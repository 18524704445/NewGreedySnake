#include<iostream>
#include<conio.h>
#include"tools.h"
#include"snake.h"
#include"food.h"

void Snake::Initsnake() {//初始化蛇
	for (auto& point : snake) {
		point.PrintCircular();
	}
}
//改进代码的方式，重构移动逻辑
void Snake::Grow() {//增长逻辑，在头部添加新位置，删除尾部
	switch (direction) {
	case Direction::UP:
		snake.emplace_back(Point(snake.back().GetX(), snake.back().GetY() - 1));//链式调用
		break;
	case Direction::DOWN:
		snake.emplace_back(Point(snake.back().GetX(), snake.back().GetY() + 1));
		break;
	case Direction::LEFT:
		snake.emplace_back(Point(snake.back().GetX() - 1, snake.back().GetY()));
		break;
	case Direction::RIGHT:
		snake.emplace_back(Point(snake.back().GetX() + 1, snake.back().GetY()));
		break;
	default:
		break;
	}
	SetColor(14);
	snake.back().PrintCircular();
}
void Snake::NormalMove() {//移动函数
	Grow();
	snake.front().Clear();
	snake.pop_front();
}
bool Snake::OverEdge() {//边界检测
	return snake.back().GetX() < 30 &&
		   snake.back().GetX() > 1  &&
		   snake.back().GetY() < 30 &&
		   snake.back().GetY() > 1;
}
bool Snake::Eatself() {//如果整条蛇中与蛇头不相同的坐标不等于蛇长，则意味着蛇头碰撞到自身
	//函数通过统计与蛇头不相同的节点数量来判断是否撞到自己。
	std::deque<Point>::size_type cnt = 1;//初始计数为1
	Point* head = new Point(snake.back().GetX(), snake.back().GetY());//取出蛇头坐标
	for (auto& point : snake) {
		if (!(point == *head)) {// 如果当前节点 ≠ 蛇头
			++cnt;//计数+1
		}
		else {
			break;// 遇到蛇头，停止计数
		}
	}
	delete head;
	if (cnt == snake.size()) {
		return true;//每吃到自己
	}
	else {
		return false;//吃到自己
	}
}
bool Snake::ChangeDirection() {
	char ch;
	if (_kbhit()) {
		ch = _getch();
		switch (ch) {
		case -32:
			ch = _getch();
			switch (ch) {
			case 72:
				if (direction != Direction::DOWN) {
					direction = Direction::UP;
					break;
				}
			case 80:
				if (direction != Direction::UP) {
					direction = Direction::DOWN;
					break;
				}
			case 75:
				if (direction != Direction::RIGHT) {
					direction = Direction::LEFT;
					break;
				}
			case 77:
				if (direction != Direction::LEFT) {
					direction = Direction::RIGHT;
					break;
				}
			default:
				break;
			}
			return true;
		case 27://esc暂停处理
			return false;
		default:
			return true;
		}
	}
	return true;
}
int Snake::GetFood(const Food& cfood) { // 只做检测，不做处理
	for (size_t i = 0; i < cfood.normalfood.size(); i++) {
		if (snake.back() == cfood.normalfood[i]) {
			return i;
		}
	}
	return -1;
}

int Snake::GetBigFood(Food& cfood) {// 做检测和食物状态重置，但也不处理蛇身增长
	for (size_t i = 0; i < cfood.bigfood.size(); i++) {
		if (snake.back() == cfood.bigfood[i]) {
			return i;
		}
	}
	return -1;
}
int Snake::GetReviveFood(Food& cfood) {//做检测和食物状态重置，以然不处理蛇身增长以及道具的使用
	for (size_t i = 0; i < cfood.revivefood.size(); i++) {
		if (snake.back() == cfood.revivefood[i]) {
			return i;
		}
	}
	return -1;
}
