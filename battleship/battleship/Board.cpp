#include "Board.h"

//bool Board::place_ship(int x, int y, int size, bool horizontal) {
//	bool isPlace{ true };
//
//	if (grid[x][y] == 'S') {
//		isPlace = false;
//	}
//	else {
//		if (horizontal) {
//			for (int i = x + 1; i < x + size && isPlace; ++i) {
//				for (int j = y; j < y + size && isPlace; ++j) {
//					if (grid[i][j] == 'S') {
//						isPlace = false;
//					}
//				}
//			}
//		}
//		else {
//			for (int i = x + 1; i < x + size && isPlace; ++i) {
//				for (int j = y; j < y + size && isPlace; ++j) {
//					if (grid[i][j] == 'S') {
//						isPlace = false;
//					}
//				}
//			}
//		}
//	}
//
//	return isPlace;
//}

void Board::print() {
	for (int i = 0; i < BOARD_SIZE; ++i) {
		for (int j = 0; j < BOARD_SIZE; ++j) {
			std::cout << grid[i][j] << ' ';
		}
		std::cout << '\n';
	}
}
