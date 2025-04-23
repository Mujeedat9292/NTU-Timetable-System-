#include <iostream>
#include "Admin.h"
#include "Student.h"
#include "TimetableManager.h"
#include "Models.h"
#include <vector>

void adminMenu(Admin& admin, TimetableManager& timetable) {
    int choice;
    do {
        std::cout << "\n--- Admin Menu ---\n";
        std::cout << "1. Add Room\n";
        std::cout << "2. Edit Room\n";
        std::cout << "3. Delete Room\n";
        std::cout << "4. Add Module\n";
        std::cout << "5. Edit Module\n";
        std::cout << "6. Delete Module\n";
        std::cout << "7. Add Lecturer\n";
        std::cout << "8. Add Student Group\n";
        std::cout << "9. Edit Student Group\n";
        std::cout << "10. Delete Student Group\n";
        std::cout << "11. Assign Lecturer to module\n";
        std::cout << "12. Register Student to Group\n";
        std::cout << "13. Create Session and Timetable\n";
        std::cout << "14. Search Timetable\n";
        std::cout << "16. View Timetable\n";
        std::cout << "0. Exit Admin Menu\n";
        std::cout << "Choice: ";
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 1) {
            std::string roomName;
            int cap;
            std::cout << "Enter room name: ";
            std::getline(std::cin, roomName);
            std::cout << "Enter capacity: ";
            std::cin >> cap;
            std::cin.ignore();
            admin.addRoom(roomName, cap);
        }
        else if (choice == 2) {
            for (size_t i = 0; i < admin.rooms.size(); ++i)
                std::cout << i << ". " << admin.rooms[i].roomName << "\n";
            int idx;
            std::string newName;
            int newCap;
            std::cout << "Select room index: ";
            std::cin >> idx;
            std::cin.ignore();
            std::cout << "New name: ";
            std::getline(std::cin, newName);
            std::cout << "New capacity: ";
            std::cin >> newCap;
            std::cin.ignore();
            admin.editRoom(idx, newName, newCap);
        }
        else if (choice == 3) {
            for (size_t i = 0; i < admin.rooms.size(); ++i)
                std::cout << i << ". " << admin.rooms[i].roomName << "\n";
            int idx;
            std::cout << "Select room to delete: ";
            std::cin >> idx;
            std::cin.ignore();
            admin.deleteRoom(idx);
        }
        else if (choice == 4) {
            std::string modName;
            std::cout << "Enter module name: ";
            std::getline(std::cin, modName);
            admin.addModule(modName);
        }
        else if (choice == 5) {
            for (size_t i = 0; i < admin.modules.size(); ++i)
                std::cout << i << ". " << admin.modules[i].moduleName << "\n";
            int idx;
            std::string newName;
            std::cout << "Select module index: ";
            std::cin >> idx;
            std::cin.ignore();
            std::cout << "New name: ";
            std::getline(std::cin, newName);
            admin.editModule(idx, newName);
        }
        else if (choice == 6) {
            for (size_t i = 0; i < admin.modules.size(); ++i)
                std::cout << i << ". " << admin.modules[i].moduleName << "\n";
            int idx;
            std::cout << "Select module to delete: ";
            std::cin >> idx;
            std::cin.ignore();
            admin.deleteModule(idx);
        }
        else if (choice == 7) {
            std::string lecName;
            std::cout << "Enter lecturer name: ";
            std::getline(std::cin, lecName);
            admin.addLecturer(lecName);
        }
        else if (choice == 8) {
            std::string name;
            std::cout << "Enter group name: ";
            std::getline(std::cin, name);
            admin.addGroup(name);
        }
        else if (choice == 9) {
            for (size_t i = 0; i < admin.groups.size(); ++i)
                std::cout << i << ". " << admin.groups[i].groupName << "\n";
            int idx;
            std::string newName;
            std::cout << "Select group index: ";
            std::cin >> idx;
            std::cin.ignore();
            std::cout << "New group name: ";
            std::getline(std::cin, newName);
            admin.editGroup(idx, newName);
        }
        else if (choice == 10) {
            for (size_t i = 0; i < admin.groups.size(); ++i)
                std::cout << i << ". " << admin.groups[i].groupName << "\n";
            int idx;
            std::cout << "Select group to delete:\n ";
            std::cin >> idx;
            std::cin.ignore();
            admin.deleteGroup(idx);
        }
        else if (choice == 11) {
            if (admin.lecturers.empty() || admin.modules.empty()) {
                std::cout << "⚠️ Please add at least one lecturer and one module first.\n";
                continue;
            }

            std::cout << "Select Lecturer:\n";
            for (size_t i = 0; i < admin.lecturers.size(); ++i)
                std::cout << i << ". " << admin.lecturers[i].name << "\n";

            int lecIndex;
            std::cout << "Enter lecturer index: ";
            std::cin >> lecIndex;
            std::cin.ignore();

            if (lecIndex < 0 || lecIndex >= admin.lecturers.size()) {
                std::cout << "Invalid lecturer index.\n";
                continue;
            }

            std::cout << "Select Module:\n";
            for (size_t i = 0; i < admin.modules.size(); ++i)
                std::cout << i << ". " << admin.modules[i].moduleName << "\n";

            int modIndex;
            std::cout << "Enter module index: ";
            std::cin >> modIndex;
            std::cin.ignore();

            if (modIndex < 0 || modIndex >= admin.modules.size()) {
                std::cout << "Invalid module index.\n";
                continue;
            }

            admin.assignLecturerToModule(&admin.lecturers[lecIndex], &admin.modules[modIndex]);
        }
        else if (choice == 12) {
            if (admin.groups.empty()) {
                std::cout << "No groups available.\n";
                continue;
            }
            std::string studentName;
            std::cout << "Enter student name: ";
            std::getline(std::cin, studentName);
            std::cout << "Select a group:\\n";
            for (size_t i = 0; i < admin.groups.size(); ++i)
                std::cout << i << ". " << admin.groups[i].groupName << "\n";
            int g;
            std::cin >> g;
            std::cin.ignore();
            if (g >= 0 && g < admin.groups.size())
                admin.registerStudent(studentName, &admin.groups[g]);
            else
                std::cout << "Invalid group selected.\n";
        }
        else if (choice == 13) {
            if (admin.rooms.empty() || admin.lecturers.empty() || admin.groups.empty()) {
                std::cout << "Please add room, lecturer, and student group first.\n";
                continue;
            }
            std::string type, time;
            std::cout << "Enter session type (Lecture/Lab): ";
            std::getline(std::cin, type);
            std::cout << "Enter time (e.g., Monday 10 AM): ";
            std::getline(std::cin, time);
            std::cout << "Select Room:\n";
            for (size_t i = 0; i < admin.rooms.size(); ++i)
                std::cout << i << ". " << admin.rooms[i].roomName << "\n";
            int r; std::cin >> r; std::cin.ignore();
            std::cout << "Select Lecturer:\n";
            for (size_t i = 0; i < admin.lecturers.size(); ++i)
                std::cout << i << ". " << admin.lecturers[i].name << "\n";
            int l; std::cin >> l; std::cin.ignore();
            std::cout << "Select Student Group:\n";
            for (size_t i = 0; i < admin.groups.size(); ++i)
                std::cout << i << ". " << admin.groups[i].groupName << "\n";
            int g; std::cin >> g; std::cin.ignore();
            int week;
            std::cout << "Enter week number (1–53): ";
            std::cin >> week;
            std::cin.ignore();
            admin.createSession(timetable, type, time, &admin.rooms[r], &admin.lecturers[l], &admin.groups[g], week);
        }
        else if (choice == 14) {
            std::string term;
            std::cout << "Search: ";
            std::getline(std::cin, term);
            timetable.searchSession(term);
        }
        else if (choice == 15) {
            std::cout << "Select group to view:\\n";
            for (size_t i = 0; i < admin.groups.size(); ++i)
                std::cout << i << ". " << admin.groups[i].groupName << "\n";
            int g;
            std::cin >> g;
            std::cin.ignore();
            if (g >= 0 && g < admin.groups.size()) {
                int week;
                std::cout << "Enter week number: ";
                std::cin >> week;
                std::cin.ignore();
                timetable.displayTimetableForGroup(&admin.groups[g], week);
            }
            else {
                std::cout << "Invalid selection.\n";
            }
            int week;
            std::cout << "Enter week to display grid: ";
            std::cin >> week;
            timetable.displayGridForWeek(week);
        }
        else if (choice == 0) {
            std::cout << "Exiting Admin Menu.\n";
        }
        else {
            std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);
}
Student* login(std::vector<Student>& students, std::string username, std::string password) {
    for (auto& student : students) {
        if (student.authenticate(username, password)) {
            return &student;
        }
    }
    return nullptr;
}

