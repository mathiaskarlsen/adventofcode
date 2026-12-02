#include <fstream>
#include <iostream>

int main() {
  std::string myText;
  std::ifstream MyReadFile("inputs/01.txt");

  while (getline(MyReadFile, myText)) {
    std::cout << myText;
  }
  MyReadFile.close();
}
