#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>

const int NUM_QUESTIONS = 20;

//
// Function: loadAnswers
// Preconditions: file exists; arr has capacity >= size
// Postconditions: arr filled with uppercase letters; returns true if file loaded successfully
//
bool loadAnswers(const std::string& filename, char arr[], int size) {
    std::ifstream in(filename);
    if (!in) return false;
    char c;
    int i = 0;
    while (in >> c && i < size) {
        arr[i++] = std::toupper(static_cast<unsigned char>(c));
    }
    return i == size;
}

//
// Function: compareAnswers
// Preconditions: arrays have length size
// Postconditions: missed[i] = true if student[i] != correct[i]
//
void compareAnswers(const char correct[], const char student[], bool missed[], int size) {
    for (int i = 0; i < size; ++i) {
        missed[i] = (student[i] != correct[i]);
    }
}

//
// Function: calculateScore
// Preconditions: missed array set by compareAnswers
// Postconditions: returns percentage (0–100)
//
double calculateScore(const bool missed[], int size) {
    int wrong = 0;
    for (int i = 0; i < size; ++i) if (missed[i]) ++wrong;
    int right = size - wrong;
    return (static_cast<double>(right) / size) * 100.0;
}

//
// Function: printReport
// Preconditions: arrays populated; missed computed
// Postconditions: formatted report printed to console
//
void printReport(const char correct[], const char student[], const bool missed[], int size, double score) {
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "Exam Results\n";
    std::cout << "------------\n";
    std::cout << "Score: " << score << "%  (" << (score >= 70.0 ? "PASS" : "FAIL") << ")\n\n";

    std::cout << "Missed Questions:\n";
    bool anyMissed = false;
    for (int i = 0; i < size; ++i) {
        if (missed[i]) {
            anyMissed = true;
            std::cout << " - Q" << (i + 1)
                << " | Correct: " << correct[i]
                << " | Your answer: " << student[i] << "\n";
        }
    }
    if (!anyMissed) std::cout << "None. Great job!\n";
}

int main() {
    char correct[NUM_QUESTIONS];
    char student[NUM_QUESTIONS];
    bool missed[NUM_QUESTIONS];

    // Update file names if needed
    const std::string correctFile = "CorrectAnswers.txt";
    const std::string studentFile = "StudentAnswers.txt";

    if (!loadAnswers(correctFile, correct, NUM_QUESTIONS)) {
        std::cerr << "Error: Unable to load " << correctFile << "\n";
        return 1;
    }
    if (!loadAnswers(studentFile, student, NUM_QUESTIONS)) {
        std::cerr << "Error: Unable to load " << studentFile << "\n";
        return 1;
    }

    compareAnswers(correct, student, missed, NUM_QUESTIONS);
    double score = calculateScore(missed, NUM_QUESTIONS);
    printReport(correct, student, missed, NUM_QUESTIONS, score);
    return 0;
}
