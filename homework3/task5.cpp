// моделируется класс LabLock
// добавлен метод переименования rename(st)
// исключение - в случае Abnormal (аварийный сценарий); видно, что RAII работает, тк released выводится (=> деструктор вызывается) раньше 
//   процедуры catch (и подтверждается in_progress имеет значение false, ресурс свободен)

#include <iostream>
#include <string>

class LabLock {
private:
  std::string name_;
  bool acquired_ = false;
  bool& in_progress_;
  void release() noexcept {
    if (acquired_) {
      acquired_ = false;
      in_progress_ = false;
      std::cout << "released " << name_ << '\n';
    }
  }
public:
  explicit LabLock(std::string name, bool& in_progress) : name_(name), acquired_(true), in_progress_(in_progress) {
    in_progress_ = true;
    std::cout << "acquired " << name_ << '\n';
  }
  ~LabLock() {
    release();
  }
  LabLock(const LabLock&) = delete;
  LabLock& operator=(const LabLock&) = delete;
  void use() const {
    if (acquired_) {
      std::cout << "using " << name_ << '\n';
    }
  }
  void rename(std::string st) {
    if (acquired_) {
      name_ = st;
    }
  }
};

void Normal() {
  std::cout << "Normal >>\n";
  bool in_progress = false;
  {
    LabLock system("a_simple_name", in_progress);
    system.rename("a_very_creative_name");
    system.use();
  }
  std::cout << ((in_progress == false) ? "free" : "busy") << '\n';
}

void Abnormal() {
  std::cout << "Abnormal >>\n";
  bool in_progress = false;
  try {
    LabLock system("qwerty", in_progress);
    throw "Custom Error";
  } catch (const char* message) {
    std::cout << "error: " << message << '\n';
  }
  std::cout << ((in_progress == false) ? "free" : "busy") << '\n';
}

int main() {
  Normal();
  Abnormal();
  return 0;
}
