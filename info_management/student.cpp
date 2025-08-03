#include "student.h"
#include <fstream>
#include <algorithm>

// Sorting function
void quick_sort(vector<Student>& stu, int low, int high) {
    float x = stu[low].calculate_avg_score();
    int i = low - 1;
    int j = high + 1;

    while (i < j) {
        do { ++i; } while (stu[i].calculate_avg_score() < x);
        do { --j; } while (stu[j].calculate_avg_score() > x);
        if (i < j) swap(stu[i], stu[j]);
    }
    if (low < j) quick_sort(stu, low, j);
    if (i < high) quick_sort(stu, i + 1, high);
}

// Calculate average score function
float Student::calculate_avg_score() const {
    if (courses.empty()) return 0.0f;
    
    float total_score = 0.0f;
    for (const auto& course : courses) total_score += course.score;

    return total_score / courses.size();
}

// Add a student function
void student_management_system::add_stu(string id, string name) {
    stu.emplace_back(id, name);
}

// Add a student's score function
void student_management_system::add_stu_score(string ID, string course_name, float score) {
    bool found = false;
    for (auto& student : stu) {
        if (student.id == ID) {
            found = true;
            student.courses.push_back({course_name, score});
            return;
        }
    }
    if (!found) cout << "Can't find student with ID " << ID << "." << endl;
}

// Find the student with the highest average score
void student_management_system::find_highest_avg_stu() {
    if (stu.empty()) return;

    float highest_avg = 0.0f;
    const Student* top_stu = nullptr;

    for (const auto& sd : stu) {
        float avg = sd.calculate_avg_score();
        if (avg > highest_avg) {
            highest_avg = avg;
            top_stu = &sd;
        }
    }
    if (top_stu != nullptr) {
        cout << "Student with the highest average score:" << endl;
        cout << "ID: " << top_stu->id << endl;
        cout << "Name: " << top_stu->name << endl;
        cout << "Average Score: " << highest_avg << endl;
        cout << "Course Scores:" << endl;
        for (const auto& course : top_stu->courses) {
            cout << "  " << course.name << ": " << course.score << endl;
        }
    }
}

// Display all students
void student_management_system::display_all_stu() {

    if (stu.empty()) {
        cout << "No students in the system." << endl;
        return;
    }

    cout << "-----------------------------" << endl;
    cout << "Total Students: " << stu.size() << endl;
    cout << "-----------------------------" << endl;
    for (const auto& student : stu) {
        cout << "ID: " << student.id << endl;
        cout << "Name: " << student.name << endl;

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
            cout << endl;
        } else {
            cout << "No courses recorded for this student." << endl;
        }
    }
}

// Find a student by ID
void student_management_system::find_stu_byid(string id) {
    bool found = false;
    for (const auto& student : stu) {
        if (student.id == id) {
            found = true;
            cout << "Student found:" << endl;
            cout << "ID: " << student.id << endl;
            cout << "Name: " << student.name << endl;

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
                cout << "No courses recorded for this student." << endl;
            }
        }
    }
    if (!found) {
        cout << "Student with ID " << id << " not found." << endl;
    }
}

// Sort students by score (output ID and name)
void student_management_system::sort_by_score_stu_list() {
    if (stu.empty()) return;

    quick_sort(stu, 0, stu.size() - 1);
    cout << "Sorted by average score in descending order :" << endl;
    cout << "-----------------------------" << endl;
    cout << left << setw(10) << "ID" << setw(20) << "Name" << "Avg Score" << endl;
    cout << "-----------------------------" << endl;

    for (const auto& student : stu) {
        cout << left << setw(10) << student.id 
             << setw(20) << student.name 
             << fixed << setprecision(2) << student.calculate_avg_score() << endl;
    }
    cout << "-----------------------------" << endl;
}

// Sort students with the best and worst scores
void student_management_system::find_best_worse_score_stu(){
   if (stu.empty()) return ;

    // Sort students by average score in descending order
    quick_sort(stu, 0, stu.size() - 1);

    // Get the student with the highest average score
    const Student& best_student = stu.back();
    
    // Get the student with the lowest average score
    const Student& worst_student = stu.front();

    // Open the file to save the results
    ofstream file("best_worst.txt");
    if (!file.is_open()) {
        cout << "Failed to open best_worst.txt" << endl;
        return;
    }
    
    // Write the information of the best student to the file
    file << "===== The best student =====" << endl;
    file << "ID: " << best_student.id << endl;
    file << "Name: " << best_student.name << endl;
    file << "Average Score: " << fixed << setprecision(2) << best_student.calculate_avg_score() << endl;

    // Write the information of the worst student to the file
    file << "\n===== The worst student =====" << endl;
    file << "ID: " << worst_student.id << endl;
    file << "Name: " << worst_student.name << endl;
    file << "Average Score: " << fixed << setprecision(2) << worst_student.calculate_avg_score() << endl;

    file.close();
    cout << "Results have been saved to best_worst.txt" << endl;
}

