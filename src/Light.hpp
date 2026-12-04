#ifndef LIGHT_HPP
#define LIGHT_HPP

#include "Vector.hpp"

struct PointLight
{
    Vector3 posicion;
    Vector3 color;
    double intensidad;

    PointLight(const Vector3 &posicion,
               const Vector3 &color = Vector3(1.0, 1.0, 1.0),
               double intensidad = 1.0)
        : posicion(posicion), color(color), intensidad(intensidad) {}
};

#endif