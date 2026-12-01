# Pong

A classic Pong game built from scratch using **C++, OpenGL, and GLFW**.

The project focuses on fundamental game development concepts, graphics programming, physics, collision detection, and game loop architecture.

## Features

- OpenGL-based rendering
- Player-controlled paddle
- AI opponent
- Ball physics and wall collisions
- Paddle collision detection
- Angle-based paddle bouncing
- Predictive AI movement
- Score tracking
- Start, pause, and restart functionality
- Game-over state
- Delta-time-based movement

## Tech Stack

- C++20
- OpenGL
- GLFW
- GLAD
- CMake

## Controls

| Key | Action |
|---|---|
| W | Move paddle up |
| S | Move paddle down |
| Space | Start / pause |
| R | Restart |
| ESC | Exit |

## Build

```bash
cmake -S . -B build
cmake --build build
```

Run the generated executable from the build directory.

## What I Learned

- OpenGL rendering pipeline
- Vertex buffers and vertex array objects
- Shader programming
- Uniform variables
- Game loop architecture
- Delta time
- Collision detection
- Basic game physics
- AI movement and prediction
- Organizing a C++ project using classes

## Future Improvements

- Multiplayer networking
- Sound effects
- Particle effects
- Improved UI
- Difficulty levels
```

### 4. Upload to GitHub

From your project folder in PowerShell:

```powershell
git init
git add .
git commit -m "Initial release: OpenGL Pong"
```

Create a new **public GitHub repository** called `pong-opengl`, then:

```powershell
git branch -M main
git remote add origin https://github.com/YOUR_USERNAME/pong-opengl.git
git push -u origin main
```

### 5. Make the repository look good

Before uploading, capture **2–3 screenshots**:
- Main gameplay
- Gameplay with score
- AI/paddle interaction

Add them to:

```text
assets/screenshots/
```

Then link them in your README.

**Pong is finished.** It's a solid first graphics/game project—you implemented the rendering, game loop, physics, collision handling, AI, and state management rather than just following a tutorial.

I'd move on to your next project instead of adding more features to this one. 💪