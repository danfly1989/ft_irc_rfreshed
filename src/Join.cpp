/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Join.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:59:34 by daflynn           #+#    #+#             */
/*   Updated: 2026/12/03 18:49:23 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Join.hpp"
#include "Server.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include <sstream>

Join::Join(bool auth_required, bool reg_required, Server & server) : Command(auth_required, reg_required, server){}

Join::~Join(){}

void    Join::execute(Client& client, std::vector<std::string> params)

{
	if(!client.isRegistered())
	{
		_server.sendReply(client.getSocketFd(), "451 * :You have not registered");
		return;
	}

	if(params.empty() || params[0].empty())
	{
		_server.sendReply(client.getSocketFd(), "461 " + client.getNickname() + "JOIN :Not enough parameters");
		return;
	}

	std::stringstream ss(params[0]);
	std::string channelName;
	while(std::getline(ss, channelName, ','))
	{
		if(channelName.empty())
			continue;
		if(channelName[0] != '#' && channelName[0] != '&')
		{
			_server.sendReply(client.getSocketFd(), "403 " + client.getNickname() + " " + channelName + " :No such channel");
			continue;
		}

		Channel* existing = _server.getChannel(channelName);
		
		//prevent duplicate join
		if(existing && existing->hasUser(&client))
			continue;

		Channel* channel = _server.joinChannel(client,channelName);
		if(!channel)
			continue;

		std::string prefix = ":" + client.getNickname() + "!" + client.getUsername() + "@" + client.getIpAddress();
			std::string joinMsg = prefix + " JOIN :"+channelName;

		//notify channel members, including the joiner
		_server.broadcastToChannel(channelName, joinMsg);

		//create user list for RPL_NAMREPLY (353)
		std::string userList;
		std::vector<Client*> users = channel->getUsers();
		for(size_t i = 0; i < users.size();++i)
		{
			if(!users[i])
				continue;
			if(!userList.empty())
				userList+= " ";
			if(channel->isOperator(users[i]))
				userList += "@";
			userList+= users[i]->getNickname();
		}

		//send 353 (RPL_NAMREPLY) and 366 (RPL_ENDOFNAMES) to the joining client
		_server.sendReply(client.getSocketFd(),":ircserv 353 " + client.getNickname() + " = " +channelName + " :" +userList);
		_server.sendReply(client.getSocketFd(),"ircserver 366 " + client.getNickname() + " " + channelName + " :End of /NAMES list");
	}
}
