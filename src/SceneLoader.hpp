#ifndef SCENELOADER_HPP
#define SCENELOADER_HPP

#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cctype>
#include <memory>
#include "Vector.hpp"
#include "Camera.hpp"
#include "Material.hpp"
#include "Light.hpp"
#include "Scene.hpp"
#include "geometry/Sphere.hpp"
#include "geometry/Plane.hpp"

// Representación de un nodo JSON en C++17 estándar
struct JsonValue
{
    enum class Type { Null, Bool, Number, String, Array, Object };

    Type type = Type::Null;
    bool bool_val = false;
    double num_val = 0.0;
    std::string str_val;
    std::vector<JsonValue> arr_val;
    std::map<std::string, JsonValue> obj_val;

    bool hasKey(const std::string &key) const
    {
        return type == Type::Object && obj_val.find(key) != obj_val.end();
    }

    const JsonValue &at(const std::string &key) const
    {
        if (type != Type::Object)
            throw std::runtime_error("Se esperaba un objeto JSON al buscar la clave '" + key + "'.");
        auto it = obj_val.find(key);
        if (it == obj_val.end())
            throw std::runtime_error("Falta el campo obligatorio '" + key + "' en el JSON.");
        return it->second;
    }

    double asNumber(const std::string &contexto = "") const
    {
        if (type != Type::Number)
            throw std::runtime_error("Se esperaba un número" + (contexto.empty() ? "." : " en '" + contexto + "'."));
        return num_val;
    }

    const std::string &asString(const std::string &contexto = "") const
    {
        if (type != Type::String)
            throw std::runtime_error("Se esperaba una cadena de texto" + (contexto.empty() ? "." : " en '" + contexto + "'."));
        return str_val;
    }

    const std::vector<JsonValue> &asArray(const std::string &contexto = "") const
    {
        if (type != Type::Array)
            throw std::runtime_error("Se esperaba un arreglo" + (contexto.empty() ? "." : " en '" + contexto + "'."));
        return arr_val;
    }
};

// Parser recursivo descendente para JSON estándar
class JsonParser
{
private:
    const std::string &src;
    size_t pos = 0;

    void skipWhitespace()
    {
        while (pos < src.size() && std::isspace(static_cast<unsigned char>(src[pos])))
            ++pos;
    }

    char peek()
    {
        skipWhitespace();
        if (pos >= src.size())
            throw std::runtime_error("Fin inesperado del archivo JSON.");
        return src[pos];
    }

    JsonValue parseValue()
    {
        char c = peek();
        if (c == '{') return parseObject();
        if (c == '[') return parseArray();
        if (c == '"') return parseString();
        if (c == 't' || c == 'f') return parseBool();
        if (c == 'n') return parseNull();
        if (c == '-' || std::isdigit(static_cast<unsigned char>(c))) return parseNumber();
        throw std::runtime_error(std::string("Carácter inesperado en JSON: '") + c + "'.");
    }

    JsonValue parseObject()
    {
        JsonValue val;
        val.type = JsonValue::Type::Object;
        ++pos; // '{'

        if (peek() == '}')
        {
            ++pos;
            return val;
        }

        while (true)
        {
            if (peek() != '"')
                throw std::runtime_error("Se esperaba una clave entre comillas en el objeto JSON.");
            std::string key = parseString().str_val;

            if (peek() != ':')
                throw std::runtime_error("Se esperaba ':' después de la clave '" + key + "'.");
            ++pos; // ':'

            val.obj_val[key] = parseValue();

            char next = peek();
            if (next == '}')
            {
                ++pos;
                break;
            }
            if (next != ',')
                throw std::runtime_error("Se esperaba ',' o '}' en el objeto JSON.");
            ++pos; // ','
        }
        return val;
    }

    JsonValue parseArray()
    {
        JsonValue val;
        val.type = JsonValue::Type::Array;
        ++pos; // '['

        if (peek() == ']')
        {
            ++pos;
            return val;
        }

        while (true)
        {
            val.arr_val.push_back(parseValue());
            char next = peek();
            if (next == ']')
            {
                ++pos;
                break;
            }
            if (next != ',')
                throw std::runtime_error("Se esperaba ',' o ']' en el arreglo JSON.");
            ++pos; // ','
        }
        return val;
    }

