# 🖊️ DarkPad

A lightweight, dark-themed text editor for Windows — built from scratch in C++ using the raw Win32 API. No dependencies, no bloat. Just a fast, minimal notepad with a sleek black interface.

![Platform](https://img.shields.io/badge/platform-Windows-blue?style=flat-square)
![Language](https://img.shields.io/badge/language-C%2B%2B-00599C?style=flat-square&logo=c%2B%2B)
![API](https://img.shields.io/badge/API-Win32-lightgrey?style=flat-square)
![License](https://img.shields.io/badge/license-MIT-green?style=flat-square)

---

## ✨ Features

- **Pure black UI** — easy on the eyes, distraction-free writing environment
- **Full keyboard navigation** — arrow keys, Enter, Backspace all work naturally
- **Blinking cursor** — smooth 500ms blink with pixel-accurate positioning
- **Open files** — `Ctrl+O` opens any `.txt` or arbitrary file via system dialog
- **Save files** — `Ctrl+S` saves your work with overwrite confirmation
- **File association** — `Ctrl+R` registers DarkPad as a handler for `.txt` files
- **Command-line support** — launch with a file path to open it directly
- **Custom icon** — ships with its own `.ico` for a polished look

---

## 🖥️ Screenshot

> *Black background · White text · Blue blinking cursor*

```
┌──────────────────────────────────────────┐
│  Text Editor                             │
├──────────────────────────────────────────┤
│                                          │
│  Hello, world!                           │
│  This is DarkPad.█                       │
│                                          │
│                                          │
└──────────────────────────────────────────┘
```

---

## 🚀 Getting Started

### Download & Run

1. Download `darkpad.exe` from the [Releases](../../releases) page
2. Double-click to launch
3. Start typing!

### Open a file at launch

```bash
darkpad.exe C:\path\to\yourfile.txt
```

---

## ⌨️ Keyboard Shortcuts

| Shortcut      | Action                            |
|---------------|-----------------------------------|
| `Ctrl + O`    | Open a file                       |
| `Ctrl + S`    | Save file                         |
| `Ctrl + R`    | Register as default `.txt` opener |
| `Arrow Keys`  | Move cursor (up/down/left/right)  |
| `Enter`       | New line                          |
| `Backspace`   | Delete character before cursor    |
| `Escape`      | Exit the application              |

---

## 🛠️ Building from Source

### Requirements

- Windows (any modern version)
- [MinGW-w64](https://www.mingw-w64.org/) or MSVC compiler
- `comdlg32` and `shell32` libraries

### Compile with MinGW

```bash
g++ main.cpp resource.o -o darkpad.exe -mwindows -lcomdlg32 -lshell32
```

### Compile with MSVC

```bash
cl main.cpp resource.obj /Fe:darkpad.exe /link comdlg32.lib shell32.lib user32.lib gdi32.lib
```

> `resource.o` / `resource.obj` contains the embedded icon. Recompile it from your `.rc` file if needed.

---

## 📁 Project Structure

```
darkpad/
├── main.cpp        # Full application source code (Win32 API)
├── resource.o      # Compiled resource file (icon)
├── darkpad.ico     # Application icon
├── darkpad.exe     # Prebuilt Windows executable
└── darkpad.lnk     # Optional Windows shortcut
```

---

## 🔧 How It Works

DarkPad is built entirely on the **Win32 API** — no frameworks, no external libraries. Here's a quick overview:

- **Window & message loop** — standard `WndProc` handles all input/output events
- **Text storage** — a single `std::string` holds the entire document in memory
- **Rendering** — `TextOutA` draws each line on every `WM_PAINT` call
- **Cursor** — position tracked as a character index; `WM_TIMER` at 500ms toggles blink
- **File I/O** — uses `fopen`/`fgets`/`fwrite` for reading and writing files
- **File association** — writes directly to `HKEY_CLASSES_ROOT` via the Windows Registry API

---

## 🤝 Contributing

Contributions are welcome! Some ideas for improvements:

- [ ] Scrolling support for long files
- [ ] Font customization
- [ ] Syntax highlighting
- [ ] Line numbers
- [ ] Word wrap toggle
- [ ] Undo / Redo (`Ctrl+Z` / `Ctrl+Y`)

Feel free to open an issue or submit a pull request.

---

## 📄 License

This project is licensed under the [MIT License](LICENSE).

---

> Built with ❤️ and raw Win32 — because sometimes, simple is best.
