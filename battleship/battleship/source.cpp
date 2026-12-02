#include <iostream>
#include "Board.h"
#include "Ship.h"

using namespace std;

int main() {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	setlocale(LC_ALL, "RU");
	Board MyBoard;
	MyBoard.print();
	// cout << MyBoard.canPlace(9, 8, 2, false); // private 
	MyBoard.placeShip(1, 1, 2, true);
	MyBoard.placeShip(1, 5, 4, false);
	MyBoard.print();
	// MyBoard.placeShip(2, 1, 2, true);
	// test transfer


	Ship myShip(4);
	myShip.print();
	myShip.addCell(1, 1);
	myShip.addCell(1, 2);
	myShip.addCell(1, 3);
	myShip.addCell(1, 4);
	myShip.print();
}