#pragma once

#include <iostream>

class Vector2D {
public:
    Vector2D() {
        x = 0;
        y = 0;
    }

    Vector2D(int x0, int y0) {
        x = x0;
        y = y0;
    }

    Vector2D operator+(const Vector2D& otro) const {
        return Vector2D(x + otro.x, y + otro.y);
    }

    bool operator==(const Vector2D& otro) const {
        return x == otro.x && y == otro.y;
    }

    friend std::ostream& operator<<(std::ostream& salida, const Vector2D& vector) {
        salida << "(" << vector.x << ", " << vector.y << ")";
        return salida;
    }

    int getX() const {
        return x;
    }

    int getY() const {
        return y;
    }

private:
    int x;
    int y;
};