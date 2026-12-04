/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Kick.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 19:05:48 by daflynn           #+#    #+#             */
/*   Updated: 2026/12/03 19:07:36 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef KICK_HPP
#define KICK_HPP

#include "Command.hpp"
#include <string>
#include <vector>

class Server;
class Client;

class Kick : public Command
{
	public:
			Kick(bool auth_required, bool reg_required, Server& server);
			~Kick();

			virtual void execute(Client& client, std::vector<std::string> params);
};

#endif
