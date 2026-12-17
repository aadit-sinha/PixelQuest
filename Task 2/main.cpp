
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

// Player Class
class Player {
public:
    int x, y;

    Player() {
        x = 0;
        y = 0;
    }

    void move(int dx, int dy) {
        int newX = x + dx;
        int newY = y + dy;

        if (newX >= 0 && newX < 10 &&
            newY >= 0 && newY < 10) {
            x = newX;
            y = newY;
        }
    }
};

// Obstacle Structure
struct Obstacle {
    int x, y;
};

// Draw Game Grid
void draw(vector<vector<char>>& grid,
          Player& player,
          vector<Obstacle>& obstacles) {

    // Reset grid
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            grid[i][j] = '.';
        }
    }

    // Place goal
    grid[8][6] = 'G';

    // Place obstacles
    for (int i = 0; i < obstacles.size(); i++) {
        grid[obstacles[i].y][obstacles[i].x] = '#';
    }

    // Place player
    grid[player.y][player.x] = '@';

    // Display grid
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            cout << grid[i][j] << " ";
        }
        cout << endl;
    }
}

int main() {

    srand(time(0));

    cout << "Welcome to PixelQuest !!" << endl;
    cout << "Let the Adventure Begin." << endl;

    vector<vector<char>> grid(10, vector<char>(10, '.'));
    vector<Obstacle> obstacles;

    Player player;

    // Generate 5-8 random obstacles
    int obstacleCount = 5 + rand() % 4;

    while (obstacles.size() < obstacleCount) {

        int obstacleX = rand() % 10;
        int obstacleY = rand() % 10;

        bool overlap = false;

        // Avoid player and goal positions
        if ((obstacleX == player.x && obstacleY == player.y) ||
            (obstacleX == 6 && obstacleY == 8)) {
            overlap = true;
        }

        // Avoid overlapping other obstacles
        for (int i = 0; i < obstacles.size(); i++) {
            if (obstacles[i].x == obstacleX &&
                obstacles[i].y == obstacleY) {
                overlap = true;
                break;
            }
        }

        // Add valid obstacle
        if (!overlap) {
            Obstacle newObstacle;
            newObstacle.x = obstacleX;
            newObstacle.y = obstacleY;

            obstacles.push_back(newObstacle);
        }
    }

    int moves = 0;
    int lives = 3;
    char direction;

    while (true) {

        draw(grid, player, obstacles);

        cout << "\nMoves: " << moves << endl;
        cout << "Lives: " << lives << endl;
        cout << "Enter move (W/A/S/D). Press Q to Quit: ";

        cin >> direction;

        if (direction == 'q' || direction == 'Q') {
            cout << "Thanks for playing!" << endl;
            break;
        }

        int dx = 0;
        int dy = 0;

        // Movement controls
        if (direction == 'w' || direction == 'W') {
            dy = -1;
        }
        else if (direction == 's' || direction == 'S') {
            dy = 1;
        }
        else if (direction == 'a' || direction == 'A') {
            dx = -1;
        }
        else if (direction == 'd' || direction == 'D') {
            dx = 1;
        }
        else {
            cout << "Invalid input! Use W, A, S, or D." << endl;
            continue;
        }

        int newX = player.x + dx;
        int newY = player.y + dy;

        // Check grid boundaries
        if (newX < 0 || newX >= 10 ||
            newY < 0 || newY >= 10) {
            cout << "You cannot move outside the grid!" << endl;
            continue;
        }

        // Check obstacle collision
        bool collision = false;

        for (int i = 0; i < obstacles.size(); i++) {
            if (obstacles[i].x == newX &&
                obstacles[i].y == newY) {
                collision = true;
                break;
            }
        }

        if (collision) {
            lives--;

            cout << "\nObstacle is hit!" << endl;
            cout << "Life Lost! Lives remaining: "
                 << lives << endl;

            if (lives == 0) {
                cout << "\nGAME OVER! Lives over."
                     << endl;
                break;
            }

            continue;
        }

        // Move player
        player.move(dx, dy);
        moves++;

        // Check goal
        if (player.x == 6 && player.y == 8) {
            cout << "\nCongratulations! Goal Reached!" << endl;
            cout << "Total moves: " << moves << endl;
            break;
        }
    }

    return 0;
}
