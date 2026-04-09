#ifndef POINT_H
#define POINT_H

class Point {
public:
	Point() {}
	Point(const int x, const int y) :x(x), y(y) {}
	void Print();//打印点
	void PrintCircular();//打印圆点
	void Clear();//清楚所有点
	void ChangePosition(const int x, const int y);//改变点坐标
	//比较坐标
	bool operator==(const Point& point) { return (point.x == this->x) && (point.y == this->y); }
	int GetX() {//私有成员访问接口
		return this->x;
	}
	int GetY() {
		return this->y;
	}
	int SetPosition(int X,int Y) {
		return this->x = X,this->y=Y;
	}
private:
	int x, y;
};

#endif
