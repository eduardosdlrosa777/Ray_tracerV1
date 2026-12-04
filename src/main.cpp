#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <atomic>
#include <chrono>
#include <iomanip>
#include "Image.hpp"
#include "SceneLoader.hpp"

void mostrarUso(const char *nombrePrograma)
{
    std::cerr << "Uso: " << nombrePrograma << " <escena.json> <salida.ppm> [--trabajadores N]\n"
              << "Ejemplo: " << nombrePrograma << " escenas/escena1.json salida.ppm --trabajadores 4\n";
}

int main(int argc, char *argv[])
{
    // 1. Validación de argumentos de línea de comandos (Requerimiento 2 y 10)
    if (argc < 3)
    {
        std::cerr << "Error: Faltan argumentos obligatorios.\n";
        mostrarUso(argv[0]);
        return 1;
    }

    std::string archivoEscena = argv[1];
    std::string archivoSalida = argv[2];
    int numTrabajadores = 1;

    for (int i = 3; i < argc; ++i)
    {
        std::string arg = argv[i];
        if (arg == "--trabajadores" || arg == "-t")
        {
            if (i + 1 >= argc)
            {
                std::cerr << "Error: Se esperaba un número entero después de '" << arg << "'.\n";
                return 1;
            }
            try
            {
                numTrabajadores = std::stoi(argv[++i]);
                if (numTrabajadores < 1)
                {
                    std::cerr << "Error: El número de trabajadores debe ser al menos 1.\n";
                    return 1;
                }
            }
            catch (...)
            {
                std::cerr << "Error: Valor inválido para --trabajadores: '" << argv[i] << "'.\n";
                return 1;
            }
        }
        else
        {
            std::cerr << "Error: Argumento desconocido '" << arg << "'.\n";
            mostrarUso(argv[0]);
            return 1;
        }
    }

    // 2. Carga y validación de la escena JSON sin excepciones no controladas (Requerimiento 1 y 10)
    RenderConfig config;
    try
    {
        config = SceneLoader::loadFromFile(archivoEscena);
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error al cargar la escena: " << e.what() << "\n";
        return 1;
    }

    const int ancho = config.ancho;
    const int alto = config.alto;
    Image imagen(ancho, alto);

    std::cout << "Renderizando '" << archivoEscena << "' (" << ancho << "x" << alto
              << ") con " << numTrabajadores << (numTrabajadores == 1 ? " trabajador (secuencial)...\n" : " trabajadores...\n");

    auto inicio = std::chrono::high_resolution_clock::now();

    // 3. Renderizado secuencial o paralelo por filas (Requerimiento 9)
    if (numTrabajadores == 1)
    {
        for (int y = 0; y < alto; ++y)
        {
            for (int x = 0; x < ancho; ++x)
            {
                Ray rayo = config.camara.getRay(x, y, ancho, alto);
                Vector3 color = config.escena.traceRay(rayo);
                imagen.setPixel(x, y, color);
            }
        }
    }
    else
    {
        // Reparto dinámico por filas usando un contador atómico (balancea carga automáticamente)
        std::atomic<int> siguienteFila(0);
        int hilosReales = std::min(numTrabajadores, alto);
        std::vector<std::thread> trabajadores;
        trabajadores.reserve(hilosReales);

        auto worker = [&]()
        {
            while (true)
            {
                int y = siguienteFila.fetch_add(1);
                if (y >= alto)
                    break;

                for (int x = 0; x < ancho; ++x)
                {
                    Ray rayo = config.camara.getRay(x, y, ancho, alto);
                    Vector3 color = config.escena.traceRay(rayo);
                    imagen.setPixel(x, y, color);
                }
            }
        };

        for (int t = 0; t < hilosReales; ++t)
        {
            trabajadores.emplace_back(worker);
        }

        for (auto &hilo : trabajadores)
        {
            hilo.join();
        }
    }

    auto fin = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duracion = fin - inicio;

    // 4. Guardar imagen PPM (Requerimiento 8)
    try
    {
        imagen.savePPM(archivoSalida);
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error al guardar la imagen: " << e.what() << "\n";
        return 1;
    }

    std::cout << std::fixed << std::setprecision(4)
              << "Render completado en " << duracion.count() << " s -> " << archivoSalida << "\n";

    return 0;
}