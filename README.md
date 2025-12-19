# Menegerie - Match-3 Puzzle Game

A classic match-3 puzzle game developed in C++ using the SFML (Simple and Fast Multimedia Library) graphics framework. This project demonstrates fundamental programming concepts including object-oriented design, game loop implementation, algorithm development, and multimedia integration.

## 📖 Project Overview

Menegerie is an engaging puzzle game where players match three or more identical animal tiles to score points. The game features two distinct modes, intelligent board management, smooth animations, and a responsive user interface. This project showcases the practical application of C++ programming concepts in game development.

## 🎮 Game Features

### Dual Game Modes
The game offers two challenging gameplay experiences:

**Normal Mode**: A goal-oriented experience where players must strategically match tiles to reach exactly 300 points. This mode emphasizes planning and efficient tile matching to achieve the target score.

**Time Trial Mode**: A survival-based challenge featuring a continuously decaying progress bar. Players must maintain momentum by creating matches to replenish the bar while racing against time to reach 300 points before the bar depletes completely.

### Advanced Gameplay Mechanics

**Intelligent Match Detection**: The game employs sophisticated algorithms to detect horizontal and vertical matches of three or more identical tiles, ensuring accurate scoring and tile removal.

**Automatic Board Management**: When no valid moves remain on the board, the game intelligently detects this state and automatically reshuffles all tiles, preventing impossible game situations and maintaining continuous gameplay.

**Dynamic Scoring System**: Points are awarded based on match complexity - standard three-tile matches earn 3 points, while four or more tile combinations provide 5 points plus additional combo bonuses for simultaneous multiple matches.

**Smooth Animation System**: All tile movements, swaps, and deletions are animated smoothly, providing visual feedback and enhancing the overall gaming experience.

**Responsive Window Scaling**: The game maintains proper aspect ratios and element positioning when the window is resized or maximized, ensuring consistent gameplay across different screen sizes.

### User Interface and Controls

**Intuitive Mouse Controls**: Players interact with the game board by clicking adjacent tiles to swap their positions, making the game accessible and easy to learn.

**Comprehensive Menu System**: Navigate through main menu, mode selection, pause functionality, and help screens using keyboard shortcuts (H for help, ESC for mode selection, B to return from pause).

**Visual Feedback**: Clear score displays, progress indicators, win/lose notifications, and helpful on-screen instructions guide players throughout their gaming experience.

## �️ Techcnical Implementation

### Development Environment
- **Programming Language**: C++ with modern programming practices
- **Graphics Framework**: SFML 2.x for rendering, window management, and input handling
- **Audio System**: SFML Audio module for sound effects and background music
- **Platform**: Windows with cross-platform compatibility potential
- **Compiler**: GCC/MinGW with standard C++ libraries

### System Architecture
The game follows a structured approach with clear separation of concerns:

**Game State Management**: Efficient handling of different game states (menu, gameplay, pause, win/lose conditions)

**Resource Management**: Optimized loading and management of textures, fonts, and audio files to ensure smooth performance

**Algorithm Implementation**: Custom algorithms for match detection, board validation, possible move analysis, and automatic shuffling

**Memory Management**: Proper resource allocation and deallocation to prevent memory leaks and ensure stable performance

## 📁 Project Structure and Assets

The project is organized with a clear directory structure containing all necessary components:

**Source Code**: Complete game implementation in a single, well-documented C++ file with comprehensive comments explaining functionality

**Executable**: Pre-compiled Windows executable for immediate gameplay without requiring compilation

**Graphics Assets**: High-quality sprite sheets for animal tiles, background images for different game screens, and UI elements

**Audio Assets**: Sound effects for tile swaps, successful matches, combo achievements, and menu interactions stored in OGG format for optimal quality and compression

**Font Resources**: Custom font files ensuring consistent text rendering across different systems

**SFML Libraries**: Complete SFML framework including headers and static libraries for independent compilation

## 🎯 Game Rules and Mechanics

### Core Gameplay Loop
Players interact with an 8x8 grid of colorful animal tiles. The objective is to create matches by swapping adjacent tiles (horizontally or vertically) to form lines of three or more identical animals. When matches are formed, the tiles disappear, new tiles fall from the top to fill empty spaces, and points are awarded based on the match size.

### Scoring System
The game implements a balanced scoring mechanism:
- **Basic Matches**: Three identical tiles in a row award 3 points
- **Extended Matches**: Four or more tiles in a row provide 5 points
- **Combo Bonuses**: Multiple simultaneous matches trigger bonus points
- **Strategic Depth**: Players must plan moves carefully to maximize scoring opportunities

### Win Conditions
Success criteria vary by game mode:
- **Normal Mode**: Achieve exactly 300 points through strategic tile matching
- **Time Trial Mode**: Reach 300 points while maintaining the progress bar above zero

### Intelligent Features
The game includes several smart features to enhance gameplay:
- **Move Validation**: Only legal swaps that create matches are allowed
- **Deadlock Prevention**: Automatic board shuffling when no valid moves exist
- **Visual Feedback**: Clear indicators for valid moves, successful matches, and game state changes

## 🚀 Installation and Execution

### Quick Start (Recommended)
The simplest way to experience the game is through the pre-compiled executable:
1. Navigate to the project directory
2. Double-click `Game.exe` or run it from the command line
3. Enjoy the game immediately without any setup requirements

### Compilation from Source
For developers interested in modifying or studying the code:

```bash
# Navigate to project directory
cd path/to/project

# Compile using the included SFML libraries
g++ -o Game.exe main.cpp -I"src/include" -L"src/lib" -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system

# Execute the compiled game
./Game.exe
```

