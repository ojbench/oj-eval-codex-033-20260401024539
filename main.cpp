#include <iostream>
#include "src.hpp"

int main() {
  // Simple sanity to produce deterministic output for OJ runner if executed.
  sjtu::list<int> lst;
  for (int i = 0; i < 5; ++i) lst.push_back(i);
  std::cout << lst.front() << " " << lst.back() << " " << lst.size() << "\n";
  lst.pop_front();
  lst.pop_back();
  std::cout << lst.front() << " " << lst.back() << " " << lst.size() << "\n";
  return 0;
}
