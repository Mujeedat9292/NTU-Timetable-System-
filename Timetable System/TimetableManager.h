#pragma once
#ifndef TIMETABLEMANAGER_H
#define TIMETABLEMANAGER_H

#include "Models.h"
#include <vector>
#include <string>

// Forward declarations for classes used in TimetableManager
class Room;
class Lecturer;
class StudentGroup;
class Timetable;  // Assuming Timetable is another class

class TimetableManager {
public:
    class Session {
    public:
        std::string sessionType;
        std::string time;
        Room* room;
        Lecturer* lecturer;
        StudentGroup* group;
        int weekNumber;

        Session(std::string type, std::string t, Room* r, Lecturer* l, StudentGroup* g, int w);
    };

    void createSession(std::string type, std::string time, Room* room, Lecturer* lecturer, StudentGroup* group, int weekNumber);
    void displayTimetableForGroup(StudentGroup* group, int selectedWeek);
    void searchSession(const std::string& searchTerm);
    void exportTimetableToCSV(const std::string& filename);
    void displayGridForWeek(int weekNumber);
    std::vector<Session>& getSessions();
    bool checkForConflicts(Session* newSession);

private:
    std::vector<Session> sessions;
};

#endif // TIMETABLEMANAGER_H
