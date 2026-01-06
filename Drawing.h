#ifndef DRAWING_H
#define DRAWING_H

#include <iostream>
#include <vector>
#include "Shape.h"
#include "Square.h"
#include "Circle.h"
#include "Rectangle.h"


class Drawing {
private:
    std::vector<Shape*> shapes;

public:

    Drawing() {}


    ~Drawing() {
        for (Shape* s : shapes)
            delete s;
        shapes.clear();
    }


    void add_front(Shape* shape) {
        shapes.insert(shapes.begin(), shape);
    }


    void add_back(Shape* shape) {
        shapes.push_back(shape);
    }


    void print_all() const {
        std::cout << "Drawing contents:" << std::endl;
        for (const Shape* s : shapes)
            s->print(), std::cout << std::endl;
        std::cout << std::endl;
    }


    double get_area_all_circles() const {
        double total = 0.0;
        for (const Shape* s : shapes) {
            const Circle* c = dynamic_cast<const Circle*>(s);
            if (c) total += c->area();
        }
        return total;
    }


    void move_squares(double incX, double incY) {
        std::cout << "Calling move_squares(" << incX << ", " << incY << ")..." << std::endl;
        for (Shape* s : shapes) {
            Square* sq = dynamic_cast<Square*>(s);
            if (sq) sq->translate(incX, incY);
        }
    }
};

#endif

