#ifndef PERSONAL_INFO_H
#define PERSONAL_INFO_H

#include <string>
#include <vector>
using namespace std;

bool checkUserInfoExists();

void saveUserInfo(const string& password, const string& id = "", const string& name = "");

// 合并后的函数
string get_info(int type);

void get_score();

void get_schedule();

void moti_per_info();



void personal_info_system();

#endif // PERSONAL_INFO_H
