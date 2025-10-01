#ifndef FUNC_H
#define FUNC_H

#include "structs.h"

// Работа с точкой
Point readPoint();
void showPoint(const Point& point);

// Работа с кругом
Circle readCircle();
void showCircle(const Circle& circle);
double getCircleLength(const Circle& circle);
double getCircleArea(const Circle& circle);

// Работа с квадратом
Square readSquare();
void showSquare(const Square& square);
double getSquarePerimeter(const Square& square);
double getSquareArea(const Square& square);

// Проверка точки относительно фигур
bool isPointInsideCircle(const Point& point, const Circle& circle);
bool isPointInsideSquare(const Point& point, const Square& square);
bool isPointOnCircle(const Point& point, const Circle& circle);
bool isPointOnSquare(const Point& point, const Square& square);

// Проверка пересечений фигур
bool doCirclesIntersect(const Circle& c1, const Circle& c2);
bool doSquaresIntersect(const Square& s1, const Square& s2);
bool doesCircleIntersectSquare(const Circle& circle, const Square& square);

// Проверка вложенности фигур
bool isCircleInsideCircle(const Circle& inner, const Circle& outer);
bool isSquareInsideSquare(const Square& inner, const Square& outer);
bool isSquareInsideCircle(const Square& square, const Circle& circle);
bool isCircleInsideSquare(const Circle& circle, const Square& square);

#endif