#include "builder.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace std;
using namespace reports;

int main(int argc, char **argv) try {
  if (argc != 3)
    throw invalid_argument("builder input.txt report.html");
  ifstream in(argv[1]);
  Report r;
  for (auto p : {&r.subject, &r.title, &r.goal, &r.task, &r.code, &r.figure,
                 &r.conclusion}) {
    if (!getline(in, *p) || p->empty())
      throw invalid_argument("header");
    if (p->back() == '\r')
      p->pop_back();
  }
  string line;
  while (getline(in, line)) {
    auto i = line.find('|');
    int value;
    string extra;
    if (i == string::npos || i == 0)
      throw invalid_argument("label|value");
    istringstream row(line.substr(i + 1));
    if (!(row >> value) || value < 0 || row >> extra)
      throw invalid_argument("value");
    r.rows.emplace_back(line.substr(0, i), value);
  }
  if (r.rows.empty())
    throw invalid_argument("empty table");
  HtmlBuilder b;
  Director director;
  ofstream out(argv[2]);
  out << director.build(b, r);
  out.close();
  if (!out)
    throw runtime_error("write");
  cout << r.subject << " -> " << argv[2] << " (" << r.rows.size() << ")\n";
} catch (const exception &e) {
  cerr << e.what() << endl;
  return 1;
}
