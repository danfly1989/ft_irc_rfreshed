#include "Client.hpp"

Client::Client() : socket_fd(-1), ip_address(""), nickname(""), username(""), buffer(""), is_registered(false), is_authenticated(false) {}

Client::Client(Client const & other) : socket_fd(other.socket_fd), ip_address(other.ip_address), nickname(other.nickname), username(other.username), buffer(other.buffer), is_registered(other.is_registered), is_authenticated(other.is_authenticated)
{}

Client & Client::operator=(Client const & other)
{
	if(this != &other)
	{
		socket_fd = other.socket_fd;
		ip_address = other.ip_address;
		nickname = other.nickname;
		username = other.username;
		buffer = other.buffer;
		is_registered = other.is_registered;
		is_authenticated = other.is_authenticated;
	}
	return *this;
}

Client::Client(int socket_fd, const std::string & ip_address) : socket_fd(socket_fd), ip_address(ip_address), nickname(""), username(""), buffer(""), is_registered(false), is_authenticated(false)
{}

Client::~Client(){}

bool Client::hasCompleteLine() const
{
	return buffer.find("\r\n") != std::string::npos ||
		buffer.find('\n') != std::string::npos;
}

//removing excess \r characters right now with an extra two lines instead
//of dealing with it later like the Yerevan project. It only costs two
//extra lines. 
std::string Client::extractLine()
{
	if(!hasCompleteLine())
		return "";

	size_t pos = buffer.find("\r\n");
	bool hasCRLF = (pos != std::string::npos);

	if(!hasCRLF)
		pos = buffer.find('\n');
	if(pos == std::string::npos)
		return "";
	std::string line = buffer.substr(0, pos);
	//remove the terminator
	buffer.erase(0, pos + (hasCRLF ? 2 : 1));
	return line; 
}

void Client::appendToBuffer(const char* data, size_t size)
{
	buffer.append(data, size);
}

int Client::getSocketFd() const
{
	return socket_fd;
}

bool Client::isAuthenticated() const
{
	return is_authenticated;
}

void Client::setAuthenticated(bool authenticated)
{
	is_authenticated = authenticated;
}

//nickname
std::string Client::getNickname() const
{
	return nickname;
}

void Client::setNickname(const std::string& nick)
{
	nickname = nick;
}

//ipAddress
std::string Client::getIpAddress() const
{
	return ip_address;
}

//username
std::string Client::getUsername() const
{
	return username;
}

void Client::setUsername(const std::string& user)
{
	username = user;	
}

//registration
bool Client::isRegistered() const
{
	return is_registered;
}

void Client::setRegistered(bool registered)
{
	is_registered = registered;
}

//buffer
void Client::setBuffer(const std::string& buf)
{	
	buffer = buf; 
}

char* Client::getReadBuffer()
{
	return read_buffer;
}

void Client::setReadBuffer(const char *buf, size_t size)
{
	size_t copySize = (size < BUFFER_SIZE) ? size : BUFFER_SIZE;
	for(size_t i = 0; i < copySize; ++i)
		read_buffer[i] = buf[i];
}

std::vector<std::string> Client::getChannels() const
{
	return channels;
}

void Client::addChannel(const std::string& channel)
{
	for (size_t i =0; i < channels.size(); ++i)
	{
		if(channels[i] == channel)
			return;
	}
	channels.push_back(channel);
}

void Client::removeChannel(const std::string& channel){
	for(size_t i = 0; i < channels.size(); ++i)
	{
		if(channels[i] == channel)
		{
			channels.erase(channels.begin() + i);
			return;
		}
	}
}