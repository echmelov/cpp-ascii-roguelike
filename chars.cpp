#include "chars.h"
#include <iostream>

Chars::Chars(char z, int startX, int startY) : znak(z), x(startX), y(startY), picked(false) {};
int Chars::getX() { return x; }
int Chars::getY() { return y; }
char Chars::getSymbol() { return znak;  }
bool Chars::isPicked() { return picked; }
void Chars::pickUp() { picked = true; }
