#include<iostream>
#include<time.h>
#include<conio.h>
#include<windows.h>
#include <memory>//智能管理指针
#include "controller.h"
#include "tools.h"
#include "map.h"
#include "snake.h"
#include "food.h"
#include "startinterface.h"

void Controller::Start() {
	SetWindowSize(41, 32);
	SetColor(2);
	auto start = std::make_unique<StartInterface>();
	start->Action();//调用开始动画

	SetCursorPosition(13, 26);
	std::cout << "Press any key to start... ";
	SetCursorPosition(13, 27);
	system("pause");//等待按键
}
void Controller::SecondStart() {//蛇死亡后的第二次动画调用
	SetWindowSize(41, 32);
	SetColor(2);
	auto start1 = std::make_unique<StartInterface>();
	start1->Printsecondtext();
}
void  Controller::Select() {
	SetColor(3);
	SetCursorPosition(13, 26);
	std::cout << "                          ";  // 清空之前的提示文字
	SetCursorPosition(13, 27);
	std::cout << "                          ";
	SetCursorPosition(6, 21);
	std::cout << "选择游戏难度";
	SetCursorPosition(6, 22);
	std::cout << "上下键选择，回车确认";
	/*显示难度选项*/
	SetCursorPosition(27, 22);
	SetBackColor();//设置背景颜色，代表选中
	std::cout << "简单模式";
	SetCursorPosition(27, 24);
	SetColor(3);
	std::cout << "普通模式";
	SetCursorPosition(27, 26);
	std::cout << "困难模式";
	SetCursorPosition(27, 28);
	std::cout << "炼狱模式";
	/*键盘输入处理逻辑*/
	int ch = 0;//记录按键的值
	int tmp_key = 1;//当前选中项（1=简单, 2=普通, 3=困难, 4=炼狱）
	bool flag = false;//是否按下回车
	while ((ch = _getch())) {//持续获取键盘输入
		switch (ch) {//这里可以简化处理
		case 72://向上键
			if (tmp_key >= 1) {
				switch (tmp_key) {
				case 1://当前是简单模式，要切换炼狱模式
					SetCursorPosition(27, 28);//给炼狱模式上背景色
					SetBackColor();
					std::cout << "炼狱模式";
					SetCursorPosition(27, 22);//取消简单模式的背景色
					SetColor(3);
					std::cout << "简单模式";
					tmp_key = 4;
					break;
				case 2://当前模式是普通，要切换为简单
					SetCursorPosition(27, 22);//给简单模式上背景色
					SetBackColor();
					std::cout << "简单模式";
					SetCursorPosition(27, 24);//取消普通模式的背景色
					SetColor(3);
					std::cout << "普通模式";
					--tmp_key;
					break;
				case 3://当前模式是困难，要切换为普通
					SetCursorPosition(27, 24);//给普通模式上背景色
					SetBackColor();
					std::cout << "普通模式";
					SetCursorPosition(27, 26);//取消困难模式的背景色
					SetColor(3);
					std::cout << "困难模式";
					--tmp_key;
					break;
				case 4://当前模式是炼狱，要切换为困难
					SetCursorPosition(27, 26);//给困难模式上背景色
					SetBackColor();
					std::cout << "困难模式";
					SetCursorPosition(27, 28);//取消炼狱模式的背景色
					SetColor(3);
					std::cout << "炼狱模式";
					--tmp_key;
					break;
				}
			}
			break;
		case 80://向下键
			if (tmp_key <= 4) {
				switch (tmp_key) {
				case 1://当前模式是简单，要切换普通模式
					SetCursorPosition(27, 24);
					SetBackColor();
					std::cout << "普通模式";
					SetCursorPosition(27, 22);
					SetColor(3);
					std::cout << "简单模式";
					++tmp_key;
					break;
				case 2://当前模式是普通，要切换困难模式
					SetCursorPosition(27, 26);
					SetBackColor();
					std::cout << "困难模式";
					SetCursorPosition(27, 24);
					SetColor(3);
					std::cout << "普通模式";
					++tmp_key;
					break;
				case 3://当前模式是困难，要切换炼狱模式
					SetCursorPosition(27, 28);
					SetBackColor();
					std::cout << "炼狱模式";
					SetCursorPosition(27, 26);
					SetColor(3);
					std::cout << "困难模式";
					++tmp_key;
					break;
				case 4://当前是炼狱模式，要切换简单模式
					SetCursorPosition(27, 22);
					SetBackColor();
					std::cout << "简单模式";
					SetCursorPosition(27, 28);
					SetColor(3);
					std::cout << "炼狱模式";
					tmp_key = 1;
					break;
				}
			}
			break;
		case 13://回车键
			flag = true;
			break;
		}
		if (flag) {
			break;
		}
		SetCursorPosition(0, 31);
	}
	key = tmp_key;
	switch (tmp_key) {
	case 1:
		speed = 135;
		break;
	case 2:
		speed = 100;
		break;
	case 3:
		speed = 60;
		break;
	case 4:
		speed = 30;
		break;
	default:
		break;
	}
}
void Controller::DrawGame() {
	//清空屏幕
	//绘制地图
	system("cls");// Windows系统命令，清空控制台屏幕
	SetColor(3);//设置地图颜色
	auto init_map = std::make_unique<Map>();
	init_map->PrintInitmap();//绘制地图
	//绘制侧边栏信息
	SetColor(3);
	SetCursorPosition(33, 1);
	std::cout << "Greedy Snake";
	SetCursorPosition(34, 2);
	std::cout << "贪吃蛇";
	SetCursorPosition(31, 4);
	std::cout << "难度：";
	SetCursorPosition(36, 5);
	switch (key) {
	case 1:
		std::cout << "简单模式";
		break;
	case 2:
		std::cout << "普通模式";
		break;
	case 3:
		std::cout << "困难模式";
		break;
	case 4:
		std::cout << "炼狱模式";
		break;
	default:
		break;
	}
	SetCursorPosition(31, 9);
	std::cout << "复活机会：";
	SetCursorPosition(37, 9);
	std::cout << "     0";
	SetCursorPosition(31, 7);
	std::cout << "得分：";
	SetCursorPosition(37, 7);
	std::cout << "     0";
	SetCursorPosition(33, 13);
	std::cout << " 方向键移动";
	SetCursorPosition(33, 15);
	std::cout << " ESC键暂停";
}
void Controller::reset(Snake& csnake) {
	for (auto& point : csnake.snake) {
		point.Clear();	
	}
	//截断蛇身，重新生成
	csnake.snake.clear();
	csnake.snake.emplace_back(14, 8);
	csnake.snake.emplace_back(15, 8);
	csnake.snake.emplace_back(16, 8);
	csnake.direction = Snake::Direction::DOWN;
	csnake.Initsnake();
}
int Controller::PlayGame() {
	//初始化游戏对象
	Snake csnake;//初始化蛇
	Food cfood;//初始化食物
	SetColor(6);
	csnake.Initsnake();//绘制蛇
	RewriteReviveItem();
	srand((unsigned)time(NULL));//随机食物种子
	//初始化整个地图食物
	cfood.InitFood(csnake);
	
	while (true) {
		//暂停菜单处理
		if (!csnake.ChangeDirection()) {
			int tmp = Menu();//属于controller.h
			switch (tmp) {
			case 1:
				break;
			case 2://重新开始
				score = 0;
				return 1;
			case 3://退出游戏
				return 2;
			default:
				break;
			}
		}
		normalfoodtype = csnake.GetFood(cfood);
		bigfoodtype = csnake.GetBigFood(cfood);
		revivefoodtype= csnake.GetReviveFood(cfood);
		//退出游戏处理，1重新开始，2退出游戏
		if (normalfoodtype !=-1) {//吃到食物处理
			csnake.Grow();//蛇增长
			UpdateScore(1);//分数加1
			RewriteScore();//重新绘制分数
			cfood.normalfood.erase(cfood.normalfood.begin() + normalfoodtype);
			CountBigFood++;
			if (CountBigFood == 5) {
				cfood.DrawBigFood(csnake);
				CountBigFood = 0;
			}
			else {
				cfood.RandFood(csnake);
			}
			normalfoodtype = -1;
		}
		else {
			csnake.NormalMove();
		}
		if (bigfoodtype!=-1) {//吃到大食物
			csnake.Grow();
			csnake.Grow();//变得更长
			cfood.bigfood.erase(cfood.bigfood.begin() + bigfoodtype);
			bigfoodtype = -1;
			CountReviveFood++;
			if (CountReviveFood == 2) {
				cfood.DrawReviveFood(csnake);
				CountReviveFood = 0;
			}
			UpdateScore(cfood.GetProgressBar() / 5); //分数根据限时食物进度条确定
			RewriteScore();
		}
		if (revivefoodtype!=-1) {//吃到道具食物
			reviveItem++;
			cfood.revivefood.erase(cfood.revivefood.begin() + revivefoodtype);
			revivefoodtype = -1;
			RewriteReviveItem();
			UpdateScore(1);//分数加1
			RewriteScore();
		}
		if (!csnake.OverEdge() || !csnake.Eatself()) {//游戏主循环:没有出界且没有撞到自己
			if (reviveItem > 0) {
				Sleep(500);
				int tmp=ReviveMenu();
				if(tmp==1){
					reset(csnake);
					reviveItem--;
					RewriteReviveItem();
					continue;
				}
				else {
					break;
				}
			}
			else {
				break;
			}
		}
		Sleep(speed);
	}
	
	int tmp = GameOver();//蛇死亡，游戏结束
	switch (tmp) {
	case 1:
		score = 0;
		return 1;
	case 2:
		return 2;
	default:
		return 2;
	}
}
void Controller::UpdateScore(const int& tmp) {//只更新分数，不显示
	score += tmp * 10 * key;//key是难度参数（ 1，2，3，4），tmp是食物权重（普通食物是1，大食物根据公式计算）
}
void Controller::RewriteScore() {//只负责渲染分数
	SetCursorPosition(37, 7);
	SetColor(13);
	int bit = 0;
	int tmp = score;
	while (tmp != 0) {
		++bit;
		tmp /= 10;
	}
	for (int i = 0; i < (6 - bit); ++i) {
		std::cout << " ";
	}
	std::cout << score;
}
void Controller::RewriteReviveItem() {
	SetCursorPosition(37, 9);
	SetColor(14);
	int tmp = reviveItem;
	int bit = 0;
	while (tmp != 0) {
		++bit;
		tmp /= 10;
	}
	for (int i = 0; i < (6 - bit); ++i) {
		std::cout << " ";
	}
	std::cout << reviveItem - 1;
}
int Controller::Menu() {
	SetColor(11);
	SetCursorPosition(32, 19);
	std::cout << "菜单：";
	Sleep(100);
	SetCursorPosition(34, 21);
	SetBackColor();
	std::cout << "继续游戏";
	Sleep(100);
	SetCursorPosition(34, 23);
	SetColor(11);
	std::cout << "重新开始";
	Sleep(100);
	SetCursorPosition(34, 25);
	std::cout << "退出游戏";
	SetCursorPosition(0, 31);
	int ch;
	int tmp_key = 1;
	bool flag = false;
	while (ch = _getch()) {
		switch (ch) {
		case 72://向上
			if (tmp_key >= 1) {
				switch (tmp_key) {
				case 1:
					SetCursorPosition(34, 21);
					SetColor(11);
					std::cout << "继续游戏";
					SetCursorPosition(34, 25);
					SetBackColor();
					std::cout << "退出游戏";
					tmp_key = 3;
					break;
				case 2:
					SetCursorPosition(34, 23);
					SetColor(11);
					std::cout << "重新开始";
					SetCursorPosition(34, 21);
					SetBackColor();
					std::cout << "继续游戏";
					--tmp_key;
					break;
				case 3:
					SetCursorPosition(34, 25);
					SetColor(11);
					std::cout << "退出游戏";
					SetCursorPosition(34, 23);
					SetBackColor();
					std::cout << "重新开始";
					--tmp_key;
					break;
				}
			}
			break;
		case 80:
			if (tmp_key < 4) {
				switch (tmp_key) {
				case 1:
					SetCursorPosition(34, 23);
					SetBackColor();
					std::cout << "重新开始";
					SetCursorPosition(34, 21);
					SetColor(11);
					std::cout << "继续游戏";
					++tmp_key;
					break;
				case 2:
					SetCursorPosition(34, 25);
					SetBackColor();
					std::cout << "退出游戏";
					SetCursorPosition(34, 23);
					SetColor(11);
					std::cout << "重新开始";
					++tmp_key;
					break;
				case 3:
					SetCursorPosition(34, 21);
					SetBackColor();
					std::cout << "继续游戏";
					SetCursorPosition(34, 25);
					SetColor(11);
					std::cout << "退出游戏";
					tmp_key = 1;
					break;
				}
			}
			break;
		case 27:
			tmp_key=1;
			flag = true;
			break;
		case 13:
			flag = true;
			break;
		default:
			break;
		}
		if (flag) {
			break;
		}
		SetCursorPosition(0, 31);
	}
	if (tmp_key == 1) {
		SetCursorPosition(32, 19);
		std::cout << "      ";
		SetCursorPosition(34, 21);
		std::cout << "        ";
		SetCursorPosition(34, 23);
		std::cout << "        ";
		SetCursorPosition(34, 25);
		std::cout << "        ";
	}
	return tmp_key;
}
void Controller::Game() {
	Start();//注释掉出现地图绘制bug是因为坐标系被打乱了
	while (true) {
		SecondStart();
		Select();
		DrawGame();
		int tmp = PlayGame();
		if (tmp == 1) {//重新开始
			system("cls");
			continue;
		}
		else if (tmp == 2) {//退出游戏
			break;
		}
		else {
			break;
		}
	}
}
int Controller::GameOver() {
	Sleep(500);
	SetColor(11);
	/*UI界面部分*/
	SetCursorPosition(10, 8);
	std::cout << "━━━━━━━━━━━━━━━━━━━━━━";
	Sleep(30);
	SetCursorPosition(9, 9);
	std::cout << " ┃               Game Over !!!              ┃";
	Sleep(30);
	SetCursorPosition(9, 10);
	std::cout << " ┃                                          ┃";
	Sleep(30);
	SetCursorPosition(9, 11);
	std::cout << " ┃              很遗憾！你挂了              ┃";
	Sleep(30);
	SetCursorPosition(9, 12);
	std::cout << " ┃                                          ┃";
	Sleep(30);
	SetCursorPosition(9, 13);
	std::cout << " ┃             你的分数为：                 ┃";
	SetCursorPosition(24, 13);
	std::cout << score;
	Sleep(30);
	SetCursorPosition(9, 14);
	std::cout << " ┃                                          ┃";
	Sleep(30);
	SetCursorPosition(9, 15);
	std::cout << " ┃   是否再来一局？                         ┃";
	Sleep(30);
	SetCursorPosition(9, 16);
	std::cout << " ┃                                          ┃";
	Sleep(30);
	SetCursorPosition(9, 17);
	std::cout << " ┃                                          ┃";
	Sleep(30);
	SetCursorPosition(9, 18);
	std::cout << " ┃    嗯，好的        不了，还是学习有意思  ┃";
	Sleep(30);
	SetCursorPosition(9, 19);
	std::cout << " ┃                                          ┃";
	Sleep(30);
	SetCursorPosition(9, 20);
	std::cout << " ┃                                          ┃";
	Sleep(30);
	SetCursorPosition(10, 21);
	std::cout << "━━━━━━━━━━━━━━━━━━━━━━";

	Sleep(100);
	SetCursorPosition(12, 18);
	SetBackColor();
	std::cout << "嗯，好的";
	SetCursorPosition(0, 31);

	/*选择部分*/
	int ch;
	int tmp_key = 1;
	bool flag = false;
	while (ch = _getch()) {
		switch (ch) {
		case 75://left
			if (tmp_key >= 1)
			{
				switch (tmp_key) {
				case 1:
					SetCursorPosition(20, 18);
					SetBackColor();
					std::cout << "不了，还是学习有意思";
					SetCursorPosition(12, 18);
					SetColor(11);
					std::cout << "嗯，好的";
					++tmp_key;
					break;
				case 2:
					SetCursorPosition(12, 18);
					SetBackColor();
					std::cout << "嗯，好的";
					SetCursorPosition(20, 18);
					SetColor(11);
					std::cout << "不了，还是学习有意思";
					--tmp_key;
					break;
				}
			}
			break;
		case 77://RIGHT
			if (tmp_key <= 2)
			{
				switch (tmp_key) {
				case 1:
					SetCursorPosition(20, 18);
					SetBackColor();
					std::cout << "不了，还是学习有意思";
					SetCursorPosition(12, 18);
					SetColor(11);
					std::cout << "嗯，好的";
					++tmp_key;
					break;
				case 2:
					SetCursorPosition(12, 18);
					SetBackColor();
					std::cout << "嗯，好的";
					SetCursorPosition(20, 18);
					SetColor(11);
					std::cout << "不了，还是学习有意思";
					--tmp_key;
					break;
				}
			}
			break;
		case 13:
			flag = true;
			break;
		default:
			break;
		}
		SetCursorPosition(0, 31);
		if (flag) {
			break;
		}
	}
	SetColor(11);
	switch (tmp_key) {
	case 1:
		return 1;
	case 2:
		return 2;
	default:
		return 1;
	}
}
//复活菜单
int Controller::ReviveMenu() {
	Sleep(500);
	SetColor(11);
	/*UI界面部分*/
	SetCursorPosition(10, 8);
	std::cout << "━━━━━━━━━━━━━━━━━━━━━━";
	Sleep(30);
	SetCursorPosition(9, 10);
	std::cout << " ┃                                         ┃";
	Sleep(30);
	SetCursorPosition(9, 11);
	std::cout << " ┃              很遗憾！你挂了             ┃";
	Sleep(30);
	SetCursorPosition(9, 12);
	std::cout << " ┃                                         ┃";
	Sleep(30);
	SetCursorPosition(9, 15);
	std::cout << " ┃          是否选择使用道具复活           ┃";
	Sleep(30);
	SetCursorPosition(9, 16);
	std::cout << " ┃               道具数量:"<<reviveItem<<"                ┃";
	Sleep(30);
	SetCursorPosition(9, 17);
	std::cout << " ┃                                         ┃";
	Sleep(30);
	SetCursorPosition(9, 18);
	std::cout << " ┃    嗯，好的        不了，还是学习有意思 ┃";
	Sleep(30);
	SetCursorPosition(10, 21);
	std::cout << "━━━━━━━━━━━━━━━━━━━━━━";
	/*选择部分*/
	int ch;
	int tmp_key = 1;
	bool flag = false;
	while (ch = _getch()) {
		switch (ch) {
		case 75://left
			if (tmp_key >= 1)
			{
				switch (tmp_key) {
				case 1:
					SetCursorPosition(20, 18);
					SetBackColor();
					std::cout << "不了，还是学习有意思";
					SetCursorPosition(12, 18);
					SetColor(11);
					std::cout << "嗯，好的";
					++tmp_key;
					break;
				case 2:
					SetCursorPosition(12, 18);
					SetBackColor();
					std::cout << "嗯，好的";
					SetCursorPosition(20, 18);
					SetColor(11);
					std::cout << "不了，还是学习有意思";
					--tmp_key;
					break;
				}
			}
			break;
		case 77://RIGHT
			if (tmp_key <= 2)
			{
				switch (tmp_key) {
				case 1:
					SetCursorPosition(20, 18);
					SetBackColor();
					std::cout << "不了，还是学习有意思";
					SetCursorPosition(12, 18);
					SetColor(11);
					std::cout << "嗯，好的";
					++tmp_key;
					break;
				case 2:
					SetCursorPosition(12, 18);
					SetBackColor();
					std::cout << "嗯，好的";
					SetCursorPosition(20, 18);
					SetColor(11);
					std::cout << "不了，还是学习有意思";
					--tmp_key;
					break;
				}
			}
			break;
		case 13://回车键
			flag = true;
			break;
		default:
			break;
		}
		if (flag) {
			break;
		}
	}
	for (int i = 8; i <= 21; ++i) {
		SetCursorPosition(9, i);
		std::cout << "                                            "; // 40个空格
	}
	SetCursorPosition(0, 31);
	return tmp_key;
}