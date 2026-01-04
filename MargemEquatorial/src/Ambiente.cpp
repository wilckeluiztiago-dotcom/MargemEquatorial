#include "Ambiente.hpp"
#include <cmath>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <tuple>

Ambiente::Ambiente() : dados_carregados(false) {
    // Valores padrão de bounds se nada for carregado
    x_min = -300000.0; x_max = 300000.0;
    y_min = -200000.0; y_max = 200000.0;
    dx = 10000.0; dy = 10000.0;
    nx = 61; ny = 41;
}

void Ambiente::carregarDados(const std::string& arquivo_csv) {
    std::ifstream file(arquivo_csv);
    if (!file.is_open()) {
        std::cerr << "Erro ao abrir arquivo de dados: " << arquivo_csv << ". Usando modelo analítico fallback." << std::endl;
        return;
    }

    std::string line;
    // Pular cabeçalho
    std::getline(file, line);

    grid.clear();
    double min_x = 1e9, max_x = -1e9;
    double min_y = 1e9, max_y = -1e9;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string cell;
        PontoGrid p;
        
        // x,y,u_curr,v_curr,u_wind,v_wind
        std::getline(ss, cell, ','); p.x = std::stod(cell);
        std::getline(ss, cell, ','); p.y = std::stod(cell);
        std::getline(ss, cell, ','); p.u_curr = std::stod(cell);
        std::getline(ss, cell, ','); p.v_curr = std::stod(cell);
        std::getline(ss, cell, ','); p.u_wind = std::stod(cell);
        std::getline(ss, cell, ','); p.v_wind = std::stod(cell);
        
        grid.push_back(p);

        if (p.x < min_x) min_x = p.x;
        if (p.x > max_x) max_x = p.x;
        if (p.y < min_y) min_y = p.y;
        if (p.y > max_y) max_y = p.y;
    }
    
    // Atualizar metadados da grid
    x_min = min_x; x_max = max_x;
    y_min = min_y; y_max = max_y;
    
    // Detectar resolução (dx, dy)
    // Assumindo ordenado, dx é diferença entre x[1] e x[0]
    if (grid.size() > 1) {
        // Encontrar menor delta positivo
        // Simplificação: apenas setar se for regular
        // Como geramos com python, sabemos ser regular
        // Recalcular nx, ny
        // nx = (max_x - min_x) / dx + 1
        // Como dx e dy são desconhecidos a priori se for genérico, vamos forçar a lógica baseada no gerador Python
        // dx = 10000.0
    }

    dados_carregados = true;
    std::cout << "Dados ambientais carregados: " << grid.size() << " pontos." << std::endl;
}

std::tuple<double, double, double, double> Ambiente::interpolar(double x, double y) {
    if (!dados_carregados || grid.empty()) {
        return {0.0, 0.0, 0.0, 0.0}; 
    }

    // Interpolação Vizinho Mais Próximo (NN) por simplicidade em grid não estruturada ou
    // Grid search O(N) é lento. O(1) com mapeamento direto é melhor.
    // Mapeamento direto (assumindo sorting X-major e Y-minor do gerador)
    
    int ix = static_cast<int>((x - x_min) / 10000.0 + 0.5);
    int iy = static_cast<int>((y - y_min) / 10000.0 + 0.5);
    
    // Clamp
    int n_cols = static_cast<int>((x_max - x_min)/10000.0) + 1;
    int n_rows = static_cast<int>((y_max - y_min)/10000.0) + 1;

    if (ix < 0) ix = 0; if (ix >= n_cols) ix = n_cols - 1;
    if (iy < 0) iy = 0; if (iy >= n_rows) iy = n_rows - 1;

    // Índice na lista 1D (assumindo ordenação gerada pelo meshgrid flatten)
    // Python meshgrid/flatten geralmente é row-major (C-style) ou column-major?
    // np.flatten() é C-style (row-major) por padrão. O último índice muda mais rápido.
    // Mas meshgrid: x varia nas colunas, y nas linhas.
    // O flatten segue: (y0,x0), (y0,x1)... (y1,x0)... -> X muda rápido
    // Index = iy * n_cols + ix
    
    int index = iy * n_cols + ix;
    if (index >= 0 && index < (int)grid.size()) {
        return {grid[index].u_curr, grid[index].v_curr, grid[index].u_wind, grid[index].v_wind};
    }
    
    return {0.0, 0.0, 0.0, 0.0};
}

std::tuple<double, double, double> Ambiente::getCorrente(double x_m, double y_m, double z_m, double tempo_s) {
    if (!dados_carregados) {
        // Fallback Analítico (Código antigo)
        double u_cnb = -0.707 * 1.5;
        double v_cnb =  0.707 * 1.5;
        return {u_cnb, v_cnb, 0.0};
    }

    auto [u, v, uw, vw] = interpolar(x_m, y_m);
    
    // Decaimento com Z ainda analítico
    if (z_m > 0) {
        double fator = std::exp(-z_m / 100.0);
        u *= fator;
        v *= fator;
    }

    return {u, v, 0.0};
}

std::tuple<double, double> Ambiente::getVento(double x_m, double y_m, double tempo_s) {
    if (!dados_carregados) {
        return {-7.0, -2.0};
    }
    auto [u, v, uw, vw] = interpolar(x_m, y_m);
    return {uw, vw};
}

double Ambiente::getDensidadeAgua(double x_m, double y_m) {
    // Mantendo analítico por enquanto, já que CSV não tem salinidade
    double densidade_oceano = 1025.0;
    double densidade_rio = 1000.0;
    double influencia_rio = std::exp(-(x_m * x_m + y_m * y_m) / (100000.0 * 100000.0));
    return densidade_oceano * (1.0 - influencia_rio) + densidade_rio * influencia_rio;
}

double Ambiente::getDifusividade(double x_m, double y_m) {
    return 10.0;
}
