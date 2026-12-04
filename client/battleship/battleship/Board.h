#pragma once

#include <vector>
#include <iostream>
#include <iomanip>
#include <windows.h>
#include "Ship.h"

enum class CellState {
	Empty,
	Ship,
	Miss,
	Hit
};

enum class ShootResult {
	Miss,
	Hit,
	Kill,
	AlreadyShot,
	OutOfBounds
};

const int BOARD_SIZE{ 10 };

class Board {
	std::vector<std::vector<CellState>> grid;
	std::vector<Ship> ships;

	bool canPlace(int x, int y, int size, bool horizontal) const;
	Ship* findShip(int x, int y);
public:
	Board() : grid(BOARD_SIZE, std::vector<CellState>(BOARD_SIZE, CellState::Empty)) {};

	bool placeShip(int x, int y, int size, bool horizontal);
	void print() const;
	ShootResult shoot(int x, int y);
};