/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Join.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:18:18 by daflynn           #+#    #+#             */
/*   Updated: 2026/12/02 17:07:26 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Command.hpp"
#include <vector>
#include <string>

class Server;
class Client;

class Join : public Command
{
        public:
                Join(bool auth_required, Server & server);
                ~Join();

                virtual void    execute(Client& client, std::vector<std::string> params);


};

