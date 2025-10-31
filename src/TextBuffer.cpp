#include "TextBuffer.h"

#include <fstream>
#include <algorithm>

TextBuffer::TextBuffer() : buffer(), cursorIndex(0) {}

void TextBuffer::moveLeft(size_t count) {
	if (count == 0) return;
	cursorIndex = (count > cursorIndex) ? 0 : (cursorIndex - count);
}

void TextBuffer::moveRight(size_t count) {
	if (count == 0) return;
	size_t remaining = buffer.size() - cursorIndex;
	cursorIndex += std::min(count, remaining);
}

void TextBuffer::moveHome() {
	cursorIndex = 0;
}

void TextBuffer::moveEnd() {
	cursorIndex = buffer.size();
}

void TextBuffer::insertString(const std::string& text) {
	if (text.empty()) return;
	buffer.insert(cursorIndex, text);
	cursorIndex += text.size();
}

void TextBuffer::insertChar(char ch) {
	buffer.insert(buffer.begin() + static_cast<std::ptrdiff_t>(cursorIndex), ch);
	cursorIndex += 1;
}

std::string TextBuffer::backspace(size_t count) {
	if (count == 0 || cursorIndex == 0) return {};
	size_t removeCount = std::min(count, cursorIndex);
	size_t start = cursorIndex - removeCount;
	std::string removed = buffer.substr(start, removeCount);
	buffer.erase(start, removeCount);
	cursorIndex -= removeCount;
	return removed;
}

std::string TextBuffer::deleteForward(size_t count) {
	if (count == 0) return {};
	size_t available = buffer.size() - cursorIndex;
	size_t removeCount = std::min(count, available);
	std::string removed = buffer.substr(cursorIndex, removeCount);
	buffer.erase(cursorIndex, removeCount);
	return removed;
}

bool TextBuffer::loadFromFile(const std::string& path, std::string& errorMessage) {
	std::ifstream in(path, std::ios::binary);
	if (!in) {
		errorMessage = "Failed to open file for reading";
		return false;
	}
	std::string content;
	in.seekg(0, std::ios::end);
	content.resize(static_cast<size_t>(in.tellg()));
	in.seekg(0, std::ios::beg);
	in.read(&content[0], static_cast<std::streamsize>(content.size()));
	if (!in.good() && !in.eof()) {
		errorMessage = "Failed to read file";
		return false;
	}
	buffer = std::move(content);
	cursorIndex = buffer.size();
	return true;
}

bool TextBuffer::saveToFile(const std::string& path, std::string& errorMessage) const {
	std::ofstream out(path, std::ios::binary | std::ios::trunc);
	if (!out) {
		errorMessage = "Failed to open file for writing";
		return false;
	}
	out.write(buffer.data(), static_cast<std::streamsize>(buffer.size()));
	if (!out.good()) {
		errorMessage = "Failed to write file";
		return false;
	}
	return true;
}

size_t TextBuffer::getCursor() const { return cursorIndex; }
size_t TextBuffer::size() const { return buffer.size(); }
const std::string& TextBuffer::str() const { return buffer; }
