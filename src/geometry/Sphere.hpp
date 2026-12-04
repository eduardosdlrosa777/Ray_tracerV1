#ifndef SPHERE_HPP
#define SPHERE_HPP

#include <cmath>
#include "Object.hpp"

class Sphere : public Object
{
private:
    Vector3 centro;
    double radio;
    Material material;

public:
    Sphere(const Vector3 &centro, double radio, const Material &material)
        : centro(centro), radio(radio), material(material) {}

    bool hit(const Ray &ray, double t_min, double t_max, HitRecord &rec) const override
    {
        Vector3 oc = ray.getOrigin() - centro;
        double a = ray.getDirection().dot(ray.getDirection());
        double b = 2.0 * oc.dot(ray.getDirection());
        double c = oc.dot(oc) - (radio * radio);
        double discriminante = (b * b) - (4.0 * a * c);

        if (discriminante < 0)
        {
            return false;
        }

        double t = (-b - std::sqrt(discriminante)) / (2.0 * a);
        if (t < t_min || t > t_max)
        {
            t = (-b + std::sqrt(discriminante)) / (2.0 * a);
            if (t < t_min || t > t_max)
            {
                return false;
            }
        }

        rec.t = t;
        rec.punto = ray.at(rec.t);
        rec.normal = (rec.punto - centro) / radio;
        rec.material = material;

        return true;
    }
};

#endif