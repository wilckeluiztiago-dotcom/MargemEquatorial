#include "Particula.hpp"

Particula::Particula(int id, double x_inicial, double y_inicial, double massa_inicial)
    : id(id), x(x_inicial), y(y_inicial), z(0.0), massa(massa_inicial), 
      densidade(850.0), // Densidade típica de óleo cru leve/médio
      idade(0.0), viscosidade(10.0), teor_agua(0.0), // 10 cSt inicial
      estado(EstadoParticula::Flutuando) {
}

int Particula::getId() const {
    return id;
}

double Particula::getX() const {
    return x;
}

double Particula::getY() const {
    return y;
}

double Particula::getZ() const {
    return z;
}

double Particula::getMassa() const {
    return massa;
}

double Particula::getIdade() const {
    return idade;
}

EstadoParticula Particula::getEstado() const {
    return estado;
}

void Particula::mover(double dx, double dy, double dz) {
    if (estado == EstadoParticula::Flutuando || estado == EstadoParticula::Dispersa) {
        x += dx;
        y += dy;
        z += dz;
        
        // Impedir que a partícula suba acima da superfície
        if (z < 0) z = 0; 
    }
}

void Particula::envelhecer(double dt) {
    idade += dt;
}

void Particula::setEstado(EstadoParticula novo_estado) {
    estado = novo_estado;
}

void Particula::reduzirMassa(double quantidade) {
    massa -= quantidade;
    if (massa < 0) massa = 0;
}

void Particula::setDensidade(double nova_densidade) {
    densidade = nova_densidade;
}

double Particula::getDensidade() const {
    return densidade;
}

void Particula::setViscosidade(double nova_viscosidade) {
    viscosidade = nova_viscosidade;
}

double Particula::getViscosidade() const {
    return viscosidade;
}

void Particula::setTeorAgua(double novo_teor) {
    teor_agua = novo_teor;
}

double Particula::getTeorAgua() const {
    return teor_agua;
}

void Particula::setDiametro(double novo_diametro) {
    diametro = novo_diametro;
}

double Particula::getDiametro() const {
    return diametro;
}
