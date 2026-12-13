#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include "../engine/Codec.h"
using namespace std;

// remove spaces and quotes (drag-and-drop paths often come with quotes)
string cleanPath(string s) {
    while (!s.empty() && (s.front() == ' ' || s.front() == '"' || s.front() == '\'')) s.erase(0, 1);
    while (!s.empty() && (s.back() == ' ' || s.back() == '"' || s.back() == '\'')) s.pop_back();
    return s;
}

string readLine(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return cleanPath(s);
}

bool sameFiles(const string& a, const string& b) {
    ifstream f1(a, ios::binary), f2(b, ios::binary);
    if (!f1 || !f2) return false;
    string c1((istreambuf_iterator<char>(f1)), istreambuf_iterator<char>());
    string c2((istreambuf_iterator<char>(f2)), istreambuf_iterator<char>());
    return c1 == c2;
}

void showStats(const Stats& s) {
    cout << fixed << setprecision(2);
    cout << "  Mode            : " << (s.stored ? "Stored (Huffman would not help)" : "Huffman") << "\n";
    cout << "  Original size   : " << s.originalSize << " bytes\n";
    cout << "  Compressed size : " << s.compressedSize << " bytes\n";
    cout << "  Space saved     : " << s.savedPercent << " %\n";
    cout << "  Time            : " << s.seconds << " s\n";
}

int main() {
    while (true) {
        cout << "\n===== ZIP FORGE (console) =====\n"
             << "1. Compress a file\n"
             << "2. Extract a .zfg file\n"
             << "3. Verify (compare two files)\n"
             << "4. Exit\n";
        string choice = readLine("Choose 1-4: ");

        if (choice == "1") {
            string in = readLine("Path of file to compress: ");
            if (in.empty()) { cout << "Path cannot be empty.\n"; continue; }
            Stats st; string err;
            if (compressFile(in, in + ".zfg", st, err)) {
                cout << "Compressed -> " << in << ".zfg\n";
                showStats(st);
            } else cout << "Error: " << err << "\n";
        }
        else if (choice == "2") {
            string in = readLine("Path of .zfg file: ");
            if (in.empty()) { cout << "Path cannot be empty.\n"; continue; }
            Stats st; string err, outName;
            if (extractFile(in, outName, st, err)) {
                cout << "Extracted -> " << outName << " (current folder)\n";
                showStats(st);
            } else cout << "Error: " << err << "\n";
        }
        else if (choice == "3") {
            string a = readLine("First file: ");
            string b = readLine("Second file: ");
            cout << (sameFiles(a, b) ? "IDENTICAL - no data lost.\n"
                                     : "DIFFERENT (or a file could not be opened).\n");
        }
        else if (choice == "4") { cout << "Bye!\n"; break; }
        else cout << "Invalid choice. Please enter 1, 2, 3 or 4.\n";
    }
    return 0;
}