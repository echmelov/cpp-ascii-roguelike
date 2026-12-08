#include "map.h"
#include <iostream>
#include <random>
#include <ctime>

Map::Map() : playerX(1), playerY(1) {
    generate(25, 15);
}
int Map::getFloors() const {
    return floors ;
}
int Map::getAliveMonstersCount() const {
    int count = 0;
    for (auto& m : monsters) {
        if(m.isAlive())
        {
            count++;
        }
    }
    return count;
    
}
bool Map::isCellFree(int x, int y) {
    if (playerX == x && playerY == y) return false;
    if (stairsX == x && stairsY == y) return false;
    if (grid[y][x] == '#') return false;
    for (auto& m : monsters) {
        if (m.isAlive() && m.getX() == x && m.getY() == y) return false;
    }
    for (auto& c : chars) {
        if (!c.isPicked() && c.getX() == x && c.getY() == y) return false;
    }

    return true;
}

void Map::generate(int width, int height) {
    stairsX = -1; stairsY = -1;
    monsters.clear();
    chars.clear();
    grid.assign(height, std::vector<char>(width, '#'));
    explored.assign(height, std::vector<bool>(width, false));


    std::mt19937 gen(static_cast<unsigned int>(std::time(nullptr)));
    std::uniform_int_distribution<> dirDist(0, 3);
    std::uniform_int_distribution<> chanceDist(1, 100);
    int diggerX = width / 2;
    int diggerY = height / 2;
    playerX = diggerX;
    playerY = diggerY;
    grid[diggerY][diggerX] = '.';
    for (int i = 0; i < 400; i++)
    {
        int dir = dirDist(gen);
        if (dir == 0 && diggerY > 1) diggerY--;             
        else if (dir == 1 && diggerY < height - 2) diggerY++; 
        else if (dir == 2 && diggerX > 1) diggerX--;          
        else if (dir == 3 && diggerX < width - 2) diggerX++;  
        grid[diggerY][diggerX] = '.';
        if (i > 0 && i % 40 == 0 && isCellFree(diggerX, diggerY)) {
                int roll = chanceDist(gen);
                if (roll < 30) {
                    monsters.push_back(Monster("Orc", 'o', 25, 50, diggerX, diggerY));
                }
                else if (roll < 65) {
                    monsters.push_back(Monster("Goblin", 'g', 15, 20, diggerX, diggerY));
                }
                else if (roll > 85) {
                    chars.push_back(Chars('$', diggerX, diggerY));
                }
                else {
                    chars.push_back(Chars('+', diggerX, diggerY));
                
            }
        }
        
    }
    if (isCellFree(diggerX, diggerY)) {
        stairsX = diggerX;
        stairsY = diggerY;
    }
}

void Map::display() {

    for (int y = 0; y < grid.size(); y++) {
        for (int x = 0; x < grid[y].size(); x++) {
            int dx = x - playerX;
            int dy = y - playerY;
            int distSq = dx * dx + dy * dy;
            bool isVisible = (distSq <= 25);
            if (isVisible) {
                explored[y][x] = true;
                bool drawn = false;
                for (auto& m : monsters) {
                    if (m.isAlive() && m.getX() == x && m.getY() == y) {
                        std::cout << m.getSymbol() << ' ';
                        drawn = true;
                        break;
                    }
                }
                if (drawn) continue;
                for (auto& c : chars) {
                    if (!c.isPicked() && c.getX() == x && c.getY() == y) {
                        std::cout << c.getSymbol() << ' ';;
                        drawn = true;
                        break;
                    }
                }
                if (drawn) continue;
            }
            if (!explored[y][x]) {
                std::cout << "  ";
                continue;
            }

            if (playerX == x && playerY == y) {
                std::cout << "@ ";
                continue;
            }
            if (stairsX == x && stairsY == y) {
                std::cout << "> ";
                continue;
            }
            std::cout << grid[y][x] << ' ';
            
        }
        std::cout << '\n';
    }
}

 

void Map::movePlayer(char move, Player& player) {
    
    int nextX = playerX;
    int nextY = playerY;
    if (move == 'w') nextY--;
    else if (move == 's') nextY++;
    else if (move == 'a') nextX--;
    else if (move == 'd') nextX++;
    
    else return;
    if (nextY < 0 || nextY >= grid.size() || nextX < 0 || nextX >= grid[0].size() || grid[nextY][nextX] == '#') return;
    for (auto& m : monsters) {
        if (m.isAlive() && m.getX() == nextX && m.getY() == nextY) {
            std::cout << "[!] You encountered a monster!\n";
            player.takeDamage(m.getDamage());
            m.takeDamage(20);
            system("pause");
            return; 
        }
    }
    playerX = nextX;
    playerY = nextY;
    if (playerX == stairsX && playerY == stairsY) {
        floors++;
        generate(25, 15);
        system("pause");
        return;
    }
    
    

    for (auto& c : chars) {
        if (!c.isPicked() && c.getX() == playerX && c.getY() == playerY) {
            if (c.getSymbol() == '$') {
                player.addGold(25);
                std::cout << "+25 $\n";
           }
            else if (c.getSymbol() == '+') {
                player.heal(25);
                std::cout << "+25 hp\n";
            }
            c.pickUp();
            player.showStats();
            system("pause");
        }
    }
    moveMonsters(player);
}
void Map::moveMonsters(Player& player) {
    int x;
    int y;
    for (auto& m : monsters) {
        x = m.getX();
        y = m.getY();
        int nextX = m.getX();
        int nextY = m.getY();
        int dx = x - playerX;
        int dy = y - playerY;

        int distSq = dx * dx + dy * dy;

        if (!m.isAlive() || distSq > 9) {
            continue;
        }
        if (m.getX() < playerX) nextX++;
        else if (m.getX() > playerX) nextX--;
        else if (m.getY() < playerY) nextY++;
        else if (m.getY() > playerY) nextY--;

        if (nextX == playerX && nextY == playerY) {
            player.takeDamage(m.getDamage());
            m.takeDamage(player.getDamageDeal());
            system("pause");
            continue;
        }

        if (grid[nextY][nextX] == '#')
        {
            continue;
        }
        bool occupied = false;
        for (auto& other : monsters) {
            if (other.isAlive() && other.getX() == nextX && other.getY() == nextY) {
                occupied = true;
                break;
            }
        }
        if (occupied) continue;

        m.setPosition(nextX, nextY);
    }
    
}
