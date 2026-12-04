#ifndef SCENE_HPP
#define SCENE_HPP

#include <vector>
#include <memory>
#include <limits>
#include <cmath>
#include <algorithm>
#include "Vector.hpp"
#include "Ray.hpp"
#include "Light.hpp"
#include "geometry/Object.hpp"

class Scene
{
private:
    std::vector<std::unique_ptr<Object>> objetos;
    std::vector<PointLight> luces;
    Vector3 color_fondo;
    double luz_ambiental;

public:
    Scene(const Vector3 &color_fondo = Vector3(0.6, 0.8, 1.0), double luz_ambiental = 0.1)
        : color_fondo(color_fondo), luz_ambiental(luz_ambiental) {}

    void setBackground(const Vector3 &fondo) { color_fondo = fondo; }
    void setAmbientLight(double amb) { luz_ambiental = amb; }

    void addObject(std::unique_ptr<Object> obj)
    {
        objetos.push_back(std::move(obj));
    }

    void addLight(const PointLight &luz)
    {
        luces.push_back(luz);
    }

    bool hit(const Ray &ray, double t_min, double t_max, HitRecord &rec_mas_cercano) const
    {
        HitRecord rec_temp;
        bool golpeo_algo = false;
        double distancia_mas_cercana = t_max;

        for (const auto &obj : objetos)
        {
            if (obj->hit(ray, t_min, distancia_mas_cercana, rec_temp))
            {
                golpeo_algo = true;
                distancia_mas_cercana = rec_temp.t;
                rec_mas_cercano = rec_temp;
            }
        }

        return golpeo_algo;
    }

    Vector3 traceRay(const Ray &ray, int profundidad = 0, int profundidad_max = 4) const
    {
        const double INFINITO = std::numeric_limits<double>::infinity();
        const double EPSILON = 1e-4;
        HitRecord rec;

        if (!hit(ray, EPSILON, INFINITO, rec))
        {
            return color_fondo;
        }

        // Si el material no definió ambiente propio (valor < 0), usa luz_ambiental de la escena
        double coef_amb = (rec.material.ambiente >= 0.0) ? rec.material.ambiente : luz_ambiental;
        Vector3 color_final = rec.material.color * coef_amb;
        Vector3 direccion_vista = (-ray.getDirection()).normalize();

        for (const auto &luz : luces)
        {
            Vector3 vector_hacia_luz = luz.posicion - rec.punto;
            double distancia_luz = vector_hacia_luz.norm();
            Vector3 dir_luz = vector_hacia_luz / distancia_luz;

            Ray rayo_sombra(rec.punto + rec.normal * EPSILON, dir_luz);
            HitRecord rec_sombra;
            bool en_sombra = hit(rayo_sombra, EPSILON, distancia_luz, rec_sombra);

            if (!en_sombra)
            {
                // Difuso (Lambert)
                double factor_difuso = std::max(0.0, rec.normal.dot(dir_luz));
                Vector3 difuso = (rec.material.color * luz.color) *
                                 (rec.material.difuso * factor_difuso * luz.intensidad);
                color_final = color_final + difuso;

                // Especular (Extra Phong si especular > 0)
                if (rec.material.especular > 0.0)
                {
                    Vector3 dir_reflejo_luz = rec.normal * (2.0 * rec.normal.dot(dir_luz)) - dir_luz;
                    double factor_especular = std::pow(std::max(0.0, dir_reflejo_luz.dot(direccion_vista)),
                                                       rec.material.shininess);
                    Vector3 especular = luz.color * (rec.material.especular * factor_especular * luz.intensidad);
                    color_final = color_final + especular;
                }
            }
        }

        // Reflexión recursiva (Extra espejo si reflectividad > 0)
        if (rec.material.reflectividad > 0.0 && profundidad < profundidad_max)
        {
            Vector3 dir_rayo = ray.getDirection().normalize();
            Vector3 dir_reflejada = dir_rayo - rec.normal * (2.0 * dir_rayo.dot(rec.normal));
            Ray rayo_reflejado(rec.punto + rec.normal * EPSILON, dir_reflejada);

            Vector3 color_reflejado = traceRay(rayo_reflejado, profundidad + 1, profundidad_max);
            color_final = color_final * (1.0 - rec.material.reflectividad) +
                          color_reflejado * rec.material.reflectividad;
        }

        return color_final.clamp(0.0, 1.0);
    }
};

#endif