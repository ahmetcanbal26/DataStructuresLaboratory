#include <iostream>
#include <stack>
#include <string>

using namespace std;

void reverseStack(stack<int>& s) {
    stack<int> tempStack;
    while (!s.empty()) {
        tempStack.push(s.top());
        s.pop();
    }
    while (!tempStack.empty()) {
        s.push(tempStack.top());
        tempStack.pop();
    }
}

void soru1() {
    cout << "Check stack initial state: empty" << endl;
    stack<int> s;

    cout << "Add elements to stack: 21 - 22 - 24 - 25" << endl;
    s.push(21);
    s.push(22);
    s.push(24);
    s.push(25);

    stack<int> temp;

    while (!s.empty()) {
        temp.push(s.top());
        s.pop();
    }

    cout << "Show stack element (print first in to last in):" << endl;
    while (!temp.empty()) {
        int val = temp.top();
        cout << val << " ";
        temp.pop();
        s.push(val);
    }
    cout << endl;

    cout << "Show stack element (print last in to first in):" << endl;
    while (!s.empty()) {
        int val = s.top();
        cout << val << " ";
        s.pop();
        temp.push(val);
    }
    cout << endl;

    while (!temp.empty()) {
        s.push(temp.top());
        temp.pop();
    }

    s.pop();
    s.pop();

    cout << "Delete last two elements from stack then show stack elements (print last in to first in)" << endl;

    while (!s.empty()) {
        cout << s.top() << " ";
        s.pop();
    }
    cout << endl << endl;
}

stack<int> sortStack(stack<int>& input) {
    stack<int> tmpStack;
    while (!input.empty()) {
        int tmp = input.top();
        input.pop();
        while (!tmpStack.empty() && tmpStack.top() > tmp) {
            input.push(tmpStack.top());
            tmpStack.pop();
        }
        tmpStack.push(tmp);
    }
    return tmpStack;
}

void soru2() {
    cout << "Question-2" << endl;
    stack<int> s;
    s.push(34);
    s.push(3);
    s.push(31);
    s.push(98);
    s.push(92);
    s.push(23);

    stack<int> sortedStack = sortStack(s);
    stack<int> printStack;
    while (!sortedStack.empty()) {
        printStack.push(sortedStack.top());
        sortedStack.pop();
    }

    cout << "Sorted stack (top to bottom): ";
    while (!printStack.empty()) {
        cout << printStack.top() << " ";
        printStack.pop();
    }
    cout << "\n\n";
}

bool isPalindrome(string str) {
    stack<char> s;
    for (char c : str) {
        s.push(c);
    }
    for (char c : str) {
        if (c != s.top()) {
            return false;
        }
        s.pop();
    }
    return true;
}

void soru3() {
    cout << "Question-3" << endl;
    cout << "Please enter a string for checking palindrome" << "\n";
    string testStr;
    cin >> testStr;

    if (isPalindrome(testStr)) {
        cout << "\"" << testStr << "\" is a palindrome." << endl;
    } else {
        cout << "\"" << testStr << "\" is NOT a palindrome." << endl;
    }
    cout << "\n";
}

bool areParenthesesBalanced(string expr) {
    stack<char> s;
    for (char c : expr) {
        if (c == '(' || c == '{' || c == '[') {
            s.push(c);
        }
        else if (c == ')' || c == '}' || c == ']') {
            if (s.empty()) return false;

            char top = s.top();

            if ((c == ')' && top == '(') ||
                (c == '}' && top == '{') ||
                (c == ']' && top == '[')) {
                s.pop();
            } else {
                return false;
            }
        }
    }
    return s.empty();
}

void soru4() {
    cout << "Question-4" << endl;

    string expression1 = "((a + b) * [c - d]) / {e}";
    string expression2 = "([a + b)]";
    string expression3 = "a + b}";
    string expression4 = "{[a + b]";

    auto printResult = [](string name, string expr) {
        cout << name << " (\"" << expr << "\") -> "
             << (areParenthesesBalanced(expr) ? "Balanced ":"Unbalanced")
             << endl;
    };

    printResult("expression1", expression1);
    printResult("expression2", expression2);
    printResult("expression3", expression3);
    printResult("expression4", expression4);
}

int main() {
    soru1();
    soru2();
    soru3();
    soru4();

    return 0;
}

