#pragma once
#include <string>
#include <istream>
#include <ostream>
#include "core/Serializable.h"

//small helpers for the binary files, nothing is stored in this class
class FileManager {
public:
    static std::string dataPath(const std::string& fileName);
    static bool exists(const std::string& path);
    static void writeHeader(std::ostream& out, int count);
    static bool readHeader(std::istream& in, int& count);
    static void writeRecord(std::ostream& out, int tag, const Serializable& item);
    static bool readRecordHead(std::istream& in, int& tag, int& size);
    static bool sizeMatches(std::istream& in, std::streampos start, int size);
    static void replaceFile(const std::string& tempPath, const std::string& finalPath);
    static void moveAside(const std::string& path);
};
