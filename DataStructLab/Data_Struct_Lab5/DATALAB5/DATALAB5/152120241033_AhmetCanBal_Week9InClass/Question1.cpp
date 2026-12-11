
#include <iostream>
#include <queue>
#include <cstdlib>
using namespace std;

queue<int> q;

void Enqueue() {
    int item;
    cout << "Enter an item to Enqueue in the Queue" << endl;
    cin >> item;
    q.push(item);
}
void Dequeue() {
    if (q.empty()) {
        cout << "Queue is Empty" << endl;
    }
    else {
        cout << "Deleted item: " << q.front() << endl;
        q.pop();
    }
}

void IsEmpty() {
    if (q.empty()) {
        cout << "Queue is Empty" << endl;
    }
    else {
        cout << "Queue is not Empty" << endl;
    }
}

void IsFull() {
    cout << "Queue is not Full" << endl;
}

void Count() {
    cout << "Number of elements: " << q.size() << endl;
}

void Display() {
    if (q.empty()) {
        cout << "Queue is Empty" << endl;
    }
    else {
        queue<int> temp = q;

        while (!temp.empty()) {
            cout << temp.front() << " ";
            temp.pop();
        }
        cout << endl;
    }
}
void ClearScreen() {
    system("cls");
}
int main() {
    int choice;

    do {
        cout << "\nWhat operation do you want to perform?Enter 0 to exit." << endl;
        cout << "1.Enqueue" << endl;
        cout << "2.Dequeue" << endl;
        cout << "3.isEmpty" << endl;
        cout << "4.isFull(" << endl;
        cout << "5.count" << endl;
        cout << "6.display" << endl;
        cout << "7.Clear Screen" << endl;

        cout << endl;
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enqueue Operation" << endl;
            Enqueue();
            break;

        case 2:
            Dequeue();
            break;

        case 3:
            IsEmpty();
            break;

        case 4:
            IsFull();
            break;

        case 5:
            Count();
            break;

        case 6:
            Display();
            break;

        case 7:
            ClearScreen();
            break;

        case 0:
            cout << "Program is terminated." << endl;
            break;

        default:
            cout << "Invalid selection! Please select between 0 and 7." << endl;
        }

    } while (choice != 0);

    return 0;
}
