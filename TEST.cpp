#include <iostream>
#include <windows.h>
#include <string>
using namespace std;

char board[3][3] = {
    {'1','2','3'},
    {'4','5','6'},
    {'7','8','9'}
};

string p1, p2;
int score1 = 0, score2 = 0, draws = 0;
int player;
char mark;

// Colors
void color(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void clear() {
    system("cls");
}

// Reset board
void reset() {
    char n = '1';
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = n++;
}

// Draw board
void draw() {
    color(11);

    cout << "\n\t+---+---+---+\n";
    for (int i = 0; i < 3; i++) {
        cout << "\t| ";
        for (int j = 0; j < 3; j++) {
            color(board[i][j] == 'X' ? 12 :
                  board[i][j] == 'O' ? 10 : 15);

            cout << board[i][j];
            color(11);
            cout << " | ";
        }
        cout << "\n\t+---+---+---+\n";
    }
}

// Check winner
bool win() {
    for (int i = 0; i < 3; i++)
        if (board[i][0] == mark &&
            board[i][1] == mark &&
            board[i][2] == mark)
            return true;

    for (int i = 0; i < 3; i++)
        if (board[0][i] == mark &&
            board[1][i] == mark &&
            board[2][i] == mark)
            return true;

    if (board[0][0] == mark &&
        board[1][1] == mark &&
        board[2][2] == mark)
        return true;

    if (board[0][2] == mark &&
        board[1][1] == mark &&
        board[2][0] == mark)
        return true;

    return false;
}

// Make move
bool move(int slot) {
    int r = (slot - 1) / 3;
    int c = (slot - 1) % 3;

    if (board[r][c] == 'X' || board[r][c] == 'O')
        return false;

    board[r][c] = mark;
    return true;
}

// Game
void game() {
    reset();

    player = 1;
    mark = 'X';

    for (int turn = 0; turn < 9; turn++) {
        clear();

        color(11);
        cout << "\n\t========== TIC TAC TOE ==========\n";

        color(14);
        cout << "\n\t" << p1 << " (X): " << score1;
        cout << "     " << p2 << " (O): " << score2;
        cout << "     Draws: " << draws << "\n";

        draw();

        color(15);
        cout << "\n\t" << (player == 1 ? p1 : p2)
             << " (" << mark << "), choose slot: ";

        int slot;
        cin >> slot;

        if (cin.fail() || slot < 1 || slot > 9) {
            cin.clear();
            cin.ignore(1000, '\n');

            color(12);
            cout << "\n\tInvalid input! Try again.";
            Sleep(1000);
            turn--;
            continue;
        }

        if (!move(slot)) {
            color(12);
            cout << "\n\tSlot already occupied!";
            Sleep(1000);
            turn--;
            continue;
        }

        if (win()) {
            clear();
            draw();

            color(10);
            cout << "\n\t*** " << (player == 1 ? p1 : p2)
                 << " WINS! ***\n";

            player == 1 ? score1++ : score2++;
            return;
        }

        // Change player
        player = (player == 1) ? 2 : 1;
        mark = (mark == 'X') ? 'O' : 'X';
    }

    clear();
    draw();

    color(14);
    cout << "\n\t*** GAME DRAW! ***\n";
    draws++;
}

// Main
int main() {
    clear();

    color(11);
    cout << "\n\t====================================\n";
    cout << "\t          TIC TAC TOE GAME\n";
    cout << "\t====================================\n";

    color(15);
    cout << "\n\tEnter Player 1 Name: ";
    cin >> p1;

    cout << "\tEnter Player 2 Name: ";
    cin >> p2;

    char again;

    do {
        game();

        color(15);
        cout << "\n\tPlay Again? (Y/N): ";
        cin >> again;

    } while (again == 'Y' || again == 'y');

    clear();

    color(10);
    cout << "\n\t====================================\n";
    cout << "\t       THANKS FOR PLAYING!\n";
    cout << "\t====================================\n";

    color(14);
    cout << "\n\t" << p1 << " Wins : " << score1;
    cout << "\n\t" << p2 << " Wins : " << score2;
    cout << "\n\tDraws      : " << draws << "\n\n";

    system("pause");
    return 0;
}