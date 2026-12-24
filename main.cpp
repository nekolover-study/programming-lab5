#include "builder.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;
using namespace reports;

bool readLine(ifstream& in, string& text) {
    if (!getline(in, text)) return false;
    if (!text.empty() && text.back() == '\r') text.pop_back();
    return !text.empty();
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cerr << "builder input.txt report.html\n";
        return 1;
    }

    ifstream in(argv[1]);
    Report r;
    if (!readLine(in, r.subject) || !readLine(in, r.title) ||
        !readLine(in, r.goal) || !readLine(in, r.task) ||
        !readLine(in, r.code) || !readLine(in, r.figure) ||
        !readLine(in, r.conclusion)) {
        cerr << "header\n";
        return 1;
    }

    string line;
    while (getline(in, line)) {
        istringstream input(line);
        Row row;
        char extra;
        getline(input, row.label, '|');
        if (row.label.empty() || !(input >> row.value) || row.value < 0 || input >> extra) {
            cerr << "label|value\n";
            return 1;
        }
        r.rows.push_back(row);
    }
    if (r.rows.empty()) {
        cerr << "empty table\n";
        return 1;
    }

    HtmlBuilder builder;
    Director director;
    ofstream out(argv[2]);
    out << director.build(builder, r);
    out.close();
    if (!out) {
        cerr << "write\n";
        return 1;
    }
    cout << r.subject << " -> " << argv[2] << " (" << r.rows.size() << ")\n";
}
