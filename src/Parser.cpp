/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Parser.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/23 18:34:55 by daflynn           #+#    #+#             */
/*   Updated: 2026/12/03 19:30:34 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parser.hpp"
#include "Pass.hpp"
#include <sstream>
#include <vector>
#include <algorithm>
#include <cctype>
#include <iostream>
#include "Nick.hpp"
#include "Server.hpp"
#include "User.hpp"
#include "Join.hpp"
#include "Privmsg.hpp"
#include "Part.hpp"
#include "Kick.hpp"

Parser::Parser(Server & server) : _server(server)
{	
	//initating the commands map
	_commands["PASS"] = new Pass(false, false, _server);
	_commands["NICK"] = new Nick(true, false, _server);
	_commands["USER"] = new User(true, false, _server);
	_commands["JOIN"] = new Join(true, true, _server);
	_commands["PRIVMSG"] = new Privmsg(true, true, _server);
	_commands["PART"] = new Part(true, true, _server); 
	_commands["KICK"] = new Kick(true, true, _server);
}

//naive attempt to loop over commands in destructor.
Parser::~Parser()
{
	std::map<std::string, Command*>::iterator i;
	i = _commands.begin();

	while(i != _commands.end())
	{
		delete i->second;
		++i;
	}
	_commands.clear();
}

void	Parser::invoke(Client & client, const std::string & line)
{
	size_t pos = 0;
	//skip spaces
	while(pos < line.size() &&(line[pos] == ' '||line[pos]=='\t'))
		++pos;
	//cancel if increment has gone beyond line size
	if(pos >= line.size())
		return;
	//start incrementing from first valid character
	size_t cmdStart = pos;
	while(pos < line.size() && line[pos]!=' ' && line[pos] != '\t')
		++pos;
	//extract the substring to isolate the command
	std::string rawCmd = line.substr(cmdStart, pos - cmdStart);
	
	//convert to upper case
	std::string upper;
	upper.resize(rawCmd.size());
	std::transform(rawCmd.begin(), rawCmd.end(), upper.begin(), ::toupper);

	// Parse remaining arguments into params; a leading ':' keeps the rest
	// of the line (including spaces) as a single trailing parameter.
	std::vector<std::string> params;
	while(pos < line.size())
	{
		while(pos < line.size() && (line[pos] == ' ' || line[pos] == '\t'))
			++pos;
		if(pos >= line.size())
			break;
		if(line[pos] == ':')
		{
			params.push_back(line.substr(pos+1));
			break;
		}
		size_t argStart = pos;
		while(pos < line.size() && line[pos] != ' ' && line[pos] != '\t')
			++pos;
		params.push_back(line.substr(argStart, pos - argStart));
	}

	//ensure command is valid and return relevant error if not
	std::map<std::string, Command*>::iterator it = _commands.find(upper);
	if(it == _commands.end())
	{
		_server.sendReply(client.getSocketFd(),"421 "+ rawCmd + " :Unknown Command");
	}
	else
	{
		Command* cmd = it->second;
		if(cmd->auth_required() && (!client.isAuthenticated()))
		{
			_server.sendReply(client.getSocketFd(), "464 :Password required");
			return;
		}
		if(cmd->reg_required() && !client.isRegistered())
		{
			std::string nick = client.getNickname().empty() ? "*" : client.getNickname();
			_server.sendReply(client.getSocketFd(), "451 " + nick + " :You have not registered");
			return;
		}
		//launches the valid command
		cmd->execute(client,params);
	}//END OF ELSE BLOCK


}
