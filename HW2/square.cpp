#include "square.h"

#include <math.h>
using namespace colliders;
using namespace std;

Square::Square() : Square(1) {}  // Default width of 1
Square::Square(double width)
    : Square(0, 0, width) {}  // Constructor chaining to int int double
Square::Square(int x, int y)
    : Square(x, y, 1) {}  // Constructor chaining to int int double
Square::Square(int x, int y, double width)
    : Colliders(x, y), width_(width) {}  // Standard Assignment
double Square::GetWidth() const { return this->width_; }
bool Square::Collides(const Colliders &other) const {
  if (this->GetX() == other.GetX() &&
      this->GetY() ==
          other.GetY())  // If perfectly overlapped automatically collided
    return true;

  double this_left = this->GetX() - this->width_ / 2;
  double this_right = this->GetX() + this->width_ / 2;
  double this_top = this->GetY() + this->width_ / 2;
  double this_bottom = this->GetY() - this->width_ / 2;

  if (const Square *const other_square = dynamic_cast<const Square *const>(&other)) {
      double other_left = other_square->GetX() - other_square->GetWidth() / 2;
      double other_right = other_square->GetX() + other_square->GetWidth() / 2;
      double other_top = other_square->GetY() + other_square->GetWidth() / 2;
      double other_bottom = other_square->GetY() - other_square->GetWidth() / 2;

      return !(this_left >= other_right || this_right <= other_left ||
                 this_top <= other_bottom || this_bottom >= other_top);
  }
  return other.Collides(*this);
}
ostream &operator<<(ostream &out, const Square &c) {
  out << "Square:\n" << "\t(X,Y): (" << c.GetX() << "," << c.GetY() << ")\n";
  out << "\tWidth: " << c.GetWidth() << "\n";
  return out;
}