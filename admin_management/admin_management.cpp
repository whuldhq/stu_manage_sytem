#include "admin_management.h"
#include <iostream>
#include <fstream>
#include <unordered_map>
using namespace std;

void add_admin_account(){

    string admin_user_name,admin_user_password;
    cout << "enter admin_user_name: ";
    cin >> admin_user_name;
    cout << "enter admin_user_password: ";
    cin >> admin_user_password;

    ofstream file("admin_account.txt", ios::app);
    
    if (!file.is_open()){
        cout << "error: "<<"admin_account.txt" << endl;
        return ;
    }

    file << admin_user_name<<" " << admin_user_password;
    file << endl;

    cout << "add successfully !" << endl;
}

unordered_map<string, bool> load_admin_accounts() {
    unordered_map<string, bool> admins;
    ifstream file("admin_account.txt");
    if (!file.is_open()) {
        cout << "Error opening admin_account.txt" << endl;
        return admins;
    }
    string username, password;
    while (file >> username >> password) {
        admins[username] = true;
    }
    file.close();
    return admins;
}



void administrator_system()
{
    int choice;

    do{
        cout << "\n==================================================" << endl;
        cout << "                Administrator_system               " << endl;
        cout << "==================================================" << endl;
        cout << "1. Add administrator account"<<endl;
        cout << "2. Exit" << endl;
        cout << "==================================================" << endl;
        cout << "Please enter your choice: " << flush;

        cin >> choice;

        switch(choice)
        {
            case 1:{
                add_admin_account();
                break;
            }

            case 2:
                cout << "Return programing..." << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    }while(choice != 2);

}