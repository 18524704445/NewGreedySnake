#include<iostream>
#include <cstdlib>
#include"food.h"
#include"tools.h"

void Food::DrawFood(Snake& csnake)//绘制食物
{
    /*利用rand函数获得坐标，并将其范围限制在2-29内，即在地图内，如果获得的坐标与蛇身重叠，则重新获取。
      同时每5颗食物就出现一颗限时食物*/
    while (true) {//循环检测直到找到有效的生成位置
        int tmp_x = rand() % 30;
        int tmp_y = rand() % 30;
        if (tmp_x < 2)tmp_x += 2;
        if (tmp_y < 2)tmp_y += 2;
        bool flag = false;
        for (auto& point : csnake.snake) {//csnake是Snake的对象，snake是csnake的成员
            if ((point.GetX() == tmp_x && point.GetY() == tmp_y) || (tmp_x == big_x && tmp_y == big_y)) {
                //比较和蛇身位置以及大型食物位置的坐标
                flag = true;
                break;
            }
        }
        if (flag) {
            continue;
           }
        //位置合适，生成食物
        x = tmp_x;
        y = tmp_y;
        SetCursorPosition(x, y);
        SetColor(13);
        std::cout << "★";
        ++cnt;
        cnt %= 5;
        //每生产5给普通食物生成一个大型食物
        if (cnt == 0) {
            DrawBigFood(csnake);
        }
        break;
    }
}
void Food::DrawBigFood(Snake& csnake) {
    //大型食物生成，但是限时
    SetCursorPosition(5, 0);
    SetColor(13);
    std::cout << "------------------------------------------";
    progress_bar = 42;
    while (true) {
        int tmp_x = rand() % 30;
        int tmp_y = rand() % 30;
        if (tmp_x < 2)tmp_x += 4;
        if (tmp_y < 2)tmp_y += 4;
        bool flag = false;
        for (auto& point : csnake.snake) {
            if (point.GetX() == tmp_x && point.GetY() == tmp_y || tmp_x == x && tmp_y == y) {
                flag = true;
                break;
            }
        }
        if (flag) {
            continue;
        }
        big_x = tmp_x;
        big_y = tmp_y;
        SetCursorPosition(big_x, big_y);
        SetColor(18);
        std::cout << "■";
        big_flag = true;
        flash_flag = true;
        ++bigcnt;
        bigcnt %= 2;
        if (bigcnt == 0) {
            DrawProperty(csnake);
        }
        break;
    }
}
void Food::DrawProperty(Snake& csnake) {
    SetCursorPosition(5, 0);
    SetColor(12);
    std::cout << "------------------------------------------";
    progress_bar = 42;
    bool flag = false;
    while (true) {
        int tmp_x = rand() % 30;
        int tmp_y = rand() % 30;
        for (auto& point : csnake.snake) {
            if (point.GetX() == tmp_x && point.GetY() == tmp_y || tmp_x == x && tmp_y == y) {
                flag = true;
                break;
            }
        }
        if (flag) {
            continue;
        }
        property_x = tmp_x;
        property_y = tmp_y;
        SetCursorPosition(property_x, property_y);
        SetColor(16);
        std::cout << "♥";
        pro_flag = true;
        pro_flash_flag = true;
        break;
    }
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
/*void Food::Flashproperty() {
    SetCursorPosition(property_x, property_y);
    SetColor(18);
    if (pro_flash_flag) {
        std::cout << " ";//隐藏食物
        flash_flag = false;
    }
    else {
        std::cout << "★";//显示食物
        flash_flag = true;
    }
    SetCursorPosition(26, 0);
    SetColor(11);
    for (int i = 42; i >= progress_bar; --i) {
        std::cout << "\b \b";//\b是回退一个字格，空格擦除字符，\b再次回退
    }
    --progress_bar;
    if (progress_bar == 0) {
        SetCursorPosition(property_x, property_y);
        std::cout << "  ";
        pro_flash_flag = false;
        property_x = 0;
        property_y = 0;
    }
}*/
int Food::GetBigFlag() {
    return big_flag;
}
int Food::GetProperty() {
    return pro_flag;
}
int Food::GetProgressBar() {
    return progress_bar;
}
