#include <algorithm>
#include <array>
//#include <charconv>
#include <fstream>
#include <functional>
#include <iostream>
//#include <memory>
#include <unordered_map>
#include <utility>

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

	std::array<std::pair<int, int>, 3> top;
	std::ranges::partial_sort_copy(
	    counter,
	    top,
	    std::ranges::greater{},
	    &std::pair<const int, int>::second,
	    &std::pair<int, int>::second
	);
	std::cout << "Part 1: " << top[0].first * top[1].first * top[2].first << '\n';

	std::array<std::pair<int, int>, 3> bottom;
	std::ranges::partial_sort_copy(
	    counter,
	    bottom,
	    std::ranges::less{},
	    &std::pair<const int, int>::second,
	    &std::pair<int, int>::second
	);
	std::cout << "Part 2: " << bottom[0].first * bottom[1].first * bottom[2].first << '\n';
}
