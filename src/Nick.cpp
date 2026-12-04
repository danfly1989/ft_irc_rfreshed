/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Nick.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 21:05:50 by daflynn           #+#    #+#             */
/*   Updated: 2026/12/01 13:38:15 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Nick.hpp"
#include "Client.hpp"
#include "Server.hpp"

Nick::Nick(bool auth_required, bool reg_required, Server & server) : Command(auth_required, reg_required, server)
{
}

Nick::~Nick()
{}

void Nick::execute(Client & client, std::vector<std::string> params)
{
	if(params.empty() || params[0].empty())
	{
		_server.sendReply(client.getSocketFd(), "431 :No nickname given");
		return;
	}

	const std::string& newNick = params[0];

	if(_server.isNicknameInUse(newNick, &client))
	{
		_server.sendReply(client.getSocketFd(), "433 " + newNick + " :Nickname is already in use");
		return;
	}

	std::string oldNick = client.getNickname();
	client.setNickname(newNick);

	if(oldNick.empty())
		_server.sendReply(client.getSocketFd(), "NOTICE :Nickname set to " + newNick);
	else
		_server.sendReply(client.getSocketFd(),":"+oldNick+"!"+client.getUsername()+"@"+client.getIpAddress()+ " NICK :" + newNick);

	if(!client.isRegistered() && !client.getUsername().empty())
	{
		client.setRegistered(true);


		_server.sendReply(client.getSocketFd(),"001 " + client.getNickname() + " :Welcome to the Internet Relay Network "
	+client.getNickname() + "!" + client.getUsername()+"@"+client.getIpAddress());
	}	
}
