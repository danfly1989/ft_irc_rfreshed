/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   User.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:03:01 by daflynn           #+#    #+#             */
/*   Updated: 2026/11/27 13:17:37 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef USER_HPP
#define USER_HPP

#include "Command.hpp"
#include <string>
#include <vector>

class User : public Command
{
	private:
	       	User();
		User(const User& other);
		User & operator=(const User & other);
	public:
		User(bool auth_required, bool reg_required, Server& server);
		virtual ~User();

		virtual void execute(Client& client, std::vector<std::string> params);


};
#endif
