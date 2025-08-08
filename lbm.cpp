#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <fstream>
using namespace std;

class Book {
public:
    string title;
    string author;
    string isbn;
    bool available;
    string dueDate;
    int borrowerId; // -1 if not checked out

    Book(string t, string a, string i)
        : title(t), author(a), isbn(i), available(true), dueDate(""), borrowerId(-1) {}
};

class Borrower {
public:
    int id;
    string name;
    Borrower(int i, string n) : id(i), name(n) {}
};

class Transaction {
public:
    int bookIndex;
    int borrowerId;
    string checkoutDate;
    string returnDate;
    Transaction(int b, int br, string co, string re = "")
        : bookIndex(b), borrowerId(br), checkoutDate(co), returnDate(re) {}
};

vector<Book> books;
vector<Borrower> borrowers;
vector<Transaction> transactions;

// Helper to get current date as string (YYYY-MM-DD)
string getCurrentDate() {
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    char buf[11];
    strftime(buf, sizeof(buf), "%Y-%m-%d", now);
    return string(buf);
}

// Helper to add days to a date string (YYYY-MM-DD)
string addDays(const string& date, int days) {
    tm tm_date = {};
    sscanf(date.c_str(), "%d-%d-%d", &tm_date.tm_year, &tm_date.tm_mon, &tm_date.tm_mday);
    tm_date.tm_year -= 1900;
    tm_date.tm_mon -= 1;
    time_t t = mktime(&tm_date) + days * 24 * 60 * 60;
    tm* new_tm = localtime(&t);
    char buf[11];
    strftime(buf, sizeof(buf), "%Y-%m-%d", new_tm);
    return string(buf);
}

// Helper to calculate days between two dates (YYYY-MM-DD)
int daysBetween(const string& d1, const string& d2) {
    tm tm1 = {}, tm2 = {};
    sscanf(d1.c_str(), "%d-%d-%d", &tm1.tm_year, &tm1.tm_mon, &tm1.tm_mday);
    sscanf(d2.c_str(), "%d-%d-%d", &tm2.tm_year, &tm2.tm_mon, &tm2.tm_mday);
    tm1.tm_year -= 1900; tm1.tm_mon -= 1;
    tm2.tm_year -= 1900; tm2.tm_mon -= 1;
    time_t t1 = mktime(&tm1);
    time_t t2 = mktime(&tm2);
    return (int)difftime(t2, t1) / (60 * 60 * 24);
}

// File I/O helpers
void saveData() {
    ofstream bf("books.txt");
    for (const auto& b : books) {
        bf << b.title << '|' << b.author << '|' << b.isbn << '|' << b.available << '|' << b.dueDate << '|' << b.borrowerId << '\n';
    }
    bf.close();
    ofstream brf("borrowers.txt");
    for (const auto& br : borrowers) {
        brf << br.id << '|' << br.name << '\n';
    }
    brf.close();
    ofstream tf("transactions.txt");
    for (const auto& t : transactions) {
        tf << t.bookIndex << '|' << t.borrowerId << '|' << t.checkoutDate << '|' << t.returnDate << '\n';
    }
    tf.close();
}

void loadData() {
    books.clear(); borrowers.clear(); transactions.clear();
    ifstream bf("books.txt");
    string line;
    while (getline(bf, line)) {
        string t, a, i, av, dd, bid;
        size_t p1 = line.find('|'), p2 = line.find('|', p1+1), p3 = line.find('|', p2+1), p4 = line.find('|', p3+1), p5 = line.find('|', p4+1);
        if (p1==string::npos||p2==string::npos||p3==string::npos||p4==string::npos||p5==string::npos) continue;
        t = line.substr(0, p1);
        a = line.substr(p1+1, p2-p1-1);
        i = line.substr(p2+1, p3-p2-1);
        av = line.substr(p3+1, p4-p3-1);
        dd = line.substr(p4+1, p5-p4-1);
        bid = line.substr(p5+1);
        Book b(t, a, i);
        b.available = (av == "1");
        b.dueDate = dd;
        b.borrowerId = stoi(bid);
        books.push_back(b);
    }
    bf.close();
    ifstream brf("borrowers.txt");
    while (getline(brf, line)) {
        size_t p = line.find('|');
        if (p == string::npos) continue;
        int id = stoi(line.substr(0, p));
        string name = line.substr(p+1);
        borrowers.emplace_back(id, name);
    }
    brf.close();
    ifstream tf("transactions.txt");
    while (getline(tf, line)) {
        size_t p1 = line.find('|'), p2 = line.find('|', p1+1), p3 = line.find('|', p2+1);
        if (p1==string::npos||p2==string::npos||p3==string::npos) continue;
        int bookIdx = stoi(line.substr(0, p1));
        int borrowerId = stoi(line.substr(p1+1, p2-p1-1));
        string co = line.substr(p2+1, p3-p2-1);
        string re = line.substr(p3+1);
        transactions.emplace_back(bookIdx, borrowerId, co, re);
    }
    tf.close();
}

void addBook() {
    string title, author, isbn;
    cout << "Enter title: ";
    getline(cin >> ws, title);
    cout << "Enter author: ";
    getline(cin >> ws, author);
    cout << "Enter ISBN: ";
    getline(cin >> ws, isbn);
    books.emplace_back(title, author, isbn);
    cout << "Book added successfully!\n";
}

