#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;
struct Report {
  string subject, title, goal, task, code, figure, conclusion;
  vector<pair<string, int>> rows;
};
string escape(const string &s) {
  string out;
  for (char c : s)
    switch (c) {
    case '&':
      out += "&amp;";
      break;
    case '<':
      out += "&lt;";
      break;
    case '>':
      out += "&gt;";
      break;
    case '"':
      out += "&quot;";
      break;
    default:
      out += c;
    }
  return out;
}
struct Builder {
  virtual ~Builder() = default;
  virtual void title(const Report &) = 0;
  virtual void section(string, string) = 0;
  virtual void listing(string) = 0;
  virtual void table(const Report &) = 0;
  virtual void chart(const Report &) = 0;
  virtual void image(string) = 0;
  virtual string finish() = 0;
};
class HtmlBuilder : public Builder {
  ostringstream out;

public:
  void title(const Report &r) override {
    out.str("");
    out.clear();
    out << "<!DOCTYPE html><html lang=\"ru\"><meta charset=utf-8>"
           "<meta name=viewport content=\"width=device-width,initial-scale=1\">"
           "<title>"
        << escape(r.title)
        << "</title>"
           "<style>body{font:17px/1.5 "
           "system-ui;color:#192f42;max-width:760px;margin:5% auto;padding:0 "
           "5%}"
           "header{border-bottom:3px solid "
           "#197465}h1{line-height:1.15}h2{font-size:21px;color:#186556}"
           "table{border-collapse:collapse;width:100%}th,td{text-align:left;"
           "padding:8px;border-bottom:1px solid #bccdd1}"
           "pre{background:#152e43;color:#fff;padding:1em;overflow:auto}img{"
           "max-width:100%}"
           "meter{width:55%;margin:0 1em}figure{margin:1em 0}</style>"
           "<header>НГТУ · АВТФ"
           "<h1>"
        << escape(r.title) << "</h1><p>" << escape(r.subject)
        << " · Новосибирск, 2026</p></header>";
  }
  void section(string h, string s) override {
    out << "<h2>" << escape(h) << "</h2><p>" << escape(s) << "</p>";
  }
  void listing(string s) override {
    out << "<h2>Листинг</h2><pre><code>" << escape(s) << "</code></pre>";
  }
  void table(const Report &r) override {
    out << "<h2>Результаты</h2><table><tr><th>Набор</th><th>Значение</th></tr>";
    for (auto &[label, value] : r.rows)
      out << "<tr><td>" << escape(label) << "</td><td>" << value
          << "</td></tr>";
    out << "</table>";
  }
  void chart(const Report &r) override {
    int top = 1;
    for (auto &x : r.rows)
      top = max(top, x.second);
    out << "<h2>Сравнение</h2>";
    for (auto &[label, value] : r.rows)
      out << "<div>" << escape(label) << "<meter max=\"" << top << "\" value=\""
          << value << "\"></meter>" << value << "</div>";
  }
  void image(string f) override {
    out << "<figure><img alt=\"Схема опыта\" src=\"" << escape(f)
        << "\"><figcaption>Рисунок 1. Схема опыта</figcaption></figure>";
  }
  string finish() override { return out.str() + "</html>"; }
};
class Director {
public:
  string build(Builder &b, const Report &r) {
    b.title(r);
    b.section("Цель", r.goal);
    b.section("Задание", r.task);
    b.listing(r.code);
    b.table(r);
    b.chart(r);
    b.image(r.figure);
    b.section("Вывод", r.conclusion);
    return b.finish();
  }
};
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
