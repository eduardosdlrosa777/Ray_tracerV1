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
    Camera(const Vector3 &posicion = Vector3(0.0, 0.0, 0.0),
           const Vector3 &mira_a = Vector3(0.0, 0.0, -1.0),
           double fov_grados = 60.0,
           double aspect_ratio = 16.0 / 9.0,
           const Vector3 &arriba = Vector3(0.0, 1.0, 0.0))
    {
        const double PI = std::acos(-1.0);
        double theta = fov_grados * (PI / 180.0);
        double h = std::tan(theta / 2.0);

        // FOV horizontal (según especificación)
        double ancho_viewport = 2.0 * h;
        double alto_viewport = ancho_viewport / aspect_ratio;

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