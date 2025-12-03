#include <iostream>
#include <vector>
#include <string>
#include <memory>

class User {
protected:
    std::string name;
public:
    User(std::string n) : name(n) {}
    virtual ~User() = default;

    std::string getName() const { return name; }
};

class Reader : public User {
public:
    Reader(std::string n) : User(n) {}

    void viewBooks() {
        std::cout << name << " просматривает список книг.\n";
    }

    void searchBook(const std::string& query) {
        std::cout << name << " ищет книгу: " << query << "\n";
    }

    void reserveBook(const std::string& title) {
        std::cout << name << " бронирует книгу: " << title << "\n";
    }

    void cancelReservation(const std::string& title) {
        std::cout << name << " отменяет бронирование книги: " << title << "\n";
    }
};

class Librarian : public Reader {
public:
    Librarian(std::string n) : Reader(n) {}

    void addBook(const std::string& title) {
        std::cout << name << " добавляет книгу: " << title << "\n";
    }

    void removeBook(const std::string& title) {
        std::cout << name << " удаляет книгу: " << title << "\n";
    }

    void lendBook(const std::string& title) {
        std::cout << name << " выдает книгу: " << title << "\n";
    }

    void returnBook(const std::string& title) {
        std::cout << name << " принимает возврат книги: " << title << "\n";
    }
};

class Admin : public Librarian {
public:
    Admin(std::string n) : Librarian(n) {}

    void addBranch(const std::string& branch) {
        std::cout << name << " добавляет филиал: " << branch << "\n";
    }

    void removeBranch(const std::string& branch) {
        std::cout << name << " удаляет филиал: " << branch << "\n";
    }

    void viewAnalytics() {
        std::cout << name << " просматривает аналитику.\n";
    }
};

int main() {
    Reader r("Читатель Иван");
    Librarian l("Библиотекарь Ольга");
    Admin a("Администратор Максим");

    r.viewBooks();
    r.searchBook("Достоевский");

    l.addBook("Война и мир");
    l.lendBook("1984");

    a.addBranch("Филиал №3");
    a.viewAnalytics();

    return 0;
}
