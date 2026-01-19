#include "point.h"
#include "tools.h"
#include <Windows.h>
#include <iostream>
#include <stdio.h>

void SetWindowSize(int cols, int lines) {
	system("title 贪吃蛇");
	char cmd[30];//为什么这里设置为30
	sprintf_s(cmd, "mode con cols=%d lines=%d", cols * 2, lines);//一个图形■占两个字符，故宽度乘以2
	system(cmd);
}
void SetCursorPosition(const int x, const int y) {//设置位置
	COORD position;//Windows API中表示坐标的结构体
	position.X = x * 2;
	position.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), position);//SetConsoleCursorPosition：Windows API函数，实际移动光标
}
void SetColor(int colorID) {
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), colorID);
}
void SetBackColor() {
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),//设置背景颜色
		FOREGROUND_BLUE |
		BACKGROUND_BLUE |
		BACKGROUND_GREEN |
		BACKGROUND_RED);
}