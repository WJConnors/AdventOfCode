#include <cstdint>
#include <fstream>
#include <iostream>
#include <mdspan>
#include <ranges>
#include <string>
#include <unordered_set>
#include <vector>

int main() {
	std::ifstream file{"text.txt"};

	std::vector<std::uint8_t> data;
	std::vector<std::vector<int>> rows;
	std::vector<std::pair<int, int>> trees;

	std::string line;
	std::size_t width = 0;
	for (int y = 0; std::getline(file, line); y++) {
		width = line.size();
		auto &row = rows.emplace_back();

		for (auto [x, c] : std::views::enumerate(line)) {
			bool isTree = c == '#';
			data.push_back(isTree);
			if (isTree) {
				row.push_back(x);
				trees.push_back(std::pair(x, y));
			}
		}
	}

	std::mdspan grid(data.data(), rows.size(), width);
	std::cout << grid.extent(0) << ' ' << grid.extent(1) << "\n\n";
	int grid_height = grid.extent(0);
	int grid_width = grid.extent(1);
	int count_p1 = 0;
	for (auto [y, row] : std::views::enumerate(rows)) {
		for (int i = 0; (i + 1) < row.size(); i++) {
			for (int j = i + 1; j < row.size(); j++) {
				int x1 = row[i];
				int x2 = row[j];
				int y_lookup = y + (x2 - x1);
				if (y_lookup >= grid_height)
					break;
				if (grid[y_lookup, x1] && grid[y_lookup, x2])
					++count_p1;
			}
		}
	}

	std::cout << "Part 1: " << count_p1 << '\n';
	// This is incredibly messy
	// ToDo: Clean this up
	int count_p2 = 0;
	for (auto [i, coord1] : std::views::enumerate(trees)) {
		std::unordered_set<int> temp_removed;
		for (int j = i + 1; j < trees.size(); j++) {
			auto coord2 = trees[j];
			if (temp_removed.contains(coord2.second * grid_width + coord2.first))
				continue;
			auto diff = std::pair(coord2.first - coord1.first, coord2.second - coord1.second);
			auto rotated_diff = std::pair(-diff.second, diff.first);
			auto coord3 =
			    std::pair(coord1.first + rotated_diff.first, coord1.second + rotated_diff.second);
			auto coord4 = std::pair(coord3.first + diff.first, coord3.second + diff.second);
			if (coord3.first < 0 || coord3.second < 0 || coord3.first >= grid_width ||
			    coord3.second >= grid_height || coord4.first < 0 || coord4.second < 0 ||
			    coord4.first >= grid_width || coord4.second >= grid_height ||
			    !grid[coord3.second, coord3.first] || !grid[coord4.second, coord4.first])
				continue;
			++count_p2;
			temp_removed.insert(coord3.second * grid_width + coord3.first);
		}
		grid[coord1.second, coord1.first] = 0;
	}

	std::cout << "Part 2: " << count_p2 << '\n';
}
