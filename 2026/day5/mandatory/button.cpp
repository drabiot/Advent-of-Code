/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   button.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchartie <tchartie@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 19:39:53 by tchartie          #+#    #+#             */
/*   Updated: 2026/12/05 19:39:53 by tchartie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "button.hpp"

bool	apply(const std::string &b, ll x, ll &out)
{
	std::string s = b.substr(1, b.size() - 2);
	const ll LIMIT = 1000000000000000LL;

	if (s == "bksp") {
		out = x / 10;
		return (true);
	}
	if (s == "oct") {
		str o;
		ll	t = x;

		if (t == 0)
			o = "0";
		while (t > 0) {
			o.insert(o.begin(), '0' + t % 8);
			t /= 8;
		}
		if (o.size() > 15)
			return (false);
		out = std::stoll(o);
		return (true);
	}

	size_t	arrow = s.find("->");

	if (arrow != str::npos) {
		str	n = std::to_string(x);
		for (size_t i = 0; i < n.size(); ++i)
			if (n[i] == s[0]) n[i] = s[arrow + 2];
		out = std::stoll(n);
		return (true);
	}
	if (s[0] == '*') { out = x * std::stoll(s.substr(1)); return out <= LIMIT; }
	if (s[0] == '/') { out = x / std::stoll(s.substr(1)); return (true); }
	if (s[0] == '+') { out = x + std::stoll(s.substr(1)); return out <= LIMIT; }
	if (s[0] == '-' ) { out = x - std::stoll(s.substr(1)); return (true); }
	if (isdigit(s[0])) {
		str	n = (x == 0 ? "" : std::to_string(x)) + s;
		if (n.size() > 15) return (false);
		out = std::stoll(n);
		return (true);
	}
	return (false);
}

void	explore(const std::vector<std::string> &buttons, ll x, int depth,
			 const std::string &seq, std::map<ll, std::string> &seen)
{
	if (seen.find(x) == seen.end())
		seen[x] = seq;
	if (depth == 0)
		return;
	for (size_t i = 0; i < buttons.size(); ++i) {
		ll y;
		if (apply(buttons[i], x, y))
			explore(buttons, y, depth - 1, seq + buttons[i], seen);
	}
}

int	main(void) {
	std::string filename = "input.txt";
	std::ifstream inputFile(filename);

	if (!inputFile.is_open())
	{
		ERROR RED "Error: Could not open file '" AND filename AND "'." CENDL;
		return (1);
	}

	std::vector<str>	button;
	str				 line;

	while (inputFile >> line) {
		button.push_back(line);
	}
	inputFile.close();

	for (size_t i = 0; i < button.size(); ++i) {
		PRINT BLUE "Button " AND i + 1 AND ": " AND button[i] CENDL;
	}

	std::map<ll, std::string> seen;
	explore(button, 0, 3, "", seen);

	ll result = 0;
	for (std::map<ll, std::string>::iterator it = seen.begin(); it != seen.end(); ++it) {
		result += it->first;
		std::cout << it->first << ": "
				  << (it->second.empty() ? "(no buttons pushed)" : it->second)
				  << std::endl;
	}

	PRINT GREEN "The sum of the buttons is: " AND result CENDL;

	return (0);
}
