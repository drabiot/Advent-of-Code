/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   id.cpp                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartie <tchartie@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:15:12 by tchartie          #+#    #+#             */
/*   Updated: 2026/12/08 14:15:15 by tchartie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "id.hpp"

bool	cmp(std::pair<int, int>& a, std::pair<int, int>& b) { 
	return (a.second > b.second); 
} 

long long	sort(std::map<int, int>& M) { 

	std::vector<std::pair<int, int> > sorted_list; 

	for (auto& it : M)
		sorted_list.push_back(it);

	std::sort(sorted_list.begin(), sorted_list.end(), cmp);

	return (sorted_list[0].first * sorted_list[1].first * sorted_list[2].first);
}

int	main(void) {
	str filename = "input.txt";
	std::ifstream inputFile(filename);

	if (!inputFile.is_open())
	{
		ERROR RED "Error: Could not open file '" AND filename AND "'." CENDL;
		return (1);
	}

	std::map<int, int> numbers;
	int number;

	while (inputFile >> number)
		numbers[number] += 1;

	inputFile.close();

	PRINT GREEN "The result is: " AND sort(numbers) CENDL;

	return (0);
}
