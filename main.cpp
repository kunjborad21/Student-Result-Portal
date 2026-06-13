#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class InvalidDataException {
public:
    string message;
    InvalidDataException(string msg) {
        message = msg;
    }
};

class User {
protected:
    string id, password;

public:
    User(string id, string password) {
        this->id = id;
        this->password = password;
    }
};

class Student : public User {
private:
    string name;
    int marks[5];
    float percentage;

public:
    Student(string id, string password, string name)
        : User(id, password) {
        this->name = name;
    }

    void inputMarks() {
        int total = 0;
        cout << "Enter marks (0-100):\n";
        for (int i = 0; i < 5; i++) {
            cin >> marks[i];
            if (marks[i] < 0 || marks[i] > 100)
                throw InvalidDataException("Invalid marks!");
            total += marks[i];
        }
        percentage = total / 5.0;
    }

    void save() {
        ofstream file("students.txt", ios::app);
        file << id << " " << password << " " << name << " ";
        for (int i = 0; i < 5; i++)
            file << marks[i] << " ";
        file << percentage << endl;
        file.close();
    }

    static void search(string sid) {
        ifstream file("students.txt");
        string id, pass, name;
        int m[5];
        float perc;
        bool found = false;

        while (file >> id >> pass >> name) {
            for (int i = 0; i < 5; i++)
                file >> m[i];
            file >> perc;

            if (id == sid) {
                cout << "\nFound:\n";
                cout << "Name: " << name << "\nMarks: ";
                for (int i = 0; i < 5; i++)
                    cout << m[i] << " ";
                cout << "\nPercentage: " << perc << "%\n";
                found = true;
            }
        }

        if (!found) cout << "Student not found!\n";
        file.close();
    }

    static void deleteStudent(string sid) {
        ifstream file("students.txt");
        ofstream temp("temp.txt");

        string id, pass, name;
        int m[5];
        float perc;
        bool found = false;

        while (file >> id >> pass >> name) {
            for (int i = 0; i < 5; i++)
                file >> m[i];
            file >> perc;

            if (id != sid) {
                temp << id << " " << pass << " " << name << " ";
                for (int i = 0; i < 5; i++)
                    temp << m[i] << " ";
                temp << perc << endl;
            } else {
                found = true;
            }
        }

        file.close();
        temp.close();

        remove("students.txt");
        rename("temp.txt", "students.txt");

        if (found) cout << "Deleted successfully!\n";
        else cout << "Student not found!\n";
    }

    static void update(string sid) {
        ifstream file("students.txt");
        ofstream temp("temp.txt");

        string id, pass, name;
        int m[5];
        float perc;
        bool found = false;

        while (file >> id >> pass >> name) {
            for (int i = 0; i < 5; i++)
                file >> m[i];
            file >> perc;

            if (id == sid) {
                found = true;
                cout << "Enter new marks:\n";

                int newMarks[5], total = 0;
                for (int i = 0; i < 5; i++) {
                    cin >> newMarks[i];
                    total += newMarks[i];
                }

                float newPerc = total / 5.0;

                temp << id << " " << pass << " " << name << " ";
                for (int i = 0; i < 5; i++)
                    temp << newMarks[i] << " ";
                temp << newPerc << endl;
            } else {
                temp << id << " " << pass << " " << name << " ";
                for (int i = 0; i < 5; i++)
                    temp << m[i] << " ";
                temp << perc << endl;
            }
        }

        file.close();
        temp.close();

        remove("students.txt");
        rename("temp.txt", "students.txt");

        if (found) cout << "Updated successfully!\n";
        else cout << "Student not found!\n";
    }

    static void login(string sid, string spass) {
        ifstream file("students.txt");

        string id, pass, name;
        int m[5];
        float perc;
        bool found = false;

        while (file >> id >> pass >> name) {
            for (int i = 0; i < 5; i++)
                file >> m[i];
            file >> perc;

            if (id == sid && pass == spass) {
                cout << "\n--- RESULT ---\n";
                cout << "Name: " << name << "\nMarks: ";
                for (int i = 0; i < 5; i++)
                    cout << m[i] << " ";
                cout << "\nPercentage: " << perc << "%\n";
                found = true;
            }
        }

        if (!found) cout << "Invalid login!\n";
        file.close();
    }
};

class Teacher : public User {
public:
    Teacher(string id, string password) : User(id, password) {}

    void menu() {
        int choice;
        do {
            cout << "\n1.Add\n2.Search\n3.Update\n4.Delete\n5.Exit\nChoice: ";
            cin >> choice;

            if (choice == 1) {
                string id, pass, name;
                cout << "ID: "; cin >> id;
                cout << "Password: "; cin >> pass;
                cout << "Name: "; cin >> name;

                try {
                    Student s(id, pass, name);
                    s.inputMarks();
                    s.save();
                    cout << "Added successfully!\n";
                } catch (InvalidDataException e) {
                    cout << e.message << endl;
                }
            }

            else if (choice == 2) {
                string id; cin >> id;
                Student::search(id);
            }

            else if (choice == 3) {
                string id; cin >> id;
                Student::update(id);
            }

            else if (choice == 4) {
                string id; cin >> id;
                Student::deleteStudent(id);
            }

        } while (choice != 5);
    }
};

int main() {
    int choice;

    do {
        cout << "\n1.Teacher\n2.Student\n3.Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            string id, pass;
            cout << "Teacher ID: "; cin >> id;
            cout << "Password: "; cin >> pass;

            if (id == "admin" && pass == "1234") {
                Teacher t(id, pass);
                t.menu();
            } else {
                cout << "Invalid login!\n";
            }
        }

        else if (choice == 2) {
            string id, pass;
            cout << "Student ID: "; cin >> id;
            cout << "Password: "; cin >> pass;

            Student::login(id, pass);
        }

    } while (choice != 3);

    return 0;
}