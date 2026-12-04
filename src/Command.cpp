/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Command.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/03 11:47:17 by daflynn           #+#    #+#             */
/*   Updated: 2026/08/07 11:12:28 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Command.hpp"

Command::Command(bool auth_required, bool reg_required,  Server & server) : _auth_required(auth_required), _reg_required(reg_required), _server(server)
{
	
}

Command::Command(Command const & other) : _auth_required(other._auth_required), _server(other._server)
{

}


Command::~Command()
{

}

bool Command::auth_required () const
{
	return this->_auth_required;
}

bool Command::reg_required() const
{
	return this-> _reg_required;
}
