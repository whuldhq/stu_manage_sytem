#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <windows.h>
#include <unordered_map>


using namespace std;


struct Course {
    string name;
    float score;
    Course(string n, float s) : name(n), score(s) {}
};


struct Student {
    string id;
    string name;
    vector<Course> courses;

    Student() : id(""), name("") {}

    Student(string id, string name) : id(id), name(name) {}

    
    float calculate_avg_score() const;
};

class student_management_system {
private:
    
    vector<Student> stu;

public:
    // Function to add a student
    void add_stu(string id, string name);

    // Function to add a student's score
    void add_stu_score(string ID, string course_name, float score);

    // Function to find the student with the highest average score
    void find_highest_avg_stu();

    // Function to display all students
    void display_all_stu();

    // Function to find a student by ID
    void find_stu_byid(string id);

    // Function to delete a student
    void delate_stu();

    // Function to sort students by score (output ID and name)
    void sort_by_score_stu_list();

    // Function to find the students with the best and worst scores
    void find_best_worse_score_stu();

    // Function to modify a student's ID, name, or score
    void modify_id_score_name();

    // Function to load student information from a file
    void load_from_file(const string& filename);

    // Function to save student information to a file
    void save_to_file(const string& filename);
};

#endif // STUDENT_H