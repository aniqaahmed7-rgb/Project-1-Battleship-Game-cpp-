/*
Battleship Game
Programming Fundamentals Project

Language: C++
Platform: Windows Console

Team Project
My contribution:
- Player vs Computer mode
- Random ship placement
- Game flow
*/
#include <iostream>
#include <windows.h> 
#include <cstdlib> 
#include <conio.h> 
#include<cstdlib>
#include<ctime>
#include<fstream>
#include<string>
using namespace std;

// COLOR & SCREEN 
const int BLACK = 0;
const int BLUE = 1;
const int GREEN = 2;
const int CYAN = 3;
const int RED = 4;
const int MAGENTA = 5;
const int YELLOW = 6;
const int WHITE = 7;


void setColor(int textColor, int bgColor) 
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (bgColor << 4) | textColor);
}

int ships[5] = {5, 4, 3, 3, 2};  

void print_cards()
{
	
		setColor(BLACK, BLUE);
		cout << " -------" <<endl;
		cout << " -     -" <<endl;
		cout << " -  5  -" <<endl;
		cout << " -     -" <<endl;
		cout << " -------"  <<endl;
}
//Clear Screen Functions
void clearScreen()
{
    system("CLS");
    
}

// BOARD FUNCTIONS 
void initializeBoard(char board[10][10])
{
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 10; j++)
            board[i][j] = '~';
}

void clearBoard(char board[10][10]) 
{
	initializeBoard(board);
}
//This print board was for window terminal, but it was not working properly, so I created a new print board function for the game.
/*void printBoard(char board[10][10], bool hideShips)  
{
    cout << "     0    1    2    3    4    5    6    7    8    9  " << endl;
    cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;
    for(int row = 0; row < 10; row++)
    {
        cout << "  " << row << " ¦";
        
        for (int i = 0; i < 10; i++)
        {
            char cell = board[row][i];
            
            if (cell == 'S')
            {
                setColor(0, 6);
                cout << "  S  ";
                setColor(7, 0);
            }
            else if (cell == 'X')
            {
                setColor(7, 4);
                cout << "  X  ";
                setColor(7, 0);
            }
            else if (cell == 'O')
            {
                setColor(0, 3);
                cout << "  O  ";
                setColor(7, 0);
            }
            else if(cell == 'P')  
            {
                setColor(7, 5);  
                cout << "  P  ";
                setColor(7, 0);
            }
            else
            {
                setColor(7, 1);
                cout << "  ~  ";
                setColor(7, 0);
            }
            
            cout << "¦";
        }
        cout << endl;
        
        if(row < 9)
            cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----¦"<<endl;
    }
    cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;
}*/

