// Roll No: BSCS26048
// Ahmad Rashid
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

const int COLS = 10;
const int ROWS = 20;
const int CELL = 30;
const int WIN_W = COLS * CELL + 200; // Extra 200px on right for score/next piece
const int WIN_H = ROWS * CELL;

//draw a solid rectangle on the Picture
void drawRect(Picture& img, int x, int y, int w, int h, unsigned char r, unsigned char g, unsigned char b) {
    int row = y;
    while (row < y + h) {
        int col = x;
        while (col < x + w) {
            if (row >= 0 && row < img.H && col >= 0 && col < img.W) {
                img.pic[row][col][0] = r;
                img.pic[row][col][1] = g;
                img.pic[row][col][2] = b;
            }
            col++;
        }
        row++;
    }
}

//to fill the whole background with dark gray
void clearScreen(Picture& img, unsigned char r, unsigned char g, unsigned char b) {
    drawRect(img, 0, 0, img.W, img.H, r, g, b);
}

// Colors
int board[ROWS][COLS] = { 0 };
unsigned char COLORS[8][3] = {
    { 30, 30, 30 },    // 0: Empty cell
    { 0, 255, 255 },   // 1: Cyan
    { 255, 255, 0 },   // 2: Yellow
    { 160, 0, 255 },   // 3: Purple
    { 0, 255, 0 },     // 4: Green
    { 255, 0, 0 },     // 5: Red
    { 0, 0, 255 },     // 6: Blue
    { 255, 165, 0 }    // 7: Orange
};

void drawBoard(Picture& img) {
    int r = 0;
    while (r < ROWS) {
        int c = 0;
        while (c < COLS) {
            int val = board[r][c];
            drawRect(img, c * CELL + 1, r * CELL + 1, CELL - 2, CELL - 2, // creating grid lines
                COLORS[val][0], COLORS[val][1], COLORS[val][2]);
            c++;
        }
        r++;
    }
}

int SHAPES[7][4][4] = {
    // 0: I
    { { 0,0,0,0 },{ 1,1,1,1 },{ 0,0,0,0 },{ 0,0,0,0 } },
    // 1: O
    { { 0,0,0,0 },{ 0,1,1,0 },{ 0,1,1,0 },{ 0,0,0,0 } },
    // 2: T
    { { 0,0,0,0 },{ 0,1,0,0 },{ 1,1,1,0 },{ 0,0,0,0 } },
    // 3: S
    { { 0,0,0,0 },{ 0,1,1,0 },{ 1,1,0,0 },{ 0,0,0,0 } },
    // 4: Z
    { { 0,0,0,0 },{ 1,1,0,0 },{ 0,1,1,0 },{ 0,0,0,0 } },
    // 5: J
    { { 0,0,0,0 },{ 1,0,0,0 },{ 1,1,1,0 },{ 0,0,0,0 } },
    // 6: L
    { { 0,0,0,0 },{ 0,0,1,0 },{ 1,1,1,0 },{ 0,0,0,0 } }
};

struct Piece {
    int type;       // 0 to 6
    int x, y;       // Top-left position on the board
    int grid[4][4]; //shape (changes when rotated)
};

#include <cstdlib>
void spawnPiece(Piece& p) {
    p.type = rand() % 7;
    p.x = COLS / 2 - 2;
    p.y = 0;

    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            p.grid[r][c] = SHAPES[p.type][r][c];
            c++;
        }
        r++;
    }
}

void drawPiece(Picture& img, const Piece& p) {
    int colorIdx = p.type + 1;

    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            if (p.grid[r][c] == 1) {
                drawRect(img, (p.x + c) * CELL + 1, (p.y + r) * CELL + 1,
                    CELL - 2, CELL - 2,
                    COLORS[colorIdx][0], COLORS[colorIdx][1], COLORS[colorIdx][2]);
            }
            c++;
        }
        r++;
    }
}

bool isValid(const Piece& p, int newX, int newY) {
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            if (p.grid[r][c] == 1) {
                int bx = newX + c;
                int by = newY + r;
                // Check left, right, bottom walls
                if (bx < 0 || bx >= COLS || by >= ROWS) return false;
                // Check locked blocks on board
                if (by >= 0 && board[by][bx] != 0) return false;
            }
            c++;
        }
        r++;
    }
    return true;
}

void lockPiece(const Piece& p) {
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            if (p.grid[r][c] == 1 && p.y + r >= 0) {
                board[p.y + r][p.x + c] = p.type + 1;
            }
            c++;
        }
        r++;
    }
}

int clearLines() {
    int linesCleared = 0;
    int r = ROWS - 1;
    while (r >= 0) {
        bool full = true;
        int c = 0;
        while (c < COLS) {
            if (board[r][c] == 0) {
                full = false;
                break;
            }
            c++;
        }
        if (full) {
            linesCleared++; // Shift everything above row r down by 1
            int rr = r;
            while (rr > 0) {
                int col = 0;
                while (col < COLS) {
                    board[rr][col] = board[rr - 1][col];
                    col++;
                }
                rr--;
            }
            // Clear the top row
            int topCol = 0;
            while (topCol < COLS) {
                board[0][topCol] = 0;
                topCol++;
            }
            r++; // Re-check this same row since a new row dropped into it
        }
        r--;
    }
    return linesCleared;
}

void rotatePiece(Piece& p) {
    if (p.type == 1) return; // 'O' piece doesn't need to rotate
    Piece temp = p;
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            temp.grid[c][3 - r] = p.grid[r][c];
            c++;
        }
        r++;
    }
    if (isValid(temp, temp.x, temp.y)) {
        p = temp;
    }
}

Picture img; // Draw everything into this Picture and display() will show it in a window.

int main() {
    img.W = WIN_W;
    img.H = WIN_H;

    Piece current;
    spawnPiece(current);
    int score = 0;
    bool gameOver = false;
    double lastDrop = get_time();

    cout << "Q: quit | Arrows: move/rotate | Space: hard drop\n";

    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();
            break;
        }

        if (!gameOver) {
            // 1. Controls
            if (is_key_pressed(263) && isValid(current, current.x - 1, current.y)) current.x--;
            if (is_key_pressed(262) && isValid(current, current.x + 1, current.y)) current.x++;
            if (is_key_pressed(265)) rotatePiece(current);

            // 2. Hard Drop (Spacebar)
            if (is_key_pressed(32)) {
                while (isValid(current, current.x, current.y + 1)) {
                    current.y++;
                }
                lockPiece(current);
                score += clearLines() * 100;
                spawnPiece(current);
                if (!isValid(current, current.x, current.y)) {
                    gameOver = true;
                    cout << "Game Over! Final Score: " << score << "\n";
                }
                lastDrop = get_time();
            }

            // 3. Gravity / Soft Drop
            double dropInterval = is_key_down(264) ? 0.05 : 0.5;
            if (get_time() - lastDrop >= dropInterval) {
                lastDrop = get_time();
                if (isValid(current, current.x, current.y + 1)) {
                    current.y++;
                }
                else {
                    lockPiece(current);
                    score += clearLines() * 100;
                    spawnPiece(current);
                    if (!isValid(current, current.x, current.y)) {
                        gameOver = true;
                        cout << "Game Over! Final Score: " << score << "\n";
                    }
                }
            }
        }

        // 4. Drawing
        clearScreen(img, 15, 15, 15);
        drawBoard(img);
        if (!gameOver) {
            drawPiece(img, current);
        }
    }
    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
