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
					for (size_t l = 0; l < forest[i].size(); ++l) {
						if (l > i || i + k >= forest.size() || j + k + l >= forest[i].size()) {
							break;
						}
						if (forest[i + k][j + l] == '#' &&
							forest[i + k - l][j + k + l] == '#' &&
							forest[i - l][j + k] == '#') {
							++result;
						}
					}
				}
			}
		}
	}
	
	PRINT GREEN "The map contains " AND result AND " squares." CENDL;

	return (0);
}
