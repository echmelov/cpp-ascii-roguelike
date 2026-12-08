#pragma once
#include <iostream>

class Chars {
private:
	char znak;
	int x;
	int y;
	bool picked;
public:
	Chars(char z, int startX, int startY);
	int getX();
	int getY();
	char getSymbol();
	bool isPicked();
	void pickUp();
};