#pragma once
#ifndef MODELS_H
#define MODELS_H

#include <string>
#include <vector>
#include <iostream>

// Forward declaration of Module class
class Module;

// Lecturer class  
class Lecturer {
public:
    std::string name;
    std::vector<Module*> assignedModules;    // Now the compiler knows about Module due to the forward declaration.

    Lecturer(std::string lecturerName) : name(lecturerName) {}
};

// Room class
class Room {
public:
    std::string roomName;
    int capacity;

    Room(std::string name, int cap) : roomName(name), capacity(cap) {}
};

// StudentGroup class
class StudentGroup {
public:
    std::string groupName;
    std::vector<std::string> students;

    StudentGroup(std::string name) : groupName(name) {}
    void addStudent(std::string studentName) {
        students.push_back(studentName);
    }
};

// Module class (now defined after the Lecturer class)
class Module {
public:
    std::string moduleName;

    Module(std::string name) : moduleName(name) {}
};

// Session class
class Session {
public:
    std::string sessionType;
    std::string time;  // Format: "Day Hour"
    Room* room;
    Lecturer* lecturer;
    StudentGroup* group;

    Session(std::string type, std::string t, Room* r, Lecturer* l, StudentGroup* g)
        : sessionType(type), time(t), room(r), lecturer(l), group(g) {
    }
};

// Timetable class
class Timetable {
public:
    std::vector<Session> sessions;

    void addSession(const Session& session) {
        sessions.push_back(session);
    }

    void viewTimetable() const {
        std::cout << "Timetable:" << std::endl;
        for (const auto& session : sessions) {
            std::cout << session.sessionType << " on " << session.time
                << " in " << session.room->roomName
                << " with " << session.lecturer->name
                << " for group " << session.group->groupName << std::endl;
        }
    }

    void searchTimetable(const std::string& searchTerm) const {
        std::cout << "Search results for: " << searchTerm << std::endl;
        bool found = false;

        for (const auto& session : sessions) {
            if (session.sessionType.find(searchTerm) != std::string::npos ||
                session.lecturer->name.find(searchTerm) != std::string::npos ||
                session.room->roomName.find(searchTerm) != std::string::npos) {
                std::cout << session.sessionType << " on " << session.time
                    << " in " << session.room->roomName
                    << " with " << session.lecturer->name
                    << " for group " << session.group->groupName << std::endl;
                found = true;
            }
        }

        if (!found) {
            std::cout << "? No sessions found matching \"" << searchTerm << "\".\n";
        }
    }

    const std::vector<Session>& getSessions() const {
        return sessions;
    }
};

#endif // MODELS_H