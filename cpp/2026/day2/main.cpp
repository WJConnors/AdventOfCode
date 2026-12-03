#include <fstream>
#include <iostream>

constexpr char chars[] = {'r', 'o', 'y', 'g', 'b', 'v'};

constexpr int char_decode(char ch) {
	switch (ch) {
	case 'r':
		return 0;
	case 'o':
		return 1;
	case 'y':
		return 2;
	case 'g':
		return 3;
	case 'b':
		return 4;
	case 'v':
		return 5;
	default:
		return -1;
	}
}

int calc_distance(int start, int dest) { return ((dest - start + 5) % 6) + 1; }

int main() {

	int distance_lookup[6][6];
	for (char c : chars) {
		for (char d : chars) {
			int start = char_decode(c);
			int dest = char_decode(d);
			distance_lookup[start][dest] = calc_distance(start, dest);
		}
	}

	std::ifstream file{"text.txt"};
	char start = 'r';
	char dest;
	int distance = 0;
	int char_count[6] = {};

	while (file >> dest) {
		int dest_num = char_decode(dest);
		distance += distance_lookup[char_decode(start)][dest_num];
		++char_count[dest_num];
		start = dest;
	}

	std::cout << "Part 1: " << distance << '\n';

	int total_chars = char_count[0] + char_count[1] + char_count[2] + char_count[3] +
	                  char_count[4] + char_count[5];

	int mathematical_distance = total_chars * 6;
	for (int i : char_count) {
	    if (i > 0) mathematical_distance--;
	}

	std::cout << "Part 2: " << mathematical_distance << '\n';
}
