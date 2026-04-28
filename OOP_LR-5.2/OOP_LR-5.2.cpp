#include "FuzzyNumber.h"
#include <iostream>

using namespace std;

// Функції підміни
void MyUnexpected() {
    cerr << ">>> Unexpected: Function violated its throw specification!" << endl;
    throw bad_exception();
}

void MyTerminate() {
    cerr << ">>> Terminate: No handler found for the exception. Exiting..." << endl;
    abort();
}

int main() {
    set_unexpected(MyUnexpected);
    set_terminate(MyTerminate);

    FuzzyNumber A;
    cout << "Enter Fuzzy Number (x l r): ";
    if (!(cin >> A.x >> A.l >> A.r)) return 1;

    try {
        cout << "Testing Inverse5 (Custom class with fields):" << endl;
        FuzzyNumber res = Inverse5(A);
        cout << "Success! Result x: " << res.x << endl;
    }
    catch (const FuzzyError& e) {
        cout << "Caught FuzzyError: " << e.what() << endl;
    }
    catch (...) {
        cout << "Caught something else!" << endl;
    }

    return 0;
}