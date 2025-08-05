#ifndef CIRCLE_INCLUDED
#define CIRCLE_INCLUDED
#include <iostream>

#include "colliders.h"
namespace colliders{
class Circle : public Colliders {
  double radius_;

 public:
  Circle();                   // Default constructor
  Circle(double);             // Radius Constructor
  Circle(int, int);           // Centroid Constructor
  Circle(int, int, double);   // Centroid and Radius Constructor
  double GetRadius() const;   // Radius Getter
  bool Collides(const Colliders&) const override; //Method definition for Virtual method Collides
  void print(std::ostream& os) const override {
        os << *this;
    }
};
}
std::ostream& operator<<(std::ostream&, const colliders::Circle&);

#endif