/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Part.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:19:28 by daflynn           #+#    #+#             */
/*   Updated: 2026/12/02 14:20:30 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef PART_HPP
# define PART_HPP

#include "Command.hpp"
#include <string>
#include <vector>

class Server;
class Client;

class Part : public Command
{
	public:
		Part(bool auth_required, bool reg_required, Server& server);
		~Part();

		void execute(Client& client, std::vector<std::string> params);

};

#endif