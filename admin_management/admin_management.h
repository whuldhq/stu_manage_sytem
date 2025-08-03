#ifndef ADMIN_MANAGEMENT_H
#define ADMIN_MANAGEMENT_H

#include <string>
#include <unordered_map>

void add_admin_account();

void administrator_system();

std::unordered_map<std::string, bool> load_admin_accounts();

#endif // ADMIN_MANAGEMENT_H