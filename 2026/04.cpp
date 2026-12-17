#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main() {
  std::string myText;
  std::ifstream MyReadFile("inputs/03.txt");
  std::vector<std::string> lines;

  // Create vector from file
  while (getline(MyReadFile, myText)) {
    // std::cout << myText << "\n";
    lines.push_back(myText);
  }
  MyReadFile.close();
  std::size_t height = lines.size();
  std::size_t width = lines[0].size();
  int squares{};
  // std::cout << "h" << height << "w" << width << '\n';
  for (std::size_t y{}; y < height; y++) {
    for (std::size_t x{}; x < width; x++) {
      if (lines[y][x] != '#')
        continue;
      for (std::size_t square_size{1};
           square_size < std::min(width - x, height - y); square_size++) {
        if (lines[y + square_size][x] != '#')
          continue;
        if (lines[y][x + square_size] != '#')
          continue;
        if (lines[y + square_size][x + square_size] != '#')
          continue;
        ++squares;
      }
    }
  }
  std::cout << "Part 1: " << squares << '\n';
  squares = 0;
  for (std::size_t y{}; y < height; y++) {
    for (std::size_t x{}; x < width; x++) {
      for (std::size_t square_size{1};
           square_size < std::min(width - x, height - y); square_size++) {
        for (std::size_t offset{0}; offset < square_size; offset++) {

          if (lines[y][x + offset] != '#')
            continue;
          if (lines[y + square_size - offset][x] != '#')
            continue;
          if (lines[y + offset][x + square_size] != '#')
            continue;
          if (lines[y + square_size][x + square_size - offset] != '#')
            continue;
          ++squares;
        }
      }
    }
  }
  std::cout << "Part 2: " << squares << '\n';
}
