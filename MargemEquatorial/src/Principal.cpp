#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <random>
#include <chrono>

#include "Particula.hpp"
#include "Ambiente.hpp"
#include "Intemperismo.hpp"

// Configurações da Simulação
const int NUM_PARTICULAS = 2000;
const double DT = 3600.0; // 1 hora
const double TEMPO_TOTAL = 15.0 * 24.0 * 3600.0; // 15 dias

// Limites do Domínio (Metros locais, 0,0 centro aproximado)
// Vamos assumir uma área de 1000km x 1000km
// X: Oeste (-) a Leste (+)
// Y: Sul (-) a Norte (+)

int main() {
    std::cout << "Iniciando Simulação de Derramamento de Óleo na Margem Equatorial..." << std::endl;

    // 1. Inicialização
    Ambiente ambiente;
    ambiente.carregarDados("data/dados_ambientais.csv");
    
    Intemperismo intemperismo;
    std::vector<Particula> mancha;

    // Ponto de derramamento (Foz do Amazonas estimada/offshore)
    double spill_x = -100000.0; // 100km a Oeste (simplificado)
    double spill_y = 0.0;       // Equador
    
    std::mt19937 gen(std::random_device{}());
    std::normal_distribution<> gauss(0.0, 5000.0); // Espalhamento inicial 5km
    
    // Distribuição Log-Normal para Diâmetros (Média ~200um)
    // log(D) ~ N(mu, sigma)
    // D_medio = 200e-6 m. Sigma = 0.5
    std::lognormal_distribution<> dsd(std::log(0.0002), 0.5);

    for (int i = 0; i < NUM_PARTICULAS; ++i) {
        double px = spill_x + gauss(gen);
        double py = spill_y + gauss(gen);
        Particula p(i, px, py, 1.0);
        
        // Atribuir diâmetro
        double diam = dsd(gen);
        if (diam < 1e-6) diam = 1e-6; // Minimo 1um
        if (diam > 0.005) diam = 0.005; // Maximo 5mm
        p.setDiametro(diam);
        
        mancha.push_back(p); 
    }

    // Arquivo de saída csv
    std::ofstream arquivo_saida("saida/trajetorias.csv");
    arquivo_saida << "tempo,id,x,y,z,status,diametro\n"; // Header atualizado

    // 2. Loop Principal
    double tempo_atual = 0.0;
    int passo = 0;

    while (tempo_atual < TEMPO_TOTAL) {
        // Output a cada 24h (ou mais frequente para animação)
        // Salvando a cada passo por enquanto para debug, mas cuidado com tamanho
        // Vamos salvar a cada 6h
        bool salvar = (passo % 6 == 0); 

        for (auto& p : mancha) {
            if (p.getEstado() == EstadoParticula::Evaporada || 
                p.getEstado() == EstadoParticula::Fundo ||
                p.getEstado() == EstadoParticula::SaiuDoDominio) {
                // Não processa partículas "mortas"
                if (salvar) {
                     arquivo_saida << tempo_atual << "," << p.getId() << "," 
                                   << p.getX() << "," << p.getY() << "," << p.getZ() << "," 
                                   << static_cast<int>(p.getEstado()) << ","
                                   << p.getDiametro() << "\n"; // Exportar Diametro
                }
                continue;
            }

            // A. Advecção (Ambiente)
            auto [u_corr, v_corr, w_corr] = ambiente.getCorrente(p.getX(), p.getY(), p.getZ(), tempo_atual);
            auto [u_vento, v_vento] = ambiente.getVento(p.getX(), p.getY(), tempo_atual);
            
            // Movimento da partícula = Corrente + 3% do Vento (Deriva de Stokes/Vento) + Difusão
            // Difusão (Random Walk)
            double D = ambiente.getDifusividade(p.getX(), p.getY());
            double r = std::sqrt(2.0 * D * DT);
            double theta = 2.0 * M_PI * std::uniform_real_distribution<>(0,1)(gen);
            double dx_diff = r * std::cos(theta);
            double dy_diff = r * std::sin(theta);

            double dx = (u_corr + 0.03 * u_vento) * DT + dx_diff;
            double dy = (v_corr + 0.03 * v_vento) * DT + dy_diff;
            double dz = w_corr * DT; // Simplificado

            p.mover(dx, dy, dz);
            
            // B. Intemperismo
            intemperismo.aplicar(p, ambiente, DT);
            p.envelhecer(DT);

            // C. Checagem de Fronteira/Costa
            // Costa aproximada (Y = X/2 + C... reta simples para teste)
            // Se Y (Norte) for muito baixo, tocou na costa
            if (p.getY() < -200000) { // Limite Sul arbitrário
                p.setEstado(EstadoParticula::NaCosta);
            }

            if (salvar) {
                arquivo_saida << tempo_atual << "," << p.getId() << "," 
                              << p.getX() << "," << p.getY() << "," << p.getZ() << "," 
                              << static_cast<int>(p.getEstado()) << ","
                              << p.getDiametro() << "\n";
            }
        }

        tempo_atual += DT;
        passo++;
    }

    arquivo_saida.close();
    std::cout << "Simulação concluída. Dados salvos em saida/trajetorias.csv" << std::endl;

    return 0;
}
