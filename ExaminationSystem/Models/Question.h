#ifndef QUESTION_H
#define QUESTION_H

#include <string>
#include <fstream>
using namespace std;

class Question {
private:
    int id;
    string text;
    string options[4];
    char correctAnswer;

    static int generateID();

public:
    Question() {}

    void input();
    void display();
    bool checkAnswer(char userAnswer);

    void saveToFile();
    void saveToSpecifiedFile(ofstream &file);

    int getID() { return id; }

    static bool loadFromFile(ifstream &file, Question &q);
};

#endif




