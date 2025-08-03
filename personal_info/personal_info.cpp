#include "personal_info.h"
#include "../info_management/student.h"
#include "../info_management/auth.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <unordered_map>
#include <iomanip>
using namespace std;




bool checkUserInfoExists() {
    ifstream file("user_info_with_id_name.txt");
    if (file.is_open()) {
        string line;
        while (getline(file, line)) {
            istringstream iss(line);
            string username;
            iss >> username;
            if (username == logged_in_username) {
                return true;
            }
        }
        file.close();
    }
    return false;
}


void saveUserInfo(const string& password, const string& id , const string& name ) {
    vector<string> lines;
    ifstream in_file("user_info_with_id_name.txt");
    if (in_file.is_open()) {
        string line;
        while (getline(in_file, line)) {
            istringstream iss(line);
            string username;
            iss >> username;
            if (username == logged_in_username) {
                continue;
            }
            lines.push_back(line);
        }
        in_file.close();
    }

    ofstream out_file("user_info_with_id_name.txt");
    if (out_file.is_open()) {
        for (const auto& l : lines) {
            out_file << l << "\n";
        }
        if (!id.empty() && !name.empty()) {
            out_file << logged_in_username << " " << password << " " << id << " " << name << "\n";
        } else {
            out_file << logged_in_username << " " << password << "\n";
        }
        out_file.close();
    }
}

string get_info(int type) {
    string result = "";
    int choice;

    do{
        if (!checkUserInfoExists()) {
            cout << "Your personal information was not found. Please select: " << endl;
            cout << "1. Enter personal information" << endl;
            cout << "2. Enter the system without inputting information" << endl;
            cin >> choice;

            switch (choice)
            {
                case 1:{
                    cout << "Please enter your password: " << endl;
                    string password;
                    cin >> password;
                    cout << "Please enter your ID: " << endl;
                    string id;
                    cin >> id;
                    cout << "Please enter your name: " << endl;
                    string name;
                    cin >> name;
                    saveUserInfo(password, id, name);
                    result = (type == 0) ? id : name;
                    break;
                }
                case 2:{
                    cout << "Please enter your password: " << endl;
                    string password;
                    cin >> password;
                    saveUserInfo(password);
                    break;
                }
                default:
                    cout << "Invalid choice, please try again." << endl;
            }
        }
        else
        {
            ifstream file("user_info_with_id_name.txt");
            if (file.is_open()) {
                string line;
                while (getline(file, line)) {
                    istringstream iss(line);
                    string username, password, id, name;
                    iss >> username >> password >> id >> name;
                    if (username == logged_in_username) {
                        result = (type == 0) ? id : name;
                        break;
                    }
                }
                file.close();
            }
        }
     return result;
    }while (choice != 2);
    
}

void get_score() {

    unordered_map<string, Student> stu_map;
    

    ifstream file("../output/students_data.txt");
    if (file.is_open()) {
        stu_map.clear();
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue; // 跳过空行
            istringstream iss(line);
            string id, name;
            int course_count;
            if (iss >> id >> name >> course_count) {
                Student new_stu(id, name);
                for (int i = 0; i < course_count; ++i) {
                    if (getline(file, line)) {
                        istringstream course_iss(line);
                        string course_name;
                        float score;
                        if (course_iss >> course_name >> score) {
                            new_stu.courses.emplace_back(course_name, score);
                        }
                    }
                }
                stu_map[id] = new_stu;
            }
        }
        file.close();
    }
    

    auto it = stu_map.find(get_info(0));
    if (it != stu_map.end()) {
        const auto& student = it->second;
        if (!student.courses.empty()) {
            cout << "Courses and Scores:" << endl;
            cout << "-----------------------------" << endl;
            cout << left << setw(20) << "Course" << "Score" << endl;
            cout << "-----------------------------" << endl;
            for (const auto& course : student.courses) {
                cout << left << setw(20) << course.name << fixed << setprecision(2) << course.score << endl;
            }
            cout << "-----------------------------" << endl;
            cout << "Average Score: " << fixed << setprecision(2) << student.calculate_avg_score() << endl;
        } else {
            cout << "No courses recorded for you." << endl;
        }
    } else {
        cout << "No student information found." << endl;
    }
}

void get_schedule() {
    // 假设课表信息存储在 schedule.txt 文件中
    ifstream schedule_file("schedule.txt");
    if (schedule_file.is_open()) {
        string line;
        cout << "Your Schedule: " << endl;
        while (getline(schedule_file, line)) {
            cout << line << endl;
        }
        schedule_file.close();
    } else {
        cout << "Unable to open schedule file." << endl;
    }
}

void moti_per_info() {
    int choice;
    cout << "Please select the information you want to modify: " << endl;
    cout << "1. Change my password" << endl;
    cout << "2. Change my username" << endl;
    cout << "Please enter your choice: ";
    cin >> choice;

    switch (choice) {
        case 1:{
            cout << "Please enter your old password: " << endl;
            string old_password;
            cin >> old_password;
            cout << "Please enter your new password: " << endl;
            string new_password;
            cin >> new_password;
            
            ifstream login_file("user_login_info.txt");
            if (login_file.is_open()) {
                string line;
                bool found = false;
                vector<string> lines;
                while (getline(login_file, line)) {
                    if (!line.empty()) {
                        istringstream iss(line);
                        string username, password;
                        iss >> username >> password;
                        if (username == logged_in_username && password == old_password) {
                            found = true;
                            line = username + " " + new_password;
                        }
                    }
                    lines.push_back(line);
                }
                login_file.close();

                if (found) {
                    ofstream out_file("user_login_info.txt");
                    if (out_file.is_open()) {
                        for (const auto& l : lines) {
                            out_file << l << "\n";
                        }
                        out_file.close();
                        cout << "Your password has been successfully changed." << endl;
                    }
                } else {
                    cout << "error" << endl;
                }
            } else {
                cout << "Unable to open login info file." << endl;
            }
            break;
        }
        case 2:{
            cout << "Please enter your new username: " << endl;
            string new_username;
            cin >> new_username;
            logged_in_username = new_username;
            cout << "Your username has been successfully changed." << endl;
            break;
        }
        default:
            cout << "Invalid choice! Please try again." << endl;
    }
}

void personal_info_system() {
    int choice;
    do {
        cout << "\n==================================================" << endl;
        cout << "                 personal_info_system               " << endl;
        cout << "==================================================" << endl;
        cout << "user name: " << logged_in_username << endl;
        cout << "==================================================" << endl;
        cout << "                    Information                   " << endl;
        cout << "==================================================" << endl;
        cout << "Name : " << get_info(0)<< endl;
        cout << "ID : " << get_info(1) << endl;
        cout << "\n==================================================" << endl;
        cout << "                        operation                   " << endl;
        cout << "\n==================================================" << endl;
        cout << "1. Modify my information" << endl;
        cout << "2. Check my score" << endl;
        cout << "3. Check my schedule" << endl;
        cout << "4. Exit" << endl;
        cout << "Please enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                moti_per_info();
                break;
            case 2:
                get_score();
                break;
            case 3:
                get_schedule();
                break;
            case 4:
                cout << "Returning to the program..." << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 4);
}
