#include "rectangle.h"

#include <math.h>
using namespace colliders;
using namespace std;

Rectangle::Rectangle() : Square(1), height_(1) {}  // Default width of 1
Rectangle::Rectangle(double width, double height)
    : Square(width), height_(height) {}  // Constructor chaining to int int double
Rectangle::Rectangle(int x, int y)
    : Square(x, y, 1), height_(1) {}  // Constructor chaining to int int double
Rectangle::Rectangle(int x, int y, double width, double height)
    : Square(x, y, width), height_ (height) {}  // Standard Assignment
double Rectangle::GetHeight() const { return this->height_; }
double Rectangle::GetWidth() const { return Square::GetWidth();}
bool Rectangle::Collides(const Colliders &other) const {
  if (this->GetX() == other.GetX() &&
      this->GetY() ==
          other.GetY())  // If perfectly overlapped automatically collided
    return true;
  if (const Rectangle *const target = dynamic_cast<const Rectangle *const>(&other)) {
    double this_left = this->GetX() - this->GetWidth() / 2;
    double this_right = this->GetX() + this->GetWidth() / 2;
    double this_top = this->GetY() + this->GetHeight() / 2;
    double this_bottom = this->GetY() - this->GetHeight() / 2;

    double target_left = target->GetX() - target->GetWidth() / 2;
    double target_right = target->GetX() + target->GetWidth() / 2;
    double target_top = target->GetY() + target->GetHeight() / 2;
    double target_bottom = target->GetY() - target->GetHeight() / 2;

    return !(this_left >= target_right || this_right <= target_left ||
             this_top <= target_bottom || this_bottom >= target_top);
    } else {
        return other.Collides(*this);
    }
}
ostream &operator<<(ostream &out, const Rectangle &c) {
  out << "Rectangle:\n" << "\t(X,Y): (" << c.GetX() << "," << c.GetY() << ")\n";
  out << "\tWidth: " << c.GetWidth() << "\n";
  out << "\tHeight: " << c.GetHeight() << "\n";
  return out;
}