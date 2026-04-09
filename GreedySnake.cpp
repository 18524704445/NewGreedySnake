#include "controller.h"
#include "snake.h"
#include<windows.h>
#include "startinterface.h"
#include "food.h"
#include <vector>
#include <iostream>
/*
* 先把ui改一改，显示复活食物数量，然后再继续做分数复活。
* 如果要改成网络对战，保留复活食物的功能（或者氪金）。
* 1.增加地图
* 2.添加关卡进度，对于每一关随机选择地图，难度递增
* 3.添加时间
* 4.可以使用分数复活
* （1）复活：在出发蛇死亡后，使蛇传送回出生点实现复活。√
* （2）使用分数复活
*/
/*
* bug:1.如果死亡时碰到的是上下的墙会无法触发复活
* 2.重新开始后的计分面板有问题
*/

int main() {
	/*Food f;
	Snake s;
	f.DrawFood(s);
	Sleep(1000);
	f.DrawBigFood(s);
	Sleep(1000);
	f.DrawReviveFood(s);
	Sleep(1000);
	f.InitFood(s);
	int n = 50;
	std::vector<int>food(n);
	int foodnum = 0;*/
	/*while (true) {
		if (foodnum < n ) {
			f.DrawFood(s);
			foodnum++;
			food.push_back(1);//将食物存放进来
			//去掉Sleep不就一瞬间铺满了吗，在主循环开始前直接调用构造函数铺满
			//Sleep(500);
		}
	}*/
	//Sleep(50000);
	Controller c;
	//c.ReviveMenu();
	//Sleep(5000);
	c.Game();
	return 0;
}
