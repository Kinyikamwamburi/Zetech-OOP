# Online Library Management System
This project is a Library Management System implemented in C++ using Object-Oriented Programming (OOP). It demonstrates the use of classes, encapsulation, modularity, and abstraction while providing essential library operations.
The system models three main entities:
* * Book → Holds book details and availability. * *
* * User → Represents library members who borrow/return books.
* * Library → Manages books and users, and coordinates borrowing/returning

The design emphasizes encapsulation (private data with controlled public methods), modularity (separate classes for distinct entities), and robustness (validations in borrowing/removing).
 
### Features Implemented
#### Book Management
Add a new book
Remove a book (only if it is not borrowed)
Search by title or author
#### User Management
Register new users
Deregister users (only if they have no borrowed books)
#### Borrowing and Returning
Users can borrow available books
Users can return borrowed books
Prevent borrowing of already borrowed books
#### Test Cases
Positive cases: Successful borrowing, returning, removing
Negative cases: Borrowing unavailable books, removing borrowed books, deregistering users with borrowed books
### Class Design
#### Book Class
Private Data: id, title, author, availability flag
Methods:
getId(), getTitle(), getAuthor(), available()
borrowBook(), returnBook()
#### User Class
Private Data: userId, name, list of borrowed book IDs
Methods:
getId(), getName(), getBorrowed()
borrowBook(int), returnBook(int)
#### Library Class
Private Data: collections of books and users
#### Methods:
addBook(), removeBook()
registerUser(), deregisterUser()
searchByTitle(), searchByAuthor()
borrowBook(userId, bookId), returnBook(userId, bookId)
printBookInfo()
 

