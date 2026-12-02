#ifndef IMAGE_HPP
#define IMAGE_HPP

#include <vector>
#include <string>
#include <fstream>
#include <stdexcept>
#include "Vector.hpp"

class Image
{
public:
    int ancho;
    int alto;
    std::vector<Vector3> pixels;

    Image(int ancho, int alto)
        : ancho(ancho), alto(alto), pixels(ancho * alto, Vector3(0.0, 0.0, 0.0)) {}

    void setPixel(int x, int y, const Vector3 &color)
    {
        if(x < 0 || x >= ancho || y < 0 || y >= alto) {
            throw std::out_of_range{"Dimensiones fuera de rango"};
        }
        pixels[y*ancho + x] = color;
    }

    void savePPM(const std::string &filename) const
    {
        std::ofstream file(filename);
        if (!file.is_open())
        {
            throw std::runtime_error("No se pudo abrir el archivo de salida: " + filename);
        }

        file << "P3\n" << ancho << " " << alto << "\n255\n";

        for (const auto &pixel : pixels)
        {
            Vector3 c = pixel.clamp(0.0, 1.0);
            int r = static_cast<int>(c.x * 255.0);
            int g = static_cast<int>(c.y * 255.0);
            int b = static_cast<int>(c.z * 255.0);

            file << r << " " << g << " " << b << "\n";
        }
    }
};

#endif