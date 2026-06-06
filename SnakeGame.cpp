//Authored by ZaifSenpai
//github repository: https://github.com/ZaifSenpai/SnakeGameInCpp.git

#include "Snake.h" // Snake queue class
#include "GameEngine.h"
#include <iostream>
using namespace std;

//2023041005 Jeon Wonjae
//replaced latin characters to default alphabet characters to run without problems

int main() {
	
	GameEngine ge;

	ge.run();

	cout << "Game Over.\n\n";

	return 0;
}
