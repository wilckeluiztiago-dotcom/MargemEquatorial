# Modelo de Derramamento de Óleo - Margem Equatorial

**Autor**: Luiz Tiago Wilcke  
**Versão**: 1.0.0

## Descrição do Projeto
Este projeto implementa um modelo computacional estocástico (Lagrangeano) para simular o transporte e destino de hidrocarbonetos na Bacia da Foz do Amazonas, na Margem Equatorial Brasileira. O foco principal é analisar a influência da Corrente do Norte do Brasil (CNB), ventos alísios e a pluma do Rio Amazonas na dispersão de manchas de óleo.

## Critérios Técnicos Atendidos

### 1. Dinâmica de Forçantes Ambientais
- **Circulação Oceânica**: Implementação analítica da Corrente do Norte do Brasil (CNB) com vetores de força predominantemente Noroeste (NW).
- **Influência da Pluma**: Simulação simplificada de gradientes de densidade causados pela descarga do Rio Amazonas.
- **Ventos**: Aplicação de campos vetoriais representando os Ventos Alísios de Nordeste/Leste.

### 2. Propriedades do Modelo (Lagrangeano)
- **Partículas Individuais**: O modelo rastreia milhares de partículas independentes (`Particula.cpp`), cada uma com propriedades físicas (massa, densidade, idade).
- **Intemperismo**:
    - **Evaporação**: Baseada no algoritmo de Stiver and Mackay.
    - **Dispersão Natural**: Entranhamento vertical estocástico dependente da velocidade do vento.
    - **Interação Óleo-Sedimento (OSA)**: Probabilidade de afundamento aumentada em zonas de baixa salinidade (pluma).

### 3. Visualização e Saídas
- **Dados**: Exportação de trajetórias em formato CSV (`saida/trajetorias.csv`).
- **Gráficos**:
    - Mapa de Trajetórias (evolução temporal).
    - Mapa de Probabilidade de Destino (Heatmap 2D).
    - Análise de toque na costa (Amapá/Pará) e deriva transfronteiriça (Guiana Francesa).

## Estrutura do Projeto
```
MargemEquatorial/
├── bin/                # Executáveis compilados
├── python/             # Scripts de análise e visualização
│   └── analise_trajetorias.py
├── src/                # Código fonte C++
│   ├── Principal.cpp
│   ├── Particula.cpp
│   ├── Ambiente.cpp
│   └── Intemperismo.cpp
├── saida/              # Dados gerados e gráficos
└── Makefile            # Script de compilação
```

## Como Executar

### Pré-requisitos
- Compilador C++ (g++)
- Python 3.x com `pandas`, `numpy`, `matplotlib`

### Compilação e Simulação
1. Compile o código C++:
   ```bash
   make
   ```
2. Execute a simulação:
   ```bash
   ./bin/modelo_simulacao
   ```
   Isso gerará o arquivo `saida/trajetorias.csv`.

3. Gere os mapas e gráficos:
   ```bash
   python3 python/analise_trajetorias.py
   ```
   Os mapas serão salvos na pasta `saida/`.

## Resultados Preliminares
O modelo indica uma forte tendência de transporte para Noroeste devido à CNB, com potencial significativo de atingir águas internacionais (Guiana Francesa) em cenários de longo prazo (15 dias), reduzindo a probabilidade de toque direto nos manguezais do Amapá, exceto sob condições específicas de vento forte empurrando para a costa.
