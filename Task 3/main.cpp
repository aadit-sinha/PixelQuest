
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <windows.h>
#include <string>

using namespace std;

const int GRID_SIZE = 10;
const int GRAVITY = 1;
const int JUMP_VELOCITY = -4;
const int MAX_FALL_SPEED = 3;
const int TICK_RATE = 150;

const int GOAL_X = 6;
const int GOAL_Y = 8;

// Player class
class Player {
public:
    int x, y;
    int vy;
    bool onGround;

    Player() {
        x = 0;
        y = 9;
        vy = 0;
        onGround = true;
    }
};

// Obstacle structure
struct Obstacle {
    int x, y;
};

// Platform structure
struct Platform {
    int y, startX, endX;
};

// Check platform
bool isPlatform(int x, int y,
                const vector<Platform>& platforms) {
    for (const auto& p : platforms) {
        if (y == p.y &&
            x >= p.startX && x <= p.endX) {
            return true;
        }
    }
    return false;
}

// Check obstacle
bool isObstacle(int x, int y,
                const vector<Obstacle>& obstacles) {
    for (const auto& o : obstacles) {
        if (o.x == x && o.y == y) {
            return true;
        }
    }
    return false;
}

// Draw game
void draw(const Player& player,
          const vector<Obstacle>& obstacles,
          const vector<Platform>& platforms,
          int moves, int lives) {

    string grid[GRID_SIZE];

    for (int y = 0; y < GRID_SIZE; y++) {
        grid[y] = "..........";
    }

    grid[GOAL_Y][GOAL_X] = 'G';

    for (const auto& p : platforms) {
        for (int x = p.startX; x <= p.endX; x++) {
            grid[p.y][x] = '#';
        }
    }

    for (const auto& o : obstacles) {
        grid[o.y][o.x] = 'X';
    }

    grid[player.y][player.x] = '@';

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    string lines[19];

    lines[0] = "==============================================";
    lines[1] = "                 PIXEL QUEST                  ";
    lines[2] = "==============================================";
    lines[3] = "";
    lines[4] = "                 GAME GRID                    ";

    for (int y = 0; y < GRID_SIZE; y++) {
        lines[5 + y] = "                 " + grid[y];
    }

    lines[15] = "";
    lines[16] = "==============================================";

    // Moves and lives displayed together
    lines[17] = "  MOVES: " + to_string(moves) +
                "  |  LIVES: " + to_string(lives);

    lines[18] = "  A = Left   D = Right   J = Jump   Q = Quit";

    // Update console without clearing screen
    for (int row = 0; row < 19; row++) {

        string output = lines[row];

        if (output.length() < 55) {
            output += string(55 - output.length(), ' ');
        }

        COORD position;
        position.X = 0;
        position.Y = row;

        DWORD written;

        WriteConsoleOutputCharacterA(
            console,
            output.c_str(),
            (DWORD)output.length(),
            position,
            &written
        );
    }

    COORD position = {0, 20};
    SetConsoleCursorPosition(console, position);
}

// Physics update
bool updatePhysics(Player& player,
                   const vector<Platform>& platforms,
                   const vector<Obstacle>& obstacles,
                   int& lives) {

    bool supported =
        (player.y == GRID_SIZE - 1) ||
        isPlatform(player.x, player.y + 1, platforms);

    if (supported && player.vy >= 0) {
        player.vy = 0;
        player.onGround = true;
        return false;
    }

    player.onGround = false;

    // Apply gravity
    player.vy += GRAVITY;

    if (player.vy > MAX_FALL_SPEED) {
        player.vy = MAX_FALL_SPEED;
    }

    int direction = (player.vy > 0) ? 1 : -1;

    // Move one cell at a time
    for (int i = 0; i < abs(player.vy); i++) {

        int nextY = player.y + direction;

        if (nextY < 0) {
            player.y = 0;
            player.vy = 0;
            break;
        }

        if (nextY >= GRID_SIZE) {
            player.y = GRID_SIZE - 1;
            player.vy = 0;
            player.onGround = true;
            break;
        }

        // Obstacle collision
        if (direction > 0 &&
            isObstacle(player.x, nextY, obstacles)) {

            lives--;

            player.x = 0;
            player.y = 9;
            player.vy = 0;
            player.onGround = true;

            return false;
        }

        // Platform landing
        if (direction > 0 &&
            isPlatform(player.x, nextY, platforms)) {

            player.vy = 0;
            player.onGround = true;
            break;
        }

        // Platform ceiling collision
        if (direction < 0 &&
            isPlatform(player.x, nextY, platforms)) {

            player.vy = 0;
            break;
        }

        player.y = nextY;

        // Goal detection
        if (player.x == GOAL_X &&
            player.y == GOAL_Y) {
            return true;
        }
    }

    if (player.y == GRID_SIZE - 1 ||
        isPlatform(player.x, player.y + 1, platforms)) {

        player.onGround = true;

        if (player.vy > 0) {
            player.vy = 0;
        }
    }

    return false;
}