### System Requirements
- **Operating System**: Windows 7 or later
- **Graphics**: DirectX 9.0c compatible graphics card
- **Audio**: Any Windows-compatible audio device
- **Memory**: 512 MB RAM minimum
- **Storage**: 50 MB available space

## 🔧 Technical Excellence

### Algorithm Implementation
The game showcases several sophisticated algorithms developed from scratch:

**Match Detection Algorithm**: Implements efficient pattern recognition to identify horizontal and vertical matches of three or more identical tiles. The algorithm uses optimized nested loops with proper boundary checking to prevent array overflow errors while maintaining O(n²) time complexity for the 8x8 grid.

**Possible Moves Analysis**: A comprehensive algorithm that simulates all potential tile swaps to determine if valid moves exist on the current board state. This prevents impossible game situations by triggering automatic board reshuffling when needed.

**Board Shuffling Logic**: Intelligent randomization system that generates new board configurations while preventing initial matches, ensuring every new board state offers valid gameplay opportunities.

**Animation System**: Smooth interpolation algorithms for tile movement, deletion effects, and visual transitions that enhance user experience without impacting game performance.

### Performance Optimization
The codebase demonstrates several optimization techniques:

**Resource Management**: Efficient loading and caching of graphics, audio, and font resources to minimize memory usage and loading times.

**Rendering Pipeline**: Optimized drawing operations with proper sprite batching and minimal state changes to maintain consistent 60 FPS performance.

**Memory Allocation**: Strategic use of stack vs heap allocation, proper object lifecycle management, and prevention of memory leaks through careful resource cleanup.

**Event Handling**: Efficient input processing and event queue management to ensure responsive user interaction.

### Scalable Architecture
The game demonstrates professional software development practices:

**Modular Design**: Clear separation between game logic, rendering, input handling, and audio systems for maintainable code structure.

**Responsive Interface**: Dynamic scaling system that maintains proper proportions and functionality across different window sizes and aspect ratios.

**Cross-Platform Considerations**: Code structure designed for potential porting to other operating systems with minimal modifications.

## 👥 Development Team

This project represents collaborative software development by a dedicated team of computer science students:

**Team Members:**
- **Safwan Hafeez** (22I-0588) - Lead Developer & Algorithm Design
- **Muhammad Zohaib** (22I-0538) - Graphics Implementation & UI Design  
- **Soban Athar** (22I-0535) - Audio Integration & Testing
- **Usaid Azeem** (22I-0515) - Documentation & Quality Assurance

## 🔄 Development Process

### Problem-Solving Approach
The development process involved systematic problem identification and resolution:

**Challenge Analysis**: Breaking down complex game mechanics into manageable programming tasks
**Algorithm Development**: Designing efficient solutions for match detection, board management, and user interaction
**Testing and Debugging**: Comprehensive testing across different scenarios to ensure robust gameplay
**Performance Optimization**: Iterative improvements to maintain smooth gameplay experience
**Code Refinement**: Multiple revision cycles to improve code quality, readability, and maintainability

### Quality Assurance
Rigorous testing procedures ensured a polished final product:
- **Functionality Testing**: Verification of all game features and mechanics
- **Performance Testing**: Ensuring consistent frame rates and responsive controls
- **Edge Case Handling**: Testing boundary conditions and unusual gameplay scenarios
- **User Experience Testing**: Validating intuitive controls and clear visual feedback

## 📚 Educational Value

### Programming Concepts Demonstrated
This project serves as a comprehensive demonstration of fundamental programming principles:

**Data Structures**: Effective use of arrays, structures, and custom data types for game state management
**Control Flow**: Implementation of complex conditional logic and loop structures for game mechanics
**Function Design**: Modular programming with well-defined functions for specific tasks
**Object-Oriented Principles**: Encapsulation of game entities and logical separation of concerns
**Algorithm Development**: Custom algorithms for game-specific challenges and optimizations

### Software Engineering Practices
The project exemplifies professional development methodologies:
- **Code Documentation**: Comprehensive commenting and clear variable naming conventions
- **Version Control**: Systematic development with proper file organization
- **Testing Methodology**: Structured approach to identifying and resolving bugs
- **Performance Monitoring**: Attention to efficiency and resource utilization
- **User-Centered Design**: Focus on intuitive interfaces and engaging user experience

## 🎓 Academic Achievement

### Course Integration
This project successfully integrates multiple aspects of the Programming Fundamentals curriculum:

**Theoretical Application**: Practical implementation of algorithms, data structures, and programming paradigms studied in coursework
**Problem-Solving Skills**: Demonstration of analytical thinking and systematic approach to complex programming challenges
**Technical Proficiency**: Mastery of C++ language features, external library integration, and multimedia programming
**Project Management**: Successful completion of a substantial software project within academic constraints

### Learning Outcomes
The development process provided valuable experience in:
- **Software Architecture**: Designing scalable and maintainable code structures
- **Graphics Programming**: Understanding 2D rendering, sprite management, and visual effects
- **Game Development**: Implementing complete game loops, state management, and user interaction
- **Debugging Techniques**: Systematic identification and resolution of software issues
- **Performance Optimization**: Balancing functionality with efficiency requirements

## 📄 Academic Integrity

This project represents original work completed as part of university coursework in Programming Fundamentals. All code, algorithms, and design decisions were developed by the team members listed above. External libraries (SFML) are properly attributed and used in accordance with their respective licenses.

**Course Information:**
- **Institution**: [University Name]
- **Course**: Programming Fundamentals (PF)
- **Semester**: Fall 2024 - 1st Semester
- **Project Classification**: Final Course Project
- **Submission Date**: [Date]

---

**This project demonstrates the practical application of programming fundamentals in creating engaging, functional software that showcases both technical competency and creative problem-solving abilities.**