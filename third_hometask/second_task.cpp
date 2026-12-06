#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

template <typename T1, typename T2> class Pair {
public:
  T1 first;
  T2 second;

  Pair(T1 a, T2 b) : first(a), second(b) {}

  void Print() { std::cout << first << ' ' << second << '\n'; }

  friend bool operator==(const Pair &a, const Pair &b) {
    return a.first == b.first && a.second == b.second;
  }

  friend std::ostream &operator<<(std::ostream &os, const Pair &p) {
    os << p.first << ' ' << p.second;
    return os;
  }
};

int main() {
  std::vector<Pair<std::string, int>> room;
  std::vector<Pair<int, std::string>> course;

  auto Eq = [&]() {
    std::string inp2;
    std::cin >> inp2;
    if (inp2 == "room") {
      int i, j;
      std::cin >> i >> j;
      if (room[i] == room[j]) {
        std::cout << "equal\n";
      } else {
        std::cout << "not equal\n";
      }
    }
  };

  auto Find = [&]() {
    std::string inp2;
    std::cin >> inp2;
    if (inp2 == "room") {
      std::string name;
      std::cin >> name;
      int i;
      for (i = 0; i < room.size(); ++i) {
        if (room[i].first == name) {
          break;
        }
      }
      if (i == room.size()) {
        std::cout << "error\n";
      } else {
        std::cout << i << '\n';
      }
    } else {
      int num;
      std::cin >> num;
      int i;
      for (i = 0; i < course.size(); ++i) {
        if (course[i].first == num) {
          break;
        }
      }
      if (i == course.size()) {
        std::cout << "error\n";
      } else {
        std::cout << i << '\n';
      }
    }
  };

  auto Print = [&]() {
    std::string inp2;
    std::cin >> inp2;
    if (inp2 == "room") {
      for (int i = 0; i < room.size(); ++i) {
        std::cout << room[i] << '\n';
      }
    } else {
      for (int i = 0; i < course.size(); ++i) {
        std::cout << course[i] << '\n';
      }
    }
  };

  auto Put = [&]() {
    std::string inp2;
    std::cin >> inp2;
    if (inp2 == "room") {
      std::string name;
      int num;
      std::cin >> name >> num;
      room.push_back(Pair<std::string, int>(name, num));
    } else {
      int num;
      std::string name;
      std::cin >> num >> name;
      course.push_back(Pair<int, std::string>(num, name));
    }
  };

  while (true) {
    std::string inp;
    std::cin >> inp;
    if (inp == "put") {
      Put();
    } else if (inp == "print") {
      Print();
    } else if (inp == "find") {
      Find();
    } else if (inp == "eq") {
      Eq();
    } else {
      return 0;
    }
  }
}