void studentMenu(TimetableManager& timetable, std::vector<StudentGroup>& sharedGroups) {
    if (sharedGroups.empty()) {
        std::cout << "No student groups exist. Please ask the admin to create groups first.\n";
        return;
    }

    std::vector<Student> students;


    std::vector<std::string> names = { "Alice", "Bob", "Charlie", "Diana", "Eve" };
    std::vector<std::string> usernames = { "N1222567", "N1222345", "N1222333", "N1222344", "N1222555" };
    std::vector<std::string> passwords = { "password123", "password456", "password789", "pass000", "123456" };


    for (size_t i = 0; i < sharedGroups.size() && i < names.size(); ++i) {
        students.emplace_back(names[i], usernames[i], passwords[i], &sharedGroups[i]);
    }


    std::string username, password;
    std::cout << "Enter Username: ";
    std::cin >> username;
    std::cout << "Enter Password: ";
    std::cin >> password;
    std::cin.ignore();

    Student* loggedInStudent = login(students, username, password);
    if (loggedInStudent == nullptr) {
        std::cout << "Invalid credentials. Please try again.\n";
        return;
    }

    std::cout << "Welcome, " << loggedInStudent->studentName << "!\n";

    int choice;
    do {
        std::cout << "\n--- Student Menu ---\n";
        std::cout << "1. View Timetable\n";
        std::cout << "2. Search Timetable\n";
        std::cout << "3. Export Timetable to CSV\n";
        std::cout << "0. Exit Student Menu\n";
        std::cout << "Choice: ";
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 1) {
            loggedInStudent->viewTimetable(timetable);
        }
        else if (choice == 2) {
            std::string term;
            std::cout << "Enter search term: ";
            std::getline(std::cin, term);
            loggedInStudent->searchTimetable(timetable, term);
        }
        else if (choice == 3) {
            std::string filename;
            std::cout << "Enter filename to export timetable (e.g., timetable.csv): ";
            std::getline(std::cin, filename);
            timetable.exportTimetableToCSV(filename);
        }
        else if (choice == 0) {
            std::cout << "Exiting the system.\n";
        }
        else {
            std::cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 0);
}

int main() {
    Admin admin;
    TimetableManager timetable;
    std::vector<StudentGroup>& groups = admin.groups;

    int role;
    do {
        std::cout << "\n===== Timetabling System =====\n";
        std::cout << "1. Admin Login\n";
        std::cout << "2. Student Login\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter your role: ";
        std::cin >> role;
        std::cin.ignore();

        if (role == 1) {
            adminMenu(admin, timetable);
        }
        else if (role == 2) {
            studentMenu(timetable, groups);
        }

    } while (role != 0);

    return 0;
}