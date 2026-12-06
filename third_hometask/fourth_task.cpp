#include <algorithm>
#include <functional>
#include <iostream>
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
  bool operator()(const Request &r) const { return r.course == target; }
};

void apply_filter(std::vector<Request> &vec,
                  std::function<bool(const Request &)> pred) {
  std::vector<Request> kept;
  for (const auto &r : vec)
    if (pred(r))
      kept.push_back(r);
  vec = std::move(kept);
}

int main() {
  std::vector<Request> vec;

  std::string cmd;
  while (std::cin >> cmd) {
    if (cmd == "add") {
      int id, course, priority;
      std::cin >> id >> course >> priority;
      vec.push_back({id, course, priority});
    } else if (cmd == "print") {
      if (vec.empty()) {
        std::cout << "(empty)\n";
      } else {
        for (std::size_t i = 0; i < vec.size(); ++i) {
          if (i)
            std::cout << ' ';
          std::cout << vec[i].id << ':' << vec[i].course << ':'
                    << vec[i].priority;
        }
        std::cout << '\n';
      }
    } else if (cmd == "filter_course") {
      int c;
      std::cin >> c;
      apply_filter(vec, IsCourse{c});
    } else if (cmd == "filter_priority") {
      int k;
      std::cin >> k;
      apply_filter(vec, [k](const Request &r) { return r.priority >= k; });
    } else if (cmd == "sort_priority") {
      std::sort(vec.begin(), vec.end(), [](const Request &a, const Request &b) {
        return a.priority > b.priority;
      });
    } else if (cmd == "sort_course") {
      std::sort(vec.begin(), vec.end(), [](const Request &a, const Request &b) {
        return a.course < b.course;
      });
    } else if (cmd == "quit") {
      return 0;
    } else {
      std::cout << "error\n";
    }
  }
  return 0;
}
