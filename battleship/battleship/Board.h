#pragma once

#include <vector>
#include <iostream>

const int BOARD_SIZE{ 10 };

class Board {
	std::vector<std::vector<char>> grid{};

public:
	Board() : grid(BOARD_SIZE, std::vector<char>(BOARD_SIZE, '~')) {};
	
	bool place_ship(int x, int y, int size, bool horizontal);

	void print();

	~Board();
};