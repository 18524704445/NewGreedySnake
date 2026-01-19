#include "map.h"
#include <Windows.h>

void Map::PrintInitmap() {
	for (auto& point : initmap) {
		point.Print();
		Sleep(10);
	}
}