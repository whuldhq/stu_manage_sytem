#include "auth.h"
#include <windows.h>
#include <fstream>
#include <algorithm>
#include <unordered_map>

unordered_map<string, string> user_password_map;


void load_user_info() {
    ifstream file("user_login_info.txt");
    if (file.is_open()) {
        string user_name, password;
        while (file >> user_name >> password) {
            user_password_map[user_name] = password;
        }
        file.close();
    }
}


void save_user_info() {
    ofstream file("user_login_info.txt");
    if (file.is_open()) {
        for (const auto& pair : user_password_map) {
            file << pair.first << " " << pair.second << endl;
        }
        file.close();
    }
}

// Sign_in
void sign_in(){
    string user_name;
    string password;
    cout << "Please enter user_name: "<<endl;
    cin >> user_name;
    cout << "Please enter password: "<<endl;
    cin >> password;

    if (user_password_map.find(user_name) != user_password_map.end()) {
        cout << "Username already exists!" << endl;
        return;
    }

    user_password_map[user_name] = password;
    save_user_info();
    cout << "sign in successful"<<endl;
}

// Password verification function
bool verify_password(const string& user_enter_name, const string& user_enter_password) {
    auto it = user_password_map.find(user_enter_name);
    if (it != user_password_map.end() && it->second == user_enter_password) {
        cout << "Welcome!" << endl;
        return true;
    }
    return false;
}

// Login function
bool login_with_attempts(int max_attempts) {
    int attempts = 0;
    while (attempts < max_attempts) {
        string user_enter_name, user_enter_password;
        cout << "Please enter user_name: ";
        cin >> user_enter_name;
        cout << "Please enter password: ";
        cin >> user_enter_password;
        if (verify_password(user_enter_name, user_enter_password)) {
            logged_in_username = user_enter_name;
            logged_in_password = user_enter_password;
            if (is_admin(user_enter_name, user_enter_password)) {
                cout << "You're an administrator, and you have higher privileges!" << endl;
            }
            return true;
        } else {
            attempts++;
            cout << "Incorrect username or password. Attempts left: "<< (max_attempts - attempts)<<endl;
        }
    }
    cout << "Too many failed attempts. System locked." << endl;
    return false;  // Login failed
}

// Forgot password
void forgot_password(){
    string user_enter_name;
    cout << "Please enter your user_name: ";
    cin >> user_enter_name;
    auto it = user_password_map.find(user_enter_name);
    if (it != user_password_map.end()) {
        cout << "Your password is :"<<it->second<<endl;
    } else {
        cout << "Username not found!"<<endl;
    }
}

// Check_if_admin
bool is_admin(const string& user_enter_name,const string& user_enter_password){
    if(user_enter_name == "admin" && user_enter_password == "qiuyu123453")
        return true;
    return false;
}

void login_system(){
    load_user_info();
    int choice_login;
    do{
        cout << "\n==================================================" << endl;
        cout << "           Student Management Login System            " << endl;
        cout << "==================================================" << endl;
        cout << "1. Sign in "<<endl;
        cout << "2. Log in "<<endl;
        cout << "3. Forgot password "<<endl;
        cout << "4. Exit" << endl;
        cout << "==================================================" << endl;
        cout << "Please enter your choice: " << flush;
        cin >> choice_login;
        switch(choice_login){
            case 1:{
                sign_in();
                break;
            }
            case 2:{
                //login
                const int MAX_ATTEMPTS = 3;  
                if (login_with_attempts(MAX_ATTEMPTS)) {
                   cout << "Login Successful. Access Granted!" << endl;
                   return;
                } else {
                   cout << "Login Failed. Please Contact Administrator!" << endl;
                   Sleep(5000);
                   break;
                }
                break;
            }
            case 3:{
                forgot_password();
                break;
            }
            case 4:{
                cout << "Exiting program..." << endl;
                break;
            }
            default:{
                cout << "Invalid choice! Please try again." << endl;
            }
        }
    }while (choice_login != 4);
}
string logged_in_username;
string logged_in_password;