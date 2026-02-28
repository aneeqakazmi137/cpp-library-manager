#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;
const string BLUE = "\033[34m";
const string CYAN = "\033[36m";
const string RED = "\033[31m";
const string RESET = "\033[0m";

struct Book {
    int id;
    string title;
    string author;
    string genre;
    bool isIssued;
};

class LibraryManager {
private:
    vector<Book> library;
    const string fileName = "books.txt";
    string genres[5] = {"Fiction", "Mystery", "Sci-Fi", "Biography", "Fantasy"};

    void saveToFile() {
        ofstream file(fileName);
        for (const auto& b : library) {
            file << b.id << "\n" << b.title << "\n" << b.author << "\n" 
                 << b.genre << "\n" << b.isIssued << "\n";
        }
        file.close();
    }

public:
    LibraryManager() {
        loadFromFile();
    }

    void loadFromFile() {
        ifstream file(fileName);
        if (!file) return;

        library.clear();
        Book b;
        while (file >> b.id) {
            file.ignore();
            getline(file, b.title);
            getline(file, b.author);
            getline(file, b.genre);
            file >> b.isIssued;
            library.push_back(b);
        }
        file.close();
    }

    void addBook() {
        Book b;
        cout << CYAN << "\n[+ Add New Book Record]" << RESET << endl;
        cout << "Enter Title: "; getline(cin, b.title);
        cout << "Enter Author: "; getline(cin, b.author);
        
        cout << "Select Genre (1-5):\n";
        for(int i=0; i<5; i++) cout << i+1 << ". " << genres[i] << endl;
        
        int choice;
        cin >> choice; cin.ignore();
        b.genre = (choice >= 1 && choice <= 5) ? genres[choice-1] : "General";
        
        b.id = library.empty() ? 101 : library.back().id + 1;
        b.isIssued = false;
        
        library.push_back(b);
        saveToFile();
        cout << BLUE << "? Book stored in database successfully!" << RESET << endl;
    }

    void displayAll() {
        if (library.empty()) {
            cout << RED << "? No records found in books.txt" << RESET << endl;
            return;
        }
        // Table Graphics
        cout << BLUE << "\n" << setfill('=') << setw(70) << "" << RESET << endl;
        cout << left << setw(6) << "ID" << setw(22) << "TITLE" << setw(20) 
             << "AUTHOR" << setw(12) << "GENRE" << "STATUS" << endl;
        cout << BLUE << setfill('-') << setw(70) << "" << setfill(' ') << RESET << endl;
        
        for (const auto& b : library) {
            string status = b.isIssued ? RED + "Issued" : BLUE + "Available";
            cout << left << setw(6) << b.id 
                 << setw(22) << (b.title.length() > 20 ? b.title.substr(0,17)+"..." : b.title)
                 << setw(20) << (b.author.length() > 18 ? b.author.substr(0,15)+"..." : b.author)
                 << setw(12) << b.genre 
                 << status << RESET << endl;
        }
        cout << BLUE << setfill('=') << setw(70) << "" << setfill(' ') << RESET << endl;
    }

    void searchBook() {
        string term;
        cout << "\nEnter Title or Author to search: ";
        getline(cin, term);
        bool found = false;
        for (const auto& b : library) {
            if (b.title.find(term) != string::npos || b.author.find(term) != string::npos) {
                cout << CYAN << "MATCH FOUND -> ID: " << b.id << " | " << b.title << RESET << endl;
                found = true;
            }
        }
        if (!found) cout << RED << "No matching records." << RESET << endl;
    }

    void updateStatus(bool issue) {
        int id;
        cout << "Enter Book ID: "; cin >> id; cin.ignore();
        for (auto& b : library) {
            if (b.id == id) {
                if (issue && b.isIssued) cout << RED << "Error: Book is already out." << RESET << endl;
                else if (!issue && !b.isIssued) cout << RED << "Error: Book was never issued." << RESET << endl;
                else {
                    b.isIssued = issue;
                    saveToFile();
                    cout << BLUE << "? Database updated successfully!" << RESET << endl;
                }
                return;
            }
        }
        cout << RED << "ID " << id << " not found." << RESET << endl;
    }
};

int main() {
    system("color"); 

    LibraryManager myLibrary;
    int choice;

    while (true) {
        cout << BLUE << "\n=======================================" << RESET << endl;
        cout << CYAN << "      LIBRARY MANAGEMENT SYSTEM        " << RESET << endl;
        cout << BLUE << "=======================================" << RESET << endl;
        cout << " 1. " << BLUE << "[+]" << RESET << " Add New Book\n";
        cout << " 2. " << BLUE << "[#]" << RESET << " View Inventory\n";
        cout << " 3. " << BLUE << "[>]" << RESET << " Issue Book\n";
        cout << " 4. " << BLUE << "[<]" << RESET << " Return Book\n";
        cout << " 5. " << BLUE << "[?]" << RESET << " Search Database\n";
        cout << " 6. " << RED << "[X]" << RESET << " Exit System\n";
        cout << "---------------------------------------\n";
        cout << "Selection: "; 
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore();

        if (choice == 6) {
            cout << CYAN << "Shutting down system... Goodbye!" << RESET << endl;
            break;
        }

        switch (choice) {
            case 1: myLibrary.addBook(); break;
            case 2: myLibrary.displayAll(); break;
            case 3: myLibrary.updateStatus(true); break;
            case 4: myLibrary.updateStatus(false); break;
            case 5: myLibrary.searchBook(); break;
            default: cout << RED << "Invalid Selection." << RESET << endl;
        }
    }
    return 0;
}