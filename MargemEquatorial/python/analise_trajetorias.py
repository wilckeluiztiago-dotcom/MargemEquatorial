import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os

def plotar_trajetorias():
    csv_path = 'saida/trajetorias.csv'
    if not os.path.exists(csv_path):
        print(f"Erro: Arquivo {csv_path} não encontrado.")
        return

    print("Carregando dados de simulação...")
    df = pd.read_csv(csv_path)

    # Filtrar dados para plotar apenas uma subamostragem se for muito grande
    # Plotar trajetórias de 100 partículas aleatórias
    ids_unicos = df['id'].unique()
    ids_plot = np.random.choice(ids_unicos, size=min(100, len(ids_unicos)), replace=False)
    
    df_plot = df[df['id'].isin(ids_plot)]

    plt.figure(figsize=(12, 10))
    
    # Plotar Costa (Simplificada) e Fronteiras
    # Fronteira Brasil (Amapá) / Guiana Francesa
    # Assumindo coordenadas locais, precisamos de referências
    plt.axhline(y=100000, color='gray', linestyle='--', label='Fronteira Guiana Francesa (Est.)')

    # Scatter plot das partículas
    # Colorir por tempo (evolução) ou status
    for particle_id in ids_plot:
        traj = df_plot[df_plot['id'] == particle_id]
        plt.plot(traj['x'], traj['y'], alpha=0.5, linewidth=0.5)

    # Plotar posição final de TODAS as partículas
    ultimos_tiempos = df.sort_values('tempo').groupby('id').last()
    
    # Status: 0=Flutuando, 1=Dispersa, 2=Evaporada, 3=NaCosta, 4=Fundo
    status_colors = {0: 'blue', 1: 'cyan', 2: 'gray', 3: 'red', 4: 'brown'}
    
    for status, color in status_colors.items():
        subset = ultimos_tiempos[ultimos_tiempos['status'] == status]
        plt.scatter(subset['x'], subset['y'], c=color, s=10, label=f'Status {status}', alpha=0.7)

    plt.title('Trajetórias de Derramamento de Óleo - Margem Equatorial (Lagrangeano)')
    plt.xlabel('Distância X (m) [Leste-Oeste]')
    plt.ylabel('Distância Y (m) [Norte-Sul]')
    plt.legend()
    plt.grid(True)
    
    output_file = 'saida/mapa_trajetorias.png'
    plt.savefig(output_file)
    print(f"Mapa salvo em {output_file}")

    # Gerar Mapa de Probabilidade (Heatmap 2D)
    plt.figure(figsize=(10, 8))
    plt.hist2d(ultimos_tiempos['x'], ultimos_tiempos['y'], bins=50, cmap='OrRd')
    plt.colorbar(label='Contagem de Partículas')
    plt.title('Densidade de Probabilidade de Destino Final')
    plt.savefig('saida/mapa_probabilidade_destino.png')
    print("Mapa de probabilidade salvo.")

if __name__ == "__main__":
    plotar_trajetorias()
