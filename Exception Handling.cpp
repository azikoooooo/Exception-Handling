
#include <string>
#include <iostream>

using namespace std;

class User {
public:
    int id;
    string nick, pass, name, surname;
    User(int i, string n, string p, string nm, string sn)
        : id(i), nick(n), pass(p), name(nm), surname(sn) {
    }
};

class BaseException {
public:
    string msg, file;
    int line;
    BaseException(string m, string f, int l) : msg(m), file(f), line(l) {}
    virtual void print() = 0;
};

class DataError : public BaseException {
public:
    DataError(string m, string f, int l) : BaseException(m, f, l) {}
    void print() override {
        cout << "[XETA] " << msg << " | Fayl: " << file << " | Setir: " << line << endl;
    }
};

class Database {
public:
    User** collection = nullptr;
    int total = 0;

    void addUser(const User& u) {
        User** temp = new User * [total + 1];
        for (int i = 0; i < total; i++) temp[i] = collection[i];
        temp[total] = new User(u);
        delete[] collection;
        collection = temp;
        total++;
    }

    void scrambleData(int id) {
        for (int i = 0; i < total; i++) {
            if (collection[i]->id == id) {
                string& p = collection[i]->pass;
                for (int j = 0; j < p.length() / 2; j++) swap(p[j], p[p.length() - 1 - j]);
                return;
            }
        }
        throw DataError("istifadeci tapilmadi!", __FILE__, __LINE__);
    }

    ~Database() {
        for (int i = 0; i < total; i++) delete collection[i];
        delete[] collection;
    }
};

class Registration {
    Database& db;
public:
    Registration(Database& d) : db(d) {}
    void signUp(string n, string p, string nm, string sn) {
        if (n.length() < 6) throw DataError("Username qisadi!", __FILE__, __LINE__);
        db.addUser(User(db.total + 1, n, p, nm, sn));
    }
};

int main() {
    Database myDb;
    Registration system(myDb);

    try {
        system.signUp("azerallahverdiyev", "19", "Azer", "Allahverdiyev");
        myDb.scrambleData(1);
        cout << "Proses ugurla bitdi." << endl;
    }
    catch (BaseException& ex) {
        ex.print();
    }

    return 0;
}