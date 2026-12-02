#ifndef RAY_HPP
#define RAY_HPP

#include "Vector.hpp"

class Ray
{
    public: 
        Vector3 origen;
        Vector3 direccion;

    Ray() {}

    Ray(const Vector3 &origen, const Vector3 &direccion)
       : origen(origen), direccion(direccion.normalize()) {}

    const Vector3 &getOrigin() const {
        return origen;
    }

    const Vector3 &getDirection() const {
        return direccion;
    }

    Vector3 at(double t) const {
        return origen + direccion*t;
    }
};

#endif