// Modify a student's ID, name, or score
void student_management_system::modify_id_score_name() {
    if (stu.empty()) {
        cout << "Student list is empty, cannot modify." << endl;
        return;
    }

    cout << "Search by ID (1) or by name (2): ";
    int choice;
    cin >> choice;

    switch (choice) {
        case 1: {  // Search by ID
            string old_id;
            cout << "Enter the student ID to modify: ";
            cin >> old_id;

            bool found = false;
            for (auto& student : stu) {
                if (student.id == old_id) {
                    found = true;
                    
                    cout << "Modify ID (A), Name (B), or Score (C): ";
                    char option;
                    cin >> option;

                    switch (option) {
                        case 'A': {  // Modify ID
                            string new_id;
                            cout << "Enter the new ID: ";
                            cin >> new_id;
                            student.id = new_id;
                            cout << "ID modified successfully." << endl;
                            break;
                        }
                        case 'B': {  // Modify name
                            string new_name;
                            cout << "Enter the new name: ";
                            cin >> new_name;
                            student.name = new_name;
                            cout << "Name modified successfully." << endl;
                            break;
                        }
                        case 'C': {  // Modify score
                            string course_name;
                            float new_score;
                            cout << "Enter the course name: ";
                            cin >> course_name;
                            cout << "Enter the new score: ";
                            cin >> new_score;

                            bool course_found = false;
                            for (auto& course : student.courses) {
                                if (course.name == course_name) {
                                    course.score = new_score;
                                    course_found = true;
                                    cout << "Score modified successfully." << endl;
                                    break;
                                }
                            }
                            if (!course_found) {
                                cout << "Course not found: " << course_name << endl;
                            }
                            break;
                        }
                        default:
                            cout << "Invalid option." << endl;
                    }
                    break;  // Exit the loop after finding the student
                }
            }
            if (!found) {
                cout << "Student with ID " << old_id << " not found." << endl;
            }
            break;
        }
        case 2: {  // Search by name
            string old_name;
            cout << "Enter the student name to modify: ";
            cin >> old_name;

            bool found = false;
            for (auto& student : stu) {
                if (student.name == old_name) {
                    found = true;
                    cout << "Modify ID (A), Name (B), or Score (C): ";
                    char option;
                    cin >> option;

                    switch (option) {
                        case 'A': {  // Modify ID
                            int new_id;
                            cout << "Enter the new ID: ";
                            cin >> new_id;
                            student.id = new_id;
                            cout << "ID modified successfully." << endl;
                            break;
                        }
                        case 'B': {  // Modify name
                            string new_name;
                            cout << "Enter the new name: ";
                            cin >> new_name;
                            student.name = new_name;
                            cout << "Name modified successfully." << endl;
                            break;
                        }
                        case 'C': {  // Modify score
                            string course_name;
                            float new_score;
                            cout << "Enter the course name: ";
                            cin >> course_name;
                            cout << "Enter the new score: ";
                            cin >> new_score;

                            bool course_found = false;
                            for (auto& course : student.courses) {
                                if (course.name == course_name) {
                                    course.score = new_score;
                                    course_found = true;
                                    cout << "Score modified successfully." << endl;
                                    break;
                                }
                            }
                            if (!course_found) {
                                cout << "Course not found: " << course_name << endl;
                            }
                            break;
                        }
                        default:
                            cout << "Invalid option." << endl;
                    }
                    break;  // Exit the loop after finding the student
                }
            }
            if (!found) {
                cout << "Student with name " << old_name << " not found." << endl;
            }
            break;
        }
        default:
            cout << "Invalid option." << endl;
    }
}

// Delete a student function
void student_management_system::delate_stu() {
    if (stu.empty()) return;
    string ID;

    cout << "Please enter the ID you want to delete: ";
    cin >> ID;

    auto it = stu.begin();
    while (it != stu.end()) {
        if (it->id == ID) {
            stu.erase(it);
            cout << "Student with ID " << ID << " has been deleted." << endl;
            return;
        } else {
            ++it;
        }
    }
    cout << "Can't find student with ID " << ID << "." << endl;
}

// Load student information from a file
void student_management_system::load_from_file(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Failed to open " << filename << endl;
        return;
    }

    string id;
    string name;
    stu.clear();
    while (file >> id >> name) {
        Student new_stu(id, name);
        int course_count;
        file >> course_count;
        for (int i = 0; i < course_count; ++i) {
            string course_name;
            float score;
            file >> course_name >> score;
            new_stu.courses.emplace_back(course_name, score);
        }
        stu.push_back(new_stu);
    }
    file.close();
}

// Save student information to a file
void student_management_system::save_to_file(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "error: " << filename << endl;
        return;
    }

    for (const auto& student : stu) {
        file << student.id << " " << student.name << " " << student.courses.size() << "\n";
        for (const auto& course : student.courses) {
            file <<course.name << " " <<  course.score << "\n";
        }
        file << "\n";
    }
    file.close();
}