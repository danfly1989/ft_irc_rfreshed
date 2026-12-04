/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Privmsg.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 13:36:45 by daflynn           #+#    #+#             */
/*   Updated: 2026/12/03 14:18:53 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PRIVMSG_HPP
#define PRIVMSG_HPP

#include "Command.hpp"
#include <string>
#include <vector>

class Server;
class Client;

class Privmsg : public Command
{
	public:
		Privmsg(bool auth_required,bool reg_required, Server& server);
		~Privmsg();

		void execute(Client& client, std::vector<std::string> params);
};

#endif
