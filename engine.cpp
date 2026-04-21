#include "board.h"
#include <cstdlib>
#include <iostream>
#include <ostream>
#include <random>
#include <string>
#include <cstdlib>
std::string flattened[9];

void flat_board()
{
  int k = 0;
  for (int i = 0; i < 3; i++)
  {
    for (int j = 0; j < 3; j++)
    {
      flattened[k++] = board[i][j];
    }
  }
}
int check_danger()
{
  // Checks if there is any 2-in-a-row marks and returns the empty space next to
  // it
  for (int i = 0; i <= 9; i++)
  {
    if (flattened[i] == flattened[i + 1] && flattened[i + 2] == " " &&
        flattened[i] != " ")
    {
      return i + 3;
    }
  }
  return 10;
}

bool legal_move(int move)
{
  if (move > 0 && move < 10 && flattened[move] != "X" &&
      flattened[move] != "O")
  {
    return true;
  }
  else
  {
    return false;
  }
}

int genrate_random_move(){
    int random_number;
    while (legal_move(random_number) == false)
    {
      std::random_device rd;
      std::mt19937 gen(rd());
      std::uniform_int_distribution<> distrib(1, 9);

      random_number = distrib(gen);
    }
    return random_number;
}

// The main move function
int move()
{
  std::cout << "AI is thinking..." << std::endl;
  int return_value;
  flat_board();
  std::cout << "2D board array: [";
  for (std::string x : flattened)
  {
    std::cout << x << ",";
  }
  std::cout << "]\n";

  if (check_danger() != 10)
  {

    if (legal_move(check_danger()) == true)
    {
      return_value = check_danger();
    }
    else {
        std::cout << "There is a danger on the board. But no legal move to block it." << std::endl;
    }
  }
  else
  {

    return_value = genrate_random_move();
  }
  std::cout << "AI move: " << return_value << std::endl;
  std::cout << "Move legality: " << (legal_move(return_value) ? "LEGAL" : "ILLIGAL") << std::endl;
  if (legal_move(return_value) != true) {
      std::exit(EXIT_FAILURE); // Crash the program if there is any fault
  }

  return return_value;
}
