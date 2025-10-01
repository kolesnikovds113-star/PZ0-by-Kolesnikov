#include "structs.h"
#include <cmath>
#include <iostream>

using namespace std;

const double EPSILON = 1e-5;

// Сравнение вещественных чисел
bool areEqual(double a, double b) {
    return fabs(a - b) < EPSILON;
}

// Расстояние между двумя точками
double distance(const Point& firstPoint, const Point& secondPoint) {
    return sqrt(pow(firstPoint.x - secondPoint.x, 2) + pow(firstPoint.y - secondPoint.y, 2));
}

// === Работа с точками ===
Point readPoint() {
    Point userPoint;
    cout << "x y: ";
    cin >> userPoint.x >> userPoint.y;
    return userPoint;
}

void printPoint(const Point& userPoint) {
    cout << "(" << userPoint.x << ", " << userPoint.y << ")";
}

// === Работа с кругами ===
Circle readCircle() {
    Circle userCircle;
    cout << "Центр круга: ";
    cin >> userCircle.center.x >> userCircle.center.y;
    cout << "Радиус круга: ";
    cin >> userCircle.radius;
    return userCircle;
}

void printCircle(const Circle& userCircle) {
    cout << "Круг: центр ";
    printPoint(userCircle.center);
    cout << ", радиус = " << userCircle.radius;
}

double circleCircumference(const Circle& userCircle) {
    return 2 * M_PI * userCircle.radius;
}

double circleArea(const Circle& userCircle) {
    return M_PI * userCircle.radius * userCircle.radius;
}

// === Работа с квадратами ===
Square readSquare() {
    Square userSquare;
    cout << "Левый верхний угол квадрата: ";
    cin >> userSquare.topLeft.x >> userSquare.topLeft.y;
    cout << "Длина стороны квадрата: ";
    cin >> userSquare.side;
    return userSquare;
}

void printSquare(const Square& userSquare) {
    cout << "Квадрат: левый верхний угол ";
    printPoint(userSquare.topLeft);
    cout << ", сторона = " << userSquare.side;
}

double squarePerimeter(const Square& userSquare) {
    return 4 * userSquare.side;
}

double squareArea(const Square& userSquare) {
    return userSquare.side * userSquare.side;
}

// === Принадлежность точки фигурам ===
bool isPointInCircle(const Point& testPoint, const Circle& testCircle) {
    return distance(testPoint, testCircle.center) < testCircle.radius - EPSILON;
}

bool isPointInSquare(const Point& testPoint, const Square& testSquare) {
    return (testPoint.x > testSquare.topLeft.x + EPSILON) && 
           (testPoint.x < testSquare.topLeft.x + testSquare.side - EPSILON) &&
           (testPoint.y < testSquare.topLeft.y - EPSILON) && 
           (testPoint.y > testSquare.topLeft.y - testSquare.side + EPSILON);
}

bool isPointOnCircle(const Point& testPoint, const Circle& testCircle) {
    return fabs(distance(testPoint, testCircle.center) - testCircle.radius) < EPSILON;
}

bool isPointOnSquare(const Point& testPoint, const Square& testSquare) {
    bool onLeft   = areEqual(testPoint.x, testSquare.topLeft.x) && 
                    (testPoint.y <= testSquare.topLeft.y) && 
                    (testPoint.y >= testSquare.topLeft.y - testSquare.side);
    bool onRight  = areEqual(testPoint.x, testSquare.topLeft.x + testSquare.side) && 
                    (testPoint.y <= testSquare.topLeft.y) && 
                    (testPoint.y >= testSquare.topLeft.y - testSquare.side);
    bool onTop    = areEqual(testPoint.y, testSquare.topLeft.y) && 
                    (testPoint.x >= testSquare.topLeft.x) && 
                    (testPoint.x <= testSquare.topLeft.x + testSquare.side);
    bool onBottom = areEqual(testPoint.y, testSquare.topLeft.y - testSquare.side) && 
                    (testPoint.x >= testSquare.topLeft.x) && 
                    (testPoint.x <= testSquare.topLeft.x + testSquare.side);
    return onLeft || onRight || onTop || onBottom;
}

