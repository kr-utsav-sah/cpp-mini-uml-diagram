#include <bits/stdc++.h>
using namespace std;

// ------------------ LOGIN AUTH ------------------
class Login_auth {
public:
    void start() {
        int choice;
        cout << "1. Already have an account (Login)\n";
        cout << "2. New User (Register)\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

        if (choice == 1) {
            login();
        } else if (choice == 2) {
            registerUser();
        } else {
            cout << "Invalid choice.\n";
        }
    }

    virtual void login() = 0;
    virtual void registerUser() = 0;
};

// ------------------ VALIDATION ------------------
class Validation {
public:
    bool valid_email(const string& email) {
        size_t atPos = email.find('@');
        if (atPos == string::npos) return false;
        if (email.find('@', atPos + 1) != string::npos) return false;
        if (atPos == 0 || atPos == email.size() - 1) return false;

        size_t dotPos = email.find('.', atPos);
        if (dotPos == string::npos) return false;
        if (dotPos == atPos + 1) return false;
        if (dotPos == email.size() - 1) return false;

        return true;
    }

    bool validate_phone_number(const string& phone) {
        if (phone.length() != 10) return false;
        for (char c : phone) if (!isdigit(c)) return false;
        return true;
    }

    bool validate_password(const string &pwd) {
        bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;
        if (pwd.length() < 8) return false;
        for (char c : pwd) {
            if (isupper(c)) hasUpper = true;
            else if (islower(c)) hasLower = true;
            else if (isdigit(c)) hasDigit = true;
            else hasSpecial = true;
        }
        return hasUpper && hasLower && hasDigit && hasSpecial;
    }
};

// ------------------ LOGIN / REGISTER ------------------
class UserSystem : public Login_auth, public Validation {
private:
    struct User {
        string fullName;
        string username;
        string email;
        string phone;
        string password;
    };

    vector<User> users;  // in-memory storage

public:
    // Registration
    void registerUser() override {
        cout << "----- New User Registration -----\n";
        User newUser;

        cout << "Enter Full Name: ";
        getline(cin, newUser.fullName);

        while (true) {
            cout << "Enter Email: ";
            getline(cin, newUser.email);
            if (!valid_email(newUser.email)) {
                cout << "Invalid email format. Try again.\n";
                continue;
            }
            break;
        }

        while (true) {
            cout << "Enter Phone Number (10 digits): ";
            getline(cin, newUser.phone);
            if (!validate_phone_number(newUser.phone)) {
                cout << "Invalid phone number. Try again.\n";
                continue;
            }
            break;
        }

        cout << "Choose a Username: ";
        getline(cin, newUser.username);

        while (true) {
            cout << "Enter Password (uppercase, lowercase, digit, special char, min 8 chars): ";
            getline(cin, newUser.password);

            string confirm_password;
            cout << "Re-enter Password: ";
            getline(cin, confirm_password);

            if (newUser.password != confirm_password) {
                cout << "Passwords do not match. Try again.\n";
                continue;
            }

            if (!validate_password(newUser.password)) {
                cout << "Password does not meet criteria. Try again.\n";
                continue;
            }
            break;
        }

        users.push_back(newUser);
        cout << "Registration successful! You can now login.\n";
    }

    // Login
    void login() override {
        cout << "----- User Login -----\n";
        string loginUser, loginPass;
        cout << "Enter Username: ";
        getline(cin, loginUser);
        cout << "Enter Password: ";
        getline(cin, loginPass);

        bool found = false;
        for (auto &u : users) {
            if (u.username == loginUser && u.password == loginPass) {
                cout << "Login successful! Welcome back, " << u.fullName << "!\n";
                found = true;
                break;
            }
        }

        if (!found) cout << "Invalid username or password.\n";
    }
};

// ------------------ MAIN ------------------
int main() {
    UserSystem app;
    app.start();

    return 0;
}
