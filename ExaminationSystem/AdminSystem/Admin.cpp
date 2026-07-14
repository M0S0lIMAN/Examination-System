#include "Admin.h"
#include "../Models/Question.h"
#include <iostream>
#include <fstream>
#include <string>
#include<vector>
#include <set>
#include <algorithm>
using namespace std;

bool Admin::login() {
    string user, pass, savedUser, savedPass;
    ifstream file("Data/admin.txt");
    if (!file) return false;

    file >> savedUser >> savedPass;
    file.close();

    cout << "Admin Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;

    if (user == savedUser && pass == savedPass) {
        username = user;
        return true;
    }
    return false;
}

void Admin::addQuestion() {
    Question q;
    q.input();
    q.saveToFile();
    cout << "Question added successfully!\n";
}

void Admin::viewQuestions() {
    ifstream file("Data/questions.txt");
    Question q;

    if (!file) {
        cout << "No questions found.\n";
        return;
    }

    while (Question::loadFromFile(file, q)) {
        q.display();
    }
    file.close();
}

void Admin::editQuestion() {
    int targetID;
    cout << "Enter Question ID to edit: ";
    cin >> targetID;
    cin.ignore(); // لمسح newline

    ifstream fin("Data/questions.txt");
    if (!fin) {
        cout << "No questions file found.\n";
        return;
    }

    // نقرأ كل الأسئلة في الذاكرة
    struct QuestionData {
        int id;
        string text, optA, optB, optC, optD, answer; 
    };
    vector<QuestionData> questions;
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        QuestionData qd;
        qd.id = stoi(line);
        getline(fin, qd.text);
        getline(fin, qd.optA);
        getline(fin, qd.optB);
        getline(fin, qd.optC);
        getline(fin, qd.optD);
        getline(fin, qd.answer);
        questions.push_back(qd);
    }
    fin.close();

    // البحث عن السؤال المطلوب
    auto it = find_if(questions.begin(), questions.end(), [targetID](const QuestionData& q){ return q.id == targetID; });
    if (it == questions.end()) {
        cout << "Question ID not found.\n";
        return;
    }

    // عرض السؤال الحالي بالكامل
    cout << "\n--- Current Question ---\n";
    cout << "Question ID: " << it->id << "\n";
    cout << "Question Text: " << it->text << "\n";
    cout << "A: " << it->optA << "\n";
    cout << "B: " << it->optB << "\n";
    cout << "C: " << it->optC << "\n";
    cout << "D: " << it->optD << "\n";
    cout << "Correct Answer: " << it->answer << "\n\n";

    // تعديل نص السؤال
    cout << "Enter new question text (leave empty to keep current): ";
    string newText;
    getline(cin, newText);
    if (!newText.empty()) it->text = newText;

    // تعديل الاختيارات
    string opts[4] = {it->optA, it->optB, it->optC, it->optD};
    set<string> uniqueCheck;
    for (int i = 0; i < 4; i++) uniqueCheck.insert(opts[i]);

    for (int i = 0; i < 4; i++) {
        while (true) {
            cout << "Current Option " << char('A'+i) << ": " << opts[i] << "\n";
            cout << "Enter new option " << char('A'+i) << " (leave empty to keep current): ";
            string input;
            getline(cin, input);
            if (!input.empty()) {
                if (uniqueCheck.find(input) != uniqueCheck.end()) {
                    if (input != opts[i]) {
                        cout << "Duplicate option! Try again.\n";
                        continue;
                    }
                }
                uniqueCheck.erase(opts[i]);
                opts[i] = input;
                uniqueCheck.insert(opts[i]);
            }
            break;
        }
    }
    it->optA = opts[0]; it->optB = opts[1]; it->optC = opts[2]; it->optD = opts[3];

    // تعديل الإجابة الصحيحة
    while (true) {
        cout << "Current correct answer: " << it->answer << "\n";
        cout << "Enter correct answer letter (A/B/C/D, leave empty to keep current): ";
        string ansInput;
        getline(cin, ansInput);
        if (!ansInput.empty()) {
            transform(ansInput.begin(), ansInput.end(), ansInput.begin(), ::toupper);
            if (ansInput.size() == 1 && (ansInput[0]=='A'||ansInput[0]=='B'||ansInput[0]=='C'||ansInput[0]=='D')) {
                it->answer = ansInput;
                break;
            } else {
                cout << "Invalid input! Try again.\n";
            }
        } else {
            break; // ترك الإجابة كما هي
        }
    }

    // إعادة كتابة الملف بالكامل
    ofstream fout("Data/questions.txt");
    for (const auto& qd : questions) {
        fout << qd.id << "\n"
             << qd.text << "\n"
             << qd.optA << "\n"
             << qd.optB << "\n"
             << qd.optC << "\n"
             << qd.optD << "\n"
             << qd.answer << "\n";
    }
    fout.close();

    cout << "\nQuestion #" << it->id << " updated successfully!\n";
}

void Admin::deleteQuestion() {
    int targetID;
    cout << "Enter Question ID to delete: ";
    cin >> targetID;

    ifstream fin("Data/questions.txt");
    if (!fin) {
        cout << "No questions file found.\n";
        return;
    }

    struct QuestionData {
        int id;
        string text, optA, optB, optC, optD, answer;
    };
    vector<QuestionData> questions;
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        QuestionData qd;
        qd.id = stoi(line);
        getline(fin, qd.text);
        getline(fin, qd.optA);
        getline(fin, qd.optB);
        getline(fin, qd.optC);
        getline(fin, qd.optD);
        getline(fin, qd.answer);
        questions.push_back(qd);
    }
    fin.close();

    auto it = remove_if(questions.begin(), questions.end(), [targetID](const QuestionData& q){ return q.id == targetID; });
    if (it == questions.end()) {
        cout << "Question ID not found.\n";
        return;
    }

    questions.erase(it, questions.end());

    ofstream fout("Data/questions.txt");
    for (const auto& qd : questions) {
        fout << qd.id << "\n"
             << qd.text << "\n"
             << qd.optA << "\n"
             << qd.optB << "\n"
             << qd.optC << "\n"
             << qd.optD << "\n"
             << qd.answer << "\n";
    }
    fout.close();

    cout << "Question deleted successfully.\n";
}

void Admin::addStudent() {
    int id;
    string name;

    cout << "Enter Student ID: ";
    cin >> id;
    cin.ignore();

    cout << "Enter Student Full Name: ";
    getline(cin, name);

    ifstream check("Data/students.txt");
    int savedID;
    string savedName;
    while (check >> savedID) {
        getline(check, savedName);
        if (savedID == id) {
            cout << "Student ID already exists!\n";
            check.close();
            return;
        }
    }
    check.close();

    ofstream fout("Data/students.txt", ios::app);
    fout << id << "\n" << name << "\n";
    fout.close();

    cout << "Student added successfully!\n";
}

void Admin::viewResults() {
    ifstream file("Data/results.txt");
    if (!file) {
        cout << "No results found.\n";
        return;
    }

    string name, score;
    cout << "\n--- Results ---\n";
    while (file >> name >> score) {
        cout << name << " : " << score << "\n";
    }
    file.close();
}
