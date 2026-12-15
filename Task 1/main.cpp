#include<iostream>
#include<vector>
using namespace std;


void draw(vector<vector<char>>& grid) {
    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){
            cout<< grid[i][j]<<" ";
        }
        cout<< endl;
    }
}


int main(){
    
    cout<<" Welcome to PixelQuest !!"<<endl;
    cout<<" Let the Adventure Begin."<<endl;

    vector<vector<char>> grid(10, vector<char>(10, '.'));
    int x=0;
    int y=0;
    grid[y][x] = '@';
    grid[8][6] = 'G';
    
    int moves=0;
    char direction;

    
while (true) {
    system("cls");
    draw(grid);

    cout << "Moves: " << moves << endl;
    cout << "Enter move (W/A/S/D). Press Q to Quit: ";
    cin >> direction;

    if (direction == 'q' || direction == 'Q') {
        cout << "Thanks for playing!" << endl;
        break;
    }

    int newX = x;
    int newY = y;

    if (direction == 'w' || direction == 'W') {
        newY--;
    }
    else if (direction == 's' || direction == 'S') {
        newY++;
    }
    else if (direction == 'a' || direction == 'A') {
        newX--;
    }
    else if (direction == 'd' || direction == 'D') {
        newX++;
    }
    else {
        cout << "Invalid input! Use W, A, S, or D." << endl;
        continue;
    }

    if (newX >= 0 && newX < 10 && newY >= 0 && newY < 10) {
        grid[y][x] = '.';
        grid[newY][newX] = '@';

        x = newX;
        y = newY;
        moves++;

        if (x == 6 && y == 8) {
            cout << "Congratulations! Goal Reached!" << endl;
            cout << "Total moves: " << moves << endl;
            break;
        }
    }
    else {
        cout << "You cannot move outside the grid!" << endl;
    }
}

    
    return 0;
}