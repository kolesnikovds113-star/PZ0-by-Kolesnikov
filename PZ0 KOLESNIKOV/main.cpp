#include <iostream>
#include "structs.h"
#include "func.h"

using namespace std;

// === Работа с точкой ===
void demoPoint() {
    cout << "=== Демонстрация работы с точкой ===" << endl;
    Point userPoint = readPoint();
    cout << "Точка: ";
    printPoint(userPoint);
    cout << endl << endl;
}

// === Работа с кругом ===
void demoCircle() {
    cout << "=== Демонстрация работы с кругом ===" << endl;
    Circle userCircle = readCircle();
    printCircle(userCircle);
    cout << endl;
    cout << "Длина окружности: " << circleCircumference(userCircle) << endl;
    cout << "Площадь круга: " << circleArea(userCircle) << endl << endl;
}

// === Работа с квадратом ===
void demoSquare() {
    cout << "=== Демонстрация работы с квадратом ===" << endl;
    Square userSquare = readSquare();
    printSquare(userSquare);
    cout << endl;
    cout << "Периметр квадрата: " << squarePerimeter(userSquare) << endl;
    cout << "Площадь квадрата: " << squareArea(userSquare) << endl << endl;
}

// === Проверка отношений точки и фигур ===
void demoPointRelations() {
    cout << "=== Проверка принадлежности точки фигурам ===" << endl;
    Point testPoint = readPoint();
    Circle testCircle = readCircle();
    Square testSquare = readSquare();   

    cout << "Точка ";
    printPoint(testPoint);
    cout << " внутри круга: " << (isPointInCircle(testPoint, testCircle) ? "Да" : "Нет") << endl;

    cout << "Точка ";
    printPoint(testPoint);
    cout << " внутри квадрата: " << (isPointInSquare(testPoint, testSquare) ? "Да" : "Нет") << endl;

    cout << "Точка ";
    printPoint(testPoint);
    cout << " на окружности: " << (isPointOnCircle(testPoint, testCircle) ? "Да" : "Нет") << endl;

    cout << "Точка ";
    printPoint(testPoint);
    cout << " на квадрате: " << (isPointOnSquare(testPoint, testSquare) ? "Да" : "Нет") << endl << endl;
}

// === Проверка вложенности фигур ===
void demoContainment() {
    cout << "=== Проверка принадлежности фигур ===" << endl;
    Circle innerCircle = readCircle();
    Circle outerCircle = readCircle();
    Square innerSquare = readSquare();
    Square outerSquare = readSquare();   

    cout << "Первый круг внутри второго: " << (isCircleInCircle(innerCircle, outerCircle) ? "Да" : "Нет") << endl;
    cout << "Первый квадрат внутри второго: " << (isSquareInSquare(innerSquare, outerSquare) ? "Да" : "Нет") << endl;
    cout << "Квадрат внутри круга: " << (isSquareInCircle(innerSquare, innerCircle) ? "Да" : "Нет") << endl;
    cout << "Круг внутри квадрата: " << (isCircleInSquare(innerCircle, innerSquare) ? "Да" : "Нет") << endl << endl;
}

// === Проверка пересечений фигур ===
void demoIntersections() {
    cout << "=== Проверка пересечений фигур ===" << endl;
    Circle circleA = readCircle();
    Circle circleB = readCircle();
    Square squareA = readSquare();
    Square squareB = readSquare();   

    cout << "Круги пересекаются: " << (circlesIntersect(circleA, circleB) ? "Да" : "Нет") << endl;
    cout << "Квадраты пересекаются: " << (squaresIntersect(squareA, squareB) ? "Да" : "Нет") << endl;
    cout << "Круг и квадрат пересекаются: " << (circleSquareIntersect(circleA, squareA) ? "Да" : "Нет") << endl << endl;
}

int main() {
    demoPoint();
    demoCircle();
    demoSquare();
    demoPointRelations();
    demoContainment();
    demoIntersections();
    
    return 0;
}