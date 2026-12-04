/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   barcode.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartie <tchartie@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 14:14:23 by tchartie          #+#    #+#             */
/*   Updated: 2026/12/04 14:14:23 by tchartie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "barcode.hpp"

size_t	shortestInstructions(cref(str) s) {
    size_t	n = s.size();

    if (n == 0)
		return (0);

    for (size_t p = 1; p <= n; ++p) {
        bool	valid = true;

        for (size_t r = 0; r < p && valid; ++r) {
            char	letter = '?';

            for (size_t i = r; i < n; i += p) {
                if (s[i] == '?')
                    continue;
                if (letter == '?')
                    letter = s[i];
                else if (letter != s[i]) {
                    valid = false;
                    break;
                }
            }
        }
        if (valid)
            return (p);
    }
    return (n);
}

int	main(void) {
	std::string filename = "input.txt";
	std::ifstream inputFile(filename);

	if (!inputFile.is_open())
	{
		ERROR RED "Error: Could not open file '" AND filename AND "'." CENDL;
		return (1);
	}

	std::vector<str>	barcode;
	str					code;

	while (inputFile >> code) {
		barcode.push_back(code);
	}

	int result = 0;

	for (size_t i = 0; i < barcode.size(); ++i) {
		int	instructions = shortestInstructions(barcode[i]);
		PRINT instructions CENDL;
		result += instructions;
	}

	inputFile.close();

	

	PRINT GREEN "The numbers of instructions needed is: " AND result CENDL;

	return (0);
}
