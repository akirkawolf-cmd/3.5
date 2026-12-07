#include <iostream>
#include <clocale>

class Figure {
protected:
    int sides_count;
    const char* name;

public:
    Figure() : sides_count(0), name("Фигура") {}
    virtual ~Figure() = default;

    const char* get_name() const { return name; }
    int get_sides_count() const { return sides_count; }

    virtual bool check() const {
        return sides_count == 0;
    }

    virtual void print_info() const {
        std::cout << name << ":" << std::endl;
        std::cout << (check() ? "Правильная" : "Неправильная") << std::endl;
        std::cout << "Количество сторон: " << sides_count << std::endl;
    }
};

class Triangle : public Figure {
protected:
    int a, b, c;
    int A, B, C;

public:
    Triangle(int a, int b, int c, int A, int B, int C)
        : a(a), b(b), c(c), A(A), B(B), C(C) {
        sides_count = 3;
        name = "Треугольник";
    }

    bool check() const {
        return (A + B + C == 180);
    }

    void print_info() const {
        Figure::print_info();
        std::cout << "Стороны: a=" << a << " b=" << b << " c=" << c << std::endl;
        std::cout << "Углы: A=" << A << " B=" << B << " C=" << C << std::endl;
    }
};

class RightTriangle : public Triangle {
public:
    RightTriangle(int a, int b, int c, int A, int B)
        : Triangle(a, b, c, A, B, 90) {
        name = "Прямоугольный треугольник";
    }

    bool check() const {
        return Triangle::check() && (C == 90);
    }
};

class IsoscelesTriangle : public Triangle {
public:
    IsoscelesTriangle(int a, int b, int A, int B)
        : Triangle(a, b, a, A, B, A) {
        name = "Равнобедренный треугольник";
    }

    bool check() const {
        return Triangle::check() && (a == c) && (A == C);
    }
};

class EquilateralTriangle : public Triangle {
public:
    EquilateralTriangle(int a)
        : Triangle(a, a, a, 60, 60, 60) {
        name = "Равносторонний треугольник";
    }

    bool check() const {
        return Triangle::check() && (a == b) && (b == c) &&
               (A == 60) && (B == 60) && (C == 60);
    }
};

class Quadrangle : public Figure {
protected:
    int a, b, c, d;
    int A, B, C, D;

public:
    Quadrangle(int a, int b, int c, int d, int A, int B, int C, int D)
        : a(a), b(b), c(c), d(d), A(A), B(B), C(C), D(D) {
        sides_count = 4;
        name = "Четырёхугольник";
    }

    bool check() const {
        return (A + B + C + D == 360);
    }

    void print_info() const {
        Figure::print_info();
        std::cout << "Стороны: a=" << a << " b=" << b
                  << " c=" << c << " d=" << d << std::endl;
        std::cout << "Углы: A=" << A << " B=" << B
                  << " C=" << C << " D=" << D << std::endl;
    }
};

class Parallelogram : public Quadrangle {
public:
    Parallelogram(int a, int b, int A, int B)
        : Quadrangle(a, b, a, b, A, B, A, B) {
        name = "Параллелограмм";
    }

    bool check() const {
        return Quadrangle::check() && (a == c) && (b == d) &&
               (A == C) && (B == D);
    }
};

class Rectangle : public Parallelogram {
public:
    Rectangle(int a, int b)
        : Parallelogram(a, b, 90, 90) {
        name = "Прямоугольник";
    }

    bool check() const {
        return Parallelogram::check() && (A == 90) && (B == 90) &&
               (C == 90) && (D == 90);
    }
};

class Rhombus : public Parallelogram {
public:
    Rhombus(int a, int A, int B)
        : Parallelogram(a, a, A, B) {
        name = "Ромб";
    }

    bool check() const {
        return Parallelogram::check() && (a == b) && (b == c) && (c == d);
    }
};

class Square : public Rectangle {
public:
    Square(int a)
        : Rectangle(a, a) {
        name = "Квадрат";
    }

    bool check() const {
        return Rectangle::check() && (a == b) && (b == c) && (c == d);
    }
};

void print_info(Figure* figure) {
    figure->print_info();
    std::cout << std::endl;
}

int main() {
    std::setlocale(LC_ALL, "ru_RU.UTF-8");

    Figure figure;
    Triangle t(10, 20, 30, 50, 60, 70);
    RightTriangle rt1(10, 20, 30, 50, 60);
    RightTriangle rt2(10, 20, 30, 50, 40);
    IsoscelesTriangle it(10, 20, 50, 60);
    EquilateralTriangle et(30);
    Quadrangle q(10, 20, 30, 40, 50, 60, 70, 80);
    Rectangle r(10, 20);
    Square s(20);
    Parallelogram p(20, 30, 30, 40);
    Rhombus rh(30, 30, 40);

    Figure* figures[] = {
        &figure, &t, &rt1, &rt2, &it, &et, &q, &r, &s, &p, &rh
    };

    for (Figure* f : figures) {
        print_info(f);
    }

    return 0;
}