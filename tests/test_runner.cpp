#include <iostream>
#include <cassert>
#include <cmath>
#include <string>
#include "../src/Vector.hpp"
#include "../src/Ray.hpp"
#include "../src/Material.hpp"
#include "../src/geometry/Sphere.hpp"
#include "../src/geometry/Plane.hpp"
#include "../src/SceneLoader.hpp"

bool casiIgual(double a, double b, double eps = 1e-6)
{
    return std::abs(a - b) < eps;
}

void probarVectores()
{
    Vector3 a(1.0, 2.0, 3.0);
    Vector3 b(4.0, -2.0, 1.0);

    // Suma y resta
    Vector3 suma = a + b;
    assert(casiIgual(suma.x, 5.0) && casiIgual(suma.y, 0.0) && casiIgual(suma.z, 4.0));

    Vector3 resta = a - b;
    assert(casiIgual(resta.x, -3.0) && casiIgual(resta.y, 4.0) && casiIgual(resta.z, 2.0));

    // Producto por escalar
    Vector3 esc = a * 2.5;
    assert(casiIgual(esc.x, 2.5) && casiIgual(esc.y, 5.0) && casiIgual(esc.z, 7.5));

    // Producto punto
    double punto = a.dot(b);
    assert(casiIgual(punto, 3.0)); // 4 - 4 + 3 = 3

    // Norma y normalización
    Vector3 v(3.0, 4.0, 0.0);
    assert(casiIgual(v.norm(), 5.0));
    Vector3 u = v.normalize();
    assert(casiIgual(u.norm(), 1.0));
    assert(casiIgual(u.x, 0.6) && casiIgual(u.y, 0.8) && casiIgual(u.z, 0.0));

    std::cout << "[OK] Pruebas de Vector3 superadas.\n";
}

void probarEsfera()
{
    Material mat(Vector3(1.0, 0.0, 0.0));
    Sphere esfera(Vector3(0.0, 0.0, -5.0), 1.0, mat);
    HitRecord rec;

    // Impacto frontal
    Ray rayoImpacto(Vector3(0.0, 0.0, 0.0), Vector3(0.0, 0.0, -1.0));
    assert(esfera.hit(rayoImpacto, 0.001, 100.0, rec));
    assert(casiIgual(rec.t, 4.0));
    assert(casiIgual(rec.punto.z, -4.0));
    assert(casiIgual(rec.normal.z, 1.0));

    // Rayo que no toca la esfera
    Ray rayoFallo(Vector3(0.0, 3.0, 0.0), Vector3(0.0, 0.0, -1.0));
    assert(!esfera.hit(rayoFallo, 0.001, 100.0, rec));

    std::cout << "[OK] Pruebas de intersección rayo-esfera superadas.\n";
}

void probarPlano()
{
    Material mat(Vector3(0.8, 0.8, 0.8));
    Plane plano(Vector3(0.0, -1.0, 0.0), Vector3(0.0, 1.0, 0.0), mat);
    HitRecord rec;

    // Rayo hacia abajo que choca con el plano
    Ray rayoAbajo(Vector3(0.0, 1.0, 0.0), Vector3(0.0, -1.0, 0.0));
    assert(plano.hit(rayoAbajo, 0.001, 100.0, rec));
    assert(casiIgual(rec.t, 2.0));
    assert(casiIgual(rec.punto.y, -1.0));
    assert(casiIgual(rec.normal.y, 1.0));

    // Rayo paralelo al plano (no debe impactar)
    Ray rayoParalelo(Vector3(0.0, 1.0, 0.0), Vector3(1.0, 0.0, 0.0));
    assert(!plano.hit(rayoParalelo, 0.001, 100.0, rec));

    std::cout << "[OK] Pruebas de intersección rayo-plano superadas.\n";
}

void probarSceneLoader()
{
    // 1. Escena JSON válida
    std::string jsonValido = R"({
        "imagen": { "ancho": 400, "alto": 225 },
        "camara": { "posicion": [0, 1, 3], "mira_a": [0, 0, -3], "fov": 60 },
        "fondo": [0.6, 0.8, 1.0],
        "luz_ambiental": 0.1,
        "luces": [ { "posicion": [5, 5, 0], "intensidad": 1.0 } ],
        "objetos": [
            { "tipo": "esfera", "centro": [0, 0, -3], "radio": 1, "color": [0.9, 0.3, 0.2] },
            { "tipo": "plano", "punto": [0, -1, 0], "normal": [0, 1, 0], "color": [0.8, 0.8, 0.8] }
        ]
    })";

    RenderConfig cfg = SceneLoader::loadFromString(jsonValido);
    assert(cfg.ancho == 400 && cfg.alto == 225);

    // 2. Archivo inexistente debe lanzar excepción controlada
    bool falloArchivo = false;
    try
    {
        SceneLoader::loadFromFile("ruta_inexistente_12345.json");
    }
    catch (const std::exception &)
    {
        falloArchivo = true;
    }
    assert(falloArchivo);

    // 3. JSON con error de sintaxis o campo faltante debe lanzar excepción
    bool falloSintaxis = false;
    try
    {
        SceneLoader::loadFromString("{ \"imagen\": { \"ancho\": 400 ");
    }
    catch (const std::exception &)
    {
        falloSintaxis = true;
    }
    assert(falloSintaxis);

    bool falloCampo = false;
    try
    {
        SceneLoader::loadFromString("{ \"imagen\": { \"ancho\": 400, \"alto\": 225 } }");
    }
    catch (const std::exception &)
    {
        falloCampo = true;
    }
    assert(falloCampo);

    std::cout << "[OK] Pruebas de lectura y errores de SceneLoader superadas.\n";
}

int main()
{
    std::cout << "Ejecutando suite de pruebas unitarias...\n";
    probarVectores();
    probarEsfera();
    probarPlano();
    probarSceneLoader();
    std::cout << "Todas las pruebas unitarias pasaron exitosamente.\n";
    return 0;
}