#include <algorithm>#include <algorithm>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <map>
#include <memory>
#include <ostream>
#include <string>
#include <utility>

class Draft {
public:
  Draft() = default;
  ~Draft() = default;

  Draft(const Draft &other)
      : data_(other.capacity_ ? std::make_unique<char[]>(other.capacity_)
                              : nullptr),
        capacity_(other.capacity_), size_(other.size_) {
    if (other.size_)
      std::memcpy(data_.get(), other.data_.get(), other.size_);
  }

  Draft(Draft &&other) noexcept
      : data_(std::move(other.data_)),
        capacity_(std::exchange(other.capacity_, 0)),
        size_(std::exchange(other.size_, 0)) {}

  Draft &operator=(Draft other) {
    swap(*this, other);
    return *this;
  }

  friend void swap(Draft &a, Draft &b) noexcept {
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

  void append(const std::string &s) {
    if (!s.empty())
      append(s.data(), s.size());
  }

  void clear() {
    data_.reset();
    capacity_ = 0;
    size_ = 0;
  }

  friend std::ostream &operator<<(std::ostream &os, const Draft &d) {
    if (d.size_ == 0)
      os << "(empty)";
    else
      os.write(d.data_.get(), static_cast<std::streamsize>(d.size_));
    return os;
  }

private:
  std::unique_ptr<char[]> data_;
  std::size_t capacity_ = 0;
  std::size_t size_ = 0;
};

int main() {
  std::map<std::string, Draft> drafts;
  std::string cmd;
  while (std::cin >> cmd) {
    if (cmd == "new") {
      std::string name;
      if (!(std::cin >> name))
        return 0;
      drafts.insert_or_assign(name, Draft{});
    } else if (cmd == "append") {
      std::string name, text;
      if (!(std::cin >> name >> text))
        return 0;
      drafts[name].append(text);
    } else if (cmd == "copy") {
      std::string dst, src;
      if (!(std::cin >> dst >> src))
        return 0;
      drafts[dst] = drafts[src];
    } else if (cmd == "move") {
      std::string dst, src;
      if (!(std::cin >> dst >> src))
        return 0;
      drafts[dst] = std::move(drafts[src]);
    } else if (cmd == "show") {
      std::string name;
      if (!(std::cin >> name))
        return 0;
      std::cout << drafts[name] << '\n';
    } else if (cmd == "quit") {
      return 0;
    }
  }
  return 0;
}
