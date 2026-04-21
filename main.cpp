#include <iostream>
#include "board.h"
#include "engine.h"

std::string checkWinner() {
    // Check Rows and Columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != " " && board[i][0] == board[i][1] && board[i][1] == board[i][2]) return board[i][0];
        if (board[0][i] != " " && board[0][i] == board[1][i] && board[1][i] == board[2][i]) return board[0][i];
    }
    // Check Diagonals
    if (board[0][0] != " " && board[0][0] == board[1][1] && board[1][1] == board[2][2]) return board[0][0];
    if (board[0][2] != " " && board[0][2] == board[1][1] && board[1][1] == board[2][0]) return board[0][2];

    return "None"; // No winner yet
}
int whose_turn = 1;
void printboard()
{
    std::cout << " " <<board[0][0] << " │ " << board[0][1] << " │ " << board[0][2] << std::endl;
    std::cout << "───┼───┼───" << std::endl;
    std::cout << " " << board[1][0] << " │ " << board[1][1] << " │ " << board[1][2] << std::endl;
    std::cout << "───┼───┼───" << std::endl;
    std::cout << " " << board[2][0] << " │ " << board[2][1] << " │ " << board[2][2] << std::endl;
}
void execute_input(int input, std::string c)
{
	int column = (input-1)%3;
	int row = (input-1)/3;
    if (board[row][column] == " ") {
        board[row][column] = c;
        whose_turn = (whose_turn == 0) ? 1 : 0; // Switch turns
    }
}
int main()
{
    bool running = true;
    using namespace std;
    while (running)
    {
        printboard();
        if (whose_turn == 1) {
            int input;
        cin >> input;
        execute_input(input, "X");
        }else{
            execute_input(move(), "O");
        }

       	string winner = checkWinner();
       	if (winner != "None") {
       		running = false;
       		cout << "The winner is: " << winner << std::endl;
       	}
    }

    return 0;
}
