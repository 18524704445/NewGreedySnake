#ifndef MAP_H
#define MAP_H
#include <vector>
#include "point.h"
class Map {
public:
    Map() {//构造函数
        for (int x = 1; x <= 30; ++x) {//上边界，y=1，x从1到30
            initmap.emplace_back(Point(x, 1));
        }
        for (int y = 1; y <= 30; ++y) {//右边界，x=30，y从1到30
            initmap.emplace_back(Point(30, y));
        }
        for (int x =30; x >= 1; --x) {//下边界，y=30，x从1到30
            initmap.emplace_back(Point(x, 30));
        }
        for (int y = 30; y >= 1; --y) {//左边界，x=1，y从1到30
            initmap.emplace_back(Point(1, y));
        }
    }
    void PrintInitmap();
private:
    std::vector<Point> initmap;

};
#endif