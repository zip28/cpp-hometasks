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

class Draft {
public:
  std::unique_ptr<char[]> data_;
  std::size_t capacity_ = 0;
  std::size_t size_ = 0;

  Draft() = default;
  ~Draft() = default;

  Draft(const Draft &other)
      : data_(other.capacity_ ? std::make_unique<char[]>(other.capacity_)
                              : nullptr),
        capacity_(other.capacity_), size_(other.size_) {
    if (other.size_)
      std::memcpy(data_.get(), other.data_.get(), other.size_);
  }

  Draft(Draft &&other)
      : data_(std::move(other.data_)),
        capacity_(std::exchange(other.capacity_, 0)),
        size_(std::exchange(other.size_, 0)) {}

  Draft &operator=(Draft other) {
    swap(*this, other);
    return *this;
  }

  friend void swap(Draft &a, Draft &b) {
    using std::swap;
    swap(a.data_, b.data_);
    swap(a.capacity_, b.capacity_);
    swap(a.size_, b.size_);
  }

  void append(const char *src, std::size_t n) {
    if (n == 0)
      return;
    if (size_ + n > capacity_) {
      const std::size_t new_cap = std::max(capacity_ * 2, size_ + n);
      auto new_data = std::make_unique<char[]>(new_cap);
      if (size_)
        std::memcpy(new_data.get(), data_.get(), size_);
      data_ = std::move(new_data);
      capacity_ = new_cap;
    }
    std::memcpy(data_.get() + size_, src, n);
    size_ += n;
  }

  void append(const char *s) {
    if (s)
      append(s, std::strlen(s));
  }

  void append(const std::string s) {
    if (!s.empty())
      append(s.data(), s.size());
  }
};

int main() {
  std::map<std::string, Draft> drafts;
  while (true) {
    std::string inp;
    std::cin >> inp;
    if (inp == "new") {
      std::string name;
      std::cin >> name;
      drafts.insert({name, Draft{}});
    } else if (inp == "append") {
      std::string name, text;
      std::cin >> name >> text;
      drafts[name].append(text);
    } else if (inp == "copy") {
      std::string src, dst;
      std::cin >> dst >> src;
      drafts[dst] = drafts[src];
    } else if (inp == "move") {
      std::string src, dst;
      std::cin >> dst >> src;
      drafts[dst] = std::move(drafts[src]);
    } else if (inp == "show") {
      std::string name;
      std::cin >> name;
      if (drafts[name].size_ > 0) {
        std::cout << drafts[name].data_.get() << '\n';
      } else {
        std::cout << "(empty)\n";
      }
    } else {
      return 0;
    }
  }
}
