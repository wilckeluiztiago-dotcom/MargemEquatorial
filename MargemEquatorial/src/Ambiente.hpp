#ifndef AMBIENTE_HPP
#define AMBIENTE_HPP

#include <tuple>
#include <vector>
#include <string>

// Estrutura para ponto da grid
struct PontoGrid {
    double x, y;
    double u_curr, v_curr;
    double u_wind, v_wind;
};

class Ambiente {
public:
    Ambiente();

    // Carregar dados de arquivo CSV
    void carregarDados(const std::string& arquivo_csv);

    // Retorna a velocidade da corrente (u, v, w) em m/s na posição (x, y, z)
    // Interpolada bilinearmente da grid carregada
    std::tuple<double, double, double> getCorrente(double x_m, double y_m, double z_m, double tempo_s);

    // Retorna a velocidade do vento (u, v) em m/s na posição (x, y)
    std::tuple<double, double> getVento(double x_m, double y_m, double tempo_s);

    // Retorna a densidade da água do mar em kg/m^3
    double getDensidadeAgua(double x_m, double y_m);

    // Retorna a difusividade turbulenta (m^2/s)
    double getDifusividade(double x_m, double y_m);

private:
    std::vector<PontoGrid> grid;
    bool dados_carregados;
    
    // Grid bounds para busca rápida (assumindo grid regular por simplicidade ou busca linear por KNN simples se desordenado)
    // Para otimização real: Quadtree ou indexação 2D. Aqui faremos busca por distância para interpolação (Inverse Distance Weighting)
    // ou simplesmente busca do vizinho mais próximo se grid muito densa.
    // Melhor: Assumir grid regular e calcular índices.
    
    double x_min, x_max, dx;
    double y_min, y_max, dy;
    int nx, ny;

    // Métodos auxiliares
    std::tuple<double, double, double, double> interpolar(double x, double y);
};

#endif // AMBIENTE_HPP
