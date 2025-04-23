#include "Student.h"
#include "Models.h"

void Student::studentMenu(TimetableManager&)
{
}

void Student::viewTimetable(TimetableManager& timetable) const {
    int week;
    std::cout << "Enter week number (1–53): ";
    std::cin >> week;

    std::cout << studentName << "'s Timetable for group " << group->groupName << ":\n";
    timetable.displayTimetableForGroup(group, week);  // ✅ Fixed
}


// Search the timetable using a term
void Student::searchTimetable(TimetableManager& timetable, const std::string& searchTerm) {
    std::cout << studentName << " - Searching for: " << searchTerm << " (within your group only)\n";

    bool found = false;
    for (const auto& session : timetable.getSessions()) {
        if (session.group == group && (  // 🔒 Only sessions from this student's group
            session.sessionType.find(searchTerm) != std::string::npos ||
            session.lecturer->name.find(searchTerm) != std::string::npos ||
            session.room->roomName.find(searchTerm) != std::string::npos)) {

            std::cout << session.sessionType << " on " << session.time
                << " in " << session.room->roomName
                << " with " << session.lecturer->name
                << " for group " << session.group->groupName
                << " (Week " << session.weekNumber << ")\n";
            found = true;
        }
    }

    if (!found) {
        std::cout << "❌ No results found in your group timetable for \"" << searchTerm << "\".\n";
    }
}