void print3Boards(char enemyTracking[10][10], char computerBoard[10][10], char board[10][10], bool hideShips ) 
{
    cout << "''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''" << endl;
    cout << "   ENEMY BOARD                    OPPONENT BOARD                            PLAYER BOARD" << endl;
    cout << "................................................................" << endl;
    
    cout << "  0 1 2 3 4 5 6 7 8 9";
    cout << "\t\t     0    1    2    3    4    5    6    7    8    9  ";
    cout << "\t\t\t          0 1 2 3 4 5 6 7 8 9" << endl;
    
    cout << "\t\t\t\t    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;
    
    for(int row = 0; row < 10; row++)
    {
        cout << row << " ";
        for(int i = 0; i < 10; i++)
        {
            char cell = enemyTracking[row][i];
            if (cell =='X')
                cout << "X ";
            else if (cell =='O')
                cout << "O ";
            else
                cout << ". ";
        } 
        cout << "\t\t"; 
        cout << "  " << row << " |";
        
        for (int i = 0; i < 10; i++)
        {
            char cell = computerBoard[row][i];
            
            if (cell == 'S')
            {
                if( hideShips == true )
                {
                   setColor(7, 1);
                   cout << "  ~  ";
                   setColor(7, 0);	
				}
				else 
				{
					setColor(0, 6);
                    cout << "  S  ";
                    setColor(7, 0 );
				}
            }
            else if (cell == 'X')
            {
                setColor(7, 4);
                cout << "  X  ";
                setColor(7, 0);
            }
            else if (cell == 'O')
            {
                setColor(0, 3);
                cout << "  O  ";
                setColor(7, 0);
            }
            else if(cell == 'P')  
            {
                setColor(7,5 );  
                cout << "  P  ";
                 setColor(7, 0);
} 
            else
            {
                setColor(7, 1);
                cout << "  ~  ";
                setColor(7, 0);
            }
            
            cout << "-----¦";
        }
        cout << "\t\t"; 
        cout << row << " ";
        for(int i = 0; i < 10; i++)
        {
            char cell = board[row][i];
            if (cell == 'X')
                cout << "X ";
            else if (cell == 'O')
                cout << "O ";
            else
                cout << ". ";
        }      
        cout << endl;    
        if(row < 9)
            cout << "\t\t\t            +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----¦" << endl;
    }
    cout << "\t\t\t            +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;
}
void printBoard(char board[10][10], bool hideShips)
{
    cout << "\n     ";
    for (int i = 0; i < 10; i++)
    {
        cout << " " << i << "  ";
    }
    cout << endl;

    cout << "   ";
    for (int i = 0; i < 10; i++)
    {
         cout << "+---";
    }
    cout << "+" << endl;

    for (int row = 0; row < 10; row++)
    {
        cout << " " << row << " ";

        for (int col = 0; col < 10; col++)
        {
            char cell = board[row][col];

            cout << "|";

            if (cell == 'S' && hideShips)
            {
                setColor(WHITE, BLUE);
                cout << " ~ ";
            }
            else if (cell == 'S')
            {
                setColor(BLACK, YELLOW);
                cout << " S ";
            }
            else if (cell == 'X')
            {
                setColor(WHITE, RED);
                cout << " X ";
            }
            else if (cell == 'O')
            {
                setColor(BLACK, CYAN);
                cout << " O ";
            }
            else if (cell == 'P')
            {
                setColor(WHITE, MAGENTA);
                cout << " P ";
            }
            else
            {
                setColor(WHITE, BLUE);
                cout << " ~ ";
            }

            setColor(WHITE, BLACK);
        }

        cout << "|" << endl;

        cout << "   ";
        for (int i = 0; i < 10; i++)
        {
            cout << "+---";
        }
        cout << "+" << endl;
    }
}


bool checkOverlap(char board[10][10], int rows, int cols, int size, int orr)
{   
    if (orr == 0) 
	{  
        for (int i = 0; i < size; i++) 
		{
            if (board[rows][cols + i] != '~') 
			{
                return true;  
            }
        }
    }
    else
	{
        for (int i = 0; i < size; i++) 
		{
            if (board[rows + i][cols] != '~') 
			{
                return true;  
            }
        }
    }
    
    return false;  
}
void shipSunk ( char board [10][10], int rows, int cols)
{
	if ( board[rows][cols] != 'X')
	{
		return ;
	}
	int size = 1;
	for(int i=1; i<6; i++)
	{
		if ( cols+i < 10 && board[rows][cols+i] == 'X')
		{
			size++;
		}
		else
		{
			break;
		}
	}
	for(int i=1; i<6; i++)
	{
		if( cols - i>=0 && board[rows][cols-i] == 'X')
		{
			size++;
		}
		else
		{
			break;
		}
	}
    for(int i=1; i<6; i++)
	{
		if( rows+i < 10 && board[rows+i][cols] == 'X')
		{
			size++;
		}
		else
		{
			break;
		}
	}
	for(int i=1; i<6; i++)
	{
		if( rows- i>= 0 && board[rows-i][cols] == 'X')
		{
			size++;
		}
		else
		{
			break;
		}
	}
	if ( size == 2 || size == 3 || size == 4 || size == 5)
	{
		if ( cols+1 < 10 && board[rows][cols+1] == 'X')
		{
			for( int i=0; i<size; i++)
			{
				if(cols+i-2 < 10 && cols+i-2 >=0)
				{
					board[rows][cols+i-2] = 'P';
				}
			}
		}
		else if ( rows+1 && board[rows+1][cols] == 'X' )
		{
			for ( int i=0; i<size; i++)
			{
				if( rows+i-2 < 10 && rows+i-2 >=0)
				{
					board[rows+i-2][cols] = 'P';
				}
			}
		}
		cout<< "Ship destroyed"<< endl;
	}
}
void setRandomShips(char board[10][10])
{
	int ships[5] = {5,4,3,3,2};
	{
		for(int i=0 ; i<5 ; i++)
		{
			int size= ships[i];
			bool placed= false;
			while(!placed)
			{
				int rows = rand() % 10;
			    int cols = rand() % 10;
			    int orr = rand() % 2;
			    bool valid= true;
			
			    //Horizontal orientation
			    if( orr == 0 )
			  {
				if( cols + size > 10 )
				{
					valid = false;
				}
			  } 
			   //Vertical orientation
		       else 
			  {
				if(rows + size > 10)
				{
					valid = false;
				}
			  }
			  if (valid) 
			 {
                if (checkOverlap(board, rows, cols, size, orr))
				{
                    valid = false;  
                }
             }
			  if(valid)
			{
			    if( orr == 0 )
			  {
				if( cols + size <= 10 )
				{
					for(int j=0 ; j<size ; j++)
					{
						board[rows][cols + j] = 'S';
					}
				}
			  }
			  else 
			 {
				if(rows + size <= 10)
				{
					for(int j=0 ; j<size; j++)
					{
						board[rows+j][cols] = 'S';
					}
				}
			 }
			 placed = true;
		   }
		}
	}
}
}
void computerAttack(char playerBoard[10][10], int &computerScore) 
{
	
    int rows, cols;
    bool valid_attack=false;
    while(!valid_attack)
    {
    	rows=rand() % 10;
    	cols=rand() % 10;
    	if(playerBoard[rows][cols] != 'O' && playerBoard[rows][cols] != 'X')
    	{
    		valid_attack=true;
		}
	}
	cout<<"Computer Attack: " << " " << "rows: " << rows << " " << "cols: " << cols << endl;
	if(playerBoard[rows][cols] == 'S')
	{
		playerBoard[rows][cols] = 'X';
		setColor(WHITE, BLACK);
		cout<<"HIT!" <<endl;
		computerScore+=10;
		shipSunk(playerBoard, rows, cols);  
		cout<<"Computer Score: "<< computerScore << endl;
	}
	else
	{
		playerBoard[rows][cols] = 'O';
		setColor(WHITE, BLACK);
		cout<<"MISS!"<<endl;
		computerScore-=1;
		shipSunk(playerBoard, rows, cols);  
		cout<<"Computer Score: "<<computerScore<<endl;
	}
}

