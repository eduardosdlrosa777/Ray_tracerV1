#ifndef MATERIAL_HPP
#define MATERIAL_HPP

#include "Vector.hpp"

struct Material
{
    Vector3 color;
    double ambiente;
    double difuso;
    double especular;
    double shininess;
    double reflectividad;

    // Constructor por defecto: material mate gris neutro
    Material(const Vector3 &color = Vector3(0.8, 0.8, 0.8),
             double ambiente = -0.1,
             double difuso = 1.0,
             double especular = 0.0,
             double shininess = 32.0,
             double reflectividad = 0.0)
        : color(color),
          ambiente(ambiente),
          difuso(difuso),
          especular(especular),
          shininess(shininess),
          reflectividad(reflectividad) {}
};

#endif