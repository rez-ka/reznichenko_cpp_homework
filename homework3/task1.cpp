// добавлена команда best: вывести данные работы с лучшим результатом (исключение, если журнал уже пуст)
// оформлена одноименной функцией

#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

class LabError : public std::exception {
private: 
  std::string message_;
public:
  explicit LabError(std::string message) : message_(message) {}
  const char* what() const noexcept override {
    return message_.c_str();
  }
};

class ParseError : public LabError {
public:
  using LabError::LabError;
};

class RangeError : public LabError {
public:
  using LabError::LabError;
};

class StateError : public LabError {
public:
  using LabError::LabError;
};

void add(std::vector<std::pair<int, int>>& data, int id, int score) {
  if (score < 0 || score > 10) {
    throw RangeError("Invalid Score");
  }
  data.push_back({id, score});
}

void undo(std::vector<std::pair<int, int>>& data) {
  if (data.empty()) {
    throw StateError("Journal Already Empty");
  }
  data.pop_back();
}

void printAll(const std::vector<std::pair<int, int>>& data) {
  if (data.empty()) {
    std::cout << "(empty)" << '\n';
  } else {
    for (size_t i = 0; i < data.size(); ++i) {
      std::cout << data[i].first << ":" << data[i].second << ' ';
    }
    std::cout << '\n';
  }
}

std::pair<int, int> best(const std::vector<std::pair<int, int>>& data) {
  if (data.empty()) {
    throw StateError("Journal Already Empty");
  }
  std::pair<int, int> ans = data[0];
  for (size_t i = 0; i < data.size(); ++i) {
    if (data[i].second > ans.second) {
      ans = data[i];
    }
  }
  return ans;
}

int main() {
  std::string cmd;
  std::string st;
  std::vector<std::pair<int, int>> data;
  while (std::getline(std::cin, st)) {
    if (st.empty()) {
      continue;
    }
    try {
      std::istringstream input_st(st);
      if (!(input_st >> cmd)) {
        continue;
      }
      if (cmd == "stop") {
        return 0;
      }
      if (cmd == "add") {
        int id;
        int score;
        if (!(input_st >> id >> score)) {
          throw ParseError("Invalid Command Structure");
        }
        add(data, id, score);
      } else if (cmd == "undo") {
        undo(data);
      } else if (cmd == "list") {
        printAll(data);
      } else if (cmd == "best") {
        std::pair<int, int> ans = best(data);
        std::cout << ans.first << ":" << ans.second << '\n';
      } else {
        throw ParseError("Command Not Found");
      }
    } catch (const LabError& error) {
      std::cout << "error: " << error.what() << '\n';
    }
  }
}
