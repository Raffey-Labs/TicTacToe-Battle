#include <iostream>
#include <windows.h>
#include <string>
#include <conio.h>

using namespace std;

//-----------------------------
// Global Variables
//-----------------------------
char board[3][3] =
{
    {'1','2','3'},
    {'4','5','6'},
    {'7','8','9'}
};

int currentPlayer = 1;
char currentMarker;

string player1, player2;

int score1 = 0;
int score2 = 0;
int drawScore = 0;

//-----------------------------
// Console Colour
//-----------------------------
void color(int c)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

//-----------------------------
// Clear Screen
//-----------------------------
void clear()
{
    system("cls");
}

//-----------------------------
// Loading Screen
//-----------------------------
void loading()
{
    color(11);

    cout << "\n\n\n";
    cout << "\t=============================================\n";
    cout << "\t            TIC TAC TOE GAME\n";
    cout << "\t=============================================\n\n";

    cout << "\tLoading ";

    for(int i=0;i<30;i++)
    {
        cout << (char)219;
        Sleep(40);
    }

    Sleep(500);
    clear();
}

//-----------------------------
// Title
//-----------------------------
void title()
{
    color(11);

    cout<<"============================================================\n";
    cout<<"                  TIC TAC TOE\n";
    cout<<"============================================================\n\n";
}

//-----------------------------
// Scoreboard
//-----------------------------
void scoreboard()
{
    color(14);

    cout<<"--------------------------------------------\n";
    cout<<" "<<player1<<" (X) : "<<score1<<endl;
    cout<<" "<<player2<<" (O) : "<<score2<<endl;
    cout<<" Draws     : "<<drawScore<<endl;
    cout<<"--------------------------------------------\n\n";
}

//-----------------------------
// Draw Board
//-----------------------------
void drawBoard()
{
    color(10);

    cout<<"\n";

    cout<<"             "<<board[0][0]<<" | "<<board[0][1]<<" | "<<board[0][2]<<endl;
    cout<<"            ---|---|---"<<endl;
    cout<<"             "<<board[1][0]<<" | "<<board[1][1]<<" | "<<board[1][2]<<endl;
    cout<<"            ---|---|---"<<endl;
    cout<<"             "<<board[2][0]<<" | "<<board[2][1]<<" | "<<board[2][2]<<endl;

    cout<<"\n";
}

//-----------------------------
// Reset Board
//-----------------------------
void resetBoard()
{
    char value='1';

    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            board[i][j]=value++;
        }
    }
}

//-----------------------------
// Instructions
//-----------------------------
void instructions()
{
    clear();
    title();

    color(15);

    cout<<"1. Player 1 chooses X or O.\n";
    cout<<"2. Players take turns.\n";
    cout<<"3. First to make three in a row wins.\n";
    cout<<"4. If board is full, match is draw.\n\n";

    system("pause");
}

//-----------------------------
// Credits
//-----------------------------
void credits()
{
    clear();
    title();

    color(13);

    cout<<"Developed By\n\n";
    cout<<"Raffey Umer\n";
    cout<<"Professional Console Version\n\n";

    system("pause");
}
//-----------------------------
// Main Menu
//-----------------------------
int menu()
{
    clear();
    title();

    color(14);

    cout<<"1. Start Game"<<endl;
    cout<<"2. Instructions"<<endl;
    cout<<"3. Credits"<<endl;
    cout<<"4. Exit"<<endl<<endl;

    cout<<"Enter Choice : ";

    int choice;
    cin>>choice;

    return choice;
}

//-----------------------------
// Player Setup
//-----------------------------
void playerSetup()
{
    clear();
    title();

    color(15);

    cout<<"Enter Player 1 Name : ";
    cin>>player1;

    cout<<"Enter Player 2 Name : ";
    cin>>player2;

    char marker;

    do
    {
        cout<<"\n"<<player1<<", Choose Marker (X/O): ";
        cin>>marker;

        marker=toupper(marker);

    }while(marker!='X' && marker!='O');

    currentPlayer=1;

    if(marker=='X')
        currentMarker='X';
    else
        currentMarker='O';
}

