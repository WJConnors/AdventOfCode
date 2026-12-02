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

	// ToDo: Optimise to mathematically calculate answer rather than work backwards
	// This has a maximum of 5 times it can walk backwards so given the limited character list it
	// might be O(1) but either way it would be better mathematically
	int long_distance = 0;
	int start_index = 0;
	int dest_index;
	for (int i = 0; i < total_chars; i++) {
		dest_index = start_index;
		while (true) {
			if (char_count[dest_index] > 0) {
				long_distance += calc_distance(start_index, dest_index);
				char_count[dest_index]--;
				start_index = dest_index;
				break;
			}
			dest_index = (--dest_index + 6) % 6;
		}
	}

	std::cout << "Part 2: " << long_distance << '\n';

	int mathematical_distance = total_chars * 6;
	for (int i : char_count) {
	    if (i > 0) mathematical_distance--;
		std::cout << i << '\n';
	}

	std::cout << "Part 2 Mathematically: " << mathematical_distance << '\n';
}
