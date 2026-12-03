#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
using namespace std::string_view_literals;

int main() {
  std::string myText;
  std::ifstream MyReadFile("inputs/02.txt");
  std::getline(MyReadFile, myText);
  MyReadFile.close();

  int P = 0;
  int rotations = 0;
  int lowest = 6;
  for (auto &c : myText) {
    int C = static_cast<int>("roygbv"sv.find(c));

    // part 1
    rotations += (C <= P);
    P = C;

    // part 2
    if (C != 0)
      lowest = std::min(lowest, C);
  }

  std::cout << "Part 1: " << 6 * rotations + P << '\n';
  std::cout << "Part 2: " << 6 * std::ssize(myText) - (6 - lowest) << '\n';
}
