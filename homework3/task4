// добавлена команда filter_priority, которая оставляет только заявки с приоритетом не меньше заданного
// реализована функцией filter_HasPriority; аргументы - массив заявок и минимальный необходимый приоритет
// здесь же - захват в лямбда-функции по значению [p] --> auto customHigherPriority = [p](const Request& a) { return a.priority >= p; };

#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct Request {
  int id;
  int course;
  int priority;
};

class IsCourse {
private:
  int course_;
public:
  explicit IsCourse(int course) : course_(course) {}
  bool operator()(const Request& a) const {
    return a.course == course_;
  }
};

void add(std::vector<Request>& data, int id, int course, int priority) {
  data.push_back({id, course, priority});
}

void customFilter(std::vector<Request>& data, std::function<bool(const Request&)> pred) {
  std::vector<Request> ans;
  for (size_t i = 0; i < data.size(); ++i) {
    if (pred(data[i])) {
      ans.push_back(data[i]);
    }
  }
  data = std::move(ans);
}

void filter_IsCourse(std::vector<Request>& data, int c) {
  customFilter(data, IsCourse(c));
}

void filter_HasPriority(std::vector<Request>& data, int p) {
  auto customHigherPriority = [p](const Request& a) { return a.priority >= p; };
  customFilter(data, customHigherPriority);
}

void printAll(const std::vector<Request>& data) {
  if (data.empty()) {
    std::cout << "(empty)" << '\n';
  } else {
    for (size_t i = 0; i < data.size(); ++i) {
      std::cout << data[i].id << ":" << data[i].course << ":" << data[i].priority << ' ';
    }
    std::cout << '\n';
  }
}

void sort(std::vector<Request>& data) {
  auto customGreater = [](const Request& a, const Request& b) { return a.priority > b.priority; };
  std::sort(data.begin(), data.end(), customGreater);
}

int main() {
  std::string cmd;
  std::string st;
  std::vector<Request> data;
  while (std::getline(std::cin, st)) {
    if (st.empty()) {
      continue;
    }
    std::istringstream input_st(st);
    if (!(input_st >> cmd)) {
      continue;
    }
    if (cmd == "quit") {
      return 0;
    }
    if (cmd == "add") {
      int id;
      int score;
      int priority;
      if (!(input_st >> id >> score >> priority)) {
        std::cout << "error" << '\n';
        continue;
      }
      add(data, id, course, priority);
    } else if (cmd == "filter_course") {
      int c;
      if (!(input_st >> c)) {
        std::cout << "error" << '\n';
        continue;
      }
      filter_IsCourse(data, c);
    } else if (cmd == "filter_priority") {
      int p;
      if (!(input_st >> p)) {
        std::cout << "error" << '\n';
        continue;
      }
      filter_HasPriority(data, p);
    } else if (cmd == "print") {
      printAll(data);
    } else if (cmd == "sort_priority") {
      sort(data);
    } else {
      std::cout << "error [Command Not Found]" << '\n';
      continue;
    }
  }
}