// === Пересечения фигур ===
bool circlesIntersect(const Circle& circleA, const Circle& circleB) {
    double dist = distance(circleA.center, circleB.center);
    return dist < circleA.radius + circleB.radius + EPSILON && 
           dist > fabs(circleA.radius - circleB.radius) - EPSILON;
}

bool squaresIntersect(const Square& squareA, const Square& squareB) {
    bool noOverlap = (squareA.topLeft.x + squareA.side < squareB.topLeft.x - EPSILON) ||
                     (squareB.topLeft.x + squareB.side < squareA.topLeft.x - EPSILON) ||
                     (squareA.topLeft.y - squareA.side > squareB.topLeft.y + EPSILON) ||
                     (squareB.topLeft.y - squareB.side > squareA.topLeft.y + EPSILON);
    return !noOverlap;
}

bool circleSquareIntersect(const Circle& testCircle, const Square& testSquare) {
    Point corners[4] = {
        testSquare.topLeft,
        {testSquare.topLeft.x + testSquare.side, testSquare.topLeft.y},
        {testSquare.topLeft.x + testSquare.side, testSquare.topLeft.y - testSquare.side},
        {testSquare.topLeft.x, testSquare.topLeft.y - testSquare.side}
    };
    if (isPointInSquare(testCircle.center, testSquare)) return true;

    for (int i = 0; i < 4; i++) {
        Point p1 = corners[i];
        Point p2 = corners[(i + 1) % 4];
        double dx = p2.x - p1.x;
        double dy = p2.y - p1.y;
        double fx = p1.x - testCircle.center.x;
        double fy = p1.y - testCircle.center.y;
        double a = dx * dx + dy * dy;
        double b = 2 * (fx * dx + fy * dy);
        double c_val = fx * fx + fy * fy - testCircle.radius * testCircle.radius;
        double discriminant = b * b - 4 * a * c_val;

        if (discriminant >= -EPSILON) {
            discriminant = max(0.0, discriminant);
            double t1 = (-b - sqrt(discriminant)) / (2 * a);
            double t2 = (-b + sqrt(discriminant)) / (2 * a);

            if ((t1 >= -EPSILON && t1 <= 1.0 + EPSILON) || 
                (t2 >= -EPSILON && t2 <= 1.0 + EPSILON)) {
                return true;
            }
        }
    }
    return false;
}

// === Вложенность фигур ===
bool isCircleInCircle(const Circle& innerCircle, const Circle& outerCircle) {
    double dist = distance(innerCircle.center, outerCircle.center);
    return dist + innerCircle.radius < outerCircle.radius + EPSILON;
}

bool isSquareInSquare(const Square& innerSquare, const Square& outerSquare) {
    return (innerSquare.topLeft.x >= outerSquare.topLeft.x - EPSILON) &&
           (innerSquare.topLeft.x + innerSquare.side <= outerSquare.topLeft.x + outerSquare.side + EPSILON) &&
           (innerSquare.topLeft.y <= outerSquare.topLeft.y + EPSILON) &&
           (innerSquare.topLeft.y - innerSquare.side >= outerSquare.topLeft.y - outerSquare.side - EPSILON);
}

bool isSquareInCircle(const Square& testSquare, const Circle& testCircle) {
    Point corners[4] = {
        testSquare.topLeft,
        {testSquare.topLeft.x + testSquare.side, testSquare.topLeft.y},
        {testSquare.topLeft.x + testSquare.side, testSquare.topLeft.y - testSquare.side},
        {testSquare.topLeft.x, testSquare.topLeft.y - testSquare.side}
    };
    for (int i = 0; i < 4; i++) {
        if (distance(corners[i], testCircle.center) > testCircle.radius - EPSILON) {
            return false;
        }
    }
    return true;
}

bool isCircleInSquare(const Circle& testCircle, const Square& testSquare) {
    return (testCircle.center.x - testCircle.radius >= testSquare.topLeft.x - EPSILON) &&
           (testCircle.center.x + testCircle.radius <= testSquare.topLeft.x + testSquare.side + EPSILON) &&
           (testCircle.center.y - testCircle.radius >= testSquare.topLeft.y - testSquare.side - EPSILON) &&
           (testCircle.center.y + testCircle.radius <= testSquare.topLeft.y + EPSILON);
}