void updateScore(int &score) 
{
    score += 10;
}

void playerAttack(char oppboard[10][10], int &score){

    int r, c;
    while (true) {
        cout << "ROW (0-9) COL (0-9): ";
        cin >> r >> c;

        if (r < 0 || r > 9 || c < 0 || c > 9) {
            cout << "INVALID!\n";
            system("pause");
            continue;
        }
        
        if (oppboard[r][c] == 'X' || oppboard[r][c] == 'O') {
            cout << "TAKEN!\n";
            system("pause");
            continue;
        }

        if (oppboard[r][c] == 'S') {
            cout << "HIT!\n";
            oppboard[r][c] = 'X';
            updateScore(score); 
        } else {
            cout << "MISS.\n";
            oppboard[r][c] = 'O';
            score = score - 1;
        }
        system("pause");
        break;
    }
}

void displayResult(int s1, int s2) {
    clearScreen();
    setColor(14, 0);
    cout << "GAME OVER\n";
    cout << "P1: " << s1 << endl;
    cout << "P2: " << s2 << endl;
    
    if (s1 > s2) cout << "P1 WINS!\n";
    else if (s2 > s1) cout << "P2 WINS!\n";
    else cout << "DRAW!\n";
    
    setColor(7, 0);
    system("pause");
}

