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
* 复活：在出发蛇死亡后，使蛇传送回出生点实现复活。√
*/

int main() {
	Controller c;
	c.Game();
	return 0;
}
