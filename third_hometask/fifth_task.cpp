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

class LabLock {
public:
  explicit LabLock(std::string name)
      : name_(std::move(name)), acquired_(false) {
    if (active_ >= 1) {
      throw std::runtime_error("resource busy");
    }
    acquired_ = true;
    ++active_;
    std::cout << "acquired " << name_ << '\n';
  }

  ~LabLock() {
    if (acquired_) {
      --active_;
      std::cout << "released " << name_ << '\n';
    }
  }

  LabLock(const LabLock &) = delete;
  LabLock &operator=(const LabLock &) = delete;

  LabLock(LabLock &&other) noexcept
      : name_(std::move(other.name_)), acquired_(other.acquired_) {
    other.acquired_ = false;
  }

  LabLock &operator=(LabLock &&other) noexcept {
    if (this != &other) {
      if (acquired_) {
        --active_;
        std::cout << "released " << name_ << '\n';
      }
      name_ = std::move(other.name_);
      acquired_ = other.acquired_;
      other.acquired_ = false;
    }
    return *this;
  }

  void use() const {
    if (!acquired_) {
      throw std::runtime_error("use on released resource");
    }
    std::cout << "using " << name_ << '\n';
  }

  void rename(const std::string &new_name) {
    if (!acquired_) {
      throw std::runtime_error("rename on released resource");
    }
    std::cout << "renamed " << name_ << " -> " << new_name << '\n';
    name_ = new_name;
  }

  static int active() { return active_; }

private:
  std::string name_;
  bool acquired_;
  static int active_;
};

int LabLock::active_ = 0;

int main() {
  {
    LabLock guard("lab-printer");
    guard.use();
    guard.rename("lab-printer-2");
  }
  std::cout << (LabLock::active() == 0 ? "free" : "busy") << '\n';

  try {
    LabLock guard("lab-printer");
    LabLock moved(std::move(guard));
    moved.use();
    guard.use();
  } catch (const std::runtime_error &e) {
    std::cout << "error: " << e.what() << '\n';
  }
  std::cout << (LabLock::active() == 0 ? "free" : "busy") << '\n';

  return 0;
}
