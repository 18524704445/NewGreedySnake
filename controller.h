#ifndef CONTROLLER_H
#define CONTROLLER_H
#include"snake.h"

class Controller
{
public:
    Controller() : speed(200), key(1), score(0) {}
    void Start();
    void Select();
    void DrawGame();
    int PlayGame();
    void reset(Snake&);//复活函数
    void UpdateScore(const int&);
    void RewriteScore();
    void RewriteReviveItem();//渲染特殊食物数量
    int Menu();
    void Game();
    int GameOver();
    void SecondStart();//蛇死亡后的第二次动画调用
    int ReviveMenu();//复活时的菜单选择
private:
    int speed;
    int key;
    int score;
    int reviveItem = 1;//复活食物
    int normalfoodtype = -1;
    int bigfoodtype = -1;
    int revivefoodtype = -1;
    int CountBigFood = 0;//大食物保底计数器
    int CountReviveFood = 0;//道具保底计数器
    //int ReviveScore = 0;
};
#endif // CONTROLLER_H