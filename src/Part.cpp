/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Part.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:08:54 by daflynn           #+#    #+#             */
/*   Updated: 2026/12/03 12:46:57 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Part.hpp"
#include "Server.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include <sstream>

Part::Part(bool auth_required, Server & server) : Command(auth_required, server)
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
		std::string partMsg = prefix + " PART " + channelName + " :" + reason;

	}
	_server.broadcastToChannel(channelName, partMsg);
	_server.leaveChannel(client, channelName);
	_server.leaveChannel(client,channelName);
}
