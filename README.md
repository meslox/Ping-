# 🏓 Ping Pong

A classic **Ping Pong (Pong)** game developed in **C++** using **Raylib**. Challenge an AI-controlled opponent, score points, and be the first to reach **5 points** to win. The game features smooth gameplay, sound effects, background music, and a simple arcade-style experience.

---

## 📸 Preview

<p align="center">
  <img width="800" height="600" alt="Image" src="https://github.com/user-attachments/assets/803a2724-04cb-434d-b8b1-9656b96c7af6" />
</p>



---

## ✨ Features

- 🏓 Classic Pong gameplay
- 🤖 AI-controlled opponent
- 🎵 Background music
- 🔊 Sound effects for paddle hits and scoring
- 🏆 First player to reach **5 points** wins
- 📈 Smooth 60 FPS gameplay
- 🎮 Keyboard controls
- 💻 Pre-built executables for Linux and Windows

---

## 🎮 Controls

| Key | Action |
|------|--------|
| **W / ↑** | Move paddle up |
| **S / ↓** | Move paddle down |
| **Any Key** | Restart after game over |
| **Ctrl + F** | Toggle FPS counter |
| **Esc** | Exit game |

---

## 🕹 Gameplay

- Control the **right paddle**.
- The **left paddle** is controlled by an AI.
- Bounce the ball past your opponent to score.
- The first player to reach **5 points** wins the match.
- After the match ends, press **any key** to start a new game.

---

## 📂 Project Structure

```text
Ping-Pong/
│
├── Audio/                 # Sound effects and background music
│   ├── bounce.wav
│   ├── bounce1.wav
│   ├── botscore.wav
│   ├── gamemusic.wav
│   ├── gamemusic1.mp3
│   └── playerscore.wav
│
├── Ping                   # Linux executable
├── Ping.exe               # Windows executable
├── ball.cpp               # Main source file
├── icon.ico               # Application icon
└── README.md
```

---

## 🛠 Built With

- C++
- Raylib

---

## 🚀 Running the Game

### Linux

Give the executable permission (only once):

```bash
chmod +x Ping
```

Run the game:

```bash
./Ping
```

### Windows

Run:

```text
Ping.exe
```

---

## 🎵 Audio

The game includes:

- Background music
- Paddle hit sound
- Player score sound
- Bot score sound

---

## 🤖 AI Opponent

The opponent automatically tracks the ball whenever it moves toward the left side of the screen, creating a simple but fun challenge.

---

## 🏆 Win Condition

- Player reaches **5 points** → **YOU WIN**
- Bot reaches **5 points** → **YOU LOSE**

After the game ends, press **any key** to play again.



## 💡 Future Improvements

- [ ] Main menu
- [ ] Pause menu
- [ ] Local two-player mode
- [ ] Adjustable AI difficulty
- [ ] Power-ups
- [ ] Particle effects
- [ ] Score limit selection
- [ ] Fullscreen support
- [ ] Controller support

---

## 🤝 Contributing

Contributions are welcome!

1. Fork the repository.
2. Create a feature branch.

```bash
git checkout -b feature-name
```

3. Commit your changes.

```bash
git commit -m "Add new feature"
```

4. Push your branch.

```bash
git push origin feature-name
```

5. Open a Pull Request.

---

## ⭐ Support

If you enjoyed this project, consider giving it a **⭐ Star** on GitHub.

---

## 👨‍💻 Author

**Sreenandh (Meslox)**

GitHub: https://github.com/meslox

---

## 📄 License

This project is licensed under the **MIT License**.
