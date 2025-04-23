#pragma once
#ifndef STUDENT_H
#define STUDENT_H

#include "Models.h"
#include "TimetableManager.h"

class Student {
public:
    std::string studentName;
    std::string username;
    std::string password;
    Student(std::string name, std::string user, std::string pass)
        : studentName(name), username(user), password(pass) {
    }

    bool authenticate(const std::string& user, const std::string& pass) const {  // Add 'const'
        return username == user && password == pass;
    }
    StudentGroup* group;  // Reference to the student's group
    Student(std::string name, std::string user, std::string pass, StudentGroup* grp)
        : studentName(name), username(user), password(pass), group(grp) {
    }
    void studentMenu(TimetableManager&);
    void viewTimetable(TimetableManager& timetable) const;
    void searchTimetable(TimetableManager& timetable, const std::string& searchTerm);

};

#endif // STUDENT_H