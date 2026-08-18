#include <iostream>
using namespace std;
int currentplayer;
char currentMarker;
char board[3][3]={{'1','2','3'},{'4','5','6'},{'7','8','9'}};
void drawBoard()
{
	cout<<" "<< board[0][0] << " | " << board[0][1] << " | " << board[0][2]<< "\n";
	cout<<"---|---|---\n";
	cout<<" "<< board[1][0] << " | " << board[1][1] << " | " << board[1][2]<< "\n";
	cout<<"---|---|---\n";
	cout<<" "<< board[2][0] << " | " << board[2][1] << " | " << board[2][2]<< "\n";
	cout<<"---|---|---\n";

}
bool placemarker(int slot)
{
	int row=(slot - 1)/3;
	int col=(slot - 1)%3;

	if (board[row][col] != 'X' && board[row][col] != 'O')
	{
		board[row][col] = currentMarker;
		return true;
	}
	else {
		return false;
	}
}
int winner()
{
	//Rows
	for (int i = 0;i < 3;i++)
	{
		if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
			return currentplayer;
	}
	//Column
	for (int i = 0;i < 3;i++)
	{
		if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
		{
			return currentplayer;
		}
	}
	//Diagonals
	if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
	{
		return currentplayer;
	}
	if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
	{
		return currentplayer;
	}
	return 0;
}
void swapPlayerandMarker() 
{
	if(currentMarker == 'X')
	{
		currentMarker = 'O';
	}
	else
	{
		currentMarker = 'X';
	}
	if (currentplayer == 1)
	{
		currentplayer = 2;
	}
	else
	{
		currentplayer = 1;
	}
}



void game()
{
	cout << " PLAYER 1 CHOOSE UR MARKER: X OR O";
	char markerP1;
	cin >> markerP1;
	
	currentplayer = 1;
	currentMarker = markerP1;
	currentplayer = 1;

	if (markerP1 == 'X' || markerP1 == 'x')
	{
		currentMarker = 'X';
	}
	else
	{
		currentMarker = 'O';
	}
	drawBoard();
	int playerwon = 0;
	for (int i = 0;i < 9;i++)
	{
		cout << "ITS PLAYER" << currentplayer << "'S TURN ENTER UR SLOT:";
		int slot;
		cin >> slot;

		if (slot < 1 || slot>9)
		{
			cout << "IT IS NOT A VALID SLOT, YOU MAY TRY AGAIN:";
			i--;
			continue; 
		}
		if (!placemarker(slot)){
			cout << "SLOT OCCUPPIED! TRY AGAIN\n";
			i--;
			continue;
		}
		drawBoard();
		playerwon=winner();

		if (playerwon == 1)
		{
			cout << "PLAYER 1 WINS!!";
			break;
		}
		if (playerwon == 2)
		{
			cout << " PLAYER 2 WINS!!";
			break;
		}
		swapPlayerandMarker();
		

	}
	if (playerwon == 0)
	{
		cout << "GAME IS DRAW!";
	}
}

int main()
{
	game();
	return 0;
}