#pragma once
#ifndef ADMIN_H
#define ADMIN_H

#include "Models.h"
#include "Student.h"           // ✅ Add this to fix the Student vector error

class TimetableManager;        // Forward declaration

class Admin {
public:
    std::vector<Module> modules;
    std::vector<StudentGroup> groups;
    std::vector<Lecturer> lecturers;
    std::vector<Room> rooms;
    std::vector<Student> students;  // ✅ This now works

    void addModule(std::string name);
    void editModule(int index, const std::string& newName);
    void deleteModule(int index);
    void addRoom(std::string roomName, int capacity);
    void editRoom(int index, std::string newName, int newCap);
    void deleteRoom(int index);
    void addGroup(std::string groupName);
    void editGroup(int index, const std::string& newName);
    void deleteGroup(int index);
    void addLecturer(std::string lecturerName);
    void assignLecturerToModule(Lecturer* lecturer, Module* module);
    void createSession(TimetableManager& timetable, std::string type, std::string time,
        Room* room, Lecturer* lecturer, StudentGroup* group, int weekNumber);
    void registerStudent(std::string studentName, StudentGroup* group);

};

#endif // ADMIN_H
