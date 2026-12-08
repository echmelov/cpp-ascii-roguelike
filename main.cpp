#include "player.h"
#include "memory"
#include "map.h"
#include "ui.h"
int main() {
	auto ui = std::make_unique<Ui>();
	auto player = std::make_unique<Player>("serpens");
	auto gameMap = std::make_unique<Map>();

	char input;
	
	while (true) {
		system("cls");
		ui->renderHUD(*player, gameMap->getFloors(), gameMap->getAliveMonstersCount());
		gameMap->display();
		std::cout << "\nMove keys - wasd\n";
		std::cin >> input;
		if (input == 'u' || input == 'U') {
			ui->openUpgradeMenu(*player);
		}
		else {
			gameMap->movePlayer(input, *player);
		}
		if (player->isAlive() == false) {
			std::cout << " You are dead. \n";
			break;
		}
	}


	return 0;
}
