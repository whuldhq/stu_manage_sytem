#include "info_management/auth.h"
#include "info_management/student.h"
#include "info_management/info_management.h"
#include "admin_management/admin_management.h"
#include "personal_info/personal_info.h"
using namespace std;
#include <unordered_map>

int main()
{
    login_system(); 
    
    
    
    int main_choice;
    do{
        cout << "\n==================================================" << endl;
        cout << "               Main Menu - Select System          " << endl;
        cout << "==================================================" << endl;
        cout << "1. Information Management System" << endl;
        cout << "2. Administrator System" << endl;
        cout << "3. My Personal Information System" << endl;
        cout << "4. Exit" << endl;
        cout << "==================================================" << endl;
        cout << "Please enter your choice: " << flush;
        cin >> main_choice;

        bool requires_admin = (main_choice == 2);
        if (requires_admin) {
            unordered_map<string, bool> admins = load_admin_accounts();
            
            if (admins.find(logged_in_username) == admins.end()) {
                cout << "Insufficient permissions! Only administrators can perform this operation." << endl;
                continue; 
            }
        }
        
        
        
        switch(main_choice){
            case 1:
                information_management_system(logged_in_username);
                break;
            case 2:
                administrator_system();
                break;
            case 3:
                personal_info_system();
                break;
            case 4:
                cout << "Thank you for using, goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice, please try again." << endl;
        }
    }while(main_choice != 4);
    
    return 0;
}