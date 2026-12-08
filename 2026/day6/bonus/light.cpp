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

std::map<str, int>	bfs(Graph& g, const str& start) {
	std::map<str, int>	dist;
	std::queue<str>		q;

	dist[start] = 0;
	q.push(start);
	while (!q.empty()) {
		str cur = q.front();
		q.pop();
		for (std::set<str>::iterator it = g[cur].begin(); it != g[cur].end(); ++it) {
			if (dist.find(*it) == dist.end()) {
				dist[*it] = dist[cur] + 1;
				q.push(*it);
			}
		}
	}
	return (dist);
}

P	transform(P p, int swp, int sx, int sy) {
	if (swp)
		std::swap(p.first, p.second);
	return (P(p.first * sx, p.second * sy));
}

int	main(void) {
	std::ifstream	inputFile("input.txt");
	if (!inputFile.is_open()) {
		std::cerr << "Error: Could not open file" << std::endl;
		return (1);
	}

	Graph	graph;
	str		line;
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

	std::vector<str>	corners;
	for (Graph::iterator it = graph.begin(); it != graph.end(); ++it)
		if (it->second.size() == 2)
			corners.push_back(it->first);

	str					A = corners[0];
	std::map<str, int>	dA = bfs(graph, A);

	str	B;
	int	best = -1;
	for (size_t i = 1; i < corners.size(); ++i) {
		if (best == -1 || dA[corners[i]] < best) {
			best = dA[corners[i]];
			B = corners[i];
		}
	}
	int					N = best + 1;
	std::map<str, int>	dB = bfs(graph, B);

	std::map<str, P>	pos;
	for (Graph::iterator it = graph.begin(); it != graph.end(); ++it) {
		int a = dA[it->first], b = dB[it->first];
		int y = (a + b - (N - 1)) / 2;
		int x = a - y;
		pos[it->first] = P(x, y);
	}

	P	target[3] = { P(47, 30), P(29, 59), P(56, 35) };
	str	ids[3] = { "1", "2", "3" };

	for (int swp = 0; swp < 2; ++swp)
	for (int sx = -1; sx <= 1; sx += 2)
	for (int sy = -1; sy <= 1; sy += 2) {
		P	p1 = transform(pos[ids[0]], swp, sx, sy);
		int	tx = target[0].first - p1.first;
		int	ty = target[0].second - p1.second;
		bool ok = true;
		for (int k = 1; k < 3; ++k) {
			P p = transform(pos[ids[k]], swp, sx, sy);
			if (p.first + tx != target[k].first || p.second + ty != target[k].second)
				ok = false;
		}
		if (ok) {
			P r = transform(pos["2026"], swp, sx, sy);
			std::cout << "Light 2026 is at: " << r.first + tx << "," << r.second + ty << std::endl;
			return (0);
		}
	}
	std::cerr << "No valid orientation found" << std::endl;
	return (1);
}