// Main function
int main() {

    srand((unsigned int)time(0));

    Player player;

    vector<Platform> platforms = {
        {7, 2, 4},
        {5, 8, 9}
    };

    // Generate random obstacles
    vector<Obstacle> obstacles;

    int obstacleCount = 5 + rand() % 4;

    while ((int)obstacles.size() < obstacleCount) {

        int x = rand() % GRID_SIZE;
        int y = rand() % 5;

        // Keep goal column clear
        if (x == GOAL_X)
            continue;

        if (isPlatform(x, y, platforms))
            continue;

        if (isObstacle(x, y, obstacles))
            continue;

        obstacles.push_back({x, y});
    }

    int moves = 0;
    int lives = 3;

    bool running = true;
    bool won = false;

    // Hide cursor
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(console, &cursorInfo);

    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(console, &cursorInfo);

    // Clear screen only once
    system("cls");

    while (running && lives > 0) {

        // Keyboard input
        if (_kbhit()) {

            char key = _getch();

            if (key == 'q' || key == 'Q') {
                running = false;
                break;
            }

            // Move left
            if (key == 'a' || key == 'A') {

                int newX = player.x - 1;

                if (newX >= 0 &&
                    !isObstacle(newX, player.y, obstacles) &&
                    !isPlatform(newX, player.y, platforms)) {

                    player.x = newX;
                    moves++;
                }
            }

            // Move right
            if (key == 'd' || key == 'D') {

                int newX = player.x + 1;

                if (newX < GRID_SIZE &&
                    !isObstacle(newX, player.y, obstacles) &&
                    !isPlatform(newX, player.y, platforms)) {

                    player.x = newX;
                    moves++;
                }
            }

            // Jump
            if (key == 'j' || key == 'J') {

                if (player.onGround) {
                    player.vy = JUMP_VELOCITY;
                    player.onGround = false;
                }
            }
        }

        // Check goal
        if (player.x == GOAL_X &&
            player.y == GOAL_Y) {
            won = true;
            break;
        }

        // Update physics
        if (updatePhysics(player, platforms, obstacles, lives)) {
            won = true;
            break;
        }

        // Check goal again
        if (player.x == GOAL_X &&
            player.y == GOAL_Y) {
            won = true;
            break;
        }

        // Refresh display, including moves and lives
        draw(player, obstacles, platforms, moves, lives);

        Sleep(TICK_RATE);
    }

    // Final result
    COORD finalPosition = {0, 21};
    SetConsoleCursorPosition(console, finalPosition);

    cout << "\n====================================\n";

    if (won) {
        cout << "       YOU WIN! CONGRATULATIONS!\n";
        cout << "       You reached the goal!\n";
    }
    else if (lives <= 0) {
        cout << "             GAME OVER!\n";
        cout << "       You ran out of lives.\n";
    }
    else {
        cout << "             GAME ENDED\n";
    }

    cout << "====================================\n";
    cout << "Moves: " << moves << "  |  Lives: " << lives << endl;

    // Restore cursor
    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(console, &cursorInfo);

    return 0;
}