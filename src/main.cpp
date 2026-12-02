#include <iostream>
#include "Image.hpp"

int main()
{
    int ancho = 400;
    int alto = 225;
    Image img(ancho, alto);

    for (int y = 0; y < alto; ++y)
    {
        for (int x = 0; x < ancho; ++x)
        {
            double r = static_cast<double>(x) / (ancho - 1);
            double g = static_cast<double>(y) / (alto - 1);
            double b = 0.25;
            img.setPixel(x, y, Vector3(r, g, b));
        }
    }

    img.savePPM("prueba.ppm");
    std::cout << "Imagen generada con exito!\n";
    return 0;
}