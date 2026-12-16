#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

int num_instructions(const std::string_view line, std::vector<std::pair<char, int>> &characters) {
	int length = line.length();
	for (int i = 0; i < length; i++) {
		char c = line[i];
		if (c == '?')
			continue;
		characters.emplace_back(std::pair{c, i});
	}
	std::vector<char> testing(length);
	std::vector<int> generation(length, 0);
	for (int i = 1; i <= length; i++) {
		bool passed = true;
		for (auto ch : characters) {
			int num = ch.second % i;
			if (generation[num] != i) {
				generation[num] = i;
				testing[num] = ch.first;
			} else if (testing[num] != ch.first) {
				passed = false;
				break;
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
	std::vector<std::pair<char, int>> characters;
	while (std::getline(file, line)) {
		int i = num_instructions(line, characters);
		if (i == -1) {
			std::cout << "error: " << line << '\n';
			return 0;
		}
		characters.clear();
		total += i;
	}
	std::cout << "Part 1: " << total << '\n';
	file.close();

	std::ifstream file_p2{"text.txt"};
	std::string lined = "";
	while (std::getline(file_p2, line)) {
		lined.append(line);
	}
	std::cout << "Part 2: " << num_instructions(lined, characters) << '\n';
}
