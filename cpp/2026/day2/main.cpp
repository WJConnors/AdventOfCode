#include <fstream>
#include <iostream>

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
	for (int i = 0; i < 6; i++) {
	    for (int j = 0; j < 6; j++) {
			distance_lookup[i][j] = calc_distance(i, j);
		}
	}

	std::ifstream file{"text.txt"};
	int start = 0;
	char dest;
	int distance = 0;
	int char_count[6] = {};

	while (file >> dest) {
		int dest_num = char_decode(dest);
		distance += distance_lookup[start][dest_num];
		++char_count[dest_num];
		start = dest_num;
	}

	std::cout << "Part 1: " << distance << '\n';

	int total_chars = char_count[0] + char_count[1] + char_count[2] + char_count[3] +
	                  char_count[4] + char_count[5];

	int mathematical_distance = total_chars * 6;
	for (int i : char_count) {
		if (i > 0)
			mathematical_distance--;
	}

	std::cout << "Part 2: " << mathematical_distance << '\n';
}
