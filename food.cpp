#include<iostream>
#include <cstdlib>
#include"food.h"
#include"tools.h"

void Food::DrawFood(Snake& csnake)//绘制食物
{
    Point p = SetFoodPosistion(csnake);
    normalfood.emplace_back(p);
    x = p.GetX();
    y = p.GetY();
    SetCursorPosition(x, y);
    SetColor(13);
    std::cout << "★";
}
Point Food::SetFoodPosistion(Snake& csnake) {
    /*利用rand函数获得坐标，并将其范围限制在2-29内，即在地图内，如果获得的坐标与蛇身重叠，则重新获取。
      同时每5颗食物就出现一颗限时食物*/
    while (true) {//循环检测直到找到有效的生成位置
        int tmp_x = rand() % 30;
        int tmp_y = rand() % 30;
        if (tmp_x < 2)tmp_x += 3;
        if (tmp_y < 2)tmp_y += 3;
        bool flag = false;
        Point p(tmp_x, tmp_y);
        for (auto& point : csnake.snake) {//csnake是Snake的对象，snake是csnake的成员
            if ((point.GetX() == tmp_x && point.GetY() == tmp_y) || (tmp_x == big_x && tmp_y == big_y)) {
                //比较和蛇身位置以及大型食物位置的坐标
                flag = true;
                break;
            }
        }
        for (auto& point : normalfood) {
            if (p == point) {
                flag = true;
                break;
            }
        }
        for (auto& point : bigfood) {
            if (p == point) {
                flag = true;
                break;
            }
        }
        for (auto& point : revivefood) {
            if (p == point) {
                flag = true;
                break;
            }
        }
        if (flag) {
            continue;
        }
        else {
            return p;
        }
        
    }
}
//初始化整个地图的食物，铺满地图
void Food::InitFood(Snake& snake) {
    //system("cls");
    for (int i = 0; i < CountFood; i++) {
        DrawFood(snake);
    }
    for (int i = 0; i < 8; i++) {
        DrawBigFood(snake);
    }
    for (int i = 0; i < 2; i++) {
        DrawReviveFood(snake);
    }
}
//把保底生成放到概率生成的前面，先检查，后生成
void Food::RandFood(Snake& snake) {
    int tmp = rand() % 100;
    if (tmp < 2) {
        DrawReviveFood(snake);
    }
    else if (tmp < 5) {
        DrawBigFood(snake);
        CountReviveFood++;
    }
    else {
        DrawFood(snake);
        CountBigFood++;
    }
}
void Food::DrawBigFood(Snake& csnake) {
    Point p = SetFoodPosistion(csnake);
    bigfood.emplace_back(p);
    big_x = p.GetX();
    big_y = p.GetY();
    SetCursorPosition(big_x, big_y);
    SetColor(18);
    std::cout << "■"; 
}
void Food::DrawReviveFood(Snake& csnake) {
    Point p = SetFoodPosistion(csnake);
    revivefood.emplace_back(p);
    property_x = p.GetX();
    property_y = p.GetY();
    SetCursorPosition(property_x, property_y);
    SetColor(16);
    std::cout << "♥";
}
int Food::GetCnt() {
    return cnt;
}
void Food::FlashBigFood() {//交替显示和隐藏食物，在游戏实现逻辑循环调用闪烁函数，实现闪烁效果
    SetCursorPosition(big_x, big_y);
    SetColor(18);
    if (flash_flag) {
        std::cout << " ";//隐藏食物
        flash_flag = false;
    }
    else {
        std::cout << "■";//显示食物
        flash_flag = true;
    }
    SetCursorPosition(26, 0);
    SetColor(11);
    for (int i = 42; i >= progress_bar; --i) {
        std::cout << "\b \b";//\b是回退一个字格，空格擦除字符，\b再次回退
    }
    --progress_bar;
    if (progress_bar == 0) {
        SetCursorPosition(big_x, big_y);
        std::cout << "  ";
        flash_flag = false;
        big_x = 0;
        big_y = 0;
    }
}

int Food::GetBigFlag() {
    return big_flag;
}
int Food::GetReviveFlag() {
    return pro_flag;
}
int Food::GetProgressBar() {
    return progress_bar;
}
