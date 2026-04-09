#ifndef SNAKE_H
#define SNAKE_H
#include "point.h"
#include<deque>
#include"food.h"
// Snake 包含 deque，deque 包含 Point
class Food;
class Snake {
public:
    enum Direction { UP, DOWN, LEFT, RIGHT };
    //直接创建枚举类型，提高代码可读性
    Snake() {//大Snake是构造函数
        snake.emplace_back(14, 8);//这里的小snake是私有成员双端队列
        snake.emplace_back(15, 8);
        snake.emplace_back(16, 8);
        direction = Direction::DOWN;
    }
    void Initsnake();
    void Grow();//增长函数
    void NormalMove();//普通移动函数
    bool OverEdge();//边界检测函数
    bool Eatself();//触碰到自身函数
    bool ChangeDirection();//方向改变函数
    int GetFood(const Food&);//吃到食物的判定函数
    int GetBigFood(Food&);//吃到大型食物的判定函数
    int GetReviveFood(Food&);//吃到道具食物的判定函数
private:
    std::deque<Point>snake;
    Direction direction;
    friend class Food;
    friend class Controller;
};

#endif
