#include "Editor.h"
#include "TextBuffer.h"

#include <iostream>
#include <cctype>

Editor::Editor() : buffer(new TextBuffer()), ownsBuffer(true) {}

void Editor::applyOperation(const Operation& op, bool recordInverse) {
	Operation inverse = inverseOf(op);
	switch (op.type) {
		case OperationType::Insert: {
			// Insert at position: move, insert, restore newCursor
			size_t original = buffer->getCursor();
			if (op.position < original) {
				buffer->moveHome();
				buffer->moveRight(op.position);
			} else {
				buffer->moveRight(op.position - original);
			}
			buffer->insertString(op.text);
			buffer->moveHome();
			buffer->moveRight(op.newCursor);
			break;
		}
		case OperationType::Delete: {
			size_t original = buffer->getCursor();
			if (op.position < original) {
				buffer->moveHome();
				buffer->moveRight(op.position);
			} else {
				buffer->moveRight(op.position - original);
			}
			// DeleteForward assumes cursor at position
			buffer->deleteForward(op.text.size());
			buffer->moveHome();
			buffer->moveRight(op.newCursor);
			break;
		}
		case OperationType::MoveCursor: {
			buffer->moveHome();
			buffer->moveRight(op.newCursor);
			break;
		}
	}
	if (recordInverse) {
		undoStack.push(inverse);
	}
}

Operation Editor::inverseOf(const Operation& op) const {
	Operation inv = op;
	switch (op.type) {
		case OperationType::Insert:
			inv.type = OperationType::Delete;
			break;
		case OperationType::Delete:
			inv.type = OperationType::Insert;
			break;
		case OperationType::MoveCursor:
			inv.newCursor = op.prevCursor;
			inv.prevCursor = op.newCursor;
			break;
	}
	return inv;
}

void Editor::clearRedo() {
	while (!redoStack.empty()) redoStack.pop();
}

void Editor::commandInsert(const std::string& text) {
	if (text.empty()) return;
	Operation op{OperationType::Insert, buffer->getCursor(), text, buffer->getCursor(), buffer->getCursor() + text.size()};
	applyOperation(op, true);
	clearRedo();
}

void Editor::commandBackspace(size_t count) {
	if (count == 0) return;
	size_t cursor = buffer->getCursor();
	if (cursor == 0) return;
	size_t actual = (count > cursor) ? cursor : count;
	// Capture text to be deleted
	size_t start = cursor - actual;
	std::string deleted = buffer->str().substr(start, actual);
	Operation op{OperationType::Delete, start, deleted, cursor, cursor - actual};
	applyOperation(op, true);
	clearRedo();
}

void Editor::commandDelete(size_t count) {
	if (count == 0) return;
	size_t cursor = buffer->getCursor();
	size_t available = buffer->size() - cursor;
	if (available == 0) return;
	size_t actual = (count > available) ? available : count;
	std::string deleted = buffer->str().substr(cursor, actual);
	Operation op{OperationType::Delete, cursor, deleted, cursor, cursor};
	applyOperation(op, true);
	clearRedo();
}

void Editor::commandMoveLeft(size_t count) {
	size_t before = buffer->getCursor();
	buffer->moveLeft(count);
	size_t after = buffer->getCursor();
	if (after != before) {
		redoStack = std::stack<Operation>();
		undoStack.push(Operation{OperationType::MoveCursor, after, "", before, after});
	}
}

void Editor::commandMoveRight(size_t count) {
	size_t before = buffer->getCursor();
	buffer->moveRight(count);
	size_t after = buffer->getCursor();
	if (after != before) {
		redoStack = std::stack<Operation>();
		undoStack.push(Operation{OperationType::MoveCursor, after, "", before, after});
	}
}

void Editor::commandMoveHome() {
	size_t before = buffer->getCursor();
	buffer->moveHome();
	size_t after = buffer->getCursor();
	if (after != before) {
		redoStack = std::stack<Operation>();
		undoStack.push(Operation{OperationType::MoveCursor, after, "", before, after});
	}
}

void Editor::commandMoveEnd() {
	size_t before = buffer->getCursor();
	buffer->moveEnd();
	size_t after = buffer->getCursor();
	if (after != before) {
		redoStack = std::stack<Operation>();
		undoStack.push(Operation{OperationType::MoveCursor, after, "", before, after});
	}
}

bool Editor::commandOpen(const std::string& path, std::string& errorMessage) {
	std::string err;
	bool ok = buffer->loadFromFile(path, err);
	if (!ok) { errorMessage = err; return false; }
	while (!undoStack.empty()) undoStack.pop();
	while (!redoStack.empty()) redoStack.pop();
	return true;
}

bool Editor::commandSave(const std::string& path, std::string& errorMessage) const {
	return buffer->saveToFile(path, errorMessage);
}

