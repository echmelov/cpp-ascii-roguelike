#pragma once
#include <iostream> 
#include <string>

class Player {
private:
	std::string name;
	int hp;
	int maxHp;
	int gold;
	int damage;
public: 
	Player(std::string n);
	void takeDamage(int damage);
	void showStats();
	bool isAlive();
	void heal(int amount);
	void addGold(int amount);
	int getHp() const;
	int getMaxHp() const;
	int getDamageDeal() const;
	int getGold() const;
	bool spendGold(int amount);
	void upgradeWeapon(int amount);
	void plusMaxHp(int amount);

};