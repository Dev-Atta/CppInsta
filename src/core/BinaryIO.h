#pragma once
#include <istream>
#include <ostream>
#include <string>

void writeInt(std::ostream& out, int value);
bool readInt(std::istream& in, int& value);
void writeLong(std::ostream& out, long value);
bool readLong(std::istream& in, long& value);
void writeString(std::ostream& out, const std::string& text);
bool readString(std::istream& in, std::string& text);
