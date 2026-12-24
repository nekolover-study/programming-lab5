#pragma once
#include "report.hpp"
#include <sstream>

namespace reports {
using namespace std;

// Символы из текста не должны превращаться в теги.
inline string escape(const string& text) {
    string result;
    for (char c : text) {
        if (c == '&') result += "&amp;";
        else if (c == '<') result += "&lt;";
        else if (c == '>') result += "&gt;";
        else if (c == '"') result += "&quot;";
        else result += c;
    }
    return result;
}

class Builder {
public:
    virtual ~Builder() = default;
    virtual void title(const Report& r) = 0;
    virtual void section(string name, string text) = 0;
    virtual void listing(string code) = 0;
    virtual void table(const Report& r) = 0;
    virtual void chart(const Report& r) = 0;
    virtual void image(string file) = 0;
    virtual string finish() = 0;
};

class HtmlBuilder : public Builder {
    ostringstream out;

public:
    void title(const Report& r) override {
        out.str("");
        out << "<!DOCTYPE html>\n<html lang=\"ru\">\n";
        out << "<head>\n<meta charset=\"UTF-8\">\n";
        out << "<title>" << escape(r.title) << "</title>\n";
        out << "</head>\n<body>\n";
        out << "<h1>" << escape(r.title) << "</h1>\n";
        out << "<p>" << escape(r.subject) << "</p>\n";
    }

    void section(string name, string text) override {
        out << "<h2>" << escape(name) << "</h2>\n";
        out << "<p>" << escape(text) << "</p>\n";
    }

    void listing(string code) override {
        out << "<h2>Код программы</h2>\n";
        out << "<pre><code>" << escape(code) << "</code></pre>\n";
    }

    void table(const Report& r) override {
        out << "<h2>Результаты</h2>\n<table border=\"1\">\n";
        out << "<tr><th>Набор</th><th>Значение</th></tr>\n";
        for (const Row& row : r.rows) {
            out << "<tr><td>" << escape(row.label) << "</td>";
            out << "<td>" << row.value << "</td></tr>\n";
        }
        out << "</table>\n";
    }

    void chart(const Report& r) override {
        int maximum = 1;
        for (const Row& row : r.rows) {
            if (row.value > maximum) maximum = row.value;
        }

        out << "<h2>Диаграмма</h2>\n";
        for (const Row& row : r.rows) {
            out << "<meter max=\"" << maximum << "\" value=\"" << row.value << "\"></meter> ";
            out << escape(row.label) << " — " << row.value << "<br>\n";
        }
    }

    void image(string file) override {
        out << "<h2>Рисунок</h2>\n";
        out << "<img src=\"" << escape(file) << "\" alt=\"Схема опыта\">\n";
    }

    string finish() override {
        out << "</body>\n</html>\n";
        return out.str();
    }
};

class Director {
public:
    string build(Builder& b, const Report& r) {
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
}