    JsonValue parseString()
    {
        JsonValue val;
        val.type = JsonValue::Type::String;
        ++pos; // '"'
        while (pos < src.size() && src[pos] != '"')
        {
            if (src[pos] == '\\' && pos + 1 < src.size())
            {
                ++pos;
                switch (src[pos])
                {
                case '"': val.str_val += '"'; break;
                case '\\': val.str_val += '\\'; break;
                case 'n': val.str_val += '\n'; break;
                case 't': val.str_val += '\t'; break;
                default: val.str_val += src[pos]; break;
                }
            }
            else
            {
                val.str_val += src[pos];
            }
            ++pos;
        }
        if (pos >= src.size())
            throw std::runtime_error("Cadena sin comilla de cierre en JSON.");
        ++pos; // '"'
        return val;
    }

    JsonValue parseNumber()
    {
        size_t start = pos;
        if (src[pos] == '-') ++pos;
        while (pos < src.size() && std::isdigit(static_cast<unsigned char>(src[pos]))) ++pos;
        if (pos < src.size() && src[pos] == '.')
        {
            ++pos;
            while (pos < src.size() && std::isdigit(static_cast<unsigned char>(src[pos]))) ++pos;
        }
        if (pos < src.size() && (src[pos] == 'e' || src[pos] == 'E'))
        {
            ++pos;
            if (pos < src.size() && (src[pos] == '+' || src[pos] == '-')) ++pos;
            while (pos < src.size() && std::isdigit(static_cast<unsigned char>(src[pos]))) ++pos;
        }

        JsonValue val;
        val.type = JsonValue::Type::Number;
        try
        {
            val.num_val = std::stod(src.substr(start, pos - start));
        }
        catch (...)
        {
            throw std::runtime_error("Número inválido en el archivo JSON.");
        }
        return val;
    }

    JsonValue parseBool()
    {
        JsonValue val;
        val.type = JsonValue::Type::Bool;
        if (src.compare(pos, 4, "true") == 0)
        {
            val.bool_val = true;
            pos += 4;
            return val;
        }
        if (src.compare(pos, 5, "false") == 0)
        {
            val.bool_val = false;
            pos += 5;
            return val;
        }
        throw std::runtime_error("Token booleano inválido en JSON.");
    }

    JsonValue parseNull()
    {
        if (src.compare(pos, 4, "null") == 0)
        {
            pos += 4;
            return JsonValue{};
        }
        throw std::runtime_error("Token 'null' inválido en JSON.");
    }

public:
    explicit JsonParser(const std::string &source) : src(source) {}

    JsonValue parse()
    {
        JsonValue root = parseValue();
        skipWhitespace();
        if (pos != src.size())
            throw std::runtime_error("Contenido extra inesperado al final del JSON.");
        return root;
    }
};

// Configuración completa cargada desde un JSON de escena
struct RenderConfig
{
    int ancho = 400;
    int alto = 225;
    Camera camara;
    Scene escena;
};

class SceneLoader
{
private:
    static Vector3 parseVector3(const JsonValue &node, const std::string &nombre)
    {
        const auto &arr = node.asArray(nombre);
        if (arr.size() != 3)
            throw std::runtime_error("El campo '" + nombre + "' debe tener exactamente 3 elementos [x, y, z].");
        return Vector3(
            arr[0].asNumber(nombre + "[0]"),
            arr[1].asNumber(nombre + "[1]"),
            arr[2].asNumber(nombre + "[2]")
        );
    }

