#include <iostream>
#include <set>
#include <string>

using namespace std;

int main() {

    set<int> numbers;

    string input;
    getline(cin, input);

    int i = 0;

    while (i < input.length()) {

        while (i < input.length() &&
            (input[i] == ' ' || input[i] == ';')) {
            i++;
        }

        string operation = "";

        while (i < input.length() &&
            input[i] >= 'a' && input[i] <= 'z') {
            operation += input[i];
            i++;
        }

        if (operation == "insert") {

            while (i < input.length() && input[i] != ';') {

                if (input[i] >= '0' && input[i] <= '9') {

                    int id = 0;

                    while (i < input.length() &&
                        input[i] >= '0' && input[i] <= '9') {
                        id = id * 10 + (input[i] - '0');
                        i++;
                    }

                    pair<set<int>::iterator, bool> result;
                    result = numbers.insert(id);

                    if (!result.second) {
                        cout << "Binary tree created "
                            << id << " is a duplicate!" << endl;
                    }
                }
                else {
                    i++;
                }
            }
        }

        else if (operation == "search") {

            while (i < input.length() && input[i] == ' ') {
                i++;
            }

            int id = 0;

            while (i < input.length() &&
                input[i] >= '0' && input[i] <= '9') {
                id = id * 10 + (input[i] - '0');
                i++;
            }

            if (numbers.find(id) != numbers.end()) {
                cout << "Found: " << id << endl;
            }
            else {
                cout << "Not found: " << id << endl;
            }
        }

        else if (operation == "delete") {

            while (i < input.length() && input[i] == ' ') {
                i++;
            }

            int id = 0;

            while (i < input.length() &&
                input[i] >= '0' && input[i] <= '9') {
                id = id * 10 + (input[i] - '0');
                i++;
            }

            if (numbers.erase(id) > 0) {
                cout << "Deleted: " << id << endl;
            }
            else {
                cout << "Not deleted: " << id << endl;
            }
        }

        else if (operation == "range") {

            while (i < input.length() &&
                !(input[i] >= '0' && input[i] <= '9')) {
                i++;
            }

            int low = 0;

            while (i < input.length() &&
                input[i] >= '0' && input[i] <= '9') {
                low = low * 10 + (input[i] - '0');
                i++;
            }

            while (i < input.length() &&
                !(input[i] >= '0' && input[i] <= '9')) {
                i++;
            }

            int high = 0;

            while (i < input.length() &&
                input[i] >= '0' && input[i] <= '9') {
                high = high * 10 + (input[i] - '0');
                i++;
            }

            if (low > high) {
                cout << "Invalid range!" << endl;
            }
            else {

                cout << "Numbers in thegiven range: ";

                auto it = numbers.lower_bound(low);
                auto last = numbers.upper_bound(high);

                bool first = true;

                while (it != last) {

                    if (!first) {
                        cout << ", ";
                    }

                    cout << *it;

                    first = false;
                    it++;
                }

                cout << endl;
            }
        }
    }

    return 0;
}