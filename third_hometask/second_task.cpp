#include <concepts>
#include <iostream>
#include <ostream>
#include <string>
#include <utility>
#include <vector>

template <typename T>
concept Out = requires(std::ostream &os, const T &v) {
  { os << v } -> std::convertible_to<std::ostream &>;
};

template <typename T>
concept Eq = requires(const T &a, const T &b) {
  { a == b } -> std::convertible_to<bool>;
};

template <typename T>
concept OutEq = Out<T> && Eq<T>;

template <typename T1, typename T2>
  requires OutEq<T1> && OutEq<T2>
class Pair {
public:
  T1 first;
  T2 second;

  Pair(T1 a, T2 b) : first(std::move(a)), second(std::move(b)) {}

  friend bool operator==(const Pair &a, const Pair &b) {
    return a.first == b.first && a.second == b.second;
  }

  friend std::ostream &operator<<(std::ostream &os, const Pair &p) {
    os << '(' << p.first << ", " << p.second << ')';
    return os;
  }
};

template <typename T1, typename T2>
  requires OutEq<T1> && OutEq<T2>
Pair<T2, T1> swap_parts(const Pair<T1, T2> &p) {
  return Pair<T2, T1>(p.second, p.first);
}

int main() {
  std::vector<Pair<std::string, int>> room;
  std::vector<Pair<int, std::string>> course;

  auto EqCmd = [&]() {
    std::string which;
    if (!(std::cin >> which)) {
      std::cout << "error\n";
      return;
    }
    long i, j;
    if (!(std::cin >> i >> j)) {
      std::cout << "error\n";
      return;
    }
    if (which == "room") {
      if (i < 0 || j < 0 || static_cast<std::size_t>(i) >= room.size() ||
          static_cast<std::size_t>(j) >= room.size()) {
        std::cout << "error\n";
        return;
      }
      std::cout << (room[i] == room[j] ? "equal\n" : "not equal\n");
    } else if (which == "course") {
      if (i < 0 || j < 0 || static_cast<std::size_t>(i) >= course.size() ||
          static_cast<std::size_t>(j) >= course.size()) {
        std::cout << "error\n";
        return;
      }
      std::cout << (course[i] == course[j] ? "equal\n" : "not equal\n");
    } else {
      std::cout << "error\n";
    }
  };

  auto Find = [&]() {
    std::string which;
    if (!(std::cin >> which)) {
      std::cout << "error\n";
      return;
    }
    if (which == "room") {
      std::string name;
      if (!(std::cin >> name)) {
        std::cout << "error\n";
        return;
      }
      for (const auto &p : room) {
        if (p.first == name) {
          std::cout << p << '\n';
          return;
        }
      }
      std::cout << "error\n";
    } else {
      std::cout << "error\n";
    }
  };

  auto Print = [&]() {
    std::string which;
    if (!(std::cin >> which)) {
      std::cout << "error\n";
      return;
    }
    if (which == "room") {
      for (std::size_t i = 0; i < room.size(); ++i) {
        if (i)
          std::cout << ' ';
        std::cout << room[i];
      }
      std::cout << '\n';
    } else if (which == "course") {
      for (std::size_t i = 0; i < course.size(); ++i) {
        if (i)
          std::cout << ' ';
        std::cout << course[i];
      }
      std::cout << '\n';
    } else {
      std::cout << "error\n";
    }
  };

  auto Put = [&]() {
    std::string which;
    if (!(std::cin >> which)) {
      std::cout << "error\n";
      return;
    }
    if (which == "room") {
      std::string name;
      int aud;
      if (!(std::cin >> name >> aud)) {
        std::cout << "error\n";
        return;
      }
      room.emplace_back(name, aud);
    } else if (which == "course") {
      int slot;
      std::string title;
      if (!(std::cin >> slot >> title)) {
        std::cout << "error\n";
        return;
      }
      course.emplace_back(slot, title);
    } else {
      std::cout << "error\n";
    }
  };

  std::string cmd;
  while (std::cin >> cmd) {
    if (cmd == "put") {
      Put();
    } else if (cmd == "print") {
      Print();
    } else if (cmd == "find") {
      Find();
    } else if (cmd == "eq") {
      EqCmd();
    } else if (cmd == "quit") {
      return 0;
    } else {
      std::cout << "error\n";
    }
  }
  return 0;
}
