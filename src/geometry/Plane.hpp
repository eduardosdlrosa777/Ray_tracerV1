#ifndef PLANE_HPP
#define PLANE_HPP

#include <cmath>
#include "Object.hpp"

class Plane : public Object
{
private:
    Vector3 punto_plano;
    Vector3 normal;
    Vector3 color;

public:
    Plane(const Vector3 &punto_plano, const Vector3 &normal, const Vector3 &color)
        : punto_plano(punto_plano), normal(normal.normalize()), color(color) {}

    bool hit(const Ray &ray, double t_min, double t_max, HitRecord &rec) const override
    {
        double denom = ray.getDirection().dot(normal);
        if (std::abs(denom) < 1e-6) {
            return false;
        }

        double t = (punto_plano - ray.getOrigin()).dot(normal) / denom;
        if(t < t_min || t > t_max) {
            return false;
        }  

        rec.t = t;
        rec.punto = ray.at(rec.t);
        rec.normal = (denom < 0) ? normal : -normal;
        rec.color = color;

        return true;
    }
};

#endif