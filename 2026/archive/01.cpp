#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>

std::vector<int> top3_keys(const std::map<int, int> &m) {
  std::vector<std::pair<int, int>> best(std::min<std::size_t>(3, m.size()));

  std::partial_sort_copy(m.begin(), m.end(), best.begin(), best.end(),
                         [](const auto &a, const auto &b) {
                           if (a.second != b.second)
                             return a.second > b.second; // higher value first
                           return a.first < b.first; // smaller key wins ties
                         });

  std::vector<int> keys;
  for (const auto &entry : best)
    keys.push_back(entry.first);
  return keys;
}

std::array<int, 3> lowest_keys(const std::map<int, int> &m) {
  std::multimap<int, int> by_value; // value -> key
  for (auto [key, value] : m) {
    if (value != 0)
      by_value.emplace(value, key);
  }

  std::array<int, 3> keys;
  auto it = by_value.begin();
  for (int &key : keys) {
    key = it->second;
    ++it;
  }
  return keys;
}

int main() {
  std::string myText;
  std::ifstream MyReadFile("inputs/01.txt");
  std::vector<int> IDs;

  while (getline(MyReadFile, myText)) {
    // std::cout << myText << "\n";
    IDs.push_back(std::stoi(myText));
  }
  MyReadFile.close();

  int max{*std::max_element(IDs.begin(), IDs.end())};
  std::map<int, int> counter;
  for (int i = 0; i < max; i++) {
    counter[i] = std::count(IDs.begin(), IDs.end(), i);
  }
  std::vector<int> top3 = top3_keys(counter);
  int answer1 = top3[0] * top3[1] * top3[2];
  std::array<int, 3> bottom3 = lowest_keys(counter);
  int answer2 = bottom3[0] * bottom3[1] * bottom3[2];

  std::cout << "Part 1: " << answer1 << " \n";
  std::cout << "Part 2: " << answer2 << " \n";
}
