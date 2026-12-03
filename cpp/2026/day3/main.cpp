#include <fstream>
#include <string>
#include <iostream>

int main() {
    std::ifstream file{"text.txt"};
    std::string line;
    for (int y = 0; std::getline(file, line); y++) {
        for (auto x = line.find('#'); x!= std::string::npos; x = line.find('#', x + 1)) {
            std::cout << x << ' ' << y << '\n';
        }
    }
}
