/*
 * ============================================================
 *  LOGIN AND REGISTRATION SYSTEM
 *  CodeAlpha C++ Internship - Task 2
 * ============================================================
 *  Features:
 *   - Register a new user (username + password + confirmation)
 *   - Prevent duplicate usernames
 *   - Login with username and password
 *   - Users are saved in a text file (users.txt)
 *   - Input validation and clear messages
 *
 *  NOTE: Passwords are stored as PLAIN TEXT in users.txt.
 *  This is only for learning/demonstration. Real applications
 *  must store a secure password HASH (e.g. bcrypt/Argon2),
 *  never the real password.
 * ============================================================
 */

#include <iostream>   // cin, cout
#include <fstream>    // ifstream, ofstream, fstream (file handling)
#include <string>     // string, getline
#include <cstdlib>    // exit

using namespace std;

// Name of the file where all users are saved.
// Each line looks like:  username password
const string USER_FILE = "users.txt";

// ------------------------------------------------------------
//  Function declarations
// ------------------------------------------------------------
void   showMenu();
string readInput(const string& prompt);
int    getMenuChoice();
bool   containsSpace(const string& text);
void   ensureUserFileExists();
bool   usernameExists(const string& username);
bool   saveUser(const string& username, const string& password);
bool   checkCredentials(const string& username, const string& password);
void   registerUser();
void   loginUser();

// ------------------------------------------------------------
//  main: shows the menu again and again until the user exits
// ------------------------------------------------------------
int main() {
    ensureUserFileExists();   // make sure users.txt exists

    int choice = 0;

    do {
        showMenu();
        choice = getMenuChoice();

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                cout << "\nThank you for using the system. Goodbye!\n";
                break;
            default:
                cout << "\n[ERROR] Invalid choice. Please enter 1, 2 or 3.\n";
                break;
        }
    } while (choice != 3);

    return 0;
}

// ------------------------------------------------------------
//  Menu and input helpers
// ------------------------------------------------------------

// Prints the main menu.
void showMenu() {
    cout << "\n==============================\n";
    cout << "   LOGIN & REGISTRATION SYSTEM\n";
    cout << "==============================\n";
    cout << "  1. Register\n";
    cout << "  2. Login\n";
    cout << "  3. Exit\n";
    cout << "------------------------------\n";
}

// Shows a message and reads one full line typed by the user.
// If the input stream closes unexpectedly, the program exits safely.
string readInput(const string& prompt) {
    string text;
    cout << prompt;
    if (!getline(cin, text)) {
        cout << "\nInput closed. Exiting program.\n";
        exit(0);
    }
    return text;
}

// Reads the menu choice. Returns 1, 2 or 3 for valid input,
// and 0 for anything else (letters, empty input, other numbers).
int getMenuChoice() {
    string text = readInput("Enter your choice (1-3): ");

    if (text == "1") return 1;
    if (text == "2") return 2;
    if (text == "3") return 3;
    return 0;   // invalid
}

// Returns true if the text contains a space or a tab.
// We do not allow spaces because each line in users.txt uses a
// space to separate the username from the password.
bool containsSpace(const string& text) {
    for (size_t i = 0; i < text.length(); i++) {
        if (text[i] == ' ' || text[i] == '\t') {
            return true;
        }
    }
    return false;
}

// ------------------------------------------------------------
//  File handling functions
// ------------------------------------------------------------

// Creates users.txt if it does not exist yet.
// Opening in "append" mode creates the file but keeps old data.
void ensureUserFileExists() {
    fstream file(USER_FILE.c_str(), ios::app);
    file.close();
}

// Checks if a username is already saved in users.txt.
bool usernameExists(const string& username) {
    ifstream file(USER_FILE.c_str());
    string storedUser, storedPass;

    // Read the file two words at a time: username, then password
    while (file >> storedUser >> storedPass) {
        if (storedUser == username) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// Adds one new user (a new line) at the end of users.txt.
// Returns true if saving worked.
bool saveUser(const string& username, const string& password) {
    ofstream file(USER_FILE.c_str(), ios::app);   // app = add to the end
    if (!file) {
        return false;   // file could not be opened
    }
    file << username << " " << password << "\n";
    file.close();
    return true;
}

// Returns true only if BOTH username and password match one record.
bool checkCredentials(const string& username, const string& password) {
    ifstream file(USER_FILE.c_str());
    string storedUser, storedPass;

    while (file >> storedUser >> storedPass) {
        if (storedUser == username && storedPass == password) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// ------------------------------------------------------------
//  Main features
// ------------------------------------------------------------

// Handles the whole registration process.
void registerUser() {
    cout << "\n--- USER REGISTRATION ---\n";
    cout << "(Type 0 as the username to go back to the main menu)\n";

    // ----- Username -----
    string username = readInput("Enter username: ");

    if (username == "0") {
        cout << "Registration cancelled. Returning to main menu.\n";
        return;
    }
    if (username.empty()) {
        cout << "[ERROR] Username cannot be empty.\n";
        return;
    }
    if (containsSpace(username)) {
        cout << "[ERROR] Username cannot contain spaces.\n";
        return;
    }
    if (username.length() < 3) {
        cout << "[ERROR] Username must be at least 3 characters long.\n";
        return;
    }
    if (usernameExists(username)) {
        cout << "[ERROR] Username '" << username
             << "' already exists. Please choose another one.\n";
        return;
    }

    // ----- Password -----
    string password = readInput("Create password: ");

    if (password.empty()) {
        cout << "[ERROR] Password cannot be empty.\n";
        return;
    }
    if (containsSpace(password)) {
        cout << "[ERROR] Password cannot contain spaces.\n";
        return;
    }
    if (password.length() < 4) {
        cout << "[ERROR] Password must be at least 4 characters long.\n";
        return;
    }

    // ----- Confirm password -----
    string confirmPassword = readInput("Confirm password: ");

    if (password != confirmPassword) {
        cout << "[ERROR] Passwords do not match. Registration failed.\n";
        return;
    }

    // ----- Save to file -----
    if (saveUser(username, password)) {
        cout << "[SUCCESS] Registration successful! You can now login, "
             << username << ".\n";
    } else {
        cout << "[ERROR] Could not save user. Please try again.\n";
    }
}

// Handles the login process.
void loginUser() {
    cout << "\n--- USER LOGIN ---\n";

    string username = readInput("Enter username: ");
    string password = readInput("Enter password: ");

    // Empty input check
    if (username.empty() || password.empty()) {
        cout << "[ERROR] Username and password cannot be empty.\n";
        return;
    }

    // Check the records in users.txt
    if (checkCredentials(username, password)) {
        cout << "[SUCCESS] Login successful! Welcome, " << username << "!\n";
    } else if (usernameExists(username)) {
        cout << "[ERROR] Incorrect password. Please try again.\n";
    } else {
        cout << "[ERROR] Username not found. Please register first.\n";
    }
}