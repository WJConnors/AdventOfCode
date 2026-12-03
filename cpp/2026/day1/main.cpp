#include <algorithm>
// #include <charconv>
#include <fstream>
#include <iostream>
// #include <memory>
#include <unordered_map>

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

	std::pair<int, int> most[3];
	std::ranges::partial_sort_copy(
	    counter,
	    most,
	    std::ranges::greater{},
	    &std::pair<const int, int>::second,
	    &std::pair<int, int>::second
	);
	std::cout << "Part 1: " << most[0].first * most[1].first * most[2].first << '\n';

	std::pair<int, int> least[3];
	std::ranges::partial_sort_copy(
	    counter,
	    least,
	    std::ranges::less{},
	    &std::pair<const int, int>::second,
	    &std::pair<int, int>::second
	);
	std::cout << "Part 2: " << least[0].first * least[1].first * least[2].first << '\n';
}
