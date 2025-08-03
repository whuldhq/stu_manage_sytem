#ifndef AUTH_H
#define AUTH_H
#include <iostream>
#include <string>
using namespace std;
extern string logged_in_username;
extern string logged_in_password;


void sign_in();


bool verify_password(const string& user_enter_name, const string& user_enter_password);


bool login_with_attempts(int max_attempts);


void forgot_password();

bool is_admin(const string& user_enter_name,const string& user_enter_password);

void login_system();


#endif // AUTH_H