void listBooks() {
    cout << left << setw(20) << "Title" << setw(20) << "Author" << setw(15) << "ISBN" << setw(10) << "Status" << endl;
    for (const auto& b : books) {
        cout << left << setw(20) << b.title << setw(20) << b.author << setw(15) << b.isbn << setw(10) << (b.available ? "Available" : "Out") << endl;
    }
}

void searchBooks() {
    int choice;
    cout << "Search by: 1) Title 2) Author 3) ISBN\nChoice: ";
    cin >> choice;
    string query;
    cout << "Enter search term: ";
    getline(cin >> ws, query);
    bool found = false;
    for (const auto& b : books) {
        if ((choice == 1 && b.title.find(query) != string::npos) ||
            (choice == 2 && b.author.find(query) != string::npos) ||
            (choice == 3 && b.isbn.find(query) != string::npos)) {
            cout << "Found: " << b.title << " by " << b.author << " (ISBN: " << b.isbn << ") - " << (b.available ? "Available" : "Out") << endl;
            found = true;
        }
    }
    if (!found) cout << "No matching books found.\n";
}

// Borrower management
void addBorrower() {
    string name;
    cout << "Enter borrower name: ";
    getline(cin >> ws, name);
    int id = borrowers.empty() ? 1 : borrowers.back().id + 1;
    borrowers.emplace_back(id, name);
    cout << "Borrower added with ID: " << id << "\n";
}

void listBorrowers() {
    cout << left << setw(5) << "ID" << setw(20) << "Name" << endl;
    for (const auto& b : borrowers) {
        cout << left << setw(5) << b.id << setw(20) << b.name << endl;
    }
}

void searchBorrowers() {
    string query;
    cout << "Enter borrower name or ID: ";
    getline(cin >> ws, query);
    bool found = false;
    for (const auto& b : borrowers) {
        if (b.name.find(query) != string::npos || to_string(b.id) == query) {
            cout << "Found: ID " << b.id << ", Name: " << b.name << endl;
            found = true;
        }
    }
    if (!found) cout << "No matching borrower found.\n";
}

// Book checkout
void checkoutBook() {
    string isbn;
    int borrowerId;
    cout << "Enter ISBN of book to checkout: ";
    getline(cin >> ws, isbn);
    auto it = find_if(books.begin(), books.end(), [&](const Book& b) { return b.isbn == isbn; });
    if (it == books.end()) { cout << "Book not found.\n"; return; }
    if (!it->available) { cout << "Book is already checked out.\n"; return; }
    cout << "Enter borrower ID: ";
    cin >> borrowerId;
    auto bit = find_if(borrowers.begin(), borrowers.end(), [&](const Borrower& br) { return br.id == borrowerId; });
    if (bit == borrowers.end()) { cout << "Borrower not found.\n"; return; }
    string today = getCurrentDate();
    string due = addDays(today, 14); // 2 weeks due
    it->available = false;
    it->dueDate = due;
    it->borrowerId = borrowerId;
    transactions.emplace_back(distance(books.begin(), it), borrowerId, today);
    cout << "Book checked out. Due date: " << due << endl;
}

// Book return
void returnBook() {
    string isbn;
    cout << "Enter ISBN of book to return: ";
    getline(cin >> ws, isbn);
    auto it = find_if(books.begin(), books.end(), [&](const Book& b) { return b.isbn == isbn; });
    if (it == books.end()) { cout << "Book not found.\n"; return; }
    if (it->available) { cout << "Book is not checked out.\n"; return; }
    string today = getCurrentDate();
    int overdue = daysBetween(it->dueDate, today);
    int fine = overdue > 0 ? overdue * 1 : 0; // ₹1 per day overdue
    it->available = true;
    it->dueDate = "";
    int borrowerId = it->borrowerId;
    it->borrowerId = -1;
    // Update transaction
    for (auto& tr : transactions) {
        if (tr.bookIndex == distance(books.begin(), it) && tr.returnDate.empty()) {
            tr.returnDate = today;
            break;
        }
    }
    cout << "Book returned.";
    if (fine > 0) cout << " Overdue fine: ₹" << fine;
    cout << endl;
}

// View transactions
void viewTransactions() {
    cout << left << setw(10) << "Book ISBN" << setw(10) << "Borrower" << setw(15) << "Checkout" << setw(15) << "Return" << endl;
    for (const auto& t : transactions) {
        string isbn = books[t.bookIndex].isbn;
        string bname = "";
        for (const auto& br : borrowers) if (br.id == t.borrowerId) bname = br.name;
        cout << left << setw(10) << isbn << setw(10) << bname << setw(15) << t.checkoutDate << setw(15) << (t.returnDate.empty() ? "-" : t.returnDate) << endl;
    }
}

void mainMenu() {
    while (true) {
        cout << "\n--- Library Management System ---\n";
        cout << "1. Add Book\n2. List Books\n3. Search Books\n";
        cout << "4. Add Borrower\n5. List Borrowers\n6. Search Borrowers\n";
        cout << "7. Checkout Book\n8. Return Book\n9. View Transactions\n10. Exit\nChoice: ";
        int choice;
        cin >> choice;
        cin.ignore(); // flush newline
        switch (choice) {
            case 1: addBook(); break;
            case 2: listBooks(); break;
            case 3: searchBooks(); break;
            case 4: addBorrower(); break;
            case 5: listBorrowers(); break;
            case 6: searchBorrowers(); break;
            case 7: checkoutBook(); break;
            case 8: returnBook(); break;
            case 9: viewTransactions(); break;
            case 10: return;
            default: cout << "Invalid choice.\n";
        }
    }
}

int main() {
    loadData();
    mainMenu();
    saveData();
    return 0;
}
