#include "Student.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>

using namespace std;

string Student::formatFullName(string s) {
    stringstream ss(s);
    string word, result;

    while (ss >> word) {
        word[0] = toupper(word[0]);
        for (int i = 1; i < word.length(); i++)
            word[i] = tolower(word[i]);
        result += word + " ";
    }

    if (!result.empty())
        result.pop_back();

    return result;
}

bool Student::login() {
    int inputID;
    string inputName;

    cout << "Enter Student ID: ";
    cin >> inputID;
    cin.ignore();

    cout << "Enter Student Name: ";
    getline(cin, inputName);

    inputName = formatFullName(inputName);

    ifstream file("Data/students.txt");
    int savedID;
    string savedName;

    while (file >> savedID) {
        getline(file, savedName);

        // إزالة المسافة قبل الاسم
        if (!savedName.empty() && savedName[0] == ' ')
            savedName.erase(0, 1);

        savedName = formatFullName(savedName);

        if (savedID == inputID && savedName == inputName) {
            username = inputName;
            file.close();
            return true;
        }
    }

    file.close();
    cout << "Invalid Credentials.\n";
    return false;
}




