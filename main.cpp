#include <iostream>
#include <cctype>
#include <fstream>
#include "matcher.h"

using namespace std;
// Helper function to check for valid DNA letters
bool isValidDNA(string seq) {
    for (int i = 0; i < seq.length(); i++) {
        char current_letter = seq[i];
        
        // If the letter is NOT A, C, G, or T...
        if (current_letter != 'A' && current_letter != 'C' && 
            current_letter != 'G' && current_letter != 'T') {
            return false; // We found a bad letter! Stop checking.
        }
    }
    return true; // If we finish the loop, all letters are good!
}

int main() {
    cout << "Welcome to the DNA Sequence Matcher!\n";
    bool keep_running = true; // This controls our whole program!

    while (keep_running == true) {
        string dna1, dna2;
        // --- CHOOSE INPUT METHOD ---
        char method;
        cout << "Do you want to type sequences Manually (M) or read from File (F)? ";
        cin >> method;

 if (method == 'F' || method == 'f') {
            // 1. Ask for the file name
            string filename;
            cout << "Enter the name of the file to load (e.g., dna.txt): ";
            cin >> filename;

            // 2. Open the specific file the user asked for
            ifstream myFile(filename);
            
            // 3. Check if the file actually exists
          // 3. Check if the file actually exists
            if (myFile.is_open()) {
                string temp; // A temporary variable to "peek" at the file
                
                // --- Get Sequence 1 ---
                myFile >> temp; 
                if (temp[0] == '>') {
                    // If the first letter is '>', it's a header! Read the next line for DNA.
                    myFile >> dna1; 
                } else {
                    // No '>', so this IS the DNA!
                    dna1 = temp; 
                }

                // --- Get Sequence 2 ---
                myFile >> temp; 
                if (temp[0] == '>') {
                    myFile >> dna2; 
                } else {
                    dna2 = temp; 
                }

                myFile.close(); // Always close your files!
                
                cout << "\n[Success] Read sequences from " << filename << "!\n";

                // Convert them to uppercase just to be safe
                for (int i = 0; i < dna1.length(); i++) dna1[i] = toupper(dna1[i]);
                for (int i = 0; i < dna2.length(); i++) dna2[i] = toupper(dna2[i]);

            } else {
                // Update error message to show the file they actually typed
                cout << "\n[Error] Could not find " << filename << "! Make sure it is saved.\n";
                continue; // This skips the rest of the loop and asks them again!
            }

        } else {
    
// --- SEQUENCE 1 ---
    bool is_dna1_valid = false;
    
    while (is_dna1_valid == false) {
        cout << "Enter Sequence 1 (A, C, G, T only): ";
        cin >> dna1;

        // 1. Convert to uppercase (the code you just wrote!)
        for (int i = 0; i < dna1.length(); i++) {
            dna1[i] = toupper(dna1[i]);
        }

        // 2. Check if it is valid using our new helper function
        if (isValidDNA(dna1) == true) {
            is_dna1_valid = true; // This breaks us out of the while loop
        } else {
            cout << "Error: Invalid letters found! Please try again.\n\n";
        }
    }

// --- SEQUENCE 2 ---
    bool is_dna2_valid = false; // Make sure to use a new variable for dna2!
    
    while (is_dna2_valid == false) {
        cout << "Enter Sequence 2 (A, C, G, T only): ";
        cin >> dna2;

        // 1. Convert to uppercase
        for (int i = 0; i < dna2.length(); i++) {
            dna2[i] = toupper(dna2[i]);
        }

        // 2. Check if it is valid
        if (isValidDNA(dna2) == true) {
            is_dna2_valid = true; // Breaks the loop
        } else {
            cout << "Error: Invalid letters found! Please try again.\n\n";
        }
    }
}
    // Optional: Print them out just to prove to yourself it worked!
    cout << "\n[Debug] Processing: " << dna1 << " vs " << dna2 << "\n";

    // 1. Get the table from the engine (Keep your existing code here)
    auto table = calculateDPTable(dna1, dna2);
    
    // ... the rest of your existing code ...
    // 2. Print the final results
    int distance = table[dna1.length()][dna2.length()];
    cout << "\nTotal Mutations Found: " << distance;

    printAlignment(dna1, dna2, table);
    // --- NEW: SAVE REPORT TO FILE ---
    ofstream reportFile("match_report.txt"); // Creates a new file (or overwrites an old one)
    
    if (reportFile.is_open()) {
        reportFile << "====================================\n";
        reportFile << "      DNA SEQUENCE MATCH REPORT     \n";
        reportFile << "====================================\n";
        reportFile << "Sequence 1: " << dna1 << "\n";
        reportFile << "Sequence 2: " << dna2 << "\n";
        reportFile << "Total Mutations: " << distance << "\n";
        reportFile << "====================================\n";
        
        reportFile.close(); // Save and close!
        cout << "\n[Success] Results saved to match_report.txt!\n";
    } else {
        cout << "\n[Error] Could not save the report file.\n";
    }

// --- ASK TO CONTINUE ---
        char choice;
        cout << "\n\nWould you like to test another pair of sequences? (Y/N): ";
        cin >> choice;

        // Check if they typed 'N' or 'n'
        if (choice == 'N' || choice == 'n') {
            keep_running = false; // This breaks the giant while loop
            cout << "Thank you for using the DNA Matcher. Goodbye!\n";
        } else {
            // Print a nice divider line before starting over
            cout << "\n------------------------------------------------\n\n";
        }

    } // <--- THIS IS THE CLOSING BRACE FOR THE GIANT WHILE LOOP

    return 0; // The program only reaches this when keep_running becomes false
}

