#ifndef SQUARE_INCLUDED
#define SQUARE_INCLUDED
#include <iostream>

#include "colliders.h"
namespace colliders{
class Square : public Colliders {
  double width_;

 public:
  Square();                   // Default constructor
  Square(double); // Widtht Constructor
  Square(int, int); // cetnroid constructor
  Square(int, int, double); // full constructor
  double GetWidth() const; // return width
  bool Collides(const Colliders&) const override; //Method definition for Virtual method Collides
  void print(std::ostream& os) const override {
        os << *this;
    }
};
}
std::ostream& operator<<(std::ostream&, const colliders::Square&);

#endif