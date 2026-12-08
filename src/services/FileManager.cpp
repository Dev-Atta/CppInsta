#include "services/FileManager.h"
#include "core/BinaryIO.h"
#include "raylib.h"

const int FILE_VERSION = 1;

//the program runs inside the resources folder so data is one folder up
std::string FileManager::dataPath(const std::string& fileName) {return "../data/" + fileName;}

bool FileManager::exists(const std::string& path) {return FileExists(path.c_str());}

//every file starts with FTG1 then a version then how many records follow
void FileManager::writeHeader(std::ostream& out, int count) {
    out.write("FTG1", 4);
    writeInt(out, FILE_VERSION);
    writeInt(out, count);
}

bool FileManager::readHeader(std::istream& in, int& count) {
    char magic[4];
    int version = 0;
    in.read(magic, 4);
    if (!in || magic[0] != 'F' || magic[1] != 'T' || magic[2] != 'G' || magic[3] != '1') {
        return false;
    }
    if (!readInt(in, version) || version != FILE_VERSION) {return false;}
    if (!readInt(in, count)) {return false;}
    return count >= 0 && count <= 100000;
}

//a record is a type tag then the size of its body then the body
void FileManager::writeRecord(std::ostream& out, int tag, const Serializable& item) {
    out.put(tag);
    std::streampos sizePlace = out.tellp();
    writeInt(out, 0);
    item.write(out);
    std::streampos end = out.tellp();

    //go back and replace the 0 with the real size
    out.seekp(sizePlace);
    writeInt(out, end - sizePlace - 4);
    out.seekp(end);
}

bool FileManager::readRecordHead(std::istream& in, int& tag, int& size) {
    tag = in.get();
    if (!in) {
        return false;
    }
    return readInt(in, size);
}

bool FileManager::sizeMatches(std::istream& in, std::streampos start, int size) {
    if (!in) {
        return false;
    }
    return in.tellg() - start == size;
}

//the new file is fully written first so a crash cannot ruin the old one
void FileManager::replaceFile(const std::string& tempPath, const std::string& finalPath) {
    if (exists(finalPath)) {FileRemove(finalPath.c_str());}
    FileRename(tempPath.c_str(), finalPath.c_str());
}

void FileManager::moveAside(const std::string& path) {
    std::string badPath = path + ".bad";
    if (exists(badPath)) {FileRemove(badPath.c_str());}
    FileRename(path.c_str(), badPath.c_str());
}
