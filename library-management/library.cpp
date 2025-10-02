// Online Library Management System Assignment


#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
 
using namespace std;
 
class Book {
private:
    int id;
    string title;
    string author;
    bool isAvailable;
 
public:
    Book() = default;
    Book(int id, const string &title, const string &author)
        : id(id), title(title), author(author), isAvailable(true) {}
 
    int getId() const { return id; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    bool available() const { return isAvailable; }
 
    void borrowBook() { isAvailable = false; }
    void returnBook() { isAvailable = true; }
};
 
class User {
private:
    int userId;
    string name;
    vector<int> borrowedBooks;
 
public:
    User() = default;
    User(int id, const string &name) : userId(id), name(name) {}
 
    int getId() const { return userId; }
    string getName() const { return name; }
 
    const vector<int>& getBorrowed() const { return borrowedBooks; }
 
    void borrowBook(int bookId) { borrowedBooks.push_back(bookId); }
 
    // returns true if bookId was removed
    bool returnBook(int bookId) {
        auto it = find(borrowedBooks.begin(), borrowedBooks.end(), bookId);
        if (it == borrowedBooks.end()) return false;
        borrowedBooks.erase(it);
        return true;
    }
};
 
class Library {
private:
    unordered_map<int, Book> books;      // bookId -> Book
    unordered_map<int, User> users;      // userId -> User
 
public:
    // Book management
    bool addBook(const Book &book) {
        int id = book.getId();
        if (books.count(id)) return false; // already exists
        books.emplace(id, book);
        return true;
    }
 
    bool removeBook(int bookId) {
        auto it = books.find(bookId);
        if (it == books.end()) return false; // not found
        if (!it->second.available()) return false; // cannot remove borrowed book
        books.erase(it);
        return true;
    }
 
    // User management
    bool registerUser(const User &user) {
        int id = user.getId();
        if (users.count(id)) return false; // already registered
        users.emplace(id, user);
        return true;
    }
 
    bool deregisterUser(int userId) {
        auto it = users.find(userId);
        if (it == users.end()) return false;
        if (!it->second.getBorrowed().empty()) return false; // cannot deregister with borrowed books
        users.erase(it);
        return true;
    }
 
    // Search utilities
    vector<Book> searchByTitle(const string &title) const {
        vector<Book> result;
        for (const auto &p : books) {
            const Book &b = p.second;
            if (b.getTitle().find(title) != string::npos) result.push_back(b);
        }
        return result;
    }
 
    vector<Book> searchByAuthor(const string &author) const {
        vector<Book> result;
        for (const auto &p : books) {
            const Book &b = p.second;
            if (b.getAuthor().find(author) != string::npos) result.push_back(b);
        }
        return result;
    }
 
    // Borrowing & returning
    // returns true on success, false on failure
    bool borrowBook(int userId, int bookId) {
        auto uit = users.find(userId);
        if (uit == users.end()) return false; // unknown user
        auto bit = books.find(bookId);
        if (bit == books.end()) return false; // unknown book
        if (!bit->second.available()) return false; // already borrowed
 
        // proceed
        bit->second.borrowBook();
        uit->second.borrowBook(bookId);
        return true;
    }
 
    bool returnBook(int userId, int bookId) {
        auto uit = users.find(userId);
        if (uit == users.end()) return false; // unknown user
        auto bit = books.find(bookId);
        if (bit == books.end()) return false; // unknown book
 
        // check user actually borrowed it
        if (!uit->second.returnBook(bookId)) return false;
 
        bit->second.returnBook();
        return true;
    }
 
    // Utility to print brief book info
    void printBookInfo(int bookId) const {
        auto it = books.find(bookId);
        if (it == books.end()) {
            cout << "Book (" << bookId << ") not found." << endl;
            return;
        }
        const Book &b = it->second;
        cout << "[" << b.getId() << "] " << b.getTitle() << " by " << b.getAuthor()
<< " - " << (b.available() ? "Available" : "Borrowed") << endl;
    }
};
 
// ----------------- Test cases / Demo -----------------
 
void printDivider() { cout << "----------------------------------------" << endl; }
 
int main() {
    Library lib;
 
    // Add books
    cout << "Adding books..." << endl;
    lib.addBook(Book(1, "1984", "George Orwell"));
    lib.addBook(Book(2, "The Hobbit", "J.R.R. Tolkien"));
    lib.addBook(Book(3, "C++ Programming", "Bjarne Stroustrup"));
    lib.addBook(Book(4, "Clean Code", "Robert C. Martin"));
 
    printDivider();
 
    // Register users
    cout << "Registering users..." << endl;
    lib.registerUser(User(1001, "Alice"));
    lib.registerUser(User(1002, "Bob"));
 
    printDivider();
 
    // Successful borrow
    cout << "Test 1: Alice borrows book 1 (1984)" << endl;
    bool ok = lib.borrowBook(1001, 1);
    cout << "Expected: success. Actual: " << (ok ? "success" : "failure") << endl;
    lib.printBookInfo(1);
 
    printDivider();
 
    // Attempt to borrow already borrowed book
    cout << "Test 2: Bob tries to borrow book 1 (already borrowed)" << endl;
    ok = lib.borrowBook(1002, 1);
    cout << "Expected: failure. Actual: " << (ok ? "success" : "failure") << endl;
    lib.printBookInfo(1);
 
    printDivider();
 
    // Return book
    cout << "Test 3: Alice returns book 1" << endl;
    ok = lib.returnBook(1001, 1);
    cout << "Expected: success. Actual: " << (ok ? "success" : "failure") << endl;
    lib.printBookInfo(1);
 
    printDivider();
 
    // Attempt to remove a book that is available
    cout << "Test 4: Remove book 4 (Clean Code) which is available" << endl;
    ok = lib.removeBook(4);
    cout << "Expected: success. Actual: " << (ok ? "success" : "failure") << endl;
    lib.printBookInfo(4);
 
    printDivider();
 
    // Attempt to remove a borrowed book
    cout << "Test 5: Borrow book 2 (The Hobbit) by Bob, then try to remove it" << endl;
    lib.borrowBook(1002, 2);
    ok = lib.removeBook(2);
    cout << "Expected: failure (cannot remove borrowed). Actual: " << (ok ? "success" : "failure") << endl;
    lib.printBookInfo(2);
 
    printDivider();
 
    // Search tests
    cout << "Test 6: Search by title 'C++'" << endl;
    auto results = lib.searchByTitle("C++");
    for (const auto &b : results) {
        cout << "Found: [" << b.getId() << "] " << b.getTitle() << " by " << b.getAuthor() << endl;
    }
 
    printDivider();
 
    cout << "All tests completed." << endl;
    return 0;
}
