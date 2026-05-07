# 🐍 Snake Game

A classic Snake Game built in **C++** using the **SFML 3.x** graphics library. Control the snake, eat food, grow longer, and beat your high score!

![C++](https://img.shields.io/badge/C++-17-blue?logo=cplusplus)
![SFML](https://img.shields.io/badge/SFML-3.1.0-green)
![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey?logo=windows)

---

## 🎮 Gameplay

- Use **arrow keys** to control the snake
- Eat the **red food** to grow and score points
- Avoid hitting the **walls** or your own **body**
- The game gets **faster** as your score increases
- Your **high score** is saved automatically between sessions

---

## 📸 Screenshot

> *(Add a screenshot of your game here)*

---![alt text](<Screenshot (993).png>)

## 🛠️ Built With

- **C++17**
- **SFML 3.1.0** — Simple and Fast Multimedia Library
- **MinGW GCC 16.1.0** (Windows)

---

## 🚀 Getting Started

### Prerequisites

- [MinGW-w64](https://winlibs.com/) (GCC 7+ recommended)
- [SFML 3.x for MinGW](https://www.sfml-dev.org/download/sfml/3.1.0/) — download the **GCC MinGW 64-bit** version

### Building from Source

1. **Clone the repository**
   ```bash
   git clone https://github.com/YOUR_USERNAME/snake-game.git
   cd snake-game
   ```

2. **Compile the game**
   ```bash
   g++ New_snake.cpp -o snake -std=c++17 -IC:\SFML-3.1.0\include -LC:\SFML-3.1.0\lib -lsfml-graphics -lsfml-window -lsfml-system
   ```

3. **Copy required DLLs** to the output folder
   ```bash
   copy C:\SFML-3.1.0\bin\*.dll .
   copy C:\mingw64\bin\libgcc_s_seh-1.dll .
   copy C:\mingw64\bin\libstdc++-6.dll .
   copy C:\mingw64\bin\libwinpthread-1.dll .
   copy C:\Windows\Fonts\arial.ttf .
   ```

4. **Run the game**
   ```bash
   .\snake
   ```

---

## 📁 Project Structure

```
snake-game/
├── New_snake.cpp       # Main game source code
├── highscore.txt       # Auto-generated high score file
├── arial.ttf           # Font file (copy from C:\Windows\Fonts\)
└── README.md
```

---

## 🎯 Features

- Real-time keyboard input
- Collision detection (walls + self)
- Dynamic difficulty scaling
- Persistent high score storage
- Score display on screen

---

## 📌 Notes

- The `arial.ttf` font must be in the same directory as the executable
- SFML DLLs must also be in the same directory as the executable
- High score is saved to `highscore.txt` in the same directory

---

## 👤 Author

**Vaibhav Singh**  
B.Tech CSE — JECRC University, Jaipur  
GitHub: [@singhvaibhav2706](https://github.com/singhvaibhav2706)

---

## 📄 License

This project is open source and available under the [MIT License](LICENSE).
