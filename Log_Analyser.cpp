#include <iostream>
#include <fstream>
#include <string>
#include <regex>
#include <map>
#include <vector>
#include <format>

using namespace std;

void LogAnalyser(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open file: " << filename << '\n';
        return;
    }
    int i = 0;
    int skip = 0;
    map<string, vector<string>> log;
    regex Line(R"((\d{4}-\d{2}-\d{2}) ((?:2[0-3]|[01]\d):[0-5]\d:[0-5]\d) (INFO|WARN|ERROR) (.+))");

    string line;
    while (getline(file, line)) {
        ++i;
        smatch match;
        if (regex_match(line, match, Line)) {
            log[match[3].str()].push_back(format(
                "{} | {} | {}",
                match[1].str(),
                match[2].str(),
                match[4].str()
            ));
        } else {
            ++skip;
            cout << "Line " << i << " Skipped" << endl;
        }
    }

    std::string summary = std::format(
        "=== Summary ===\n"
        "INFO : {}\n"
        "WARN : {}\n"
        "ERROR: {}\n"
        "Skipped: {}",
        log["INFO"].size(), log["WARN"].size(),log["ERROR"].size(), skip
    );

    std::cout << summary << "\n";

    for (const auto& key : {"ERROR", "WARN", "INFO"}) {
        std::cout << "=== " << key << " ===\n";

        for (const auto& i : log[key]) {
            std::cout << i << '\n';
        }
    }
}

int main() {
    LogAnalyser("server.log");
    return 0;
}