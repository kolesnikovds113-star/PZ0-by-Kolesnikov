#ifndef STRUCTS_H
#define STRUCTS_H

// Структура точки на плоскости
struct Coord {
    double x;
    double y;
};

// Структура круга
struct Circle {
    Coord center;   // центр круга
    double radius;  // радиус
};

// Структура квадрата
struct Square {
    Coord topLeft;  // координаты верхнего левого угла
    double side;    // длина стороны
};

#endif