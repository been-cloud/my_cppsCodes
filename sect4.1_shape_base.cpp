#include <iostream>
#include <cmath>

/* 以下宏定义二选一，
 * 分别为不使用继承的老设计和使用继承的代码重用设计
 */
#define OLD_APPROACH
//#define USE_INHERIT

using namespace std;

class Point2D {
    double x, y;
public:
    Point2D(double x = 0.0, double y = 0.0) {
        this->x = x;
        this->y = y;
    }

    ~Point2D() {}

    void Move(double x, double y) {
        this->x += x;
        this->y += y;
    }

    void print() const {
        /* 课件未展示本函数的设计，仅作为测试用
         * 要逐渐形成自己设计测试的能力
         */
        cout << '(' << this->x << "," << this->y << ')';
    }
};

#ifdef OLD_APPROACH

class Rectangle {
    Point2D c;
    double w, h;
public:
    Rectangle(const Point2D &c, double w = 0.0, double h = 0.0) : c(c) {
        this->w = w;
        this->h = h;
    }

    ~Rectangle() {}

    void Move(double x, double y) {
        this->c.Move(x, y);
    }

    void print() const {
        /* 课件未展示本函数的设计，仅作为测试用
         * 要逐渐形成自己设计测试的能力
         */
        cout << "Rectangle: ";
        this->c.print();
        cout << ", w = " << this->w << ", h = " << this->h << endl;
    }
};

class CTriangle {
    Point2D c;
    double w, h;
    /* w和h在等腰三角形中也可以分别表示底边长和高
     * 于是导致除了类名，均与Rectangle类一模一样，代码冗余。
     */
public:
    CTriangle(const Point2D &c, double w = 0.0, double h = 0.0) : c(c) {
        this->w = w;
        this->h = h;
    }

    ~CTriangle() {}

    void Move(double x, double y) {
        this->c.Move(x, y);
    }

    void print() const {
        /* 课件未展示本函数的设计，仅作为测试用
         * 要逐渐形成自己设计测试的能力
         */
        cout << "CTriangle: ";
        this->c.print();
        cout << ", w = " << this->w << ", h = " << this->h << endl;
    }
};

class Circle {
    Point2D c;
    double r;
    /* 圆类的设计也与上述两个类高度重复，也是代码冗余
     */
public:
    Circle(const Point2D &c, double r = 0.0) : c(c) {
        this->r = r;
    }

    ~Circle() {}

    void Move(double x, double y) {
        this->c.Move(x, y);
    }

    void print() const {
        /* 课件未展示本函数的设计，仅作为测试用
         * 要逐渐形成自己设计测试的能力
         */
        cout << "Circle: ";
        this->c.print();
        cout << ", r = " << this->r << endl;
    }
};
#endif // OLD_APPROACH

#ifdef USE_INHERIT
class Shape {
protected:
    Point2D c; // 注意细节，这里设计为保护，是伏笔

public:
    Shape(const Point2D &c) : c(c) {}

    ~Shape() {}

    void Move(double x, double y) {
        this->c.Move(x, y);
    }
};

class Rectangle : public Shape {
    /* 从 Shape 基类继承来了 Point2D c，所以不需要重新声明 */
    double w, h;
public:
    Rectangle(const Point2D &c, double w = 0.0, double h = 0.0) : Shape(c) {
        this->w = w;
        this->h = h;
    }
    /* void Move(double, double) 函数已从 Shape 基类继承，无需重新定义 */

    void print() const {
        cout << "Rectangle: ";
        this->c.print();
        cout << ", w = " << this->w << ", h = " << this->h << endl;
    }
};

class CTriangle : public Shape {
    double w, h;
public:
    CTriangle(const Point2D &c, double w = 0.0, double h = 0.0) : Shape(c) {
        this->w = w;
        this->h = h;
    }

    void print() const {
        cout << "CTriangle: ";
        this->c.print();
        cout << ", w = " << this->w << ", h = " << this->h << endl;
    }
};

class Circle : public Shape {
protected:
    double r; // 注意细节，这里也是保护
public:
    Circle(const Point2D &c, double r = 0.0) : Shape(c) {
        this->r = r;
    }

    /* 新增一个计算面积的函数 */
    double Area() const {
        /* 有的同学可能会疑问为什么pi不用静态常成员
         * 用静态常成员是更好的设计，但不是此处的重点
         * 这里重点是搞清继承时的覆盖
         */
        return acos(-1) * r * r;
    }

    void print() const {
        /* 看到这里有没有觉得print函数好像也很冗余，这是下一章要解决的问题 */
        cout << "Circle: ";
        this->c.print();
        cout << ", r = " << this->r << endl;
    }
};

class Ellipse : public Circle {
    double r2; // 椭圆只比圆多一维半径
public:
    Ellipse( // 同一行过长时可以换行分别写变量，根据自己的习惯即可
        const Point2D &c,
        double r = 0.0,
        double r2 = 0.0
    ) : Circle(c, r) {
        this->r2 = r2;
    }

    /* 覆盖 Circle 圆类的 Area() 成员（成员重定义） */
    double Area() const {
        return acos(-1) * r * r2;
    }
};

#endif // USE_INHERIT

int main() {
    /* 设计一些没有在课件上出现的简单测试 */
    Rectangle r(Point2D(2.3, 3.4), 3, 4);
    r.print();
    r.Move(-1, -1);
    r.print();

    CTriangle ct(Point2D(1.2, 2.3), 6, 8);
    ct.print();
    ct.Move(1.8, 0.7);
    ct.print();

#ifdef OLD_APPROACH
    Circle c(Point2D(0.0, 0.0), 1);
    c.print();
    c.Move(10, -1);
    c.print();
#endif // OLD_APPROACH

#ifdef USE_INHERIT
    Circle c(Point2D(1, 1), 1);
    Ellipse e(Point2D(0, 0), 1, 2);
    cout << c.Area() << ' ' << e.Area();

#endif // USE_INHERIT

    return 0;
}
