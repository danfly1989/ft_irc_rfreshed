/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Nick.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 17:43:46 by daflynn           #+#    #+#             */
/*   Updated: 2026/11/26 17:50:10 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef NICK_HPP
#define NICK_HPP

#include "Client.hpp"
#include "Server.hpp"
#include "Command.hpp"

class Nick : public Command{
	public:
		Nick(bool auth_required, bool reg_required, Server & server);
		~Nick();
		
		void execute(Client& client, std::vector<std::string> params);
};
#endif
