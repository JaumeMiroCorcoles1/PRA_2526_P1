#ifndef SQUARE_H
#define SQUARE_H

#include <stdexcept>
#include <iostream>
#include "Rectangle.h"

class Square : public Rectangle {
private:
  
    static bool check(Point2D* vertices) {
        if (!vertices) return false;
        double d01 = Point2D::distance(vertices[0], vertices[1]);
        double d12 = Point2D::distance(vertices[1], vertices[2]);
        double d23 = Point2D::distance(vertices[2], vertices[3]);
        double d30 = Point2D::distance(vertices[3], vertices[0]);
        return (d01 == d12) && (d12 == d23) && (d23 == d30);
    }

public:

    Square() : Rectangle() {
        delete[] vs; 
        vs = new Point2D[N_VERTICES]{
            Point2D(-1,1),
            Point2D(1,1),
            Point2D(1,-1),
            Point2D(-1,-1)
        };
    }

    Square(std::string color, Point2D* vertices) : Rectangle() {
        if (!check(vertices)) throw std::invalid_argument("Provided vertices do not build a valid square!");
        delete[] vs;
        vs = new Point2D[N_VERTICES];
        for (int i=0; i<N_VERTICES; i++) vs[i] = vertices[i];
        this->color = color;
    }


    void set_vertices(Point2D* vertices) override {
        if (!check(vertices)) throw std::invalid_argument("Provided vertices do not build a valid square!");
        for (int i=0; i<N_VERTICES; i++) vs[i] = vertices[i];
    }


    void print() const override {
        std::cout << "[Square: color = " << color;
        for (int i=0; i<N_VERTICES; i++)
            std::cout << "; v" << i << " = (" << vs[i].x << "," << vs[i].y << ")";
        std::cout << "]";
    }

    friend std::ostream& operator<<(std::ostream &out, const Square &sq) {
        sq.print();
        return out;
    }
};

#endif

