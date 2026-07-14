#ifndef STUDENT_H
#define STUDENT_H
#include "../Models/User.h"
#include <string>

class Student : public User {
private:
    int id;
public:
    bool login() override;
    std::string formatFullName(std::string s);
};

#endif
