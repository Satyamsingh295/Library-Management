#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Book {
    string title, author, isbn;
    bool available;
};

struct Member {
    string name, id;
    vector<string> borrowedBooks;
};

class Library {
    vector<Book> books;
    vector<Member> members;

public:
    // Add a book
    void addBook(string title, string author, string isbn) {
        books.push_back({title, author, isbn, true});
    }

    // Add a member
    void addMember(string name, string id) {
        members.push_back({name, id});
    }

    // Display all books
    void displayBooks() {
        for (auto &b : books)
            cout << b.isbn << " - " << b.title
                 << " by " << b.author
                 << " [" << (b.available ? "Available" : "Issued") << "]\n";
    }

    // Search for a book
    void searchBook(string key) {
        for (auto &b : books)
            if (b.title.find(key) != string::npos ||
                b.author.find(key) != string::npos ||
                b.isbn == key)
                cout << b.isbn << " - " << b.title
                     << " by " << b.author
                     << " [" << (b.available ? "Available" : "Issued") << "]\n";
    }

    // Issue a book
    void issueBook(string isbn, string memberId) {
        for (auto &b : books) {
            if (b.isbn == isbn && b.available) {
                for (auto &m : members) {
                    if (m.id == memberId) {
                        m.borrowedBooks.push_back(isbn);
                        b.available = false;
                        cout << "Book issued successfully.\n";
                        return;
                    }
                }
            }
        }
        cout << "Cannot issue book.\n";
    }

    // Return a book
    void returnBook(string isbn, string memberId) {
        for (auto &m : members) {
            if (m.id == memberId) {
                for (size_t i = 0; i < m.borrowedBooks.size(); i++) {
                    if (m.borrowedBooks[i] == isbn) {
                        m.borrowedBooks.erase(m.borrowedBooks.begin() + i);
                        for (auto &b : books)
                            if (b.isbn == isbn) b.available = true;
                        cout << "Book returned successfully.\n";
                        return;
                    }
                }
            }
        }
        cout << "Cannot return book.\n";
    }
};

int main() {
    Library lib;

    // Sample data
    lib.addBook("The C++ Programming Language", "Bjarne Stroustrup", "123");
    lib.addBook("Effective C++", "Scott Meyers", "456");
    lib.addMember("Alice", "M1");
    lib.addMember("Bob", "M2");

    int choice;
    string title, author, isbn, name, id, key;

    while (true) {
        cout << "\n1. Add Book\n2. Add Member\n3. Display Books\n4. Search Book\n5. Issue Book\n6. Return Book\n0. Exit\nChoice: ";
        cin >> choice;
        cin.ignore();
        if (choice == 0) break;

        switch (choice) {
            case 1:
                cout << "Title: "; getline(cin, title);
                cout << "Author: "; getline(cin, author);
                cout << "ISBN: "; getline(cin, isbn);
                lib.addBook(title, author, isbn);
                break;

            case 2:
                cout << "Name: "; getline(cin, name);
                cout << "ID: "; getline(cin, id);
                lib.addMember(name, id);
                break;

            case 3:
                lib.displayBooks();
                break;

            case 4:
                cout << "Enter title/author/ISBN to search: "; getline(cin, key);
                lib.searchBook(key);
                break;

            case 5:
                cout << "ISBN: "; getline(cin, isbn);
                cout << "Member ID: "; getline(cin, id);
                lib.issueBook(isbn, id);
                break;

            case 6:
                cout << "ISBN: "; getline(cin, isbn);
                cout << "Member ID: "; getline(cin, id);
                lib.returnBook(isbn, id);
                break;
        }
    }

    return 0;
}
