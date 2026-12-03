/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zwaschwi <zwaschwi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/24 15:15:24 by zwaschwi          #+#    #+#             */
/*   Updated: 2026/12/03 13:18:57 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
#define SERVER_HPP

#include <poll.h>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sys/socket.h>
#include "Client.hpp"
#include "Channel.hpp"
#include "Parser.hpp"

class Server {
    private:
        int                             port;
        std::string                     password;
        int                             master_fd;
	std::vector<struct pollfd>	fds; 
        std::map<int, Client*>           clients;
        std::map<std::string, Channel*>  channels;
        Parser                          parser;

    public:
        Server(int port, std::string password);
        Server(Server const & other);
        Server& operator=(Server const & other);
        ~Server();
	void run();
        
        int getPort() const;
        std::string getPassword() const;
        int getMasterFd() const;
        std::map<int, Client*> getClients() const;
        std::map<std::string, Channel> getChannels() const;
        
        void setPort(int port);
        void setPassword(const std::string& password);
        void setMasterFd(int fd);
        
        void addClient(int fd, Client* client);
        void removeClient(int fd);
        void addChannel(const std::string& name, const Channel& channel);
        void removeChannel(const std::string& name);
        void processCommand(Client& client, const std::string& line);
        void sendReply(int client_fd, const std::string& reply);
        bool isNicknameInUse(const std::string & nickname, const Client* excludeClient = NULL) const;


        //channels
        Channel* joinChannel(Client& client, const std::string& rawname);
        Channel* getOrCreateChannel(const std::string& name);
        void leaveChannel(Client& client, const std::string& name);
	void tryRegister(Client & client);
	void broadcastToChannel(const std::string& channelName, const std::string& message, const Client* excludeClient =NULL);
Client*	findClientByNick(const std::string& nickname) const;
Channel* getChannel(const std::string& channelName) const;

};

#endif
