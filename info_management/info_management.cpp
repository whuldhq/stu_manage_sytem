#include "../info_management/auth.h"
#include "student.h"
#include <iostream>
#include <unordered_map>
#include "../admin_management/admin_management.h"
using namespace std;

void information_management_system(const string& current_user)
{
    student_management_system sms;
    sms.load_from_file("students_data.txt");

   

    int choice;
    do{
        cout << "\n==================================================" << endl;
        cout << " Information Management System - Student Management " << endl;
        cout << "==================================================" << endl;
        cout << "1. Add Student" << endl;
        cout << "2. Add Course Score" << endl;
        cout << "3. Find Student with Highest Average Score" << endl;
        cout << "4. Display All Students" << endl;
        cout << "5. Find Student by ID" << endl;
        cout << "6. Sort Students by Score" << endl;
        cout << "7. Find Best and Worst Students" << endl;
        cout << "8. Modify Student Info" << endl;
        cout << "9. Delete Student" << endl;
        cout << "10. Exit" << endl;
        cout << "==================================================" << endl;
        cout << "Please enter your choice: " << flush;

        cin >> choice;

        
        bool requires_admin = (choice == 1 || choice == 2 || choice == 8 || choice == 9);
        if (requires_admin) {
            unordered_map<string, bool> admins = load_admin_accounts();
            
            if (admins.find(current_user) == admins.end()) {
                cout << "Insufficient permissions! Only administrators can perform this operation." << endl;
                continue; 
            }
        }

        switch(choice){
            case 1:{
                string id;
                string name;
                cout << "Please enter student ID (input 'back' to return): " << flush;
                cin.ignore();
                getline(cin, id);
                if (id == "back") break;
                cout << "Please enter student name (input 'back' to return): " << flush;
                getline(cin, name);
                if (name == "back") break;
                sms.add_stu(id, name);
                cout << "Student added successfully!" << endl;
                break;
            }
            case 2:{
                string id;
                string course_name;
                float score;
                cout << "Please enter student ID (input 'back' to return): " << flush;
                cin.ignore();
                getline(cin, id);
                if (id == "back") break;
                cout << "Please enter course name (input 'back' to return): " << flush;
                getline(cin, course_name);
                if (course_name == "back") break;
                cout << "Please enter score (input -1 to return): " << flush;
                cin >> score;
                if (score == -1) break;
                sms.add_stu_score(id, course_name, score);
                break;
            }
            case 3:
                sms.find_highest_avg_stu();
                break;
            case 4:
                sms.display_all_stu();
                break;
            case 5:{
                string id;
                cout << "Please enter student ID (input 'back' to return): " << flush;
                cin.ignore();
                getline(cin, id);
                if (id == "back") break;
                sms.find_stu_byid(id);
                break;
            }
            case 6:
                sms.sort_by_score_stu_list();
                break;
            case 7:
                sms.find_best_worse_score_stu();
                break;
            case 8:
                sms.modify_id_score_name();
                break;
            case 9:
                sms.delate_stu();
                break;
            case 10:
                cout << "....." << endl;
                sms.save_to_file("students_data.txt");
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    }while(choice != 10);
}