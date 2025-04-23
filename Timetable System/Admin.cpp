#include "Admin.h"
#include "TimetableManager.h"
#include <iostream>

// === MODULES ===
void Admin::addModule(std::string name) {
    for (const auto& module : modules) {
        if (module.moduleName == name) {
            std::cout << "⚠️ Module already exists.\n";
            return;
        }
    }
    modules.push_back(Module(name));
    std::cout << "✅ Module added: " << name << "\n";
}

void Admin::editModule(int index, const std::string& newName) {
    if (index >= 0 && index < modules.size()) {
        modules[index].moduleName = newName;
        std::cout << "✅ Module name updated.\n";
    }
    else {
        std::cout << "❌ Invalid module index.\n";
    }
}

void Admin::deleteModule(int index) {
    if (index >= 0 && index < modules.size()) {
        std::cout << "🗑️ Deleting: " << modules[index].moduleName << "\n";
        modules.erase(modules.begin() + index);
    }
    else {
        std::cout << "❌ Invalid module index.\n";
    }
}

// === ROOMS ===
void Admin::addRoom(std::string roomName, int capacity) {
    for (const auto& room : rooms) {
        if (room.roomName == roomName) {
            std::cout << "⚠️ Room already exists.\n";
            return;
        }
    }
    rooms.push_back(Room(roomName, capacity));
    std::cout << "✅ Room added: " << roomName << "\n";
}

void Admin::editRoom(int index, std::string newName, int newCap) {
    if (index >= 0 && index < rooms.size()) {
        rooms[index].roomName = newName;
        rooms[index].capacity = newCap;
        std::cout << "✅ Room updated.\n";
    }
    else {
        std::cout << "❌ Invalid room index.\n";
    }
}

void Admin::deleteRoom(int index) {
    if (index >= 0 && index < rooms.size()) {
        std::cout << "🗑️ Deleting room: " << rooms[index].roomName << "\n";
        rooms.erase(rooms.begin() + index);
    }
    else {
        std::cout << "❌ Invalid room index.\n";
    }
}

// === STUDENT GROUPS ===
void Admin::addGroup(std::string groupName) {
    for (const auto& group : groups) {
        if (group.groupName == groupName) {
            std::cout << "Group already exists.\n";
            return;
        }
    }
    groups.push_back(StudentGroup(groupName));
    std::cout << "Group added: " << groupName << "\n";
}

void Admin::editGroup(int index, const std::string& newName) {
    if (index >= 0 && index < groups.size()) {
        groups[index].groupName = newName;
        std::cout << "Group name updated.\n";
    }
    else {
        std::cout << "Invalid group index.\n";
    }
}

void Admin::deleteGroup(int index) {
    if (index >= 0 && index < groups.size()) {
        std::cout << "Deleting group: " << groups[index].groupName << "\n";
        groups.erase(groups.begin() + index);
    }
    else {
        std::cout << "Invalid group index.\n";
    }
}

// === LECTURERS ===
void Admin::addLecturer(std::string lecturerName) {
    for (const auto& lecturer : lecturers) {
        if (lecturer.name == lecturerName) {
            std::cout << "Lecturer already exists.\n";
            return;
        }
    }
    lecturers.push_back(Lecturer(lecturerName));
    std::cout << "Lecturer added: " << lecturerName << "\n";
}

void Admin::assignLecturerToModule(Lecturer* lecturer, Module* module) {
    if (!lecturer || !module) {
        std::cout << "❌ Cannot assign: Lecturer or Module is null.\n";
        return;
    }

    for (const auto& mod : lecturer->assignedModules) {
        if (mod == module) {
            std::cout << "⚠️ " << lecturer->name << " is already assigned to module " << module->moduleName << "\n";
            return;
        }
    }

    lecturer->assignedModules.push_back(module);
    std::cout << "✅ " << lecturer->name << " assigned to module " << module->moduleName << "\n";
}


// === REGISTER STUDENT ===
void Admin::createSession(TimetableManager& timetable, std::string type, std::string time,
    Room* room, Lecturer* lecturer, StudentGroup* group, int weekNumber) {

    TimetableManager::Session newSession(type, time, room, lecturer, group, weekNumber);

    if (timetable.checkForConflicts(&newSession)) {
        std::cout << "Cannot create session due to conflict.\n";
        return;
    }

    timetable.createSession(type, time, room, lecturer, group, weekNumber);
    std::cout << "Session successfully created.\n";
}
void Admin::registerStudent(std::string studentName, StudentGroup* group) {
    for (const auto& student : students) {
        if (student.studentName == studentName) {
            std::cout << "Student already exists.\n";
            return;
        }
    }
    students.push_back(Student(studentName, "", "", group));
    group->addStudent(studentName);
    std::cout << "Student registered: " << studentName << "\n";
}