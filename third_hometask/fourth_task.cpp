#include <algorithm>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

struct Request {
  int id;
  int course;
  int priority;
};

struct IsCourse {
  int target;
  explicit IsCourse(int c) : target(c) {}
  bool operator()(const Request &r) const {
    if (target == -1)
      return true;
    return r.course == target;
  }
};

int main() {
  std::vector<Request> vec{};

  auto Filter = [&](int c) {
    IsCourse comp{c};
    std::vector<Request> new_vec{};
    for (int i = 0; i < vec.size(); ++i) {
      if (comp(vec[i]))
        new_vec.push_back(vec[i]);
    }
    vec = new_vec;
  };

  auto Print = [&]() {
    if (vec.empty()) {
      std::cout << "(empty)\n";
    } else {
      for (int i = 0; i < vec.size(); ++i) {
        std::cout << vec[i].id << ':' << vec[i].course << ':' << vec[i].priority
                  << ' ';
      }
      std::cout << '\n';
    }
  };

  while (true) {
    std::string inp;
    std::cin >> inp;
    if (inp == "add") {
      int id, course, priority;
      std::cin >> id >> course >> priority;
      vec.push_back({id, course, priority});
    } else if (inp == "print") {
      Print();
    } else if (inp == "filter_course") {
      int c;
      std::cin >> c;
      Filter(c);
    } else if (inp == "sort_priority") {
      std::sort(vec.begin(), vec.end(), [](const Request &a, const Request &b) {
        return a.priority > b.priority;
      });
    } else {
      return 0;
    }
  }
}
