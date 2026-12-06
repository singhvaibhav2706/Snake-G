# 🐍 Snake Game

A classic Snake Game built in **C++** using the **SFML 3.x** graphics library. Control the snake, eat food, grow longer, and beat your high score!

![C++](https://img.shields.io/badge/C++-17-blue?logo=cplusplus)
![SFML](https://img.shields.io/badge/SFML-3.1.0-green)
![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey?logo=windows)

---

## 🎮 Gameplay

- Use the **arrow keys** to control the snake
- Eat the **red food** to grow and score points
- Avoid hitting the **walls** or your own **body**
- The game gets **faster** with every food you eat, up to a speed limit
- Your **high score** is saved automatically between sessions
- When you crash, the game restarts straight away

---

## 📸 Screenshot

![Snake Game gameplay](screenshot.png)

---

## ▶️ Quick Play (Windows, no setup)

1. Go to the [**Releases**](../../releases/latest) page of this repository
2. Download **`Snake-G-Windows.zip`**
3. Extract the zip and double-click **`snake.exe`**

Keep every file from the zip together: the game needs the `.dll` files and `arial.ttf` next to the executable.

---

## 🛠️ Built With

- **C++17**
- **SFML 3.1.0**: Simple and Fast Multimedia Library
- **MinGW-w64 GCC 16.1.0** (Windows)

---

## 🚀 Building from Source

### Prerequisites

- [MinGW-w64](https://winlibs.com/): **GCC 9 or newer** (tested with 16.1.0). Older compilers such as GCC 6 fail because SFML 3 needs C++17 (`<optional>`).
- [SFML 3.x for MinGW](https://www.sfml-dev.org/download/sfml/3.1.0/): download the **GCC 64-bit MinGW (SEH)** version and extract it to `C:\SFML-3.1.0`

Check your compiler first:
```bash
g++ --version
```

### Steps

1. **Clone the repository**
   ```bash
   git clone https://github.com/singhvaibhav2706/Snake-G.git
   cd Snake-G
   ```

2. **Compile the game** (the executable is created in a new `build` folder)
   ```bash
   mkdir build
   g++ New_snake.cpp -o build\snake.exe -std=c++17 -IC:\SFML-3.1.0\include -LC:\SFML-3.1.0\lib -lsfml-graphics -lsfml-window -lsfml-system
   ```

3. **Copy the required files** into `build`
   ```bash
   copy C:\SFML-3.1.0\bin\sfml-graphics-3.dll build
   copy C:\SFML-3.1.0\bin\sfml-window-3.dll build
   copy C:\SFML-3.1.0\bin\sfml-system-3.dll build
   copy C:\mingw64\bin\libgcc_s_seh-1.dll build
   copy C:\mingw64\bin\libstdc++-6.dll build
   copy C:\mingw64\bin\libwinpthread-1.dll build
   copy arial.ttf build
   ```

4. **Run the game** from inside `build`, so it finds the font and DLLs
   ```bash
   cd build
   snake
   ```

---

## 📁 Project Structure

```
Snake-G/
├── New_snake.cpp          # Game source code
├── arial.ttf              # Font for the score text (Liberation Sans)
├── screenshot.png         # Gameplay screenshot
├── LICENSE
└── README.md
```

---

## 🎯 Features

- Real-time keyboard input, buffered so quick key presses can't reverse the snake into itself
- Wall and self-collision detection
- Speed increases with each food eaten, up to a limit
- Food always spawns on a free cell, never on the snake
- High score saved to a file and loaded on the next launch
- Live score and high score on screen

---

## 🧩 How It Works

- The game is a `SnakeGame` class holding the snake body (a `std::vector` of grid cells), the food position, the score and the speed.
- The main loop uses an `sf::Clock` timer: the snake moves one grid step each time the current delay has passed, so the speed is independent of the frame rate.
- Food positions are chosen with `<random>` from the cells the snake does not occupy.

---

## 📌 Notes

- `arial.ttf` and the SFML DLLs must be in the same folder as `snake.exe`
- The high score is stored in `highscore.txt` in the folder you run the game from
- The bundled font `arial.ttf` is actually Liberation Sans, licensed under the SIL Open Font License

---

## 👤 Author

**Vaibhav Singh**  
B.Tech CSE, JECRC University, Jaipur  
GitHub: [@singhvaibhav2706](https://github.com/singhvaibhav2706)

---

## 📄 License

This project is open source and available under the [MIT License](LICENSE).
