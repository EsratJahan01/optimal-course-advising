#include <iostream>
using namespace std;

struct Course {
    int id;
    float credits;
};

// ---------------- GREEDY - Largest Credit First ----------------
void greedyLargest(Course courses[], int n, float maxCredits) {
    bool selected[50] = {false};
    float total = 0;

    for (int count = 0; count < n; count++) {
        float maxC = -1;
        int idx = -1;
        for (int i = 0; i < n; i++) {
            if (!selected[i] && courses[i].credits > maxC) {
                maxC = courses[i].credits;
                idx = i;
            }
        }
        if (idx == -1) break;
        if (total + courses[idx].credits <= maxCredits) {
            selected[idx] = true;
            total += courses[idx].credits;
        }
    }

    cout << "\n--- Greedy Largest Credit First ---\n";
    cout << "Selected courses: ";
    for (int i = 0; i < n; i++) {
        if (selected[i]) {
            cout << courses[i].id << " ";
        }
    }
    cout << "\nTotal credits: " << total << "\n";
}

// ---------------- GREEDY - Smallest Credit First ----------------
void greedySmallest(Course courses[], int n, float maxCredits) {
    bool selected[50] = {false};
    float total = 0;

    for (int count = 0; count < n; count++) {
        float minC = 1000;
        int idx = -1;
        for (int i = 0; i < n; i++) {
            if (!selected[i] && courses[i].credits < minC) {
                minC = courses[i].credits;
                idx = i;
            }
        }
        if (idx == -1) break;
        if (total + courses[idx].credits <= maxCredits) {
            selected[idx] = true;
            total += courses[idx].credits;
        }
    }

    cout << "\n--- Greedy Smallest Credit First ---\n";
    cout << "Selected courses: ";
    for (int i = 0; i < n; i++) {
        if (selected[i]) {
            cout << courses[i].id << " ";
        }
    }
    cout << "\nTotal credits: " << total << "\n";
}

// ---------------- DYNAMIC PROGRAMMING ----------------
void dp(Course courses[], int n, float maxCredits) {
    float dp[50][1000] = {0};

    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= maxCredits * 2; j++) {
            float c = courses[i - 1].credits * 2;
            if (c > j) {
                dp[i][j] = dp[i - 1][j];
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i - 1][j - (int)c] + c);
            }
        }
    }

    bool selected[50] = {false};
    int remain = maxCredits * 2;
    for (int i = n; i > 0; i--) {
        if (dp[i][remain] != dp[i - 1][remain]) {
            selected[i - 1] = true;
            remain -= courses[i - 1].credits * 2;
        }
    }

    cout << "\n--- Dynamic Programming ---\n";
    cout << "Selected courses: ";
    float total = 0;
    for (int i = 0; i < n; i++) {
        if (selected[i]) {
            cout << courses[i].id << " ";
            total += courses[i].credits;
        }
    }
    cout << "\nTotal credits: " << total << "\n";
}

// ---------------- BRUTE FORCE ----------------
float bruteForce(Course courses[], int n, float maxCredits, bool selected[], bool bestSelected[], int i, float current, float &best) {
    if (i == n) {
        if (current > best) {
            best = current;
            for (int k = 0; k < n; k++) {
                bestSelected[k] = selected[k];
            }
        }
        return best;
    }

    if (current + courses[i].credits <= maxCredits) {
        selected[i] = true;
        bruteForce(courses, n, maxCredits, selected, bestSelected, i + 1, current + courses[i].credits, best);
        selected[i] = false;
    }
    bruteForce(courses, n, maxCredits, selected, bestSelected, i + 1, current, best);

    return best;
}

// ---------------- MAIN ----------------
int main() {
    int n;
    float maxCredits;
    cout << "Enter number of courses: ";
    cin >> n;

    Course courses[50];
    for (int i = 0; i < n; i++) {
        courses[i].id = i + 1;
        cout << "Enter credits for Course " << courses[i].id << ": ";
        cin >> courses[i].credits;
    }

    cout << "Enter maximum credits student can take: ";
    cin >> maxCredits;

    greedyLargest(courses, n, maxCredits);
    greedySmallest(courses, n, maxCredits);
    dp(courses, n, maxCredits);

    bool selected[50] = {false}, bestSelected[50] = {false};
    float bestTotal = 0;
    bruteForce(courses, n, maxCredits, selected, bestSelected, 0, 0, bestTotal);

    cout << "\n--- Brute Force ---\n";
    cout << "Selected courses: ";
    float total = 0;
    for (int i = 0; i < n; i++) {
        if (bestSelected[i]) {
            cout << courses[i].id << " ";
            total += courses[i].credits;
        }
    }
    cout << "\nTotal credits: " << total << "\n";

    return 0;
}