void vsComputer(char playerBoard[10][10], char computerBoard[10][10]) 
{
	int score=0;
	int computerScore=0;
	bool gameover = false;
	
	char enemyTracking[10][10];
    initializeBoard(enemyTracking);
	
	cout << "Placing random ships..." << endl;
    setRandomShips(computerBoard);

    cout << "Your Board" << endl;
    printBoard(playerBoard, false);

    cout << "Press any key to start...";
    getch();
    clearScreen(); 
	
	int turn = 1;
	while(!gameover)
	{
		cout << "TURN :" << turn << endl;
		cout<<"....................................................."<< endl;
		cout<<"========Your Turn======="<< endl;
		cout << "Your Score: " << score << " | Computer: " << computerScore << endl;
		cout << "Press any key to start your turn...";
		getch();
		clearScreen();
		
		for(int i = 1; i <= 6; i++)  
		{
			cout << " Your Shot :  " << i << " of 6 ";
			print3Boards(enemyTracking, computerBoard, playerBoard, true);
			playerAttack (computerBoard, score);
			for(int r = 0; r < 10; r++)
            {
                for(int c = 0; c < 10; c++)
                {
                    if(computerBoard[r][c] == 'X') enemyTracking[r][c] = 'X';
                    else if(computerBoard[r][c] == 'O') enemyTracking[r][c] = 'O';
                }
            }
			
			bool computerShipsLeft = false;
			for(int r = 0; r < 10; r++)
			{
				for(int c = 0; c < 10; c++)
				{
					if(computerBoard[r][c] == 'S')
					{
						computerShipsLeft = true;
						break;
					}
				}
				if(computerShipsLeft) break;
			}
			
			if(!computerShipsLeft)
			{
				gameover = true;
				clearScreen();
				print3Boards(enemyTracking, computerBoard, playerBoard, true);
				cout << "========== YOU WIN! =========="<< endl;
				cout << "All computer ships destroyed!"<< endl;;
				cout << "Final Scores ===== You: " << score << " | Computer: " << computerScore << endl;
				cout << "Press any key to continue...";
				getch();
				return;
			}
			
			if(i < 6)
			{
				cout << "\nPress any key for next shot...";
				getch();
				clearScreen();
			}
		}
		
		cout << "TURN : " << turn << endl;
		cout<<"======Computer's Turn======="<< endl;
		cout << "Your Score: " << score << " | Computer: " << computerScore << endl;
		cout << "Press any key for computer to attack...";
         for (int i=1; i<=6; i++)
        {
            cout << "Computer Shot " <<i<< ":" << endl;
            cout<<".........................................................."<< endl;
            computerAttack(playerBoard, computerScore);
            cout<<".........................................................."<< endl;

            cout << "Player Board after shot " << i << ":" << endl;
            print3Boards(enemyTracking, computerBoard, playerBoard, true);

            if (i< 6)
            {
                cout << "Press any key for next shot...";
                getch();
                clearScreen();
            }
        }
		
		bool shipsleft = false;
        for(int r = 0; r < 10; r++)
        {
            for(int c = 0; c < 10; c++)
            {
                if (playerBoard[r][c] == 'S')
                {
                    shipsleft = true;
                    break;
                }
            }
            if(shipsleft) break;
        }
        
        if(!shipsleft)
        {
            gameover = true;
            clearScreen();
            print3Boards(enemyTracking, computerBoard, playerBoard, true);
            cout << "==========COMPUTER WINS!=========="<< endl;
            cout << "All your ships destroyed"<< endl;
            cout << "Final Scores : You: " << score << " | Computer: " << computerScore << endl;
            cout << "Press any key to continue...";
            getch();
            return;
        }
        
        turn++;
        cout << "\n\nPress any key for next turn...";
        getch();
        clearScreen();
    }	
}



