#include <iostream>
#include <regex>
using namespace std;

vector<vector<int>> StrengthChecker(const string& password) {
    vector<vector<int>> result = {{0}, {0, 0, 0, 0, 0, 0}};
    regex digit(R"(\d)");
    regex lower(R"([a-z])");
    regex upper(R"([A-Z])");
    regex special(R"([^a-zA-Z0-9\s])");
    regex space(R"( )");

    result[1] = {
        password.size() >= 8,
        regex_search(password, digit),
        regex_search(password, lower),
        regex_search(password, upper),
        regex_search(password, special),
        !regex_search(password, space)
    };

    int zeroes = count(result[1].begin(), result[1].end(), 0);
    result[0][0] = zeroes == 0 ? 0 : (zeroes <= 2 ? 1 : 2);

    return result;
}

int main() {
    const vector<string> levels = {"Strong", "Medium", "Weak"};
    const vector<string> rules = {
        "At least 8 characters", "Digit", "Lowercase letter",
        "Uppercase letter", "Special character", "No spaces"
    };
    string line;

    while (true) {
        cout << "\nInput -> ";
        getline(cin, line);
        if (line == "exit") {
            break;
        }

        vector<vector<int>> result = StrengthChecker(line);

        for (size_t i = 0; i < rules.size(); i++) {
            if (result[1][i] == 0) {
                cout << "Missing: " << rules[i] << '\n';
            }
        }
        cout << "Strength: " << levels[result[0][0]] << '\n';
    }
}