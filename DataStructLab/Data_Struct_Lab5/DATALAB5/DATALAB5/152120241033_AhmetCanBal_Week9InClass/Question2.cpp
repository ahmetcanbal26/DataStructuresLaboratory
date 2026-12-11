
#include <iostream>
#include <queue>
#include <string>
using namespace std;

void Display(queue<string>& earth, queue<string>& mars) {

    cout << "\nEARTH QUEUE" << endl;
    cout << "Size: " << earth.size() << endl;

    if (earth.empty()) {
        cout << "Front:empty" << endl;
        cout << "Back:empty" << endl;
    }
    else {
        cout << "Front: " << earth.front() << endl;
        cout << "Back: " << earth.back() << endl;
    }

    cout << "\nMARS QUEUE" << endl;
    cout << "Size: " << mars.size() << endl;

    if (mars.empty()) {
        cout << "Front:empty" << endl;
        cout << "Back:empty" << endl;
    }
    else {
        cout << "Front: " << mars.front() << endl;
        cout << "Back: " << mars.back() << endl;
    }

    cout << "-----------------------------" << endl;
}

void Serve(queue<string>& q, string gate) {

    if (q.empty()) {
        cout << gate << " Error Queue is empty" << endl;
    }
    else {
        cout << gate << " delivered: " << q.front() << endl;
        q.pop();
    }
}

int main() {

    queue<string> earth;
    queue<string> mars;

    earth.push("E1");
    earth.push("E2");

    mars.push("M1");
    mars.push("M2");

    cout << "INITIAL QUEUES" << endl;
    Display(earth, mars);

    // STEP 1
    cout << "\nSTEP 1: SERVE EARTH" << endl;
    Serve(earth, "EARTH");
    Display(earth, mars);

    // STEP 2
    cout << "\nSTEP 2: ARRIVE MARS" << endl;
    mars.push("M3");
    cout << "M3 arrived at Mars Gate." << endl;
    Display(earth, mars);

    // STEP 3
    cout << "\nSTEP 3: ARRIVE EARTH" << endl;
    earth.push("E3");
    cout << "E3 arrived at Earth Gate." << endl;
    Display(earth, mars);

    // STEP 4
    cout << "\nSTEP 4: TELEPORT" << endl;
    earth.swap(mars);
    cout << "Queues exchanged successfully!" << endl;
    Display(earth, mars);

    // STEP 5
    cout << "\nSTEP 5: SERVE EARTH" << endl;
    Serve(earth, "EARTH");
    Display(earth, mars);

    // STEP 6
    cout << "\nSTEP 6: SERVE MARS" << endl;
    Serve(mars, "MARS");
    Display(earth, mars);

    // STEP 7
    cout << "\nSTEP 7: SERVE EARTH" << endl;
    Serve(earth, "EARTH");
    Display(earth, mars);

    // STEP 8
    cout << "\nSTEP 8: ARRIVE MARS" << endl;
    mars.push("M4");
    cout << "M4 arrived at Mars Gate." << endl;
    Display(earth, mars);

    // STEP 9
    cout << "\nSTEP 9: SERVE MARS" << endl;
    Serve(mars, "MARS");
    Display(earth, mars);

    // STEP 10
    cout << "\nSTEP 10: SERVE EARTH" << endl;
    Serve(earth, "EARTH");
    Display(earth, mars);

    // STEP 11
    cout << "\n STEP 11: SERVE EARTH" << endl;
    Serve(earth, "EARTH");
    Display(earth, mars);

    // STEP 12
    cout << "\n STEP 12: SERVE MARS" << endl;
    Serve(mars, "MARS");
    Display(earth, mars);

    // STEP 13
    cout << "\n STEP 13: SERVE MARS" << endl;
    Serve(mars,"MARS");
    Display(earth, mars);

    cout << "\nSimulation completed." << endl;

    return 0;
}
