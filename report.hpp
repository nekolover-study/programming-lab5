#pragma once
#include <string>
#include <utility>
#include <vector>

namespace reports {
struct Report {
  std::string subject, title, goal, task, code, figure, conclusion;
  std::vector<std::pair<std::string, int>> rows;
};
} // namespace reports
