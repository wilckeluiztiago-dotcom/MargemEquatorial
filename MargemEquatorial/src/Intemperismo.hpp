#ifndef INTEMPERISMO_HPP
#define INTEMPERISMO_HPP

#include "Particula.hpp"
#include "Ambiente.hpp"

class Intemperismo {
public:
    Intemperismo();

    // Aplica processos de intemperismo a uma partícula em um passo de tempo dt
    void aplicar(Particula& p, Ambiente& amb, double dt);

private:
    double calcularTaxaEvaporacao(const Particula& p, double velocidade_vento, double dt);
    void calcularEmulsificacao(Particula& p, double velocidade_vento, double dt); // V2
    bool verificarDispersaoNatural(const Particula& p, double velocidade_vento, double dt);
    bool verificarInteracaoSedimento(const Particula& p, double densidade_agua);
};

#endif // INTEMPERISMO_HPP
