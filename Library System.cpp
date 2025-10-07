#include <iostream>
#include <string>
using namespace std;

//--------------------------------------------------------------------------------------------------

const int MAX_BOOKS = 100;

string ids[MAX_BOOKS];
string titles[MAX_BOOKS];
string authors[MAX_BOOKS];
bool isAvailable[MAX_BOOKS];
int bookCount = 0;

//--------------------------------------------------------------------------------------------------

void addBook() {
    if (bookCount >= MAX_BOOKS) {
        cout << "Library is full.\n";
        return;
    }

    cout << "Enter book ID: ";
    getline(cin, ids[bookCount]);

    cout << "Enter book title: ";
    getline(cin, titles[bookCount]);

    cout << "Enter book author: ";
    getline(cin, authors[bookCount]);

    isAvailable[bookCount] = true;
    bookCount++;

    cout << "Book added successfully.\n";
}

//--------------------------------------------------------------------------------------------------

int findBookIndexById(string id) {
    for (int i = 0; i < bookCount; i++) {
        if (ids[i] == id)
            return i;
    }
    return -1;
}
//--------------------------------------------------------------------------------------------------
void displayBooks() {
    if (bookCount == 0) {
        cout << "No books in library.\n";
        return;
    }
    cout << "\nBooks List:\n";
    for (int i = 0; i < bookCount; i++) {
        cout << "ID: " << ids[i]
            << " | Title: " << titles[i]
                << " | Author: " << authors[i]
                    << " | Status: " << (isAvailable[i] ? "Available" : "Borrowed")
                        << "\n";
    }
}

//--------------------------------------------------------------------------------------------------

void updateBook() {
    cout << "Enter book ID to update: ";
    string id; getline(cin, id);

    int index = findBookIndexById(id);
    if (index == -1) {
        cout << "Book not found.\n";
        return;
    }

    cout << "Enter new title: ";
    getline(cin, titles[index]);

    cout << "Enter new author: ";
    getline(cin, authors[index]);

    cout << "Book updated successfully.\n";
}

//--------------------------------------------------------------------------------------------------

void removeBook() {
    cout << "Enter book ID to remove: ";
    string id; getline(cin, id);

    int index = findBookIndexById(id);
    if (index == -1) {
        cout << "Book not found.\n";
        return;
    }

    for (int i = index; i < bookCount - 1; i++) {
        ids[i] = ids[i + 1];
        titles[i] = titles[i + 1];
        authors[i] = authors[i + 1];
        isAvailable[i] = isAvailable[i + 1];
    }
    bookCount--;

    cout << "Book removed successfully.\n";
}

//--------------------------------------------------------------------------------------------------

void borrowBook() {
    cout << "Enter book ID to borrow: ";
    string id; getline(cin, id);

    int index = findBookIndexById(id);
    if (index == -1) {
        cout << "Book not found.\n";
        return;
    }

    if (isAvailable[index]) {
        isAvailable[index] = false;
        cout << "Book borrowed successfully.\n";
    }
    else {
        cout << "Book is already borrowed.\n";
    }
}

//--------------------------------------------------------------------------------------------------

void returnBook() {
    cout << "Enter book ID to return: ";
    string id; getline(cin, id);

    int index = findBookIndexById(id);
    if (index == -1) {
        cout << "Book not found.\n";
        return;
    }

    if (!isAvailable[index]) {
        isAvailable[index] = true;
        cout << "Book returned successfully.\n";
    }
    else {
        cout << "Book was not borrowed.\n";
    }
}

//--------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------
int main() {
    string choice;

    while (true) {
        cout << "\n--- Simple Library System ---\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Remove Book\n";
        cout << "4. Update Book\n";
        cout << "5. Borrow Book\n";
        cout << "6. Return Book\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        getline(cin, choice);

        if (choice == "1") addBook();
        else if (choice == "2") displayBooks();
        else if (choice == "3") removeBook();
        else if (choice == "4") updateBook();
        else if (choice == "5") borrowBook();
        else if (choice == "6") returnBook();
        else if (choice == "0") {
            cout << "Goodbye!\n";
            break;
        }
        else cout << "Invalid choice.\n";
    }
}