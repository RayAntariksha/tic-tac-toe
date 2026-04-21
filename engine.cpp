#include "board.h"
#include <cstdlib>
#include <random>
#include "engine.h"
#include <string>
std::string flattened[9];

void flat_board() {
    int k = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            flattened[k++] = board[i][j];
        }
    }
}

bool legal_move(int move) {
  int column = (move - 1) % 3;
  int row = (move - 1) / 3;
  if (move > 0 && move < 10 && board[row][column] == " ") {
    return true;
  } else {
    return false;
  }
}

int genrate_random_move() {
  int random_number;
  while (legal_move(random_number) == false) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(1, 9);

    random_number = distrib(gen);
  }
  return random_number;
}

int check_danger() {
  // Checks danger and returns the move which is gonna save it from the danger.
  for (int i = 0; i <= 8; i++) {
    if (flattened[i] == " " && flattened[i - 1] == "X" &&
        flattened[i - 2] == "X") {
      return i + 1;
    }
    if (flattened[i] == " " && flattened[i + 1] == "X" &&
        flattened[i + 2] == "X") {
      return i + 1;
    }
    if (flattened[i] == " " && flattened[i + 6] == "X" &&
        flattened[i + 3] == "X") {
      return i + 1;
    }
    if (flattened[i] == " " && flattened[i - 6] == "X" &&
        flattened[i - 3] == "X") {
      return i + 1;
    }
    if (flattened[i] == " " && flattened[i + 2] == "X" &&
        flattened[i + 4] == "X") {
      return i + 1;
    }
    if (flattened[i] == " " && flattened[i + 4] == "X" &&
        flattened[i + 8] == "X") {
      return i + 1;
    }
    if (flattened[i] == " " && flattened[i - 4] == "X" &&
        flattened[i - 8] == "X") {
      return i + 1;
    }
  }
  return 10;
}

// The main move function
int move() {
  int return_value;
  flat_board();
  if (check_danger() != 10) {
    return_value = check_danger();
  } else {
    return_value = genrate_random_move();

    if (legal_move(return_value) != true) {
      std::exit(EXIT_FAILURE); // Crash the program if there is any fault
    }
  }

  return return_value;
}
