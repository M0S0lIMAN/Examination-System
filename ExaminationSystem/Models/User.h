#ifndef USER_H
#define USER_H
#include <string>
using namespace std;

class User {
protected:
    string username;
public:
    virtual bool login() = 0;
    virtual ~User() {}
    string getUsername() { return username; }
};

#endif
