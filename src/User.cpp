/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   User.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:06:08 by daflynn           #+#    #+#             */
/*   Updated: 2026/12/01 13:36:46 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "User.hpp"
#include "Server.hpp"

User::User(bool auth_required, bool reg_required, Server & server) : Command(auth_required, reg_required, server){}

User::~User(){}

void User::execute(Client & client, std::vector<std::string> params)
{
	if(!client.isAuthenticated())
		return;
	if(client.isRegistered())
	{
		_server.sendReply(client.getSocketFd(), "462 :You may not reregister");
			return;
	}

	if(params.size()<4)
	{
		_server.sendReply(client.getSocketFd(), "461 USER :not enough parameters");
		return;
	}
	client.setUsername(params[0]);

	if(!client.getNickname().empty())
	{
		client.setRegistered(true);
		_server.sendReply(client.getSocketFd(),
		"001 " + client.getNickname() + " :Welcome to the Internet Relay Network "
		+ client.getNickname() + "!" + params[0] + "@" + client.getIpAddress());
	}
}

