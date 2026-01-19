#include"startinterface.h"
#include <windows.h>

void StartInterface::PrintFirst() {//蛇从左边出现的过程
	for (auto& point : startsnake) {
		point.Print();//打印蛇身
		Sleep(speed);//控制速度
	}
}
void StartInterface::PrintSecond() {//蛇从左向右的移动过程
	for (int i = 10; i != 40; ++i) {
		/*计算蛇头的下一个位置，并将其压入startsnake中，绘制出来，将蛇尾去掉*/
		int j = (((i - 2) % 8) < 4) ? (15 + (i - 2) % 8) : (21 - (i - 2) % 8);//创造波浪形
		startsnake.emplace_back(Point(i, j));
		startsnake.back().Print();//打印新的头部
		startsnake.front().Clear();//隐藏旧的尾部，视觉清楚
		startsnake.pop_front();//删除旧的尾部，内存释放
		Sleep(speed);
	}
}
void StartInterface::PrintThird() {//蛇在右边消失的过程
	while (!startsnake.empty() || textsnake.back().GetX() < 33) {//蛇还没有完全消失或文字还没有移动到目标位置
		if (!startsnake.empty()) {
			startsnake.front().Clear();
			startsnake.pop_front();
		}
		ClearText();//清除当前位置的文字，更新新的位置
		PrintText();//显示新的位置的文字
		Sleep(speed);
	}
}
void StartInterface::PrintText() {//显示x>0的文字
	for (auto& point : textsnake) {
		if (point.GetX() >= 0) {//文字从左侧(x为负)飞入，只有进入屏幕区域(x>=0)的部分才显示
			point.Print();
		}
	}
}
void StartInterface::ClearText() {
	for (auto& point : textsnake) {
		if (point.GetX() >= 0) {
			point.Clear();
		}
		point.ChangePosition(point.GetX() + 1, point.GetY());
	}
}
void StartInterface::Action() {
	PrintFirst();
	PrintSecond();
	PrintThird();
}
void StartInterface::Printsecondtext() {
    secondtextsnake.emplace_back(Point(7, 14));//S
    secondtextsnake.emplace_back(Point(8, 14));
    secondtextsnake.emplace_back(Point(6, 15));
    secondtextsnake.emplace_back(Point(7, 16));
    secondtextsnake.emplace_back(Point(8, 17));
    secondtextsnake.emplace_back(Point(6, 18));
    secondtextsnake.emplace_back(Point(7, 18));

    secondtextsnake.emplace_back(Point(10, 14));//N
    secondtextsnake.emplace_back(Point(10, 15));
    secondtextsnake.emplace_back(Point(10, 16));
    secondtextsnake.emplace_back(Point(10, 17));
    secondtextsnake.emplace_back(Point(10, 18));
    secondtextsnake.emplace_back(Point(11, 15));
    secondtextsnake.emplace_back(Point(12, 16));
    secondtextsnake.emplace_back(Point(13, 17));
    secondtextsnake.emplace_back(Point(14, 14));
    secondtextsnake.emplace_back(Point(14, 15));
    secondtextsnake.emplace_back(Point(14, 16));
    secondtextsnake.emplace_back(Point(14, 17));
    secondtextsnake.emplace_back(Point(14, 18));

    secondtextsnake.emplace_back(Point(16, 18));//A
    secondtextsnake.emplace_back(Point(17, 17));
    secondtextsnake.emplace_back(Point(18, 16));
    secondtextsnake.emplace_back(Point(19, 15));
    secondtextsnake.emplace_back(Point(19, 16));
    secondtextsnake.emplace_back(Point(20, 14));
    secondtextsnake.emplace_back(Point(20, 16));
    secondtextsnake.emplace_back(Point(21, 15));
    secondtextsnake.emplace_back(Point(21, 16));
    secondtextsnake.emplace_back(Point(23, 16));
    secondtextsnake.emplace_back(Point(23, 17));
    secondtextsnake.emplace_back(Point(24, 18));

    secondtextsnake.emplace_back(Point(26, 14));//K
    secondtextsnake.emplace_back(Point(26, 15));
    secondtextsnake.emplace_back(Point(26, 16));
    secondtextsnake.emplace_back(Point(26, 17));
    secondtextsnake.emplace_back(Point(26, 18));
    secondtextsnake.emplace_back(Point(27, 16));
    secondtextsnake.emplace_back(Point(28, 15));
    secondtextsnake.emplace_back(Point(28, 17));
    secondtextsnake.emplace_back(Point(29, 14));
    secondtextsnake.emplace_back(Point(29, 18));

    secondtextsnake.emplace_back(Point(31, 14));//E
    secondtextsnake.emplace_back(Point(31, 15));
    secondtextsnake.emplace_back(Point(31, 16));
    secondtextsnake.emplace_back(Point(31, 17));
    secondtextsnake.emplace_back(Point(31, 18));
    secondtextsnake.emplace_back(Point(32, 14));
    secondtextsnake.emplace_back(Point(32, 16));
    secondtextsnake.emplace_back(Point(32, 18));
    secondtextsnake.emplace_back(Point(33, 14));
    secondtextsnake.emplace_back(Point(33, 16));
    secondtextsnake.emplace_back(Point(33, 18));
    for (auto& point : secondtextsnake) {
        if (point.GetX() >= 0) {
            point.Print();
        }
    }
}