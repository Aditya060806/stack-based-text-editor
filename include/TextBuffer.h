#ifndef STACK_TEXT_EDITOR_TEXTBUFFER_H
#define STACK_TEXT_EDITOR_TEXTBUFFER_H

#include <string>
#include <vector>

class TextBuffer {
public:
	TextBuffer();

	// Cursor movement
	void moveLeft(size_t count = 1);
	void moveRight(size_t count = 1);
	void moveHome();
	void moveEnd();

	// Editing
	void insertString(const std::string& text);
	void insertChar(char ch);
	std::string backspace(size_t count = 1); // returns deleted text
	std::string deleteForward(size_t count = 1); // returns deleted text

	// I/O
	bool loadFromFile(const std::string& path, std::string& errorMessage);
	bool saveToFile(const std::string& path, std::string& errorMessage) const;

	// Accessors
	size_t getCursor() const;
	size_t size() const;
	const std::string& str() const;

private:
	std::string buffer;
	size_t cursorIndex;
};

#endif // STACK_TEXT_EDITOR_TEXTBUFFER_H
