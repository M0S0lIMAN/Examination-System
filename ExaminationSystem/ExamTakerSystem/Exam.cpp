#include "Exam.h"
#include "../Models/Question.h"
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

void Exam::start(string studentName) {
    ifstream file("Data/questions.txt");
    if (!file) {
        cout << "No questions available.\n";
        return;
    }

    vector<Question> questions;
    Question q;

    // تحميل كل الأسئلة مرة واحدة
    while (Question::loadFromFile(file, q)) {
        questions.push_back(q);
    }
    file.close();

    int total = questions.size();
    vector<char> answers(total, '\0'); // تخزين إجابات الطالب
    int current = 0;
    char choice;

    while (true) {
        system("cls"); // لو مش شغال عندك استخدمي system("clear")

        cout << "Question " << current + 1 << " of " << total << "\n";
        questions[current].display();

        if (answers[current] != '\0') {
            cout << "\nYour Answer: " << answers[current] << endl;
        }

        cout << "\nOptions:\n";
        if (current > 0) cout << "P - Previous\n";
        if (current < total - 1) cout << "N - Next\n";
        cout << "S - Submit\n";
        cout << "Choose (A/B/C/D or option): ";

        cin >> choice;
        choice = toupper(choice);

        // اختيار إجابة
        if (choice >= 'A' && choice <= 'D') {
            answers[current] = choice;
        }
        // Next
        else if (choice == 'N') {
            if (current < total - 1)
                current++;
        }
        // Previous
        else if (choice == 'P') {
            if (current > 0)
                current--;
        }
        // Submit
        else if (choice == 'S') {
            break;
        }
        else {
            cout << "Invalid input.\n";
            system("pause");
        }
    }

    // حساب النتيجة
    int score = 0;
    for (int i = 0; i < total; i++) {
        if (answers[i] != '\0' && questions[i].checkAnswer(answers[i]))
            score++;
    }

    int finalScore = (score * 100) / total;

    cout << "\nFinal Score: " << finalScore << "%\n";

    ofstream result("Data/results.txt", ios::app);
    result << studentName << " " << finalScore << "%" << endl;
    result.close();
}







