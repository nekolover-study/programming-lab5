#pragma once
#include <string>
#include <vector>

namespace reports {
struct Row {
    std::string label;
    int value;
};

struct Report {
    std::string subject, title, goal, task, code, figure, conclusion;
    std::vector<Row> rows;
};
}
