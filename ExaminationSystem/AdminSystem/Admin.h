#ifndef ADMIN_H
#define ADMIN_H

#include "../Models/User.h"

class Admin : public User {
public:
    bool login() override;

    void addQuestion();
    void viewQuestions();
    void editQuestion();
    void deleteQuestion();

    void addStudent();     // جديد
    void viewResults();    // جديد
};

#endif

