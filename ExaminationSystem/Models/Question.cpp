#include "Question.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <set>

using namespace std;

int Question::generateID() {
    ifstream file("Data/questions.txt");
    int maxID = 0;
    Question q;

    while (loadFromFile(file, q)) {
        if (q.id > maxID)
            maxID = q.id;
    }
    file.close();
    return maxID + 1;
}

void Question::input() {
    id = generateID();
    cout << "Question ID (auto-generated): " << id << endl;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Question Text: ";
    getline(cin, text);

    set<string> used;

    for (int i = 0; i < 4; i++) {
        while (true) {
            cout << "Option " << char('A' + i) << ": ";
            getline(cin, options[i]);

            if (options[i].empty() || used.count(options[i])) {
                cout << "Invalid or duplicate option.\n";
                continue;
            }
            used.insert(options[i]);
            break;
        }
    }

    while (true) {
        cout << "Correct Answer (A/B/C/D): ";
        cin >> correctAnswer;
        correctAnswer = toupper(correctAnswer);
        if (correctAnswer >= 'A' && correctAnswer <= 'D')
            break;
        cout << "Invalid choice.\n";
    }
}

void Question::display() {
    cout << "\n[" << id << "] " << text << endl;
    for (int i = 0; i < 4; i++)
        cout << "   " << char('A' + i) << ". " << options[i] << endl;
}

bool Question::checkAnswer(char userAnswer) {
    return toupper(userAnswer) == correctAnswer;
}

void Question::saveToFile() {
    ofstream file("Data/questions.txt", ios::app);
    saveToSpecifiedFile(file);
    file.close();
}

void Question::saveToSpecifiedFile(ofstream &file) {
    file << id << endl << text << endl;
    for (int i = 0; i < 4; i++)
        file << options[i] << endl;
    file << correctAnswer << endl;
}

bool Question::loadFromFile(ifstream &file, Question &q) {
    if (!(file >> q.id)) return false;
    file.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(file, q.text);
    for (int i = 0; i < 4; i++)
        getline(file, q.options[i]);
    file >> q.correctAnswer;
    file.ignore(numeric_limits<streamsize>::max(), '\n');
    return true;
}




