# ANSI-Anaconda 🐍

A small, classic terminal-based Snake game implemented in C++ that uses ANSI colors for a retro look. The project is Windows-focused (uses <conio.h> and <windows.h>) and is a great starting point for learning simple game loops, console drawing, and user input handling.

---

## 🚀 Features

- Simple, lightweight ANSI-colored terminal graphics
- Head and tail rendering with growing snake behavior
- Random food spawning
- Increasing speed as score grows
- Keyboard controls: **W / A / S / D**

---

## 🛠️ Build & Run (Windows)

**Requirements:**
- Windows 10 or later (console with ANSI support)
- A C++ compiler (MinGW-w64 / MSYS2 `g++` or Visual Studio `cl`)

Using MinGW (g++):

```bash
g++ -std=c++11 -O2 snake.cpp -o ansi_anaconda.exe
./ansi_anaconda.exe
```

Using Visual Studio Developer Command Prompt:

```powershell
cl /EHsc snake.cpp
snake.exe
```

> Tip: If colors look odd, ensure your terminal supports ANSI escape codes (Windows 10+); try running in Windows Terminal or enable "Use legacy console" off in cmd settings.

---

## 🎮 Gameplay & Controls

- Use **W** to move UP, **A** to move LEFT, **S** to move DOWN, **D** to move RIGHT.
- Eat the yellow food to grow your tail (score increases with length).
- Game ends when you hit the border or your own tail.

---

## ✨ Ideas & Wishlist (Please contribute!)

I'd love help adding features — please open issues or PRs for any of these ideas:

- Smooth frame rate and input buffering improvements
- Configurable board size and difficulty levels
- Save high scores to a local file
- Sound effects using simple beeps
- Power-ups (speed boost, shrink, score multiplier)
- Multiplayer (local hotseat or networked)
- Better cross-platform support (remove Windows-only APIs)
- Unit tests and CI to build on Windows and Linux

---

## 🤝 Contributing

Contributions are welcome! Please:
1. Open an issue to discuss big changes or feature requests.
2. Fork the repo and create a branch for your feature/fix.
3. Send a clear, focused pull request with a short description of changes.

When adding big features, include short notes on design and how to test locally.

---

## 📝 License

This project is open-source. If no license file exists, consider contributing under the **MIT License**.

---

## 📫 Get Involved

Please open an issue or submit a pull request to add features, fix bugs, or improve documentation — your contributions make this project better! Thank you 🙏
