#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <algorithm>
#include <iomanip>

using namespace std;
using namespace chrono;

#define ITER 100

// Brute Force Pattern Matching
vector<int> bruteForce(string text, string pattern, long long &comparisons)
{
    vector<int> positions;
    comparisons = 0;

    int n = text.length();
    int m = pattern.length();

    for(int i = 0; i <= n - m; i++)
    {
        int j;

        for(j = 0; j < m; j++)
        {
            comparisons++;

            if(text[i + j] != pattern[j])
                break;
        }

        if(j == m)
            positions.push_back(i);
    }

    return positions;
}

// Preprocessing for Good Suffix Rule
void preprocessGoodSuffix(string pattern, vector<int> &shift,
                          vector<int> &bpos)
{
    int m = pattern.length();
    int i = m;
    int j = m + 1;

    bpos[i] = j;

    while(i > 0)
    {
        while(j <= m && pattern[i - 1] != pattern[j - 1])
        {
            if(shift[j] == 0)
                shift[j] = j - i;

            j = bpos[j];
        }

        i--;
        j--;
        bpos[i] = j;
    }

    j = bpos[0];

    for(i = 0; i <= m; i++)
    {
        if(shift[i] == 0)
            shift[i] = j;

        if(i == j)
            j = bpos[j];
    }
}

// Boyer-Moore using Bad Character and Good Suffix Rules
vector<int> boyerMoore(string text, string pattern,
                       long long &comparisons)
{
    vector<int> positions;
    comparisons = 0;

    int n = text.length();
    int m = pattern.length();

    int last[256];

    for(int i = 0; i < 256; i++)
        last[i] = -1;

    for(int i = 0; i < m; i++)
        last[(unsigned char)pattern[i]] = i;

    vector<int> shift(m + 1, 0);
    vector<int> bpos(m + 1, 0);

    preprocessGoodSuffix(pattern, shift, bpos);

    int s = 0;

    while(s <= n - m)
    {
        int j = m - 1;

        while(j >= 0)
        {
            comparisons++;

            if(pattern[j] == text[s + j])
                j--;
            else
                break;
        }

        if(j < 0)
        {
            positions.push_back(s);
            s = s + shift[0];
        }
        else
        {
            int badShift =
                j - last[(unsigned char)text[s + j]];

            int goodShift = shift[j + 1];

            s = s + max(1, max(badShift, goodShift));
        }
    }

    return positions;
}

// Display matching positions
void displayPositions(vector<int> positions)
{
    if(positions.empty())
    {
        cout << "Pattern not found";
    }
    else
    {
        cout << "Pattern found at position(s): ";

        for(int i = 0; i < positions.size(); i++)
            cout << positions[i] << " ";
    }

    cout << endl;
}

// Run all correctness test cases
void runTestCase(string name, string text, string pattern)
{
    cout << "\n-----------------------------------\n";
    cout << name << endl;
    cout << "Text: " << text << endl;
    cout << "Pattern: " << pattern << endl;

    if(pattern.empty())
    {
        cout << "Empty pattern is not allowed." << endl;
        return;
    }

    if(pattern.length() > text.length())
    {
        cout << "Pattern is longer than text." << endl;
        cout << "Pattern not found." << endl;
        return;
    }

    long long bfComparisons, bmComparisons;

    auto start1 = high_resolution_clock::now();

    vector<int> bfResult =
        bruteForce(text, pattern, bfComparisons);

    auto end1 = high_resolution_clock::now();

    auto start2 = high_resolution_clock::now();

    vector<int> bmResult =
        boyerMoore(text, pattern, bmComparisons);

    auto end2 = high_resolution_clock::now();

    double bfTime =
        duration<double, micro>(end1 - start1).count();

    double bmTime =
        duration<double, micro>(end2 - start2).count();

    cout << "\nBrute Force Result: ";
    displayPositions(bfResult);

    cout << "Boyer-Moore Result: ";
    displayPositions(bmResult);

    cout << "\nBrute Force Comparisons: "
         << bfComparisons << endl;

    cout << "Boyer-Moore Comparisons: "
         << bmComparisons << endl;

    cout << fixed << setprecision(4);

    cout << "Brute Force Time: "
         << bfTime << " microseconds" << endl;

    cout << "Boyer-Moore Time: "
         << bmTime << " microseconds" << endl;

    if(bfResult == bmResult)
        cout << "Both algorithms give the same result." << endl;
    else
        cout << "Results do not match." << endl;
}

// Performance comparison for different text sizes
void performanceTest()
{
    int sizes[] = {100, 500, 1000, 5000, 10000, 50000};

    string pattern = "ABCD";

    cout << "\n\n========== PERFORMANCE TABLE ==========\n";

    cout << left
         << setw(12) << "Text Size"
         << setw(20) << "BF Time (us)"
         << setw(20) << "BM Time (us)"
         << setw(20) << "BF Comparisons"
         << setw(20) << "BM Comparisons"
         << endl;

    for(int k = 0; k < 6; k++)
    {
        int n = sizes[k];

        string text = "";

        for(int i = 0; i < n; i++)
            text += char('A' + rand() % 5);

        // Place the pattern at the end of the text
        text.replace(n - pattern.length(),
                     pattern.length(), pattern);

        long long bfComparisons = 0;
        long long bmComparisons = 0;

        auto start1 = high_resolution_clock::now();

        for(int i = 0; i < ITER; i++)
        {
            long long temp;
            vector<int> result =
                bruteForce(text, pattern, temp);

            if(i == 0)
                bfComparisons = temp;
        }

        auto end1 = high_resolution_clock::now();

        auto start2 = high_resolution_clock::now();

        for(int i = 0; i < ITER; i++)
        {
            long long temp;
            vector<int> result =
                boyerMoore(text, pattern, temp);

            if(i == 0)
                bmComparisons = temp;
        }

        auto end2 = high_resolution_clock::now();

        double bfTime =
            duration<double, micro>(end1 - start1).count() / ITER;

        double bmTime =
            duration<double, micro>(end2 - start2).count() / ITER;

        cout << fixed << setprecision(4);

        cout << left
             << setw(12) << n
             << setw(20) << bfTime
             << setw(20) << bmTime
             << setw(20) << bfComparisons
             << setw(20) << bmComparisons
             << endl;
    }
}

int main()
{
    srand(1);

    cout << "BOYER-MOORE VS BRUTE FORCE\n";

    // Test Case 1: Normal case
    runTestCase("TEST CASE 1: Normal Case",
                "ABAAABCD", "ABC");

    // Test Case 2: Pattern at the beginning
    runTestCase("TEST CASE 2: Pattern at Beginning",
                "ABCDEFG", "ABC");

    // Test Case 3: Pattern not found
    runTestCase("TEST CASE 3: Pattern Not Found",
                "AAAAAA", "B");

    // Test Case 4: Text and pattern are equal
    runTestCase("TEST CASE 4: Text Equals Pattern",
                "ABC", "ABC");

    // Test Case 5: Repeated and overlapping matches
    runTestCase("TEST CASE 5: Repeated Characters",
                "AAAAA", "AA");

    // Test Case 6: Pattern longer than text
    runTestCase("TEST CASE 6: Pattern Longer Than Text",
                "AB", "ABC");

    // Test Case 7: Empty pattern
    runTestCase("TEST CASE 7: Empty Pattern",
                "ABCD", "");

    // Performance measurement
    performanceTest();

    return 0;
}
