/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Join.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:18:18 by daflynn           #+#    #+#             */
/*   Updated: 2026/12/03 12:32:49 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef JOIN_HPP
#define JOIN_HPP

#include "Command.hpp"
#include <vector>
#include <string>

class Server;
class Client;

class Join : public Command
{
        public:
                Join(bool auth_required, bool reg_required, Server & server);
                ~Join();

                virtual void    execute(Client& client, std::vector<std::string> params);


};

#endif
