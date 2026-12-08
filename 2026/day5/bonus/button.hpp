/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   button.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartie <tchartie@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 19:41:08 by tchartie          #+#    #+#             */
/*   Updated: 2026/12/08 14:15:50 by tchartie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUTTON_HPP
#define BUTTON_HPP

# include <string>
# include <iostream>
# include <fstream>
# include <map>
# include <algorithm>
# include <vector>
# include <set>
# include <queue>

//COLOR
# define BASE_COLOR	"\033[0m"
# define GRAY 		"\033[0;90m"
# define RED 		"\033[0;91m"
# define GREEN 		"\033[0;92m"
# define YELLOW 	"\033[0;93m"
# define BLUE 		"\033[0;94m"
# define MAGENTA	"\033[0;95m"
# define CYAN 		"\033[0;96m"
# define WHITE		"\033[0;97m"

# define AND	<<
# define PRINT	std::cout AND
# define ERROR	std::cerr AND
# define NLINE	PRINT std::endl
# define ENDL	AND std::endl
# define CENDL	AND BASE_COLOR ENDL
# define TAB	"\t"

typedef std::string str;
# define cref(type) const type &
# define ref(type) type &
typedef long long ll;


#endif // BUTTON_HPP
