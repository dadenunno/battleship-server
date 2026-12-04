#include "Ship.h"


int Ship::getSize()
{
	return size;
}
int Ship::getHits()
{
	return hits;
}

void Ship::takeHit()
{
	++hits;
}

//добавление клетки корабля
void Ship::addCell(int x, int y)
{
	cells.push_back({ x, y });
}
//проверка на потопленность
bool Ship::isSunk() const
{
	return hits == size;
}
//проверка наличия клетки в корабле
bool Ship::containsCell(int x, int y) const
{
	bool isFind{};
	for (const std::pair<int, int>& i : cells)
		if (i.first == x && i.second == y)
			isFind = true;
	return isFind;
}

void Ship::print() const 
{
	std::cout << "Корабль размером " << size << " | Попаданий: " << hits;
	if (isSunk()) 
		std::cout << " ПОТОПЛЕН";
	std::cout << "\n";

	std::cout << "Клетки: ";
	for (const std::pair<int,int>& i : cells)
		std::cout << "(" << i.first << "," << i.second << ") ";
	std::cout << "\n";
}