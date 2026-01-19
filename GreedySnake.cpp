#include "controller.h"
#include "snake.h"
#include<windows.h>
#include "startinterface.h"
/*对此游戏的一些添加模块
* 1.去除碰撞墙体的设定
* 2.添加电脑蛇竞争
*/
int main() {
	Controller c;
	c.Game();
	return 0;
}
