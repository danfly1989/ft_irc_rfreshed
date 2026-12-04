/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Part.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:08:54 by daflynn           #+#    #+#             */
/*   Updated: 2026/12/03 18:47:01 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Part.hpp"
#include "Server.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include <sstream>

Part::Part(bool auth_required, bool reg_required, Server & server) : Command(auth_required, reg_required, server)
{}

Part::~Part(){}

void Part::execute(Client & client, std::vector<std::string> params)
{
	if(params.empty() || params[0].empty())
	{
		_server.sendReply(client.getSocketFd(), "461 " + client.getNickname() + " PART :Not enough parameters");
		return;
	}

	std::string reason = (params.size() > 1 && !params[1].empty()) ? params[1] : client.getNickname();
	std::string prefix = ":" + client.getNickname() +  "!" + client.getUsername() + "@"+ client.getIpAddress();
	
	std::stringstream ss(params[0]);
	std::string channelName;

	while(std::getline(ss, channelName, ','))
	{
		if(channelName.empty())
			continue;
		
		Channel* ch = _server.getChannel(channelName);
		if(!ch)
		{
			_server.sendReply(client.getSocketFd(), "403 " + client.getNickname() + " " + channelName + " :No such channel");
			continue;
		}
		if(!ch->hasUser(&client))
                {
                        _server.sendReply(client.getSocketFd(), "442 " + client.getNickname() + " " + channelName + " :You're not on that channel");
                        continue;
                }
	//channelName updates on every iteration of std::getline, so partMsg
	//depends on the current iterations value (thus needs to be in the whil e loop)
		std::string partMsg = prefix + " PART " + channelName + " :" + reason;
		//broadcast before leaving is necessary because departing user 
		//must receive confirmation (irc clients depend on this
		_server.broadcastToChannel(channelName, partMsg);
        	_server.leaveChannel(client, channelName);

	}
}
