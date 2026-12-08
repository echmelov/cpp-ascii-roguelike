#include <iostream>
#include "ui.h"

void Ui::renderHUD(const Player& player, int floor, int aliveMonsters) {
	int bars = (player.getHp() * 10) / (player.getMaxHp());
    std::cout << "========================================\n";
    std::cout << " Floor: " << floor << " | Enemies left: " << aliveMonsters << '\n';
    std::cout << " HP: [";
    for (int i = 0; i < 10; i++) {
        if (i < bars) std::cout << '#';
        else std::cout << '-';
    }
    std::cout << "] " << player.getHp() << "/" << player.getMaxHp() << '\n';
    std::cout << " ATK: " << player.getDamageDeal() << " | Gold: " << player.getGold() << "$\n";
    std::cout << "========================================\n";
}
void Ui::openUpgradeMenu(Player& player) {
    while(true){
        char choice;
        system("cls");
        std::cout << "Upgrade menu\n ";
        std::cout << "Gold: " << player.getGold() << " | Max hp: " << player.getMaxHp() << " | Current hp: " << player.getHp() << '\n';
        std::cout << "What do you want to do?\n";
        std::cout << "[1] Upgrade dmg (+ 5 ATK) - 50 $\n";
        std::cout << "[2] Upgrade max hp (+25 max hp) - 50$\n";
        std::cout << "[3] Health potion (+50 hp) - 30$\n";
        std::cout << "[0] Continue game\n";
        std::cin >> choice;
        if (choice == '0') {
            break;
        }
        else if (choice == '1') {
            if (player.spendGold(50)) {
                std::cout << "[+]Damage up + 5\n";
                player.upgradeWeapon(5);
        }
            else {
                std::cout << "Not enough gold.\n ";
            }
        }
        else if (choice == '2') {
            if (player.spendGold(50)) {
                std::cout << "[+]Max hp up + 25\n";
                player.plusMaxHp(25);
            }
            else {
                std::cout << "Not enough gold.\n ";
            }
        }
        else if (choice == '3') {
            if (player.spendGold(30)) {
                std::cout << "[+]Health potion (+50 hp)\n";
                player.heal(50);
            }
            else {
                std::cout << "Not enough gold.\n ";
            }
            
        }
        else {
            std::cout << "Invalid choice.";
        }
        system("pause");
    }

}