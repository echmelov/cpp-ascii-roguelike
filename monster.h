#pragma once
#include <iostream>
#include <string>
#include "player.h"

class Monster {
private:
	std::string name;
	char symb;
	int hp;
	int damage;
	int x;
	int y;
public:
	Monster(std::string n, char sym, int d, int h, int startX, int startY);
	void takeDamage(int amount);
	int getDamage();
	char getSymbol();
	void setPosition(int newX, int newY);
	int getX();
	int getY();
	bool isAlive() const;
};