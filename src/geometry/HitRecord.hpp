#ifndef HITRECORD_HPP
#define HITRECORD_HPP

#include "../Vector.hpp"
#include "../Material.hpp"

struct HitRecord
{
    double t;           // Distancia desde el origen del rayo hasta el impacto
    Vector3 punto;      // Coordenadas 3D del impacto
    Vector3 normal;     // Vector normal unitario en el punto de impacto
    Material material;     // Color base del objeto (más adelante lo cambiaremos por un struct Material)
};

#endif