//-----------------------------
// Place Marker
//-----------------------------
bool placeMarker(int slot)
{
    int row=(slot-1)/3;
    int col=(slot-1)%3;

    if(board[row][col]!='X' && board[row][col]!='O')
    {
        board[row][col]=currentMarker;
        return true;
    }

    return false;
}

//-----------------------------
// Check Winner
//-----------------------------
int winner()
{
    // Rows
    for(int i=0;i<3;i++)
    {
        if(board[i][0]==board[i][1] &&
           board[i][1]==board[i][2])
            return currentPlayer;
    }

    // Columns
    for(int i=0;i<3;i++)
    {
        if(board[0][i]==board[1][i] &&
           board[1][i]==board[2][i])
            return currentPlayer;
    }

    // Diagonal
    if(board[0][0]==board[1][1] &&
       board[1][1]==board[2][2])
        return currentPlayer;

    // Reverse Diagonal
    if(board[0][2]==board[1][1] &&
       board[1][1]==board[2][0])
        return currentPlayer;

    return 0;
}

//-----------------------------
// Switch Player
//-----------------------------
void switchPlayer()
{
    if(currentMarker=='X')
        currentMarker='O';
    else
        currentMarker='X';

    if(currentPlayer==1)
        currentPlayer=2;
    else
        currentPlayer=1;
}

//-----------------------------
// Current Player Name
//-----------------------------
string currentName()
{
    if(currentPlayer==1)
        return player1;

    return player2;
}

//-----------------------------
// Current Player Symbol
//-----------------------------
char currentSymbol()
{
    return currentMarker;
}
//-----------------------------
// Game
//-----------------------------
void game()
{
    playerSetup();

    bool playAgain = true;

    while(playAgain)
    {
        resetBoard();

        currentPlayer = 1;

        // Set marker according to Player 1 choice
        cout << "\nWho starts first? (1 or 2): ";
        cin >> currentPlayer;

        if(currentPlayer == 1)
        {
            if(currentMarker != 'X' && currentMarker != 'O')
                currentMarker = 'X';
        }
        else
        {
            currentPlayer = 2;

            if(currentMarker == 'X')
                currentMarker = 'O';
            else
                currentMarker = 'X';
        }

        int playerWon = 0;

        for(int turn = 0; turn < 9; turn++)
        {
            clear();
            title();
            scoreboard();
            drawBoard();

            color(11);

            cout << currentName()
                 << " (" << currentSymbol() << ") Turn\n";

            cout << "Enter Slot (1-9): ";

            int slot;
            cin >> slot;

            if(slot < 1 || slot > 9)
            {
                color(12);
                cout << "\nInvalid Slot!";
                Sleep(1000);
                turn--;
                continue;
            }

            if(!placeMarker(slot))
            {
                color(12);
                cout << "\nSlot Already Occupied!";
                Sleep(1000);
                turn--;
                continue;
            }

            playerWon = winner();

            if(playerWon != 0)
                break;

            switchPlayer();
        }

        clear();
        title();
        scoreboard();
        drawBoard();

        if(playerWon == 1)
        {
            color(10);
            cout << "\nCongratulations "
                 << player1
                 << " Wins!\n";

            score1++;
        }
        else if(playerWon == 2)
        {
            color(10);
            cout << "\nCongratulations "
                 << player2
                 << " Wins!\n";

            score2++;
        }
        else
        {
            color(14);
            cout << "\nMatch Draw!\n";
            drawScore++;
        }

        color(15);

        char choice;

        cout << "\nPlay Again? (Y/N): ";
        cin >> choice;

        if(choice == 'Y' || choice == 'y')
        {
            currentPlayer = 1;
        }
        else
        {
            playAgain = false;
        }
    }
}

//-----------------------------
// Main Function
//-----------------------------
int main()
{
    loading();

    while(true)
    {
        int choice = menu();

        switch(choice)
        {
        case 1:
            game();
            break;

        case 2:
            instructions();
            break;

        case 3:
            credits();
            break;

        case 4:
            clear();
            color(10);
            cout << "\nThank You For Playing!\n\n";
            return 0;

        default:
            color(12);
            cout << "\nInvalid Choice!";
            Sleep(1000);
        }
    }

    return 0;
}