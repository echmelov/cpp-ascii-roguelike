#pragma once
#include <vector>
#include "player.h"
#include "monster.h"
#include "chars.h"
#include "ui.h"

class Map {
private:
	int playerX;
	int playerY;
	std::vector<Monster> monsters;
	std::vector<Chars> chars;
	std::vector<std::vector<bool>> explored;
	std::vector<std::vector<char>> grid;
	bool isCellFree(int x, int y);
	int stairsX;
	int stairsY;
	int floors = 1;
	void moveMonsters(Player& player);
public:
	Map();
	void display();
	void movePlayer(char move, Player& player);
	void generate(int width, int height);
	int getFloors() const;
	int getAliveMonstersCount() const;
};