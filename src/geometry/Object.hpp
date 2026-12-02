#ifndef OBJECT_HPP
#define OBJECT_HPP

#include "../Ray.hpp"
#include "HitRecord.hpp"

class Object
{
public:
    virtual ~Object() = default;

    // Retorna true si el rayo golpea al objeto entre t_min y t_max, llenando 'rec'
    virtual bool hit(const Ray &ray, double t_min, double t_max, HitRecord &rec) const = 0;
};

#endif