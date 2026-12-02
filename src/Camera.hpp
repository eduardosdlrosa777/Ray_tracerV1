#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <cmath>
#include "Vector.hpp"
#include "Ray.hpp"

class Camera
{
private:
    Vector3 origen;
    Vector3 esquina_sup_izq;
    Vector3 horizontal;
    Vector3 vertical;

public:
    Camera(const Vector3 &posicion, const Vector3 &mira_a, const Vector3 &arriba,
           double fov_grados, double aspect_ratio)
    {
        const double PI = std::acos(-1.0);
        double theta = fov_grados * (PI / 180.0);
        double h = std::tan(theta / 2.0);
        double alto_viewport = 2.0 * h;
        double ancho_viewport = aspect_ratio * alto_viewport;

        Vector3 w = (posicion - mira_a).normalize();
        Vector3 u = (arriba.cross(w)).normalize();
        Vector3 v = w.cross(u);

        origen = posicion;
        horizontal = u * ancho_viewport;
        vertical = v * alto_viewport;
        esquina_sup_izq = origen - (horizontal / 2.0) + (vertical / 2.0) - w;
    }

    Ray getRay(int x, int y, int ancho_img, int alto_img) const
    {
        double s = (x + 0.5) / ancho_img;
        double t = (y + 0.5) / alto_img;

        Vector3 destino = esquina_sup_izq + (horizontal * s) - (vertical * t);
        return Ray(origen, destino - origen);
    }
};

#endif