/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartie <tchartie@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 19:39:53 by tchartie          #+#    #+#             */
/*   Updated: 2026/12/08 14:20:13 by tchartie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "light.hpp"

int	eccentricity(std::map<str, std::set<str> >& g, const str& start) {
	std::map<str, int>	dist;
	std::queue<str>		q;
	int					maxd = 0;

	dist[start] = 0;
	q.push(start);
	while (!q.empty()) {
		str cur = q.front();
		q.pop();
		maxd = std::max(maxd, dist[cur]);
		for (std::set<str>::iterator it = g[cur].begin(); it != g[cur].end(); ++it) {
			if (dist.find(*it) == dist.end()) {
				dist[*it] = dist[cur] + 1;
				q.push(*it);
			}
		}
	}
	return (maxd);
}

int	main(void) {
	std::ifstream	inputFile("input.txt");
	if (!inputFile.is_open()) {
		std::cerr << "Error: Could not open file" << std::endl;
		return (1);
	}

	std::map<str, std::set<str> >	graph;
	str								line;

	while (inputFile >> line) {
		size_t pos = line.find('-');
		if (pos == str::npos)
			continue;
		str					base = line.substr(0, pos);
		std::stringstream	flux(line.substr(pos + 1));
		str					part;
		while (std::getline(flux, part, ',')) {
			graph[base].insert(part);
			graph[part].insert(base);
		}
	}

	str	best;
	int	bestEcc = -1;
	for (std::map<str, std::set<str> >::iterator it = graph.begin(); it != graph.end(); ++it) {
		int e = eccentricity(graph, it->first);
		if (bestEcc == -1 || e < bestEcc) {
			bestEcc = e;
			best = it->first;
		}
	}
	std::cout << "The ID of the middle button is: " << best << std::endl;
	return (0);
}
