#include "TimetableManager.h"
#include <iostream>
#include <fstream>
#include <iomanip>

// Session constructor now takes weekNumber too
TimetableManager::Session::Session(std::string type, std::string t, Room* r, Lecturer* l, StudentGroup* g, int w)
    : sessionType(type), time(t), room(r), lecturer(l), group(g), weekNumber(w) {
}

void TimetableManager::displayTimetableForGroup(StudentGroup* group, int selectedWeek) {
    std::cout << "Timetable for group: " << group->groupName << " (Week " << selectedWeek << ")\n";

    bool found = false;
    for (const auto& session : sessions) {
        if (session.group == group && session.weekNumber == selectedWeek) {
            std::cout << session.sessionType << " on " << session.time
                << " in " << session.room->roomName
                << " with " << session.lecturer->name << std::endl;
            found = true;
        }
    }

    if (!found) {
        std::cout << "No sessions found for this group in Week " << selectedWeek << ".\n";
    }
}

void TimetableManager::searchSession(const std::string& searchTerm) {
    std::cout << "\n🔍 Search Results for \"" << searchTerm << "\":\n";
    bool found = false;

    for (const auto& session : sessions) {
        if (session.room->roomName.find(searchTerm) != std::string::npos ||
            session.lecturer->name.find(searchTerm) != std::string::npos ||
            session.group->groupName.find(searchTerm) != std::string::npos ||
            session.sessionType.find(searchTerm) != std::string::npos) {

            std::cout << "- " << session.sessionType << " | "
                << session.time << " | "
                << session.room->roomName << " | "
                << session.lecturer->name << " | "
                << session.group->groupName << " | Week " << session.weekNumber << "\n";
            found = true;
        }
    }

    if (!found) {
        std::cout << "❌ No matches found.\n";
    }
}

// Updated: accepts weekNumber
void TimetableManager::createSession(std::string type, std::string time, Room* room, Lecturer* lecturer, StudentGroup* group, int weekNumber) {
    if (!room || !lecturer || !group) {
        std::cout << "⚠️ Null pointer detected in session creation. Aborting.\n";
        return;
    }

    Session newSession(type, time, room, lecturer, group, weekNumber);

    if (checkForConflicts(&newSession)) {
        std::cout << "❌ Conflict detected! The session cannot be added.\n";
        return;
    }

    sessions.push_back(newSession);
    std::cout << "✅ Session added: " << newSession.sessionType << " with " << newSession.lecturer->name << " (Week " << weekNumber << ")\n";
}

std::vector<TimetableManager::Session>& TimetableManager::getSessions() {
    return sessions;
}

// ✅ Conflict detection (checks for same time, week, group/lecturer/room)
bool TimetableManager::checkForConflicts(Session* newSession) {
    for (const auto& session : sessions) {
        // Check for same week and time
        if (session.weekNumber == newSession->weekNumber &&
            session.time == newSession->time) {

            // Check if there's a conflict in group, room, or lecturer
            if (session.group == newSession->group ||
                session.room == newSession->room ||
                session.lecturer == newSession->lecturer) {

                std::cout << "❌ Conflict detected with session:\n";
                std::cout << "  Type: " << session.sessionType
                    << ", Time: " << session.time
                    << ", Room: " << session.room->roomName
                    << ", Lecturer: " << session.lecturer->name
                    << ", Group: " << session.group->groupName
                    << "\n";
                return true;
            }
        }
    }
    return false;
}
void TimetableManager::exportTimetableToCSV(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "❌ Failed to open file for writing.\n";
        return;
    }

    file << "Week,Time,Session Type,Room,Lecturer,Group\n";
    for (const auto& session : sessions) {
        file << session.weekNumber << ","
            << session.time << ","
            << session.sessionType << ","
            << session.room->roomName << ","
            << session.lecturer->name << ","
            << session.group->groupName << "\n";
    }

    file.close();
    std::cout << "✅ Timetable exported to " << filename << "\n";
}
void TimetableManager::displayGridForWeek(int weekNumber) {
    std::cout << "\n📅 Weekly Timetable Grid - Week " << weekNumber << "\n";
    std::cout << "-------------------------------------------------------------\n";
    std::cout << "| Time        | Room       | Lecturer      | Group      | Type |\n";
    std::cout << "-------------------------------------------------------------\n";

    for (const auto& session : sessions) {
        if (session.weekNumber == weekNumber) {
            std::cout << "| " << std::setw(11) << session.time
                << " | " << std::setw(10) << session.room->roomName
                << " | " << std::setw(13) << session.lecturer->name
                << " | " << std::setw(10) << session.group->groupName
                << " | " << std::setw(5) << session.sessionType << " |\n";
        }
    }

    std::cout << "-------------------------------------------------------------\n";
}
