# 🎮 Menegerie - Match-3 Puzzle Game

A classic match-3 puzzle game developed in C++ using SFML. Match three or more identical animal tiles to score points and reach 300 points to win!

## 🚀 Quick Start

### Option 1: Play Immediately (Windows)
1. Download or clone this repository
2. Run `Game.exe` directly - no installation required!

### Option 2: Compile from Source
```bash
# Clone the repository
git clone https://github.com/soban511/PF-Project-Menegerie.git
cd PF-Project-Menegerie

# Compile (Windows with MinGW)
g++ -o Game.exe main.cpp -Isrc/include -Lsrc/lib -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

# Run the game
./Game.exe
```

## 🎯 How to Play

### Game Modes
- **Normal Mode**: Reach exactly 300 points in 30 moves through strategic matching
- **Time Trial Mode**: Race against time - keep the progress bar alive while reaching 300 points

### Controls
- **Mouse**: Click adjacent tiles to swap them
- **H**: Open help menu
- **ESC**: Return to mode selection
- **B**: Return from pause menu

### Rules
1. Click two adjacent tiles (horizontal or vertical) to swap them
2. Create lines of 3+ identical animals to score points
3. Longer matches give bonus points
4. Board automatically shuffles when no moves are available
5. **Normal Mode**: You have 30 moves to reach 300 points
6. **Time Trial Mode**: Keep the progress bar alive while reaching 300 points

## 🛠️ System Requirements

- **Windows 7 or later**
- **DirectX 9.0c compatible graphics**
- **Audio device for sound effects**
- **~50 MB disk space**

## 🔧 Troubleshooting

### "openal32.dll not found" Error
If you get this error when running the game:

1. **Download OpenAL**: Visit [OpenAL Downloads](https://www.openal.org/downloads/) and install OpenAL
2. **Alternative**: Download `openal32.dll` and place it in the same folder as `Game.exe`

### Compilation Issues
- Ensure you have MinGW/GCC installed
- All SFML libraries are included in the `src/` folder
- Use the exact compile command shown above

## 📁 Project Structure

```
├── main.cpp              # Main game source code
├── Game.exe              # Pre-compiled executable
├── README.md             # This file
├── font/                 # Game fonts
├── images/               # Game graphics and sprites
├── sound/                # Audio files (.ogg format)
├── src/                  # SFML libraries and headers
│   ├── include/          # SFML header files
│   └── lib/              # SFML static libraries
├── sfml-*.dll            # SFML runtime libraries
└── .gitignore            # Git ignore rules
```

## 🎮 Features

- **Two Game Modes**: Normal (30 moves limit) and Time Trial challenges
- **Moves Counter**: Track remaining moves in Normal Mode
- **Smart Board Management**: Automatic shuffling when no moves available
- **Smooth Animations**: Fluid tile movements and effects
- **Responsive Scaling**: Window resizing support
- **Audio Effects**: Sound feedback for actions and matches
- **Intuitive Controls**: Easy mouse-based gameplay

## 🔧 Technical Details

- **Language**: C++
- **Graphics**: SFML 2.x
- **Platform**: Windows (cross-platform potential)
- **Compiler**: GCC/MinGW
- **Architecture**: Single-file implementation with modular functions

## 👥 Development Team

**Team Members:**
- **Safwan Hafeez** (22I-0588)
- **Muhammad Zohaib** (22I-0538)  
- **Soban Athar** (22I-0535)
- **Usaid Azeem** (22I-0515)

## 📚 Educational Purpose

This project was developed as part of a Programming Fundamentals course, demonstrating:
- C++ programming concepts
- Game development basics
- Algorithm implementation
- Graphics and audio integration
- Project collaboration

## 📄 License

This project is for educational purposes. SFML is used under its respective license.

---

**Enjoy playing Menegerie! 🐾**