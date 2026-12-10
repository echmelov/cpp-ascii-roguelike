#include "player.h"
#include <iostream>

Player::Player(std::string n) : hp(100) ,maxHp(150), gold(0), damage(30){
	name = n;
}
void Player::showStats() {
	std::cout << "Health points: " << hp << '\n';	
	std::cout << "Gold: " << gold << '\n';
}
bool Player::isAlive() {
	if (hp > 0) {
		return true;
	}	
	else{
		return false;
	}
}
void Player::takeDamage(int damage) {
	std::cout << name << " took " << damage << " damage. \n";
	hp = hp - damage;
	showStats();
}
void Player::heal(int amount){
	hp = amount + hp;
	if (hp > maxHp) {
		hp = maxHp;
	}
}
void Player::addGold(int amount) {
	gold = gold + amount;
}
int Player::getHp() const { return hp; }
int Player::getMaxHp() const { return maxHp; }
bool Player::spendGold(int amount)  {
	if (gold < amount) {
		return false;
	}
	else {
		gold = gold - amount;
		return true;
	}
	
}
void Player::upgradeWeapon(int amount) {
	damage = damage + amount;
}
void Player::plusMaxHp(int amount) {
	maxHp = maxHp + amount;
}
int Player::getDamageDeal() const {
	return damage;
}
int Player::getGold() const {
	return gold;
}