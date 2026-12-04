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

Ship* Board::findShip(int x, int y) {
	Ship* result{};
	for (int i = 0; i < ships.size() && !result; ++i) {
		if (ships[i].containsCell(x,y)) {
			result = &ships[i];
		}
	}
	return result;
}

bool Board::placeShip(int x, int y, int size, bool horizontal) {
	bool isPlace{ true };

	Ship shp{ size };

	if (canPlace(x, y, size, horizontal)) {
		for (int i = 0; i < size; ++i) {
			int cellx{ horizontal ? x + i: x };
			int celly{ horizontal ? y : y + i };

			grid[celly][cellx] = CellState::Ship;
			shp.addCell(cellx, celly);
		}
		ships.push_back(shp);
	}
	else {
		isPlace = false;
	}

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

ShootResult Board::shoot(int x, int y) {
	ShootResult shootresult{};

	if (x < 0 || y < 0 || x >= BOARD_SIZE || y >= BOARD_SIZE) {
		shootresult = ShootResult::OutOfBounds;
	}
	else {
		switch (grid[y][x]) {
		case CellState::Empty:
			shootresult = ShootResult::Miss;
			grid[y][x] = CellState::Miss;
			break;

		case CellState::Miss:
			shootresult = ShootResult::AlreadyShot;
			break;

		case CellState::Hit:
			shootresult = ShootResult::AlreadyShot;
			break;

		case CellState::Ship:
			shootresult = ShootResult::Hit;
			grid[y][x] = CellState::Hit;

			// Находит корабль, по которому нанесли урон
			Ship* curr{ findShip(x, y) };
			// Проверяем, утонул ли он
			if (curr) {
				curr->takeHit();
				if (curr->isSunk()) {
					shootresult = ShootResult::Kill;
				}	
			}

			break;
		}
	}

	return shootresult;
}
