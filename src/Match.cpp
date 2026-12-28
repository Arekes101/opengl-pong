#include "Match.h"

#include <algorithm>
#include <cmath>

namespace
{
constexpr float PlayerSpeed = 1.0f;
constexpr float OpponentSpeed = 0.9f;
constexpr float StartSpeed = 0.7f;
constexpr float SpeedUpPerHit = 0.03f;
constexpr float MaxBounceAngle = 60.0f * 3.14159265f / 180.0f;

// A slow frame is played in small steps, so that the ball cannot jump over a paddle.
constexpr float StepSeconds = 1.0f / 240.0f;
constexpr float LongestFrame = 0.1f;

bool overlaps(const GameObject& a, const GameObject& b)
{
    return std::abs(a.x - b.x) < (a.width + b.width) / 2 &&
           std::abs(a.y - b.y) < (a.height + b.height) / 2;
}

void keepOnScreen(GameObject& paddle)
{
    const float limit = 1.0f - paddle.height / 2;
    paddle.y = std::clamp(paddle.y, -limit, limit);
}
}

Match::Match(unsigned int seed)
    : player(-0.85f, 0.0f, 0.025f, 0.25f, 0.0f, 0.8f, 1.0f),
      opponent(0.85f, 0.0f, 0.025f, 0.25f, 1.0f, 0.3f, 0.3f),
      ball(0.0f, 0.0f, 0.025f, 0.025f),
      random(seed)
{
    resetBall();
}

void Match::start()
{
    playerScore = 0;
    opponentScore = 0;
    player.y = 0.0f;
    opponent.y = 0.0f;
    resetBall();
    state = GameState::Playing;
}

void Match::togglePause()
{
    if (state == GameState::Playing)
        state = GameState::Paused;
    else if (state == GameState::Paused)
        state = GameState::Playing;
}

void Match::update(float seconds, float playerDirection)
{
    float remaining = std::clamp(seconds, 0.0f, LongestFrame);

    while (remaining > 0.0f && state == GameState::Playing)
    {
        const float time = std::min(remaining, StepSeconds);
        step(time, playerDirection);
        remaining -= time;
    }
}

void Match::step(float seconds, float playerDirection)
{
    player.y += playerDirection * PlayerSpeed * seconds;
    keepOnScreen(player);
    updateOpponent(seconds);
    updateBall(seconds);
}

void Match::updateOpponent(float seconds)
{
    const float difference = predictBallY() - opponent.y;

    if (std::abs(difference) > 0.05f)
        opponent.y += std::copysign(OpponentSpeed * seconds, difference);

    keepOnScreen(opponent);
}

// Where the ball will be when it reaches the opponent, including bounces off the walls.
float Match::predictBallY() const
{
    if (ballVelocityX <= 0 || ball.x >= opponent.x)
        return ball.y;

    const float limit = 1.0f - ball.height / 2;
    float y = ball.y + ballVelocityY * (opponent.x - ball.x) / ballVelocityX;

    while (std::abs(y) > limit)
        y = std::copysign(2.0f * limit, y) - y;

    return y;
}

void Match::updateBall(float seconds)
{
    ball.x += ballVelocityX * seconds;
    ball.y += ballVelocityY * seconds;

    const float limit = 1.0f - ball.height / 2;

    if (std::abs(ball.y) >= limit)
    {
        ball.y = std::copysign(limit, ball.y);
        ballVelocityY = -std::copysign(ballVelocityY, ball.y);
    }

    if (ballVelocityX < 0 && overlaps(ball, player))
    {
        ball.x = player.x + (player.width + ball.width) / 2;
        bounceFromPaddle(player);
    }
    else if (ballVelocityX > 0 && overlaps(ball, opponent))
    {
        ball.x = opponent.x - (opponent.width + ball.width) / 2;
        bounceFromPaddle(opponent);
    }

    if (ball.x > 1.0f)
        addPoint(playerScore);
    else if (ball.x < -1.0f)
        addPoint(opponentScore);
}

// The further from the middle of the paddle the ball hits, the steeper it leaves.
void Match::bounceFromPaddle(const GameObject& paddle)
{
    const float hit = std::clamp((ball.y - paddle.y) / (paddle.height / 2), -1.0f, 1.0f);
    const float angle = hit * MaxBounceAngle;
    const float direction = paddle.x < 0 ? 1.0f : -1.0f;

    ballSpeed += SpeedUpPerHit;
    ballVelocityX = direction * ballSpeed * std::cos(angle);
    ballVelocityY = ballSpeed * std::sin(angle);
}

void Match::resetBall()
{
    ball.x = 0.0f;
    ball.y = 0.0f;
    ballSpeed = StartSpeed;
    ballVelocityX = std::bernoulli_distribution(0.5)(random) ? StartSpeed : -StartSpeed;
    ballVelocityY = std::uniform_real_distribution<float>(-0.35f, 0.35f)(random);
}

void Match::addPoint(int& score)
{
    if (++score >= WinningScore)
        state = GameState::GameOver;
    else
        resetBall();
}
