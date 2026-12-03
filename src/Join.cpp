/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Join.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:59:34 by daflynn           #+#    #+#             */
/*   Updated: 2026/12/03 12:45:52 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Join.hpp"
#include "Server.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include <sstream>

Join::Join(bool auth_required, Server & server) : Command(auth_required, server){}

Join::~Join(){}

       void    Join::execute(Client& client, std::vector<std::string> params)

{
	if(params.empty() || params[0].empty())
	{
		_server.sendReply(client.getSocketFd(), "461 " + client.getNickname() + " JOIN :Not enough parameters" );
		return;
	}
	std::stringstream ss(params[0]);
	std::string channelName;
	while(std::getline(ss,channelName, ','))
	{
		if(channelName.empty())
			continue;
		Channel* channel = _server.joinChannel(client, channelName);
		if(!channel)
			continue;
		std::string prefix = ":" + client.getNickname() + "!" + client.getUsername()+"@"+client.getIpAddress();
		std::string joinMsg = prefix + " Join :" + channelName;
	
		//Notify channel members (including the joining client)
		//Iterate channel -> sers and call _server.sendREply(member->getSocketFD, joinMsg)
		_server.broadcastToChannel(channelName, joinMsg);
	}
}
