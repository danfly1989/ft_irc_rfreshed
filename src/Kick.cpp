/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Kick.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 19:07:51 by daflynn           #+#    #+#             */
/*   Updated: 2026/12/03 19:29:26 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Kick.hpp"
#include "Server.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include <sstream>

Kick::Kick(bool auth_required, bool reg_required, Server& server) : Command(auth_required, reg_required, server)
{
}

Kick::~Kick(){}

void Kick::execute(Client& client, std::vector<std::string> params)
{
	if(params.size() < 2 || params[0].empty() || params[1].empty())
	{
		_server.sendReply(client.getSocketFd(), "461 " + client.getNickname() + " Kick :Not enough parameters" );
		return;
	}

	std::string channelName = params[0];
	Channel* channel = _server.getChannel(channelName);
	if(!channel)
	{
		_server.sendReply(client.getSocketFd(), "403 " + client.getNickname() + " " +channelName + " :No such channel");
		return;
	}
	if(!channel->hasUser(&client))
	{
		_server.sendReply(client.getSocketFd(), "442 " + client.getNickname() + " " + channelName + " :You're not on that channel");
		return;
	}
	if(!channel->isOperator(&client))
	{
		_server.sendReply(client.getSocketFd(), "482 " + client.getNickname() + " " + channelName + " :You're not channel operator");
		return;
	}

	std::string reason = (params.size() > 2 && !params[2].empty()) ? params[2] : client.getNickname();
	std::string prefix = ":" + client.getNickname() + "!" + client.getUsername() + "@" + client.getIpAddress();

	std::stringstream ss(params[1]);
	std::string targetNick;
	
	while(std::getline(ss, targetNick, ','))
	{
		if(targetNick.empty())
			continue;
		Client* target = _server.findClientByNick(targetNick);
		if(!target || !channel->hasUser(target))
		{
			_server.sendReply(client.getSocketFd(), "441 " + client.getNickname() + " " + targetNick + " " + channelName + " :They aren't on that channel");
			continue;
		}
		//broadcast BEFORE removing so the kicked user sees the banhammer being applied
		std::string kickMsg = prefix + " KICK " + channelName + " " + targetNick + " :" + reason;
		_server.broadcastToChannel(channelName, kickMsg);
		_server.leaveChannel(*target, channelName);
	}
}
