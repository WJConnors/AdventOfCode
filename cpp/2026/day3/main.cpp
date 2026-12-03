#include <cstdint>
#include <fstream>
#include <iostream>
#include <mdspan>
#include <ranges>
#include <string>
#include <vector>

int main() {
	std::ifstream file{"text.txt"};

	std::vector<std::uint8_t> data;
	std::vector<std::vector<int>> rows;

	std::string line;
	std::size_t width = 0;
	for (int y = 0; std::getline(file, line); y++) {
		width = line.size();
		auto &row = rows.emplace_back();

		for (auto [x, c] : std::views::enumerate(line)) {
			bool isTree = c == '#';
			data.push_back(isTree);
			if (isTree)
				row.push_back(x);
		}
	}

	std::mdspan grid(data.data(), rows.size(), width);
	int count = 0;
	for (auto [y, row] : std::views::enumerate(rows)) {
		for (int i = 0; (i + 1) < row.size(); i++) {
			for (int j = i + 1; j < row.size(); j++) {
			    int x1 = row[i];
				int x2 = row[j];
				int y_lookup = y + (x2 - x1);
				if (y_lookup >= grid.extent(0))
					break;
				if (grid[y_lookup, x1] && grid[y_lookup, x2])
					++count;
			}
		}
	}

	std::cout << count << '\n';
}
