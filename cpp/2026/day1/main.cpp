#include <algorithm>
#include <charconv>
#include <fstream>
#include <functional>
#include <iostream>
#include <memory>
#include <unordered_map>
#include <vector>
#include <ranges>


int main() {
    /*
	std::ifstream file{"text.txt", std::ios::binary | std::ios::ate};
	const auto size = file.tellg();
	auto data = std::make_unique_for_overwrite<char[]>(size);
	file.seekg(0);
	file.read(data.get(), size);

	const char *ptr = data.get();
	const char *end = ptr + file.gcount();

	std::unordered_map<int, int> counter;

	while (ptr < end) {
		int value;
		ptr = std::from_chars(ptr, end, value).ptr + 1;

		++counter[value];
		}
		*/

	// The above is an example of doing this without using streams
	// It's likely more efficient but not worth how much less simple it is
	std::ifstream file("text.txt");
	std::unordered_map<int, int> counter;

	int value;
	while (file >> value) {
	    ++counter[value];
	}

	std::vector<std::pair<int, int>> sorted(counter.begin(), counter.end());
	// Potential speed up with partial_sort_copy twice for top 3 and bottom 3 elements
	std::ranges::sort(
	    sorted,
	    std::ranges::greater{},
		&std::pair<int, int>::second
	);

	std::cout << "Part 1: " << sorted[0].first * sorted[1].first * sorted[2].first << '\n';
	auto rev = sorted | std::views::reverse;
	std::cout << "Part 2: " << rev[0].first * rev[1].first * rev[2].first << '\n';
}
