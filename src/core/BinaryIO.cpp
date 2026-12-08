#include "core/BinaryIO.h"

// write needs chars so the number is treated as raw bytes
void writeInt(std::ostream& out, int value) {
    out.write((const char*)&value, sizeof(value));
}

bool readInt(std::istream& in, int& value) {

    in.read((char*)&value, sizeof(value));
    return !in.fail();
}

void writeLong(std::ostream& out, long value) {
    out.write((const char*)&value, sizeof(value));
}

bool readLong(std::istream& in, long& value) {
    
    in.read((char*)&value, sizeof(value));
    return !in.fail();
}



// text is saved as its length first and then the characters
void writeString(std::ostream& out, const std::string& text) {
    
    writeInt(out, (int)text.size());
    out.write(text.c_str(), text.size());
}

bool readString(std::istream& in, std::string& text) {
    int length = 0;
    
    if (!readInt(in, length)) {
        return false;
    }
    
    // Damaged File ChecK
    if (length < 0 || length > 100000) {
        return false;
    }
    char* buffer = new char[length + 1];
    in.read(buffer, length);
    if (in.fail()) {
        delete[] buffer;
        return false;
    }
    buffer[length] = '\0';
    text = buffer;
    delete[] buffer;
    return true;
}
