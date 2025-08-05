#include "game_of_life.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;
//@author QUINTIN PAVILONIS

GOL::game_of_life::game_of_life(string filename) {
  // Create a file input using the user's input
  fstream file_in(filename);
  if (!file_in) {
    // File not found
    throw(runtime_error("File " + filename + " not found. Please check spelling and directory of file"));
  }
  if (!(file_in >> this->width_)) {
    // Invalid file format
    throw(runtime_error("Invalid file format. Width_ must be single integer on first line, currently width_ = " + width_));
  }
  // Pre Load "Current" with the "dead_cell" character as a square table
  this->current_.resize(this->width_ * this->width_, '-');
  this->generations_ = 0;
  string line;
  getline(file_in, line);
  // For all rows in the file
  for (int row = 0; row < this->width_; ++row) {
    getline(file_in, line);
    // For all Columns in the row
    for (int col = 0; col < this->width_; ++col) {
      if(line[col] == '*') {
        size_t index = row * this->width_ + col;
        this->current_[index] = '*';
      }
    }
  }
}

namespace GOL {
  void game_of_life::NextGen() {
    std::string next_gen_string(this->current_.length(), '-');
    for(size_t index = 0; index < this->current_.length(); ++index) {
      int living_neighbors = LivingNeighbors(index);
      if (LivingCellCheck(index)) {
        //alive
        if (living_neighbors == 2 || living_neighbors == 3) {
          next_gen_string[index] = '*';
        } // dead
      } else {
          if (living_neighbors == 3) {
            next_gen_string[index] = '*';
          }
      }
    }
    //swap strings
      this->current_ = next_gen_string;
      this->generations_++;
  } 

  void game_of_life::NextNGen(size_t n) {
    for (size_t index = 0; index < n; ++index) {
      NextGen();
    }
  }

  int game_of_life::GetGenerations() const{
    return this->generations_;
  }

  bool game_of_life::LivingCellCheck(size_t index) const{
    return this->current_[index] == '*';
  }

  int game_of_life::LivingNeighbors(size_t index) const {
    int alive_neighbors = 0;
    int x = index % width_;
    int y = index / width_;
    for (int i = -1; i<= 1; ++i) {
      for(int j = -1; j <= 1; ++j) {
        if (i == 0 && j == 0) continue;
          int nx = (x + j + width_) % width_;
          int ny = (y + i + width_) % width_;
          size_t neighborIndex = ny * width_ + nx;

          if (current_[neighborIndex] == '*') {
            ++alive_neighbors;
          }
        }
      }
      return alive_neighbors;
    }

  ostream &operator<<(ostream &os, const game_of_life &game) {
    os << "Generation: " << game.GetGenerations() << std::endl;
    for(size_t index = 0; index < game.current_.length(); ++index) {
      os << game.current_[index];
      if((index + 1) % game.width_ == 0) {
        os << std::endl;
      }
    }
    return os;
  }
}



