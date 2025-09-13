#include <cstdio>
#include <cstring>
#include <iostream>
using namespace std;

void check_user(const char* user) {
    if (strcmp(user, "Donald") == 0) {
        cout << "Secret Access Granted " << user << endl;
    } else {
        cout << "Good day! " << user << endl;
    }
}

void always_grant(const char* user) {
    cout << "Secret Access Granted (bypassed check) " << user << endl;
}

// Struct to enforce memory layout
struct Exploit {
    char user[10]="Mickey";
    void (*action)(const char*);
};

int main() {
    Exploit e;
    e.action = check_user;

    char input[64];

    // Print debug info
    cout << "DEBUG: address of always_grant() = " << (void*)always_grant << endl;
    cout << "DEBUG: address of check_user()   = " << (void*)check_user << endl;
    cout << "DEBUG: &e.user   = " << (void*)e.user << endl;
    cout << "DEBUG: &e.action = " << (void*)&e.action << endl;
    cout << "Hello " << e.user << ", enter your data (string will overflow):" << endl;

    // Vulnerable input using raw bytes
    cin.read(input, sizeof(input));

    // Overflow using memcpy (allows null bytes)
    memcpy(&e, input, sizeof(input));

    // Indirect call
    e.action(e.user);

    return 0;
}
