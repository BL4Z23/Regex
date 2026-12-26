// Roll number format: course/number/year, e.g. btech/10059/26
//   course : ex btech, mtech, mba etc
//   id : exactly 5 digits
//   year   : last 2 digits of a year (26 means 2026)

#include <iostream>
#include <vector>
#include <string>
#include <regex>

using namespace std;

vector<string> roll_no_parser(const string& line) {
    regex pattern(R"(([a-z]+)/(\d{5})/(\d{2})$)", std::regex::icase);
    std::smatch match;
    vector<string> result;

    if (regex_match(line, match ,pattern)) {
        result.push_back(match[1].str());
        result.push_back(match[2].str());
        result.push_back(match[3].str());
    } else {
        result.emplace_back("0");
    }
    return result;
}

int main() {
    string line;

    while (true) {
        cout << "\nInput -> ";
        getline(cin, line);
        if (line == "exit") {
            break;
        }

        vector<string> result = roll_no_parser(line);

        if (result[0] == "0") {
            cout << "Invalid Input" << endl;
        } else {
            cout << "Course -> " << result[0] << endl;
            cout << "ID -> " << result[1] << endl;
            cout << "Year -> 20" << result[2] << endl;
        }
    }
    return 0;
}