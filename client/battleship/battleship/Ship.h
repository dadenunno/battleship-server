#pragma once

#include <iostream>
#include <vector>

class Ship
{
	int size;
	int hits;
	std::vector<std::pair<int, int>> cells;

public:
	Ship(int Size) : size(Size), hits(0) {}

	int getSize();
	int getHits();

	void takeHit();
	void addCell(int x, int y);
	bool isSunk() const;
	bool containsCell(int x, int y) const;

	void print() const;
};