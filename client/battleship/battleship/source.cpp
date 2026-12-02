#include "Board.h"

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
}