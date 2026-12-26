#include <iostream>
#include <string>
#include <vector>
#include <regex>
#include <algorithm>

using namespace std;

string Masker(const string& line) {
    regex email(R"((\w)(\w*)@([a-zA-Z0-9-]+\.[a-zA-Z]{2,}))");
    return regex_replace(line, email, "$1***@$3");
}
int main() {
    string line;

    while (true) {
        cout << "\nInput -> ";
        getline(cin, line);
        if (line == "exit") {
            break;
        }

        string masked = Masker(line);

        if (masked == line) {
            cout << "No email found" << '\n';
        } else {
            cout << "Masked -> " << masked << '\n';
        }
    }
}