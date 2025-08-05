#ifndef GAME_OF_LIFE_H_DEFINED
#define GAME_OF_LIFE_H_DEFINED
#include <iostream>
#include <string>
//@author QUINTIN PAVILONIS
namespace GOL {
class game_of_life {
  // Insert Data Member Variables here
  /***
   * int width_, this integer stores the value for the width and height
   * of the game table
   * int generations_, this integer stores how many times NextGen() has been called
   * std::string current_, this string stores the current grid which is file input upon program start
   */
  int width_;
  int generations_ = 0;
  std::string current_;

 public:
  // No need to include a doxygen comment for a deleted ctor
  game_of_life() = delete;
  // TODO Write Doxygen comment for this constructor,
  // Look at the implementation in game_of_life.cpp for reference
  /**
   * game_of_life constructor
   * @param filename this is the input file for first generation
  */
  game_of_life(std::string filename);
  //TODO Define the Remaining Methods of Game of Life here
  void NextGen();
  void NextNGen(size_t n);
  int GetGenerations() const;
  bool LivingCellCheck(size_t index)const;
  void SetNextCellStatus();
  int LivingNeighbors(size_t index) const;
  //NOTE: Nothing needed for a friend statement
  friend std::ostream &operator<<(std::ostream &os, const game_of_life &game);
};
//TODO Write a Doxygen comment for your output operator function
/**
 * output stream
 * @param os this is the output stream to write to
 * @param game this is the game object to output
 */
std::ostream &operator<<(std::ostream &os, const game_of_life &game);
}

#endif