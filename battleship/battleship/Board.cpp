#include "Board.h"

bool Board::canPlace(int x, int y, int size, bool horizontal) const {
	bool isPlace{ true };
	int dir{ horizontal ? x : y };

	// неверные координаты
	if (x < 0 || y < 0 || size > 4 || size < 1 || x >= BOARD_SIZE || y >= BOARD_SIZE) {
		isPlace = false; 
	}

	// корабль вылазеет за границу
	else if (dir + size > BOARD_SIZE) {
		isPlace = false;
	}

	// уже есть корабль 
	// или рядом уже есть корабль
	else {
		for (int i = 0; i < size && isPlace; ++i) { // каждая клетка корабля
			// выбираем, что двигать: px, if horizontal = true, else py
			int px{ horizontal ? (x + i) : x }; 
			int py{ horizontal ? y : (y + i) }; 

			for (int dx = -1; dx <= 1; ++dx) {
				for (int dy = -1; dy <= 1; ++dy) {
					int nx{ px + dx };
					int ny{ py + dy };

					if (nx >= 0 && nx < BOARD_SIZE && ny >= 0 && ny < BOARD_SIZE) {
						if (grid[ny][nx] == CellState::Ship) {
							isPlace = false;
						}
					}
				}
			}
		}
	}

	return isPlace;
}

bool Board::placeShip(int x, int y, int size, bool horizontal) {
	bool isPlace{ true };

	// Ship shp(size) {};

	if (canPlace(x, y, size, horizontal)) {
		for (int i = 0; i < size; ++i) {
			int cellx{ horizontal ? x + i: x };
			int celly{ horizontal ? y : y + i };

			grid[celly][cellx] = CellState::Ship;
			// добавление палубы в корабль 
			// ..........................
		}
	}
	else {
		isPlace = false;
	}

	// добавление корабля в вектор ships
	// ...............................

	return isPlace;
}
void Board::print() const {
	std::cout << std::setw(4) << ' ';

	for (int i = 0; i < BOARD_SIZE; ++i) {
		std::cout << std::setw(3) << i + 1;
	}
	std::cout << '\n';
	
	for (int i = 0; i < BOARD_SIZE; ++i) {
		std::cout << std::setw(2) << i + 1 << " |";
		for (int j = 0; j < BOARD_SIZE; ++j) {
			char symbol{};
			switch (grid[i][j]) {
				case CellState::Empty:
					symbol = '~';
					break;

				case CellState::Ship:
					symbol = 'S';
					break;

				case CellState::Miss:
					symbol = '.';
					break;

				case CellState::Hit:
					symbol = 'X';
					break;
			}
			std::cout << std::setw(3) << symbol;
		}
		std::cout << " |\n";
	}
	std::cout << '\n';
}
