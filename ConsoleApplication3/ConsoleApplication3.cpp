#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

const int NUM_QUESTIONS = 20;

bool getAnswers(const string& filename, char answers[]) {
    ifstream file(filename);
    if (!file) {
        cout << "FILE NOT WORKING: " << filename << endl;
        return false;
    }
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        file >> answers[i];
    }
    file.close();
    return true;
}
int gradeExam(const char correct[], const char student[],
    int missed[], char missedAnswers[][2]) {
    int missedCount = 0;
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        if (correct[i] != student[i]) {
            missed[missedCount] = i + 1; // store queston
            missedAnswers[missedCount][0] = correct[i];
            missedAnswers[missedCount][1] = student[i];
            missedCount++;
        }
    }
    return missedCount;
}
void writeReport(int missed[], char missedAnswers[][2], int missedCount) {
    cout << "questions missed:\n";
    for (int i = 0; i < missedCount; i++) {
        cout << "Q" << missed[i] << ": Correct = "
            << missedAnswers[i][0] << ", Student = "
            << missedAnswers[i][1] << endl;
    }

    cout << "\nTotal missed: " << missedCount << endl;
    int correctCount = NUM_QUESTIONS - missedCount;
    double percentage = (double)correctCount / NUM_QUESTIONS * 100.0;
    cout << fixed << setprecision(2);
    cout << "percentage correct: " << percentage << "%" << endl;

    if (percentage >= 70.0)
        cout << "Reswult: PASS\n";
    else
        cout << "Result: FAIL\n";
}
int main() {
    char correctAnswers[NUM_QUESTIONS];
    char studentAnswers[NUM_QUESTIONS];
    int missed[NUM_QUESTIONS];
    char missedAnswers[NUM_QUESTIONS][2];

    if (!getAnswers("CorrectAnswers.txt", correctAnswers)) return 1;
    if (!getAnswers("StudentAnswers.txt", studentAnswers)) return 1;

    int missedCount = gradeExam(correctAnswers, studentAnswers, missed, missedAnswers);
    writeReport(missed, missedAnswers, missedCount);

    return 0;
}
