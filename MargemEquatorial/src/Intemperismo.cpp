#include "Intemperismo.hpp"
#include <cmath>
#include <random>
#include <iostream>

// Gerador global para simplificação
static std::mt19937 gen(12345);
static std::uniform_real_distribution<> dis(0.0, 1.0);

Intemperismo::Intemperismo() {}

void Intemperismo::aplicar(Particula& p, Ambiente& amb, double dt) {
    if (p.getEstado() != EstadoParticula::Flutuando) return;

    // Obter dados do ambiente
    auto [u_vento, v_vento] = amb.getVento(p.getX(), p.getY(), p.getIdade());
    double vel_vento = std::sqrt(u_vento*u_vento + v_vento*v_vento);
    double densidade_agua = amb.getDensidadeAgua(p.getX(), p.getY());

    // 1. Evaporação
    // Reduz massa da partícula
    double taxa_evap = calcularTaxaEvaporacao(p, vel_vento, dt);
    p.reduzirMassa(taxa_evap);

    // Se massa for muito pequena, considera totalmente evaporada
    if (p.getMassa() < 0.01) { // 1% da massa inicial (assumindo 1.0)
        p.setEstado(EstadoParticula::Evaporada);
        return;
    }

    // Aumenta densidade devido à perda de leves
    // Simplificado: densidade aumenta até certo limite
    double nova_densidade = p.getDensidade() + (taxa_evap * 100.0);
    if (nova_densidade > 1020.0) nova_densidade = 1020.0; // Limite físico
    p.setDensidade(nova_densidade);

    // 1.1 Emulsificação (V2)
    calcularEmulsificacao(p, vel_vento, dt);

    // 2. Movimento Vertical (V3 - Stokes + Turbulência)
    // Velocidade Terminal (Lei de Stokes)
    // w = g * d^2 * (rho_agua - rho_oleo) / (18 * mu_agua)
    double g = 9.81;
    double mu_agua = 0.001; // Viscosidade dinâmica da água (Pa.s)
    double d = p.getDiametro();
    double delta_rho = densidade_agua - p.getDensidade();
    
    // Stokes velocity (positiva = subindo)
    double w_stokes = (g * d * d * delta_rho) / (18.0 * mu_agua); 
    
    // Dispersão Turbulenta Vertical
    // Difusividade vertical (Eddy diffusivity)
    double K_z = 0.01; // m^2/s (fixo simplificado)
    double r_z = std::sqrt(2.0 * K_z * dt);
    double dz_diff = r_z * std::normal_distribution<>(0.0, 1.0)(gen);
    
    double dz_total = (w_stokes * dt) + dz_diff;
    
    // Mover verticalmente (z é positivo para baixo, então subtraímos w_stokes)
    // Se w_stokes > 0 (subindo), z diminui.
    // Mas a convenção no Particula::mover era +dz = descendo? Vamos checar.
    // Particula.cpp: z += dz; if (z<0) z=0;
    // Se w_stokes é velocidade de SUBIDA, então dz de advecção deve ser negativo.
    p.mover(0, 0, -w_stokes * dt + dz_diff);
    
    // Checar estado (se estiver muito fundo, vira disperso)
    if (p.getZ() > 5.0) { // Mais de 5m de profundidade -> Disperso na coluna
         p.setEstado(EstadoParticula::Dispersa);
    } else {
         p.setEstado(EstadoParticula::Flutuando);
    }

    // 3. Interação Óleo-Sedimento (OSA) - Mantido igual
    if (densidade_agua < 1015.0) { // Indicativo de pluma
        if (verificarInteracaoSedimento(p, densidade_agua)) {
            // Aumenta densidade drasticamente e afunda
            p.setDensidade(1100.0);
            // Com densidade > agua, w_stokes será negativo (descendo), então -(-w) = descendo
            // O loop físico cuidará do afundamento natural agora
        }
    }
}

double Intemperismo::calcularTaxaEvaporacao(const Particula& p, double velocidade_vento, double dt) {
    // Modelo simplificado baseado em Stiver e Mackay
    // Taxa depende da "fração evaporada" e do vento
    
    // Supondo massa inicial 1.0, massa atual p.getMassa()
    // Fração restante
    double f = p.getMassa(); // Se normalizado
    
    // Taxa decresce exponencialmente com a idade/massa perdida
    double K = 0.0025 * std::pow(velocidade_vento, 0.78); // Coeficiente de transferência de massa
    double evaporado = K * f * dt; 
    
    return evaporado;
}

void Intemperismo::calcularEmulsificacao(Particula& p, double velocidade_vento, double dt) {
    // Modelo simplificado de taxa de absorção de água
    // dY/dt = K * (Y_max - Y) * (1 + W_wind)^2
    
    double Y_atual = p.getTeorAgua();
    double Y_max = 0.75; // 75% água (Mousse estável)
    
    if (Y_atual >= Y_max) return;

    double K_em = 2.0e-6; // Constante cinética lenta
    double fator_vento = std::pow(velocidade_vento + 1.0, 2.0); // Vento agita e mistura
    
    double dY = K_em * (Y_max - Y_atual) * fator_vento * dt;
    double Y_novo = Y_atual + dY;
    if (Y_novo > Y_max) Y_novo = Y_max;
    
    p.setTeorAgua(Y_novo);

    // Atualizar Viscosidade (Mooney equation simplificada)
    // mu = mu0 * exp (2.5 * Y / (1 - 0.65 * Y))
    double mu0 = 10.0; // Viscosidade inicial do óleo (cSt)
    double argumento = (2.5 * Y_novo) / (1.0 - 0.65 * Y_novo);
    double nova_viscosidade = mu0 * std::exp(argumento);
    
    // Aumentar densidade ligeiramente com água
    double dens_oleo = p.getDensidade();
    double dens_agua = 1025.0;
    double nova_dens_composta = dens_oleo * (1.0 - Y_novo) + dens_agua * Y_novo;
    
    p.setDensidade(nova_dens_composta);
    p.setViscosidade(nova_viscosidade);
}

bool Intemperismo::verificarDispersaoNatural(const Particula& p, double velocidade_vento, double dt) {
    if (velocidade_vento < 5.0) return false;

    // Probabilidade aumenta com vento^2
    double prob = 0.0001 * (velocidade_vento - 5.0) * dt;
    return dis(gen) < prob;
}

bool Intemperismo::verificarInteracaoSedimento(const Particula& p, double densidade_agua) {
    // Probabilidade baixa, mas existente em zonas de pluma
    const double PROB_OSA = 0.001; // por passo de tempo na pluma
    if (densidade_agua < 1010.0) { // Pluma muito forte
         return dis(gen) < (PROB_OSA * 5.0);
    }
    return dis(gen) < PROB_OSA;
}
