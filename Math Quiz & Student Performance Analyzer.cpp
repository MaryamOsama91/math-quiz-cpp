/*
 * =====================================================
 *   Math Quiz System — C++ Project
 * =====================================================
 *  Features:
 *   - Random math questions (add, sub, mul, div)
 *   - Three difficulty levels
 *   - Student name + score + date storage
 *   - Performance analysis
 *   - File save/load (results.txt)
 * =====================================================
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>  
#include <ctime>     
#include <iomanip>   
#include <algorithm> 

using namespace std;


struct StudentResult {
    string name;
    int score;
    int totalQuestions;
    string date;
};


vector<StudentResult> allResults;

// =====================================================

string getDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    string day   = to_string(ltm->tm_mday);
    string month = to_string(1 + ltm->tm_mon);
    string year  = to_string(1900 + ltm->tm_year);
    return day + "/" + month + "/" + year;
}

// =====================================================

void loadResults() {
    ifstream file("results.txt");
    if (!file.is_open()) return; 

    StudentResult r;
    while (file >> r.name >> r.score >> r.totalQuestions) {
        file.ignore(); // skip newline before date
        getline(file, r.date);
        allResults.push_back(r);
    }
    file.close();
}

// =====================================================

void saveResults() {
    ofstream file("results.txt");
    for (const StudentResult& r : allResults) {
        file << r.name << "\n"
             << r.score << "\n"
             << r.totalQuestions << "\n"
             << r.date << "\n";
    }
    file.close();
}

// =====================================================
void printLine(char c = '-', int len = 45) {
    for (int i = 0; i < len; i++) cout << c;
    cout << "\n";
}

// =====================================================
int generateQuestion(int difficulty, int questionNum) {
    int minNum, maxNum;

    // Set number range based on difficulty
    if      (difficulty == 1) { minNum = 1;  maxNum = 10;  } // Easy
    else if (difficulty == 2) { minNum = 10; maxNum = 50;  } // Medium
    else                      { minNum = 50; maxNum = 200; } // Hard

    int a = rand() % (maxNum - minNum + 1) + minNum;
    int b = rand() % (maxNum - minNum + 1) + minNum;

    // Choose operation: 0=add, 1=sub, 2=mul, 3=div
    int op = rand() % 4;
    if (op == 3) {
        b = rand() % 9 + 1; // b between 1..9
        a = b * (rand() % 10 + 1); // a is a clean multiple of b
    }

    int answer = 0;
    cout << "\nQ" << questionNum << ": ";

    if (op == 0) { cout << a << " + " << b << " = "; answer = a + b; }
    if (op == 1) {
        if (a < b) swap(a, b); // keep result positive
        cout << a << " - " << b << " = "; answer = a - b;
    }
    if (op == 2) { cout << a << " * " << b << " = "; answer = a * b; }
    if (op == 3) { cout << a << " / " << b << " = "; answer = a / b; }

    return answer;
}

// =====================================================
void startQuiz() {
    printLine('=');
    cout << "         START QUIZ\n";
    printLine('=');

    // Get student name 
    string name;
    cout << "Enter your name: ";
    cin.ignore();
    getline(cin, name);

    //  Choose difficulty 
    cout << "\nChoose difficulty:\n";
    cout << "  1. Easy   (numbers 1-10)\n";
    cout << "  2. Medium (numbers 10-50)\n";
    cout << "  3. Hard   (numbers 50-200)\n";
    cout << "Your choice: ";
    int difficulty;
    cin >> difficulty;

    // Validate input
    if (difficulty < 1 || difficulty > 3) {
        cout << "Invalid choice. Setting to Easy.\n";
        difficulty = 1;
    }

    // Choose number of questions 
    cout << "\nHow many questions? (5-20): ";
    int numQ;
    cin >> numQ;
    if (numQ < 5)  numQ = 5;
    if (numQ > 20) numQ = 20;

    //  Run the quiz 
    printLine();
    int score = 0;
    for (int i = 1; i <= numQ; i++) {
        int correct = generateQuestion(difficulty, i);
        int userAnswer;
        cin >> userAnswer;

        if (userAnswer == correct) {
            cout << "  Correct!\n";
            score++;
        } else {
            cout << "  Wrong. Answer was: " << correct << "\n";
        }
    }

    // Show result 
    printLine('=');
    double percent = (double)score / numQ * 100;
    cout << "\nQuiz finished, " << name << "!\n";
    cout << "Score: " << score << " / " << numQ;
    cout << " (" << fixed << setprecision(1) << percent << "%)\n";

    // Save to vector and file 
    StudentResult result;
    result.name           = name;
    result.score          = score;
    result.totalQuestions = numQ;
    result.date           = getDate();

    allResults.push_back(result);
    saveResults();

    cout << "Result saved!\n";
    printLine('=');
}

// =====================================================
void viewPreviousResults() {
    printLine('=');
    cout << "         PREVIOUS RESULTS\n";
    printLine('=');

    if (allResults.empty()) {
        cout << "No results yet. Take a quiz first!\n";
        printLine('=');
        return;
    }

    // Table header
    cout << left
         << setw(16) << "Name"
         << setw(8)  << "Score"
         << setw(8)  << "Total"
         << setw(8)  << "%"
         << "Date\n";
    printLine();

    for (const StudentResult& r : allResults) {
        double pct = (double)r.score / r.totalQuestions * 100;
        cout << left
             << setw(16) << r.name
             << setw(8)  << r.score
             << setw(8)  << r.totalQuestions
             << setw(8)  << fixed << setprecision(1) << pct
             << r.date << "\n";
    }
    printLine('=');
}

// =====================================================
string performanceLevel(double percent) {
    if (percent >= 90) return "Excellent";
    if (percent >= 75) return "Good";
    if (percent >= 50) return "Fair";
    return "Needs Improvement";
}

// =====================================================
void analyzePerformance() {
    printLine('=');
    cout << "         PERFORMANCE ANALYSIS\n";
    printLine('=');

    if (allResults.empty()) {
        cout << "No data yet. Take a quiz first!\n";
        printLine('=');
        return;
    }

    int total = allResults.size();
    double sum = 0, highest = 0, lowest = 100;

    for (const StudentResult& r : allResults) {
        double pct = (double)r.score / r.totalQuestions * 100;
        sum += pct;
        if (pct > highest) highest = pct;
        if (pct < lowest)  lowest  = pct;
    }

    double average = sum / total;

    cout << "Total quizzes taken : " << total    << "\n";
    cout << "Highest score       : " << fixed << setprecision(1) << highest << "%\n";
    cout << "Lowest score        : " << lowest   << "%\n";
    cout << "Average score       : " << average  << "%\n";
    cout << "Overall level       : " << performanceLevel(average) << "\n";

    // Show per-student breakdown if more than one
    if (total > 1) {
        printLine();
        cout << "Per-student average:\n";
        printLine();

        // Build unique name list
        vector<string> seen;
        for (const StudentResult& r : allResults) {
            bool found = false;
            for (const string& s : seen)
                if (s == r.name) { found = true; break; }
            if (!found) seen.push_back(r.name);
        }

        for (const string& name : seen) {
            double nameSum = 0;
            int count = 0;
            for (const StudentResult& r : allResults) {
                if (r.name == name) {
                    nameSum += (double)r.score / r.totalQuestions * 100;
                    count++;
                }
            }
            double avg = nameSum / count;
            cout << left << setw(16) << name
                 << setw(8) << fixed << setprecision(1) << avg << "% — "
                 << performanceLevel(avg) << "\n";
        }
    }
    printLine('=');
}

// =====================================================
void showMenu() {
    printLine('=');
    cout << "        MATH QUIZ SYSTEM\n";
    printLine('=');
    cout << "  1. Start Quiz\n";
    cout << "  2. View Previous Results\n";
    cout << "  3. Student Performance Analysis\n";
    cout << "  4. Exit\n";
    printLine('-');
    cout << "  Your choice: ";
}


//  MAIN — program entry point
// =====================================================
int main() {
    // Seed random number generator once at startup
    srand(time(0));

    loadResults();

    cout << "\nWelcome to the Math Quiz System!\n";
    if (!allResults.empty())
        cout << "Loaded " << allResults.size() << " previous result(s).\n";


    int choice = 0;
    while (choice != 4) {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1: startQuiz();           break;
            case 2: viewPreviousResults(); break;
            case 3: analyzePerformance();  break;
            case 4: cout << "\nGoodbye!\n"; break;
            default: cout << "\nInvalid choice. Try again.\n"; break;
        }
    }

    return 0;
}