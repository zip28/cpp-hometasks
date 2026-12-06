//the custom command is counter of scores 6 - 7 together in the list
//to execute it type "sixseven"
#include <sstream>
#include <vector>
#include <iostream>
#include <stdexcept>

class Custom_runtime_error : public std::runtime_error {
public:
  explicit Custom_runtime_error(const std::string& msg)
    : std::runtime_error("error: " + msg) {}
};

class ParseError : public Custom_runtime_error {
public:
  explicit ParseError(const std::string& msg)
    : Custom_runtime_error(msg) {}
};

class EmptyListException : public Custom_runtime_error {
  public:
    EmptyListException() : Custom_runtime_error("The list is empty") {};
};

class InvalidScoreException : public Custom_runtime_error {
  public:
    InvalidScoreException() : Custom_runtime_error("The score is invalid") {};
};

class InvalidIdException : public Custom_runtime_error {
  public:
    InvalidIdException() : Custom_runtime_error("The ID is invalid") {};
};

class InvalidCommandException : public Custom_runtime_error {
  public:
    InvalidCommandException() : Custom_runtime_error("Unknown command") {};
};

int SixSeven(const std::vector<std::pair<int, int>>& notes) {
  int ans = 0;
  for (int i = 1; i < static_cast<int>(notes.size()); ++i) {
    if (notes[i - 1].second == 6 && notes[i].second == 7) {
      ++ans;
    }
  }
  return ans;
}

int main() {
  std::vector<std::pair<int, int>> notes;
  auto Add = [&](int id, int score) {
    if (id < 0) {
      throw InvalidIdException();
    }
    if (score < 0 || score > 10) {
      throw InvalidScoreException();
    }
    notes.push_back({id, score});
  };

  auto Undo = [&]() {
    if (notes.empty()) {
      throw EmptyListException();
    }
    notes.pop_back();
  };

  auto List = [&]() {
    if (notes.empty()) {
      std::cout << "(empty)\n";
    } else {
      for (int i = 0; i < notes.size(); ++i) {
        std::cout << notes[i].first << ':' << notes[i].second << '\n';
      }
    }
  };

  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      std::istringstream in(line);
      std::string inp;

      if (!(in >> inp)) {
        continue;
      }

      if (inp == "add") {
        int id, score;
        if (!(in >> id >> score)) {
          throw ParseError("invalid arguments");
        }
        std::string extra;
        if (in >> extra) {
          throw ParseError("invalid arguments");
        }
        Add(id, score);
      } else if (inp == "undo") {
        std::string extra;
        if (in >> extra) {
          throw ParseError("invalid arguments");
        }
        Undo();
      } else if (inp == "sixseven") {
        std::string extra;
        if (in >> extra) {
          throw ParseError("invalid arguments");
        }
        std::cout << SixSeven(notes) << '\n';
      } else if (inp == "list") {
        std::string extra;
        if (in >> extra) {
          throw ParseError("invalid arguments");
        }
        List();
      } else if (inp == "stop") {
        return 0;
      } else {
        throw InvalidCommandException();
      }
    } catch (const Custom_runtime_error& e) {
      std::cout << e.what() << '\n';
    }
  }
}
