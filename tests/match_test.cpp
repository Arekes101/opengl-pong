#include "Font.h"
#include "Match.h"

#include <cmath>
#include <iostream>

namespace
{
int failures = 0;

#define CHECK(condition) \
    do { if (!(condition)) { std::cerr << "Line " << __LINE__ << ": " #condition "\n"; failures++; } } while (false)

Match playing()
{
    Match match(1);
    match.start();
    return match;
}

// Puts the ball just in front of the player's paddle, on its way to it.
void aimAtPlayer(Match& match, float offset, float speed = 0.7f)
{
    match.ball.x = match.player.x + 0.05f;
    match.ball.y = match.player.y + offset;
    match.ballSpeed = speed;
    match.ballVelocityX = -speed;
    match.ballVelocityY = 0.0f;
}

void nothingMovesUntilTheGameStarts()
{
    Match match(1);
    match.update(0.1f, 1.0f);
    CHECK(match.state == GameState::Menu);
    CHECK(match.ball.x == 0.0f && match.player.y == 0.0f);
}

void pauseStopsTheBall()
{
    Match match = playing();
    match.togglePause();
    match.update(0.1f, 1.0f);
    CHECK(match.state == GameState::Paused && match.ball.x == 0.0f);
    match.togglePause();
    match.update(0.1f, 0.0f);
    CHECK(match.ball.x != 0.0f);
}

void paddleStaysOnScreen()
{
    Match match = playing();
    for (int i = 0; i < 30 && match.state == GameState::Playing; i++)
        match.update(0.1f, 1.0f);
    CHECK(std::abs(match.player.y + match.player.height / 2 - 1.0f) < 0.001f);
}

void ballBouncesAndSpeedsUp()
{
    Match match = playing();
    aimAtPlayer(match, 0.06f);
    match.update(0.1f, 0.0f);
    CHECK(match.ballVelocityX > 0.0f);
    CHECK(match.ballVelocityY > 0.0f);
    CHECK(std::abs(std::hypot(match.ballVelocityX, match.ballVelocityY) - 0.73f) < 0.001f);
}

void fastBallDoesNotPassThroughThePaddle()
{
    Match match = playing();
    aimAtPlayer(match, 0.0f, 5.0f);
    match.update(0.1f, 0.0f);
    CHECK(match.ballVelocityX > 0.0f && match.opponentScore == 0);
}

void ballBouncesOffTheWall()
{
    Match match = playing();
    match.ball.y = 0.98f;
    match.ballVelocityX = 0.1f;
    match.ballVelocityY = 0.7f;
    match.update(0.1f, 0.0f);
    CHECK(match.ballVelocityY < 0.0f && match.ball.y < 1.0f);
}

void missedBallGivesAPoint()
{
    Match match = playing();
    match.ball.x = 0.99f;
    match.ballVelocityX = 0.7f;
    match.update(0.02f, 0.0f);
    CHECK(match.playerScore == 1 && match.opponentScore == 0);
    CHECK(std::abs(match.ball.x) < 0.1f && match.ballSpeed == 0.7f);
}

void firstToFiveWins()
{
    Match match = playing();
    match.opponentScore = Match::WinningScore - 1;
    match.ball.x = -0.99f;
    match.ballVelocityX = -0.7f;
    match.update(0.1f, 0.0f);
    CHECK(match.state == GameState::GameOver && match.opponentScore == Match::WinningScore);
    match.start();
    CHECK(match.state == GameState::Playing && match.opponentScore == 0);
}

void aLongFrameMovesTheGameOnlyALittle()
{
    Match match = playing();
    match.update(60.0f, 0.0f);
    CHECK(std::abs(match.ball.x) < 0.1f && match.playerScore + match.opponentScore == 0);
}

void opponentReturnsASlowBall()
{
    Match match = playing();
    match.ballVelocityX = 0.7f;
    match.ballVelocityY = 0.5f;
    for (int i = 0; i < 200 && match.ballVelocityX > 0.0f; i++)
        match.update(0.01f, 0.0f);
    CHECK(match.ballVelocityX < 0.0f && match.playerScore == 0);
}

void fontHasEveryCharacterTheGameUses()
{
    for (char character = 'A'; character <= 'Z'; character++)
        CHECK(glyphFor(character) != Glyph{});
    for (char character = '0'; character <= '9'; character++)
        CHECK(glyphFor(character) != Glyph{});
    CHECK(glyphFor(' ') == Glyph{});
}
}

int main()
{
    nothingMovesUntilTheGameStarts();
    pauseStopsTheBall();
    paddleStaysOnScreen();
    ballBouncesAndSpeedsUp();
    fastBallDoesNotPassThroughThePaddle();
    ballBouncesOffTheWall();
    missedBallGivesAPoint();
    firstToFiveWins();
    aLongFrameMovesTheGameOnlyALittle();
    opponentReturnsASlowBall();
    fontHasEveryCharacterTheGameUses();

    std::cout << (failures ? "Failed\n" : "All tests passed\n");
    return failures ? 1 : 0;
}
