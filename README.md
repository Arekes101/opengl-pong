# Pong

The classic arcade game in C++ and OpenGL. You play the left paddle against the computer, and the first to five points wins.

![A game in progress](docs/screenshot.png)

## How it plays

- The ball leaves the paddle at a steeper angle the further from the middle it hits, and gets faster with every hit.
- The computer works out where the ball will arrive, including bounces off the walls. It moves a little slower than you, so it can be beaten.

| Key | Action |
| --- | --- |
| W or Up | Move up |
| S or Down | Move down |
| Space | Start or pause |
| P | Pause |
| R | Restart |
| Esc | Quit |

**Built with:** C++20, OpenGL 3.3, GLFW, GLAD, CMake

## Build and run

You need CMake 3.20 or later, a C++20 compiler and Git. CMake downloads GLFW.

On Debian and Ubuntu, first install GLFW's build packages:

```bash
sudo apt install libwayland-dev libxkbcommon-dev xorg-dev
```

Then:

```bash
cmake -S . -B build
cmake --build build --config Release
```

The program is `build/Pong`, or `build\Release\Pong.exe` with Visual Studio. It runs from any folder.

## Test

```bash
ctest --test-dir build -C Release --output-on-failure
```

## Code

| File | Purpose |
| --- | --- |
| `src/Match` | The rules: movement, bounces, score and the computer player |
| `src/Renderer` | Draws a match |
| `src/Font` | The pixel letters |
| `src/Shader` | Compiles the shaders, which CMake puts into the program |
| `src/Game` | Connects the window and the keyboard to the match |
| `tests/` | Tests of the rules, without a window |

## License

[MIT](LICENSE)