    static Material parseMaterial(const JsonValue &objNode)
    {
        Vector3 color = parseVector3(objNode.at("color"), "color");
        double ambiente = objNode.hasKey("ambiente") ? objNode.at("ambiente").asNumber("ambiente") : -1.0;
        double difuso = objNode.hasKey("difuso") ? objNode.at("difuso").asNumber("difuso") : 1.0;
        double especular = objNode.hasKey("especular") ? objNode.at("especular").asNumber("especular") : 0.0;
        double shininess = objNode.hasKey("shininess") ? objNode.at("shininess").asNumber("shininess") : 32.0;
        double reflectividad = objNode.hasKey("reflectividad") ? objNode.at("reflectividad").asNumber("reflectividad") : 0.0;

        return Material(color, ambiente, difuso, especular, shininess, reflectividad);
    }

public:
    static RenderConfig loadFromString(const std::string &contenidoJson)
    {
        JsonParser parser(contenidoJson);
        JsonValue root = parser.parse();

        if (root.type != JsonValue::Type::Object)
            throw std::runtime_error("La raíz del JSON debe ser un objeto { ... }.");

        RenderConfig cfg;

        // 1. Imagen
        const auto &imgNode = root.at("imagen");
        cfg.ancho = static_cast<int>(imgNode.at("ancho").asNumber("imagen.ancho"));
        cfg.alto = static_cast<int>(imgNode.at("alto").asNumber("imagen.alto"));
        if (cfg.ancho <= 0 || cfg.alto <= 0)
            throw std::runtime_error("Las dimensiones de 'imagen' deben ser mayores a 0.");

        // 2. Cámara
        const auto &camNode = root.at("camara");
        Vector3 pos = parseVector3(camNode.at("posicion"), "camara.posicion");
        Vector3 mira = parseVector3(camNode.at("mira_a"), "camara.mira_a");
        double fov = camNode.at("fov").asNumber("camara.fov");
        if (fov <= 0.0 || fov >= 180.0)
            throw std::runtime_error("El campo 'camara.fov' debe estar entre 0 y 180 grados.");

        double aspect_ratio = static_cast<double>(cfg.ancho) / cfg.alto;
        cfg.camara = Camera(pos, mira, fov, aspect_ratio);

        // 3. Fondo y luz ambiental global
        Vector3 fondo = parseVector3(root.at("fondo"), "fondo");
        double luz_amb = root.at("luz_ambiental").asNumber("luz_ambiental");
        cfg.escena.setBackground(fondo);
        cfg.escena.setAmbientLight(luz_amb);

        // 4. Luces
        const auto &lucesArr = root.at("luces").asArray("luces");
        for (size_t i = 0; i < lucesArr.size(); ++i)
        {
            const auto &luzNode = lucesArr[i];
            Vector3 lpos = parseVector3(luzNode.at("posicion"), "luces[" + std::to_string(i) + "].posicion");
            double intensidad = luzNode.at("intensidad").asNumber("luces[" + std::to_string(i) + "].intensidad");
            Vector3 lcolor = luzNode.hasKey("color")
                                 ? parseVector3(luzNode.at("color"), "luces[" + std::to_string(i) + "].color")
                                 : Vector3(1.0, 1.0, 1.0);
            cfg.escena.addLight(PointLight(lpos, lcolor, intensidad));
        }

        // 5. Objetos
        const auto &objsArr = root.at("objetos").asArray("objetos");
        for (size_t i = 0; i < objsArr.size(); ++i)
        {
            const auto &objNode = objsArr[i];
            std::string tipo = objNode.at("tipo").asString("objetos[" + std::to_string(i) + "].tipo");
            Material mat = parseMaterial(objNode);

            if (tipo == "esfera")
            {
                Vector3 centro = parseVector3(objNode.at("centro"), "esfera.centro");
                double radio = objNode.at("radio").asNumber("esfera.radio");
                if (radio <= 0.0)
                    throw std::runtime_error("El radio de la esfera debe ser mayor a 0.");
                cfg.escena.addObject(std::make_unique<Sphere>(centro, radio, mat));
            }
            else if (tipo == "plano")
            {
                Vector3 punto = parseVector3(objNode.at("punto"), "plano.punto");
                Vector3 normal = parseVector3(objNode.at("normal"), "plano.normal");
                if (normal.norm() == 0.0)
                    throw std::runtime_error("La normal de un plano no puede ser el vector cero.");
                cfg.escena.addObject(std::make_unique<Plane>(punto, normal, mat));
            }
            else
            {
                throw std::runtime_error("Tipo de objeto desconocido en JSON: '" + tipo + "'.");
            }
        }

        return cfg;
    }

    static RenderConfig loadFromFile(const std::string &rutaArchivo)
    {
        std::ifstream archivo(rutaArchivo);
        if (!archivo.is_open())
            throw std::runtime_error("No se pudo abrir el archivo de escena: '" + rutaArchivo + "'.");

        std::stringstream buffer;
        buffer << archivo.rdbuf();
        return loadFromString(buffer.str());
    }
};

#endif