#include <array>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

std::vector<std::pair<char, int>> characters;

int num_instructions(const std::string_view line) {
	int length = line.length();
	for (int i = 0; i < length; i++) {
		char c = line[i];
		if (c == '?')
			continue;
		characters.emplace_back(std::pair{c, i});
	}
	for (int i = 1; i <= length; i++) {
		std::unordered_map<int, char> testing;
		bool passed = true;
		for (auto ch : characters) {
			int num = ch.second % i;
			if (auto test = testing.find(num); test != testing.end()) {
				if (test->second != ch.first) {
					passed = false;
					break;
				}
			} else {
				testing[num] = ch.first;
			}
		}
		if (passed)
			return i;
	}
	return -1;
}

int main() {
	std::ifstream file{"text.txt"};
	int total = 0;
	std::string line;
	while (std::getline(file, line)) {
		int i = num_instructions(line);
		if (i == -1) {
			std::cout << "error: " << line << '\n';
			return 0;
		}
		characters.clear();
		total += i;
	}
	std::cout << total << '\n';
}
