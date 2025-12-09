#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>    // for std::reverse

using namespace std;

// ---- Reversal function (step 2b) ----
string reverseText(const string &text) {
    string reversed = text;
    reverse(reversed.begin(), reversed.end());
    return reversed;
}

int main() {
    const string originalFile = "CSC450_CT5_mod5.txt";
    const string reverseFile  = "CSC450-mod5-reverse.txt";

    // ---- Step 1: Get input from the user ----
    cout << "Enter a line of text to append to the file:\n";
    string userInput;
    getline(cin, userInput);           // allows spaces

    // ---- Step 2: Append user input to CSC450_CT5_mod5.txt ----
    ofstream outFile(originalFile, ios::app);  // ios::app = append mode

    if (!outFile) {
        cerr << "Error: could not open " << originalFile << " for appending.\n";
        return 1; // exit with error code
    }

    outFile << userInput << '\n';      // append user input + newline
    outFile.close();

    // ---- Step 3: Read the entire CSC450_CT5_mod5.txt file ----
    ifstream inFile(originalFile);
    if (!inFile) {
        cerr << "Error: could not open " << originalFile << " for reading.\n";
        return 1;
    }

    // Read whole file into one string
    string fileContents(
        (istreambuf_iterator<char>(inFile)),
        istreambuf_iterator<char>()
    );
    inFile.close();

    // ---- Step 4: Reverse all characters using the function ----
    string reversedContents = reverseText(fileContents);

    // ---- Step 5: Write reversed data to CSC450-mod5-reverse.txt ----
    ofstream reverseOut(reverseFile);  // default: overwrite / create new
    if (!reverseOut) {
        cerr << "Error: could not open " << reverseFile << " for writing.\n";
        return 1;
    }

    reverseOut << reversedContents;
    reverseOut.close();

    cout << "Data appended to " << originalFile
         << " and reversed file created as "
         << reverseFile << ".\n";

    return 0;
}
