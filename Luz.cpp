#include "Luz.h"
#include <algorithm>

namespace PAG {

    Luz::Luz() {} // Constructor por defecto
    Luz::~Luz() {} // Destructor

    // Constructor parametrizado
    Luz::Luz(TipoLuz tipoInicial) : tipo(tipoInicial) {}

    // Getters y Setters
    TipoLuz Luz::getTipo() const {
        return tipo;
    }
    void Luz::setTipo(TipoLuz nuevoTipo) {
        tipo = nuevoTipo;
    }

    bool Luz::isEncendida() const {
        return encendida;
    }
    void Luz::setEncendida(bool estado) {
        encendida = estado;
    }

    glm::vec3& Luz::getIa() {
        return Ia;
    }
    void Luz::setIa(const glm::vec3& color) {
        Ia = color;
    }

    glm::vec3& Luz::getId() {
        return Id;
    }
    void Luz::setId(const glm::vec3& color) {
        Id = color;
    }

    glm::vec3& Luz::getIs() {
        return Is;
    }
    void Luz::setIs(const glm::vec3& color) {
        Is = color;
    }

    glm::vec3& Luz::getPosicion() {
        return posicion;
    }
    void Luz::setPosicion(const glm::vec3& pos) {
        posicion = pos;
    }

    glm::vec3& Luz::getDireccion() {
        return direccion;
    }
    void Luz::setDireccion(const glm::vec3& dir) {
        direccion = dir;
    }

    float Luz::getGamma() const {
        return gamma;
    }
    void Luz::setGamma(float anguloGrados) {
        gamma = std::clamp(anguloGrados, 1.0f, 89.0f);
    }

    float Luz::getExponenteBordes() const {
        return exponenteBordes;
    }
    void Luz::setExponenteBordes(float s) {
        exponenteBordes = std::max(0.0f, s);
    }
}