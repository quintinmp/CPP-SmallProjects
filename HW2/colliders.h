#ifndef COLLIDERS_INCLUDED
#define COLLIDERS_INCLUDED
#include <iostream>
namespace colliders {
class Colliders {
  int x_, y_;
 public:
  Colliders(): x_(0),y_(0) {}
  Colliders(int x, int y) : x_(x), y_(y){}
  int GetX() const {return this->x_;}
  int GetY() const {return this->y_;}
  virtual bool Collides(const Colliders&) const = 0;
  virtual void print(std::ostream& os) const = 0;
};

inline std::ostream& operator<<(std::ostream& os, const Colliders& shape) {
  shape.print(os);
  return os;
}
}  // namespace colliders

#endif