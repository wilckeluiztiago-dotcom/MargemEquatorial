#ifndef PARTICULA_HPP
#define PARTICULA_HPP

#include <string>

// Enum para o estado da partícula
enum class EstadoParticula {
    Flutuando,
    Dispersa,
    Evaporada,
    NaCosta, // Beached
    Fundo,   // Sedimentada
    SaiuDoDominio
};

class Particula {
public:
    // Construtor
    Particula(int id, double x_inicial, double y_inicial, double massa_inicial);

    // Métodos de Acesso (Getters)
    int getId() const;
    double getX() const;
    double getY() const;
    double getZ() const; // Profundidade (positiva para baixo)
    double getMassa() const;
    double getIdade() const; // Em segundos
    EstadoParticula getEstado() const;

    // Métodos de Modificação (Setters/Action)
    void mover(double dx, double dy, double dz);
    void envelhecer(double dt);
    void setEstado(EstadoParticula novo_estado);
    void reduzirMassa(double quantidade);
    void setDensidade(double nova_densidade);
    double getDensidade() const;
    
    // V2: Emulsificação
    void setViscosidade(double nova_viscosidade);
    double getViscosidade() const;
    void setTeorAgua(double novo_teor);
    double getTeorAgua() const;

    // V3: Microfísica
    void setDiametro(double novo_diametro);
    double getDiametro() const;

private:
    int id;
    double x; // Longitude (graus ou metros, a definir no sistema) -> Vamos usar metros (Cartesiano local)
    double y; // Latitude (graus ou metros)
    double z; // Profundidade (m)
    
    double massa; // kg
    double densidade; // kg/m^3
    double idade; // segundos

    // V2
    double viscosidade; // cSt ou Pa.s
    double teor_agua; // 0.0 a 1.0 (fração)

    // V3
    double diametro; // metros

    EstadoParticula estado;
};

#endif // PARTICULA_HPP
