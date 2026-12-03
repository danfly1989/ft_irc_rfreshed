/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Privmsg.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 13:39:51 by daflynn           #+#    #+#             */
/*   Updated: 2026/12/03 16:22:14 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Privmsg.hpp"
#include "Server.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include <sstream>

Privmsg::Privmsg(bool auth_required, Server& server) : Command(auth_required, server){}

Privmsg::~Privmsg()
{

}

void Privmsg::execute(Client& client, std::vector<std::string> params)
{
	std::string nick = client.getNickname().empty() ? "*" : client.getNickname();
	std::cerr <<"Params.size() at this point: " << params.size() << std::endl;
	std::cerr << "Params[0]: " << params[0] << std::endl;
	std::cerr << "Params[1]: " << params[1] << std::endl;
	if(params.empty() || params[0].empty())
	{
		_server.sendReply(client.getSocketFd(), "411 " + nick + " : No recipient given (PRIVMSG)");
	       return;	
	}
	if(params.size()<2 || params.empty())
	{
		_server.sendReply(client.getSocketFd(), "412 " + nick + " :No text to send");
	}		
	std::string prefix = ":" + client.getNickname() + "!" + client.getUsername() +"@" + client.getIpAddress();
	std::string text = params[1];
	std::stringstream ss(params[0]);
	std::string target;
	while(std::getline(ss,target, ','))
	{
		if(target.empty())
			continue;
		std::string wireMsg = prefix + " PRIVMSG " + target + " :" + text;
		if(target[0] == '#' || target[0] == '&')
		{
			Channel* ch = _server.getChannel(target);
			if(!ch)
			{
				_server.sendReply(client.getSocketFd(), "403" + nick + " " + target + " :No such channel");
				continue;
			}
			_server.broadcastToChannel(target, wireMsg, &client);
		}
		else
		{
			Client* dest = _server.findClientByNick(target);
			if(!dest)
			{
				_server.sendReply(client.getSocketFd(), "401 " + nick + " " + target + " :No such nick/channel");
				continue;	
			}
		_server.sendReply(dest->getSocketFd(), wireMsg);
		}
	}
}

