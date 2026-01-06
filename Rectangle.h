#ifndef RECTANGLE_H
#define RECTANGLE_H

#include <stdexcept>
#include <iostream>
#include "Shape.h"
#include "Point2D.h"

class Rectangle : public Shape {
protected:
    Point2D* vs;  

public:
    static const int N_VERTICES = 4;

private:

    static bool check(Point2D* vertices) {
        if (!vertices) return false;
        double d01 = Point2D::distance(vertices[0], vertices[1]);
        double d23 = Point2D::distance(vertices[2], vertices[3]);
        double d12 = Point2D::distance(vertices[1], vertices[2]);
        double d30 = Point2D::distance(vertices[3], vertices[0]);
        return (d01 == d23) && (d12 == d30);
    }

public:

    Rectangle() : Shape() {
        vs = new Point2D[N_VERTICES]{
            Point2D(-1,0.5),
            Point2D(1,0.5),
            Point2D(1,-0.5),
            Point2D(-1,-0.5)
        };
    }

    Rectangle(std::string color, Point2D* vertices) : Shape(color) {
        if (!check(vertices)) throw std::invalid_argument("Vertices do not form a valid rectangle");
        vs = new Point2D[N_VERTICES];
        for (int i=0; i<N_VERTICES; i++) vs[i] = vertices[i];
    }

    Rectangle(const Rectangle &r) : Shape(r.color) {
        vs = new Point2D[N_VERTICES];
        for (int i=0; i<N_VERTICES; i++) vs[i] = r.vs[i];
    }

    ~Rectangle() {
        delete[] vs;
    }


    Point2D get_vertex(int ind) const {
        if (ind < 0 || ind >= N_VERTICES) throw std::out_of_range("Index out of range");
        return vs[ind];
    }

    Point2D operator[](int ind) const { return get_vertex(ind); }

    virtual void set_vertices(Point2D* vertices) {
        if (!check(vertices)) throw std::invalid_argument("Vertices do not form a valid rectangle");
        for (int i=0; i<N_VERTICES; i++) vs[i] = vertices[i];
    }


    Rectangle& operator=(const Rectangle &r) {
        if (this != &r) {
            color = r.color;
            for (int i=0; i<N_VERTICES; i++) vs[i] = r.vs[i];
        }
        return *this;
    }


    double area() const override {
        double width = Point2D::distance(vs[0], vs[1]);
        double height = Point2D::distance(vs[1], vs[2]);
        return width * height;
    }

    double perimeter() const override {
        double width = Point2D::distance(vs[0], vs[1]);
        double height = Point2D::distance(vs[1], vs[2]);
        return 2*(width + height);
    }

    void translate(double incX, double incY) override {
        for (int i=0; i<N_VERTICES; i++) {
            vs[i].x += incX;
            vs[i].y += incY;
        }
    }

    virtual void print() const override {
        std::cout << "[Rectangle: color = " << color << "; vertices = ";
        for (int i=0; i<N_VERTICES; i++) {
            std::cout << "(" << vs[i].x << "," << vs[i].y << ")";
            if (i < N_VERTICES-1) std::cout << ", ";
        }
        std::cout << "]";
    }

    friend std::ostream& operator<<(std::ostream &out, const Rectangle &r) {
        r.print();
        return out;
    }
};

#endif

