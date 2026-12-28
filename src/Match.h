#pragma once

#include "GameObject.h"

#include <random>

enum class GameState
{
    Menu,
    Playing,
    Paused,
    GameOver
};

// The rules of the game. It knows nothing about windows or drawing, so it can be tested.
class Match
{
public:
    static constexpr int WinningScore = 5;

    explicit Match(unsigned int seed = std::random_device{}());

    void start();
    void togglePause();

    // Moves the game on. `playerDirection` is 1 for up, -1 for down and 0 for no movement.
    void update(float seconds, float playerDirection);

    GameObject player;
    GameObject opponent;
    GameObject ball;

    float ballVelocityX = 0.0f;
    float ballVelocityY = 0.0f;
    float ballSpeed = 0.0f;

    int playerScore = 0;
    int opponentScore = 0;

    GameState state = GameState::Menu;

private:
    void step(float seconds, float playerDirection);
    void updateOpponent(float seconds);
    void updateBall(float seconds);
    float predictBallY() const;
    void bounceFromPaddle(const GameObject& paddle);
    void resetBall();
    void addPoint(int& score);

    std::mt19937 random;
};
