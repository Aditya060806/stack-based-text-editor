#ifndef STACK_TEXT_EDITOR_EDITOR_H
#define STACK_TEXT_EDITOR_EDITOR_H

#include <stack>
#include <string>
#include <vector>
#include <optional>

class TextBuffer;

enum class OperationType {
	Insert,
	Delete,
	MoveCursor
};

struct Operation {
	OperationType type;
	size_t position;
	std::string text; // for insert/delete
	size_t prevCursor;
	size_t newCursor;
};

class Editor {
public:
	Editor();

	// High-level commands
	void commandInsert(const std::string& text);
	void commandBackspace(size_t count = 1);
	void commandDelete(size_t count = 1);
	void commandMoveLeft(size_t count = 1);
	void commandMoveRight(size_t count = 1);
	void commandMoveHome();
	void commandMoveEnd();

	bool commandOpen(const std::string& path, std::string& errorMessage);
	bool commandSave(const std::string& path, std::string& errorMessage) const;

	bool undo();
	bool redo();

	// Utilities
	std::vector<std::pair<size_t, size_t>> computeBracketPairs() const;

	// Visualization
	std::string getStatusLine() const;
	std::string getBufferPreview(size_t maxChars = 200) const;

	// CLI entry
	void runInteractive();

private:
	void applyOperation(const Operation& op, bool recordInverse);
	Operation inverseOf(const Operation& op) const;
	void clearRedo();

	TextBuffer* buffer;
	std::stack<Operation> undoStack;
	std::stack<Operation> redoStack;
	bool ownsBuffer;
};

#endif // STACK_TEXT_EDITOR_EDITOR_H
