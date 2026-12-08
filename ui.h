#pragma once
#include <iostream>
#include "player.h"
#include "monster.h"
#include "map.h"
class Ui {
public:
	void renderHUD(const Player& player, int floor, int aliveMonsters);
	void openUpgradeMenu(Player& player);
	
};