#include "monster.h"
#include "iostream"

Monster::Monster(std::string n, char sym, int d, int h, int startX, int startY)
    : name(n), symb (sym), damage(d), hp(h), x(startX), y(startY) {}

void Monster::takeDamage(int amount) {
    hp -= amount;
    std::cout << "[!] " << name << " taken " << amount << " damage! (HP left: " << hp << ")\n";
}
int Monster::getDamage() { return damage; }
char Monster::getSymbol() { return symb; }
void Monster::setPosition(int newX, int newY) {
    x = newX;
    y = newY;
}
int Monster::getX() { return x; }
int Monster::getY() { return y; }
bool Monster::isAlive() const { return hp > 0; }