#include <iostream>
#include "AdminSystem/Admin.h"
#include "ExamTakerSystem/Student.h"
#include "ExamTakerSystem/Exam.h"

using namespace std;

int main() {
    int role;
    cout << "Select Role:\n1. Admin\n2. Student\nChoice: ";
    cin >> role;

    if (role == 1) {
        Admin admin;
        if (admin.login()) {
            int choice;
            do {
                cout << "\n===== Admin Dashboard =====";
                cout << "\n1. Add Question";
                cout << "\n2. View Questions";
                cout << "\n3. Edit Question";
                cout << "\n4. Delete Question";
                cout << "\n5. Add Student";
                cout << "\n6. View Results";
                cout << "\n0. Exit\nChoice: ";
                cin >> choice;

                if (choice == 1) admin.addQuestion();
                else if (choice == 2) admin.viewQuestions();
                else if (choice == 3) admin.editQuestion();
                else if (choice == 4) admin.deleteQuestion();
                else if (choice == 5) admin.addStudent();
                else if (choice == 6) admin.viewResults();

            } while (choice != 0);
        }
    } else if (role == 2) {
        Student student;
        if (student.login()) {
            Exam exam;
            exam.start(student.getUsername());
        }
    } else {
        cout << "Invalid choice.\n";
    }

    cout << "\nThank you for using the Examination System!\n";
    return 0;
}

