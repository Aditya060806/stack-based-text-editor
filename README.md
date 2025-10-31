# Stack-based Text Editor (C++)

A console text editor demonstrating Advanced DSA concepts with a focus on stacks for undo/redo, bracket matching, and structured operation modeling.

## Features
- Stack-based undo/redo using Command pattern (two stacks)
- Insert, backspace, delete forward, cursor move (left/right/home/end)
- Open and save files (binary-safe)
- Bracket/parentheses matching using stacks: (), [], {}
- Simple CLI interface with predictable commands

## Build

### Using CMake (recommended)
```
mkdir build
cd build
cmake ..
cmake --build . --config Release
```
Run: `./StackTextEditor` (Windows: `StackTextEditor.exe`).

### Using g++ directly (Windows PowerShell)
```
mkdir build
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/*.cpp -o build/StackTextEditor.exe
```
Run: `build/StackTextEditor.exe`

## CLI Commands
- `i <text>`: insert text at cursor
- `bs [k]`: backspace k chars (default 1)
- `dl [k]`: delete forward k chars (default 1)
- `ml [k]` / `mr [k]`: move cursor left/right by k
- `home` / `end`: move cursor to start/end
- `undo` / `redo`
- `open <path>` / `save <path>`
- `show`: print preview and status line
- `pairs`: print count of matched bracket pairs
- `help` / `quit`

## DSA Focus
- **Stacks**: core for undo/redo and bracket matching.
- **Command pattern**: operations modeled as invertible records to support O(1) push/pop on stacks.
- **String manipulation**: buffer is a contiguous string with cursor index; operations are position-based and recorded for reversibility.

## File Layout
- `include/` headers: `TextBuffer.h`, `Editor.h`
- `src/` sources: `TextBuffer.cpp`, `Editor.cpp`, `main.cpp`
- `CMakeLists.txt` build configuration

## Notes
- The editor focuses on core DSA mechanics over full text UI.
- Binary file handling is supported for load/save, but the CLI display assumes UTF-8 compatible text.