bool Editor::undo() {
	if (undoStack.empty()) return false;
	Operation last = undoStack.top();
	undoStack.pop();
	Operation redoOp = inverseOf(last);
	// Apply 'last' without recording new inverse on undo stack
	applyOperation(last, false);
	redoStack.push(redoOp);
	return true;
}

bool Editor::redo() {
	if (redoStack.empty()) return false;
	Operation op = redoStack.top();
	redoStack.pop();
	Operation undoOp = inverseOf(op);
	applyOperation(op, false);
	undoStack.push(undoOp);
	return true;
}

std::vector<std::pair<size_t, size_t>> Editor::computeBracketPairs() const {
	const std::string& s = buffer->str();
	std::vector<std::pair<size_t, size_t>> pairs;
	std::vector<size_t> stackRound;
	std::vector<size_t> stackSquare;
	std::vector<size_t> stackCurly;
	for (size_t i = 0; i < s.size(); ++i) {
		char c = s[i];
		switch (c) {
			case '(': stackRound.push_back(i); break;
			case '[': stackSquare.push_back(i); break;
			case '{': stackCurly.push_back(i); break;
			case ')': if (!stackRound.empty()) { pairs.emplace_back(stackRound.back(), i); stackRound.pop_back(); } break;
			case ']': if (!stackSquare.empty()) { pairs.emplace_back(stackSquare.back(), i); stackSquare.pop_back(); } break;
			case '}': if (!stackCurly.empty()) { pairs.emplace_back(stackCurly.back(), i); stackCurly.pop_back(); } break;
			default: break;
		}
	}
	return pairs;
}

std::string Editor::getStatusLine() const {
	return "Len=" + std::to_string(buffer->size()) + " | Cur=" + std::to_string(buffer->getCursor());
}

std::string Editor::getBufferPreview(size_t maxChars) const {
	const std::string& s = buffer->str();
	if (s.size() <= maxChars) return s;
	return s.substr(0, maxChars) + "...";
}

static void printHelp() {
	std::cout << "Commands:\n"
			  << "  i <text>        : insert text at cursor\n"
			  << "  bs [k]          : backspace k (default 1)\n"
			  << "  dl [k]          : delete forward k (default 1)\n"
			  << "  ml [k] | mr [k] : move left/right\n"
			  << "  home | end      : move to start/end\n"
			  << "  undo | redo     : undo/redo\n"
			  << "  open <path>     : open file\n"
			  << "  save <path>     : save file\n"
			  << "  show            : show preview and status\n"
			  << "  pairs           : show bracket pairs count\n"
			  << "  help            : help\n"
			  << "  quit            : exit\n";
}

void Editor::runInteractive() {
	std::cout << "Stack-based Text Editor (C++)\n";
	printHelp();
	std::string line;
	for (;;) {
		std::cout << "> ";
		if (!std::getline(std::cin, line)) break;
		if (line.empty()) continue;
		// Parse command token
		size_t sp = line.find(' ');
		std::string cmd = (sp == std::string::npos) ? line : line.substr(0, sp);
		std::string arg = (sp == std::string::npos) ? std::string() : line.substr(sp + 1);
		if (cmd == "i") {
			commandInsert(arg);
		} else if (cmd == "bs") {
			size_t k = 1; if (!arg.empty()) k = static_cast<size_t>(std::stoul(arg));
			commandBackspace(k);
		} else if (cmd == "dl") {
			size_t k = 1; if (!arg.empty()) k = static_cast<size_t>(std::stoul(arg));
			commandDelete(k);
		} else if (cmd == "ml") {
			size_t k = 1; if (!arg.empty()) k = static_cast<size_t>(std::stoul(arg));
			commandMoveLeft(k);
		} else if (cmd == "mr") {
			size_t k = 1; if (!arg.empty()) k = static_cast<size_t>(std::stoul(arg));
			commandMoveRight(k);
		} else if (cmd == "home") {
			commandMoveHome();
		} else if (cmd == "end") {
			commandMoveEnd();
		} else if (cmd == "undo") {
			if (!undo()) std::cout << "Nothing to undo\n";
		} else if (cmd == "redo") {
			if (!redo()) std::cout << "Nothing to redo\n";
		} else if (cmd == "open") {
			std::string err; if (!commandOpen(arg, err)) std::cout << err << "\n"; else std::cout << "Opened.\n";
		} else if (cmd == "save") {
			std::string err; if (!commandSave(arg, err)) std::cout << err << "\n"; else std::cout << "Saved.\n";
		} else if (cmd == "show") {
			std::cout << getBufferPreview(400) << "\n" << getStatusLine() << "\n";
		} else if (cmd == "pairs") {
			auto pairs = computeBracketPairs();
			std::cout << "Bracket pairs: " << pairs.size() << "\n";
		} else if (cmd == "help") {
			printHelp();
		} else if (cmd == "quit") {
			break;
		} else {
			std::cout << "Unknown command. Type 'help'.\n";
		}
	}
}
