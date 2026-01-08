#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void registerUser() {
    string username, password;
    cout << "\n--- Registration ---" << endl;
    cout << "Enter Username: ";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;

    ofstream file("data.txt", ios::app);
    if (file.is_open()) {
        file << username << " " << password << endl;
        cout << "User registered successfully." << endl;
        file.close();
    } else {
        cout << "Error accessing file." << endl;
    }
}

void loginUser() {
    string username, password, u, p;
    cout << "\n--- Login ---" << endl;
    cout << "Enter Username: ";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;

    ifstream file("data.txt");
    bool found = false;

    if (file.is_open()) {
        while (file >> u >> p) {
            if (u == username && p == password) {
                found = true;
                break;
            }
        }
        file.close();
    }

    if (found) {
        cout << "Login successful. Welcome back, " << username << "!" << endl;
    } else {
        cout << "Invalid username or password." << endl;
    }
}

int main() {
    int choice;
    cout << "1. Register\n2. Login\nSelect an option: ";
    cin >> choice;

    if (choice == 1) registerUser();
    else if (choice == 2) loginUser();
    else cout << "Invalid choice." << endl;

    return 0;
}