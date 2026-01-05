#include <iostream>
#include <conio.h>
#include <windows.h>
#include <time.h>
using namespace std;

// ANSI color codes for terminal output
#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define BOLD "\033[1m"
#define STRIKE "\033[9m"
#define GREENBG "\033[32;42m"
#define REDBG "\033[32;41m"
#define YELLOWBG "\033[32;43m"
static int highest_score = 0, score = 0;

// Enum to represent snake direction states
enum dir
{
    STOP = 0,
    RIGHT,
    DOWN,
    LEFT,
    UP
};

// Moves cursor to specified console position
void gotoxy(int x, int y)
{
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// Renders the game board with snake, food, and borders
void drawDisplay(int hX, int hY, int fX, int fY, int tailX[], int tailY[], int ntail)
{
    gotoxy(0, 0);
    string output = ""; // Build the frame here

    for (int i = 0; i < 15; i++)
    {
        for (int j = 0; j < 30; j++)
        {
            // Draw red borders
            if (i == 0 || i == 14 || j == 0 || j == 29)
                output += REDBG " # " RESET;
            // Draw snake head in green
            else if (i == hX && j == hY)
                output += GREENBG " . " RESET;
            // Draw food in yellow
            else if (i == fX && j == fY)
                output += YELLOWBG "   " RESET;
            else
            {
                // Draw snake tail segments in green
                bool isTail = false;
                for (int k = 0; k < ntail; k++)
                {
                    if (i == tailX[k] && j == tailY[k])
                    {
                        output += GREENBG "   " RESET;
                        isTail = true;
                        break;
                    }
                }
                // Draw empty space
                if (!isTail)
                    output += " . ";
            }
        }
        output += "\n"; // New line for each row
    }
    cout << output;                                                                            // Print entire frame at once
    cout << "Your Score: " << ntail << "  \t\t" << "Highest Score: " << highest_score << endl; // Display score
}

// Updates snake position and checks for collisions
void snake(int dir, int &x, int &y, int &ntail, int tailX[], int tailY[], int fX, int fY, bool &check)
{
    // Store previous tail positions for shifting
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;

    // Move head to first tail position
    tailX[0] = x;
    tailY[0] = y;

    // Shift tail segments forward
    for (int i = 1; i < ntail; i++)
    {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    // Move head in specified direction
    switch (dir)
    {
    case RIGHT:
        y++;
        break;
    case LEFT:
        y--;
        break;
    case UP:
        x--;
        break;
    case DOWN:
        x++;
        break;
    default:
        break;
    }

    // Check collision with borders
    if (x <= 0 || x >= 14 || y <= 0 || y >= 29)
    {
        check = true;
        gotoxy(38, 6);
        cout << BOLD RED << "GAME OVER"
             << RESET;
        gotoxy(23, 8);
        cout << BOLD GREEN << "Press " << BOLD BLUE "Enter" << RESET BOLD GREEN " to 'Restart' and "
             << BOLD RED "Escape" RESET << BOLD GREEN " to 'Exit'\n\n\n\n\n\n\n\n\n\n\n\n"
             << RESET;
    }
    else
    {
        // Check collision with own tail
        for (int i = 1; i < ntail; i++)
        {
            if (x == tailX[i] && y == tailY[i])
            {
                check = true;
                gotoxy(38, 6);
                cout << BOLD RED << "GAME OVER\n\n\n\n\n\n\n\n\n\n\n\n"
                     << RESET;
                gotoxy(23, 8);
                cout << BOLD GREEN << "Press " << BOLD BLUE "Enter" << RESET BOLD GREEN " to 'Restart' and "
                     << BOLD RED "Escape" RESET << BOLD GREEN " to 'Exit'\n\n\n\n\n\n\n\n\n\n\n\n"
                     << RESET;
                break;
            }
        }
    }
}

// Handles keyboard input for direction control
void input(int &dir)
{
    if (_kbhit())
    {
        switch (_getch())
        {
        case 'a':
            if (dir != RIGHT) // Prevent reversing into self
                dir = LEFT;
            break;
        case 'd':
            if (dir != LEFT)
                dir = RIGHT;
            break;
        case 's':
            if (dir != UP)
                dir = DOWN;
            break;
        case 'w':
            if (dir != DOWN)
                dir = UP;
            break;
        }
    }
}

// Checks if food is eaten and spawns new food
void food(int headX, int headY, int &ntail, int &fX, int &fY)
{
    if (headX == fX && headY == fY)
    {
        ntail++;              // Increase snake length
        fX = rand() % 13 + 1; // Random x position
        fY = rand() % 28 + 1; // Random y position
    }
}

int main()
{
    srand(time(0)); // Seed random number generator
    bool check = false;
    bool checkLoop = true;
    int headX = 2, headY = 4,
        foodX = 10, foodY = 10, ntail = 0;
    int tailX[500], tailY[500];
    int direction = RIGHT;

    // Hide console cursor to prevent flickering
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hOut, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hOut, &cursorInfo);

    // Main game loop
    while (true)
    {
        headX = 2, headY = 4,
        foodX = 10, foodY = 10,
        ntail = 0;
        direction = RIGHT;
        while (!check)
        {
            drawDisplay(headX, headY, foodX, foodY, tailX, tailY, ntail);             // Render game
            input(direction);                                                         // Get player input
            snake(direction, headX, headY, ntail, tailX, tailY, foodX, foodY, check); // Update snake
            food(headX, headY, ntail, foodX, foodY);                                  // Check food collision

            // Increase speed as score grows
            if (ntail >= 7 && ntail <= 15)
                Sleep(100);
            else if (ntail >= 15)
                Sleep(80);
            else
                Sleep(120);
            score = ntail;
        }
        if (_kbhit())
        {
            char ch = _getch();
            if (ch == 27)
                break;
            else if (ch == 13)
            {
                highest_score = score;
                check = false;
                continue;
            }
        }
    }
}
