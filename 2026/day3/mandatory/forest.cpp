/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   forest.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartie <tchartie@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 13:54:13 by tchartie          #+#    #+#             */
/*   Updated: 2026/12/03 13:54:13 by tchartie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "forest.hpp"

int	main(void) {
	std::string filename = "input.txt";
	std::ifstream inputFile(filename);

	if (!inputFile.is_open())
	{
		ERROR RED "Error: Could not open file '" AND filename AND "'." CENDL;
		return (1);
	}

	std::vector<str>	forest;
	str					tree;

	while (inputFile >> tree) {
		forest.push_back(tree);
	}

	inputFile.close();

	int result = 0;

	for (size_t i = 0; i < forest.size(); ++i) {
		for (size_t j = 0; j < forest[i].size(); ++j) {
			if (forest[i][j] == '#') {
				for (size_t k = 1; k < forest.size(); ++k) {
					if (i + k >= forest.size() || j + k >= forest[i].size()) {
						break;
					}
					if (forest[i + k][j + k] == '#' && forest[i][j + k] == '#' && forest[i + k][j] == '#') {
							++result;
					}
				}
			}
		}
	}
	
	PRINT GREEN "The map contains " AND result AND " squares." CENDL;

	return (0);
}
