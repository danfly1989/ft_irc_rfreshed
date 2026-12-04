#include "Server.hpp"
#include "Client.hpp"
#include "ServerException.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <poll.h>
#include <cstring>
#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>
#include <sstream>
#include <cctype>
#include <map>

//constructor
Server::Server(int port, std::string password) : port(port), password(password), parser(*this)
{
	master_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if(master_fd < 0)
		throw ServerException("Socket() failed");
	int opt = 1;
	setsockopt(master_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
	fcntl(master_fd, F_SETFL, O_NONBLOCK);

	//create a socket
	struct sockaddr_in addr;
	std::memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = INADDR_ANY;
	addr.sin_port = htons(port);
	
	//bind
	if(bind(master_fd, (struct sockaddr*)&addr, sizeof(addr)) <0 )
		throw ServerException("bind() failed");

	//listen
	listen(master_fd, 10);
	std::cout << "server listening on port " << port << std::endl;

	struct pollfd pfd;
	pfd.fd = master_fd;
	pfd.events = POLLIN;
	fds.push_back(pfd);
}

//destructor
Server::~Server()
{
	//free all cient objects and close
	for(std::map<int, Client*>::iterator it = clients.begin();it!=clients.end();it++)
	{
		if(it->first>=0)
			close(it->first);
		delete it->second;
	}
	clients.clear();
	//free all channel objects
	for(std::map<std::string, Channel*>::iterator it = channels.begin();it!=channels.end();it++)
	{
		delete it->second;
	}
	channels.clear();

	//close listening socket
	if(master_fd >= 0)
		close(master_fd);
}

//functions
void Server::sendReply(int client_fd, const std::string& message)
{
	std::string msg = message + "\r\n";
	send(client_fd, msg.c_str(), msg.size(), 0);
}

void Server::processCommand(Client & client, const std::string& line)
{
	parser.invoke(client,line);
	/*
	//Deprecated code to show change from original functionality
	//before being outsourced to parser.invoke()
	std::istringstream iss(line);
	std::string command;
	iss >> command;
	std::string params;
	std::getline(iss >> std::ws, params);
	for(size_t i = 0; i < command.length(); ++i)
		command[i] = std::toupper(command[i]);
	if(command == "PASS")
	{
		
		if(client->isAuthenticated())
		{
			sendReply(client->getSocketFd(), "462: You may not reregister");
			return;	
		}
		if(params == password)
		{
			client->setAuthenticated(true);
			sendReply(client->getSocketFd(), "Password accepted");
		}else
		{
			sendReply(client->getSocketFd(), "464 : Password incorrect");
		}
	}*/
}

//the bones of this entire thing
void Server::run()
{
while(true)
	{
		int ret = poll(&fds[0], fds.size(), -1);
		if(ret < 0){
			std::cerr << "poll() failed" << std::endl;
			break;
		}
		for(size_t i = 0; i < fds.size(); i++)
		{
			if(!(fds[i].revents & POLLIN))
				continue;
			if(fds[i].fd == master_fd)
			{
				struct sockaddr_in client_addr;
				socklen_t client_len = sizeof(client_addr);
				//accept
				int client_fd = accept(master_fd, (struct sockaddr*)&client_addr, &client_len );
				if(client_fd < 0)
					continue;
					//do not create a client for unusable fd
				if(fcntl(client_fd, F_SETFL, O_NONBLOCK) < 0)
				{
					close(client_fd);
					continue;
				}
				Client* newClient = new Client(client_fd, inet_ntoa(client_addr.sin_addr));
				addClient(client_fd, newClient);
				std::cout << "New client connected: fd=" << client_fd << std::endl;
				struct pollfd cpfd; 
				cpfd.fd = client_fd;
				cpfd.events = POLLIN;
				fds.push_back(cpfd);
			
			}
			else
			{
				char buf[512];
				int n = recv(fds[i].fd, buf, sizeof(buf) - 1, 0);
				if(n <= 0)
				{
					std::cout << "Client fd=" << fds[i].fd << " disconnected" <<std::endl;
					removeClient(fds[i].fd);
					//original close removed because
					//remove client already calls it
					//close(fds[i].fd);
					fds.erase(fds.begin() + i);
					--i;
				}	
				else
				{
					buf[n]  = '\0';
					//get client object for this fd
					Client* client = clients[fds[i].fd];
					if(!client)continue;

					//append the raw chunk to clients butfer
					client->appendToBuffer(buf, n);
					while(client->hasCompleteLine())
					{
						std::string line = client->extractLine();
						processCommand(*client, line);}
				}
			}
		}
	}
}

        void Server::addClient(int fd, Client* client)
	{
		clients[fd] = client;
	}
		
/*rmove client is in need of serious editing*/
	void Server::removeClient(int fd)
	{
		std::map<int, Client*>::iterator clientIt = clients.find(fd);
		if(clientIt == clients.end())
			return;
		Client* target = clientIt->second;
		if(target)
		{
			std::vector<std::string> joinedChannels;
			for (std::map<std::string, Channel*>::iterator chIt = channels.begin(); chIt != channels.end(); ++chIt)
			{
				Channel* ch = chIt->second;
				if(!ch)
					continue;
			const std::vector<Client*>& users = ch->getUsers();
		for(size_t i=0; i < users.size(); ++i)
		{
			if(users[i] == target)
			{
				joinedChannels.push_back(chIt->first);
				break;
			}
		}	
	}
			//2 leave each channel cleandly before deleting
			for(size_t i=0; i < joinedChannels.size(); ++i)
			{
				leaveChannel(*target,joinedChannels[i]);
			}
	}
	//3. close socket, erase from map and free client
	close(fd);
	clients.erase(clientIt);
	delete target;	
}

	/*Checking whether a nickname already exists within the server
	is the responsibility of the server. Call needed by Nick command
	command class*/
	bool Server::isNicknameInUse(const std::string & nickname, const Client* excludeClient) const
	{
		for(std::map<int, Client*>::const_iterator it =clients.begin(); it != clients.end(); it++)
		{
			if(!it->second)
				continue;
			if(excludeClient && it->second == excludeClient)
				continue;
			if(it->second->getNickname() == nickname)
				return true;
		}
		return false;

	}

	std::string Server::getPassword() const
{
	return this->password;
}

Channel* Server::getOrCreateChannel(const std::string& name)
{
	std::map<std::string, Channel*>::iterator it = channels.find(name);
	if(it != channels.end())
		return it->second;
	Channel* created = new Channel(name);
	channels[name] = created;
	return created;
}

Channel* Server::joinChannel(Client& client, const std::string& rawname)
{
	if(rawname.empty())
		return NULL;
	bool isNewChannel = (channels.find(rawname) == channels.end());
	Channel* channel = getOrCreateChannel(rawname);
	if(!channel->hasUser(&client))
	{
		channel->addUser(&client);
		client.addChannel(rawname);
		//if the user created the channel
		//they should be operator by default
		if(isNewChannel)
			channel->addOperator(&client);
	}
	return channel;
}

void Server::leaveChannel(Client& client, const std::string& name)
{
		if(name.empty())
			return;
		std::map<std::string, Channel*>::iterator it = channels.find(name);
		if(it == channels.end())
			return;
		Channel* channel = it->second;
		channel->removeUser(&client);
		client.removeChannel(name);
		//empty channels should not stick around
		if(channel->isEmpty())
		{
			channels.erase(it);
			delete channel;
		}
}

void Server::tryRegister(Client & client)
{
			if(client.isRegistered())
				return;
			if(client.getUsername().empty())
				return;
			if(client.getNickname().empty())
				return;
			client.setRegistered(true);
			std::string nick = client.getNickname();
			std::string user = client.getUsername();
			std::string host = client.getIpAddress();
			sendReply(client.getSocketFd(), "001 " + nick + " :Welcome to the Internet Relay Network " + nick + "!" + user + "@" + host);
}

void Server::broadcastToChannel(const std::string& channelName, const std::string& message, const Client* excludeClient)
{
if(channelName.empty())
	return;
std::map<std::string, Channel*>::iterator it = channels.find(channelName);
if(it == channels.end() || !it->second)
	return;

Channel* channel = it->second;
const std::vector<Client*>& users = channel->getUsers();
for(size_t i = 0; i < users.size();++i)
{
	Client* member = users[i];
	if(!member)
		continue;
	if(excludeClient && member == excludeClient)
		continue;
	sendReply(member->getSocketFd(), message);
	}
}

Client* Server::findClientByNick(const std::string& nickname) const
{
	if(nickname.empty())
		return NULL;
	for(std::map<int, Client*>::const_iterator it = clients.begin(); it!=clients.end(); ++it)
	{
		Client* client = it->second;
		if(client && client->getNickname() == nickname)
			return client;
	}
	return NULL;
}

Channel* Server::getChannel(const std::string& channelName) const
{
	if(channelName.empty())
		return NULL;
	std::map<std::string, Channel*>::const_iterator it = channels.find(channelName);
	if(it == channels.end())
		return NULL;
	return it->second;
}
