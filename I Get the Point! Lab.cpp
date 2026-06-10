#include <iostream>
#include <cmath>
#include <string>
#include <cctype>
#include <stdexcept>

class Point {
private:
    double x;
    double y;

public:
    Point(double x_val = 0.0, double y_val = 0.0) : x(x_val), y(y_val) {}

    double operator-(const Point& other) const {
        return std::sqrt(std::pow(other.x - this->x, 2) + std::pow(other.y - this->y, 2));
    }

    bool operator==(const Point& other) const {
        return (this->x == other.x && this->y == other.y);
    }

    bool operator!=(const Point& other) const {
        return !(*this == other);
    }

    Point operator/(const Point& other) const {
        return Point((this->x + other.x) / 2.0, (this->y + other.y) / 2.0);
    }

    Point operator*(double scalar) const {
        return Point(this->x * scalar, this->y * scalar);
    }

    double& operator[](int index) {
        if (index == 0) return x;
        if (index == 1) return y;
        throw std::out_of_range("Index must be 0 (x) or 1 (y)");
    }

    double& operator[](char coord) {
        if (coord == 'x' || coord == 'X') return x;
        if (coord == 'y' || coord == 'Y') return y;
        throw std::invalid_argument("Character index must be 'x' or 'y'");
    }

    double operator[](int index) const {
        if (index == 0) return x;
        if (index == 1) return y;
        throw std::out_of_range("Index must be 0 (x) or 1 (y)");
    }

    double operator[](char coord) const {
        if (coord == 'x' || coord == 'X') return x;
        if (coord == 'y' || coord == 'Y') return y;
        throw std::invalid_argument("Character index must be 'x' or 'y'");
    }

    Point& operator++() {
        x += 1.0;
        return *this;
    }

    Point operator++(int) {
        Point temp = *this;
        y += 1.0;
        return temp;
    }

    Point& operator--() {
        x -= 1.0;
        return *this;
    }

    Point operator--(int) {
        Point temp = *this;
        y -= 1.0;
        return temp;
    }

    friend std::ostream& operator<<(std::ostream& os, const Point& p);
    friend std::istream& operator>>(std::istream& is, Point& p);
};

std::ostream& operator<<(std::ostream& os, const Point& p) {
    os << "(" << p.x << ", " << p.y << ")";
    return os;
}

std::istream& operator>>(std::istream& is, Point& p) {
    char ch;
    double temp_x, temp_y;

    is >> ch;
    if (ch != '(') { is.setstate(std::ios::failbit); return is; }

    is >> temp_x;

    is >> ch;
    if (ch != ',') { is.setstate(std::ios::failbit); return is; }

    is >> temp_y;

    is >> ch;
    if (ch != ')') { is.setstate(std::ios::failbit); return is; }

    if (is) {
        p.x = temp_x;
        p.y = temp_y;
    }
    return is;
}

int main() {
    Point p1(3.2, 9.8);
    Point p2(5.5, -1.2);

    std::cout << p1 - p2 << std::endl;
    std::cout << (p1 == p2) << std::endl;
    std::cout << (p1 != p2) << std::endl;
    std::cout << p1 / p2 << std::endl;

    std::cout << p1 * 2 << std::endl;
    std::cout << p1 * -3.0 << std::endl;

    std::cout << p1['x'] << std::endl;
    std::cout << p1['y'] << std::endl;
    std::cout << p1[0] << std::endl;
    std::cout << p1[1] << std::endl;

    ++p1;
    std::cout << p1 << std::endl;

    p1++;
    std::cout << p1 << std::endl;

    --p1;
    std::cout << p1 << std::endl;

    p1--;
    std::cout << p1 << std::endl;

    return 0;
}