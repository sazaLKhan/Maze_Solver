# Maze Solver

Mini lab project for **CSE214: Algorithm Lab**, Daffodil International University.
It has two parts.

## 1. Software Maze Solver (C)
Finds a path from the top-left to the bottom-right of a 5×5 grid using Depth-First Search with backtracking.
(`0` = open path, `1` = wall.) The path found is valid but not necessarily the shortest.

```bash
gcc software/maze_solver.c -o maze_solver
./maze_solver          # Windows: maze_solver.exe
```

## 2. ESP32 Maze Solver Robot
An autonomous robot using the Left-Wall Following method, with a Wi-Fi web dashboard.

**Hardware:** ESP32, 3 × HC-SR04, L298N motor driver, 2 DC motors, 2 × 18650 cells, LEDs

| Part | GPIO |
|---|---|
| L298N IN1–IN4 | 26, 27, 14, 12 |
| Left sensor (Trig, Echo) | 5, 18 |
| Front sensor (Trig, Echo) | 19, 21 |
| Right sensor (Trig, Echo) | 22, 23 |
| Green / Red LED | 17 / 16 |

HC-SR04 Echo outputs 5 V, so use a voltage divider before the ESP32 pins.

**Run:** open `robot/MazeRobot/MazeRobot.ino` in Arduino IDE (with ESP32 board support), upload,
connect to the Wi-Fi network set in the code, and open `http://192.168.4.1`.

## Team
- Md. Ashraful Islam Sazal
- Maimuna Siddiki
- Nusrat Jahan
- Nusrat Jahan
- Shifat Bin Muzahid

**Supervisor:** Fariha Jahan, Lecturer, Department of CSE