void vsPlayer(char b1[10][10], char b2[10][10]) {
    initializeBoard(b1);
    initializeBoard(b2);
    
    int s1 = 0;
    int s2 = 0;
    string n1, n2;

    clearScreen();
    cout << "P1 NAME: "; cin >> n1;
    
    for (int i = 0; i < 5; i++) {
        bool placed = false;
        while (!placed) {
            clearScreen();
            cout << "--- " << n1 << " SETUP ---\n";
            printBoard(b1, false);
            cout << "SHIP " << (i+1) << " SZ: " << ships[i] << endl;
            
            int r, c, d;
            cout << "ROW (0-9): "; cin >> r;
            cout << "COL (0-9): "; cin >> c;
            cout << "DIR (0-HZ, 1-VT): "; cin >> d;

            bool safe = true;
            if (d == 0 && c + ships[i] > 10) safe = false;
            else if (d == 1 && r + ships[i] > 10) safe = false;
            
            if (safe) {
                for (int k = 0; k < ships[i]; k++) {
                    if (d == 0 && b1[r][c+k] == 'S') safe = false;
                    if (d == 1 && b1[r+k][c] == 'S') safe = false;
                }
            }

            if (safe) {
                for (int k = 0; k < ships[i]; k++) {
                    if (d == 0) b1[r][c+k] = 'S';
                    else b1[r+k][c] = 'S';
                }
                placed = true;
            } else {
                cout << "WRONG POS!\n";
                system("pause");
            }
        }
    }

    clearScreen();
    cout << "PASS TO P2...\n";
    system("pause");

    clearScreen();
    cout << "P2 NAME: "; cin >> n2;
    
    for (int i = 0; i < 5; i++) {
        bool placed = false;
        while (!placed) {
            clearScreen();
            cout << "--- " << n2 << " SETUP ---\n";
            printBoard(b2, false);
            cout << "SHIP " << (i+1) << " SZ: " << ships[i] << endl;
            
            int r, c, d;
            cout << "ROW (0-9): "; cin >> r;
            cout << "COL (0-9): "; cin >> c;
            cout << "DIR (0-HZ, 1-VT): "; cin >> d;

            bool safe = true;
            if (d == 0 && c + ships[i] > 10) safe = false;
            else if (d == 1 && r + ships[i] > 10) safe = false;
            
            if (safe) {
                for (int k = 0; k < ships[i]; k++) {
                    if (d == 0 && b2[r][c+k] == 'S') safe = false;
                    if (d == 1 && b2[r+k][c] == 'S') safe = false;
                }
            }

            if (safe) {
                for (int k = 0; k < ships[i]; k++) {
                    if (d == 0) b2[r][c+k] = 'S';
                    else b2[r+k][c] = 'S';
                }
                placed = true;
            } else {
                cout << "WRONG POS!\n";
                system("pause");
            }
        }
    }

    bool run = true;
    int turn = 1;

    while (run) {
        clearScreen();
        if (turn == 1) {
            cout << "TURN: " << n1 << "\n";
            system("pause");
            
            cout << "\nENEMY:\n";
            printBoard(b2, true);
            cout << "\nYOU:\n";
            printBoard(b1, false);

            for (int i = 0; i < 6; i++) {
                cout << "\nSHOT " << (i+1) << "/6:\n";
                playerAttack(b2, s1);

                int left = 0;
                for (int r = 0; r < 10; r++) {
                    for (int c = 0; c < 10; c++) {
                        if (b2[r][c] == 'S') left++;
                    }
                }
                if (left == 0) {
                    displayResult(s1, s2);
                    return;
                }
            }
            turn = 2;
        } else {
            cout << "TURN: " << n2 << "\n";
            system("pause");

            cout << "\nENEMY:\n";
            printBoard(b1, true);
            cout << "\nYOU:\n";
            printBoard(b2, false);

            for (int i = 0; i < 6; i++) {
                cout << "\nSHOT " << (i+1) << "/6:\n";
                playerAttack(b1, s2);

                int left = 0;
                for (int r = 0; r < 10; r++) {
                    for (int c = 0; c < 10; c++) {
                        if (b1[r][c] == 'S') left++;
                    }
                }
                if (left == 0) {
                    displayResult(s1, s2);
                    return;
                }
            }
            turn = 1;
        }
    }
}
void showGameMenu()
{
    setColor(11, 0);
    cout << "=================================\n";
    cout << "        BATTLESHIP GAME\n";
    cout << "=================================\n";
    setColor(7, 0);

    cout << "1. Player vs Player\n";
    cout << "2. Player vs Computer\n";
    cout << "3. Rules\n";
    cout << "4. Exit\n";
    cout << "\nEnter your choice: ";
}
void showRules()
{
    clearScreen();

    setColor(11, 0);
    cout << "========== BATTLESHIP RULES ==========\n\n";
    setColor(7, 0);

    cout << "1. Each player has a 10 x 10 board.\n";
    cout << "2. There are 5 ships of sizes: 5, 4, 3, 3, and 2.\n";
    cout << "3. Ships are placed either horizontally or vertically.\n";
    cout << "4. On each turn, a player gets 6 shots.\n";
    cout << "5. Hit a ship to earn +10 points.\n";
    cout << "6. Miss a shot and lose 1 point.\n";
    cout << "7. 'X' represents a hit.\n";
    cout << "8. 'O' represents a missed shot.\n";
    cout << "9. Destroy all opponent ships to win the game.\n";

    cout << "\nPress any key to return to the menu...";
    getch();
}




// ---------------- MAIN ----------------
int main()
{
    system("title Battleship Game");
    srand(time(0));

    char playerBoard[10][10];
    char computerBoard[10][10];

    int choice;

    do
    {
        clearScreen();
        showGameMenu();
        cin >> choice;

        switch(choice)
        {
        case 1:
            initializeBoard(playerBoard);
            initializeBoard(computerBoard);
            vsPlayer(playerBoard, computerBoard);
            break;

        case 2:
            initializeBoard(playerBoard);
            initializeBoard(computerBoard);
            setRandomShips(playerBoard);
            setRandomShips(computerBoard);
            vsComputer(playerBoard, computerBoard);
            break;

        case 3:
            showRules();
            break;

        case 4:
            cout << "\nThank you for playing Battleship!\n";
            break;

        default:
            cout << "\nInvalid choice! Please try again.\n";
            system("pause");
        }

    } while (choice != 4);

    return 0;
}