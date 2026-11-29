#include "Board.h"

using namespace std;

int main() {
	Board MyBoard;
	MyBoard.print();
	cout << MyBoard.place_ship(1, 1, 2, true);
}