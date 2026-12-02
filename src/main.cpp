#include <iostream>
#include <vector>
#include <limits>
#include "Vector.hpp"
#include "Ray.hpp"
#include "Image.hpp"
#include "Camera.hpp"
#include "geometry/Object.hpp"
#include "geometry/Sphere.hpp"
#include "geometry/Plane.hpp"

int main()
{
    // 1. Configuración de la imagen (16:9)
    const int ancho = 800;
    const int alto = 450;
    const double aspect_ratio = static_cast<double>(ancho) / alto;
    Image imagen(ancho, alto);

    // 2. Configurar la Cámara
    // Posición: un poco arriba y atrás | Mira hacia el origen | Arriba: eje Y | FOV: 60°
    Camera camara(
        Vector3(0.0, 1.0, 3.0),
        Vector3(0.0, 0.5, 0.0),
        Vector3(0.0, 1.0, 0.0),
        60.0,
        aspect_ratio
    );

    // 3. Crear objetos de la escena usando polimorfismo (Object*)
    std::vector<Object *> escena;
    // Esfera centrada en (0, 0.5, 0) con radio 0.5
    escena.push_back(new Sphere(Vector3(0.0, 0.5, 0.0), 0.5, Vector3(1.0, 0.2, 0.2)));
    // Plano infinito en y = 0 (el piso) con normal apuntando hacia arriba (0, 1, 0)
    escena.push_back(new Plane(Vector3(0.0, 0.0, 0.0), Vector3(0.0, 1.0, 0.0), Vector3(0.3, 0.35, 0.4)));

    const double INFINITO = std::numeric_limits<double>::infinity();

    std::cout << "Renderizando escena de prueba (" << ancho << "x" << alto << ")...\n";

    // 4. Recorrer cada píxel de la imagen
    for (int y = 0; y < alto; ++y)
    {
        for (int x = 0; x < ancho; ++x)
        {
            Ray rayo = camara.getRay(x, y, ancho, alto);

            HitRecord rec_mas_cercano;
            bool golpeo_algo = false;
            double distancia_mas_cercana = INFINITO;
            int indice_objeto = -1;

            // Buscar el objeto MÁS CERCANO que intercepte el rayo
            for (size_t i = 0; i < escena.size(); ++i)
            {
                HitRecord rec_temp;
                if (escena[i]->hit(rayo, 0.001, distancia_mas_cercana, rec_temp))
                {
                    golpeo_algo = true;
                    distancia_mas_cercana = rec_temp.t;
                    rec_mas_cercano = rec_temp;
                    indice_objeto = static_cast<int>(i);
                }
            }

            Vector3 color_pixel;

            if (golpeo_algo)
            {
                if (indice_objeto == 0)
                {
                    // Esfera: pintamos según su vector normal [-1, 1] -> [0, 1] para ver el volumen 3D
                    color_pixel = (rec_mas_cercano.normal + Vector3(1.0, 1.0, 1.0)) * 0.5;
                }
                else
                {
                    // Piso: efecto tablero de ajedrez rápido para notar la perspectiva
                    int cuadricula = static_cast<int>(std::floor(rec_mas_cercano.punto.x * 2.0) +
                                                      std::floor(rec_mas_cercano.punto.z * 2.0));
                    color_pixel = (cuadricula % 2 == 0) ? Vector3(0.8, 0.8, 0.8) : Vector3(0.2, 0.2, 0.25);
                }
            }
            else
            {
                // Cielo: degradado vertical suave de blanco a azul cielo
                double t_cielo = 0.5 * (rayo.getDirection().y + 1.0);
                color_pixel = Vector3(1.0, 1.0, 1.0) * (1.0 - t_cielo) + Vector3(0.5, 0.7, 1.0) * t_cielo;
            }

            imagen.setPixel(x, y, color_pixel);
        }
    }

    // 5. Guardar imagen y liberar memoria
    imagen.savePPM("prueba_3d.ppm");

    for (Object *obj : escena)
    {
        delete obj;
    }

    std::cout << "Listo. Abre prueba_3d.ppm para ver tu primer render 3D.\n";
    return 0;
}