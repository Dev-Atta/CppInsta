#include "services/ActivityLogger.h"
#include "services/FileManager.h"
#include <fstream>

//std::ios::app adds to the end of the file instead of replacing it
void ActivityLogger::onEvent(const Event& event) {
    std::ofstream out(FileManager::dataPath("activity.log"), std::ios::app);
    if (out) {
        out << event << "\n";
    }
}
