#ifndef VECTOR_HPP
#define VECTOR_HPP

#include <iostream>
#include <stdexcept>
#include <cmath>

class Vector3
{

public:
    double x, y, z;

    // Constructor por defecto y con parámetros
    Vector3(double x = 0.0, double y = 0.0, double z = 0.0)
        : x(x), y(y), z(z) {}

    void imprimir() const
    {
        std::cout << "Vector3(" << x << ", " << y << ", " << z << ")\n";
    }

    Vector3 operator+(const Vector3 &other) const
    {
        return Vector3(x + other.x, y + other.y, z + other.z);
    }

    Vector3 operator-(const Vector3 &other) const
    {
        return Vector3(x - other.x, y - other.y, z - other.z);
    }

    Vector3 operator-() const
    {
        return Vector3(-x, -y, -z);
    }

    Vector3 operator/(double escalar) const
    {
        if (escalar == 0.0)
        {
            throw std::runtime_error("División por cero en Vector3");
        }
        return *this * (1.0 / escalar);
    }

    Vector3 operator*(double escalar) const
    {
        return Vector3(x * escalar, y * escalar, z * escalar);
    }

    // Producto componente a componente
    Vector3 operator*(const Vector3 &other) const
    {
        return Vector3(x * other.x, y * other.y, z * other.z);
    }

    // Producto punto
    double dot(const Vector3 &other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    Vector3 cross(const Vector3 &other) const
    {
        return Vector3(
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x);
    }

    // Norma
    double norm() const
    {
        return std::sqrt(dot(*this));
    }

    double normSquared() const
    {
        return dot(*this);
    }

    // Normalización
    Vector3 normalize() const
    {
        double n = norm();
        if (n == 0.0)
        {
            throw std::runtime_error("No se puede normalizar un Vector3 cero");
        }
        return Vector3(x / n, y / n, z / n);
    }

    Vector3 clamp(double minVal = 0.0, double maxVal = 1.0) const
    {
        auto clampComp = [&](double val)
        {
            if (val < minVal)
                return minVal;
            if (val > maxVal)
                return maxVal;
            return val;
        };
        return Vector3(clampComp(x), clampComp(y), clampComp(z));
    }
};

// Permite escribir operaciones de la forma: double * Vector3
inline Vector3 operator*(double escalar, const Vector3 &v)
{
    return v * escalar;
}

#endif