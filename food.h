#ifndef FOOD_H
#define FOOD_H
#include"snake.h"
#include<iostream>
#include<vector>
class Snake;
class Controller;
//开局40:8:2的食物比
//普通食物被吃掉有概率生成大食物或者道具食物
//有保底，比如5个普通食物必然生成大食物，俩个大食物必然生成道具食物
class Food
{
public:
	Food() :cnt(0), flash_flag(), big_flag(), x(0), y(0), big_x(0), big_y(0), progress_bar(0) {};
	//构造函数，总直接初始化所有成员变量
	Point SetFoodPosistion(Snake&);
	void DrawFood(Snake&);//绘制食物
	void InitFood(Snake&);//绘制初始地图食物
	void RandFood(Snake&);//概率生成特殊食物
	void DrawBigFood(Snake&);//绘制大型食物
	void DrawReviveFood(Snake&);//绘制道具食物
	int GetCnt();//获取计数器值
	void FlashBigFood();//闪烁大型食物
	int GetBigFlag();//获取大型食物标志
	int GetProgressBar();//获取进度条
	int GetReviveFlag();//获取道具食物标志
private:
	//int Initnum = 50;
	int CountFood = 50;
	int CountBigFood = 0;//大食物保底计数器
	int CountReviveFood = 0;//道具保底计数器
	std::vector<Point>normalfood;
	std::vector<Point>bigfood;
	std::vector<Point>revivefood;
	int cnt;//计数器
	int bigcnt;//大食物计数器
	bool flash_flag;//食物闪烁标志
	bool big_flag;//大型食物标志
	bool pro_flash_flag;//道具食物标志
	bool pro_flag;//道具闪烁
	int x, y;//普通食物坐标
	int big_x, big_y;//大型食物坐标
	int property_x,property_y;//道具食物坐标
	int progress_bar;//进度条
	friend class Snake;
	friend class Controller;
};
#endif
