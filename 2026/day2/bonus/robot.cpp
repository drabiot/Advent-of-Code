/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   robot.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartie <tchartie@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:10:53 by tchartie          #+#    #+#             */
/*   Updated: 2026/12/02 13:10:53 by tchartie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "robot.hpp"

int	main(void) {
	std::string filename = "input.txt";
	std::ifstream inputFile(filename);

	if (!inputFile.is_open())
	{
		ERROR RED "Error: Could not open file '" AND filename AND "'." CENDL;
		return (1);
	}

	std::vector<int>	instructions;
	char				color;

	instructions.push_back(1);

	while (inputFile >> color) {
		switch (color) {
			case 'r':
				instructions.push_back(1);
				break;
			case 'o':
				instructions.push_back(2);
				break;
			case 'y':
				instructions.push_back(3);
				break;
			case 'g':
				instructions.push_back(4);
				break;
			case 'b':
				instructions.push_back(5);
				break;
			case 'v':
				instructions.push_back(6);
				break;
			default:
				ERROR RED "Error: Invalid color value '" AND color AND "'." CENDL;
				return (1);
		}
	}

	sort(instructions.begin(), instructions.end(), std::greater<int>());
	std::stable_partition(instructions.begin(), instructions.end(), [](int x) {
    	return x == 1;
	});

	inputFile.close();

	int result = 0;

	for (size_t i = 1; i < instructions.size(); i++) {
		int	current = instructions[i] - instructions[i - 1];

		if (current <= 0)
			current += 6;

		result += current;
	}
	
	PRINT GREEN "The distance the robot travels is: " AND result CENDL;

	return (0);
}
