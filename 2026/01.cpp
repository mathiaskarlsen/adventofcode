#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <vector>

int main() {
  std::string myText;
  std::ifstream MyReadFile("inputs/01.txt");
  std::vector<int> IDs;

  // Create vector from file
  while (getline(MyReadFile, myText)) {
    // std::cout << myText << "\n";
    IDs.push_back(std::stoi(myText));
  }
  MyReadFile.close();

  // begin solution

  std::map<int, int> counts;
  for (std::size_t i{}; i < IDs.size(); i++) {
    counts[IDs[i]] += 1;
  }

  std::sort(IDs.begin(), IDs.end(), [&counts](int a, int b) {
    if (counts.at(a) == counts.at(b))
      return a < b;

    return counts.at(a) < counts.at(b);
  });

  auto last = std::unique(IDs.begin(), IDs.end());
  IDs.erase(last, IDs.end());

  int answer1 = std::accumulate(IDs.rbegin(), IDs.rbegin() + 3, 1,
                                std::multiplies<int>{});
  int answer2 =
      std::accumulate(IDs.begin(), IDs.begin() + 3, 1, std::multiplies<int>{});

  std::cout << "Part 1: " << answer1 << " \n";
  std::cout << "Part 2: " << answer2 << " \n";
}
