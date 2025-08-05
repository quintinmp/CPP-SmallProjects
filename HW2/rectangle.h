#ifndef RECTANGLE_INCLUDED
#define RECTANGLE_INCLUDED
#include <iostream>

#include "square.h"
namespace colliders{
class Rectangle : public Square {
  double height_;

 public:
  Rectangle();                   // Default constructor
  Rectangle(double, double);       // size constructor
  Rectangle(int, int);           // coordinate constructor
  Rectangle(int, int, double, double);   // Cfull constructor
  double GetHeight() const;   // height Getter
  double GetWidth() const; // width Getter
  bool Collides(const Colliders&) const override; //Method definition for Virtual method Collides
  void print(std::ostream& os) const override {
        os << *this;
    }
};
}
std::ostream& operator<<(std::ostream&, const colliders::Rectangle&);

#endif