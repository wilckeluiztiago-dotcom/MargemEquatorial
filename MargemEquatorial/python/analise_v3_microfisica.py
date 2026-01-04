import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os
import json

# --- Configurações Geográficas ---
LAT_REF = 1.5  # 1.5 Graus N
LON_REF = -49.0 # 49.0 Graus W
M_PER_DEG_LAT = 110574.0
M_PER_DEG_LON = 111320.0 * np.cos(np.deg2rad(LAT_REF)) 

def metros_para_latlon(x, y):
    lon = LON_REF + (x / M_PER_DEG_LON)
    lat = LAT_REF + (y / M_PER_DEG_LAT)
    return lat, lon

def desenhar_costa(ax):
    json_path = 'data/costa_detalhada.json'
    if os.path.exists(json_path):
        with open(json_path, 'r') as f:
            features = json.load(f)
        for feat in features:
            coords = np.array(feat['coords'])
            ax.plot(coords[:,0], coords[:,1], color='black', linewidth=1.5)
            # Preenchimento simplificado (Visual apenas)
            poly_lons = np.concatenate([coords[:,0], [coords[-1,0]-2, coords[0,0]-2]])
            poly_lats = np.concatenate([coords[:,1], [coords[-1,1], coords[0,1]]])
            ax.fill(poly_lons, poly_lats, color='#e6d1b3', alpha=0.5)
            
    # Texto
    ax.text(-51.0, 2.0, 'BRASIL', fontsize=8, ha='center', color='#5c4033')
    ax.text(-53.0, 5.0, 'GUIANA FR.', fontsize=8, ha='center', color='#5c4033')

def gerar_analise_v3():
    print("Iniciando Análise V3 (Microfísica)...")
    csv_path = 'saida/trajetorias.csv'
    if not os.path.exists(csv_path): return

    df = pd.read_csv(csv_path)
    df['lat'], df['lon'] = metros_para_latlon(df['y'].values, df['x'].values)

    # --- 1. Histograma de Tamanho de Gotas (Final) ---
    ultimos = df.sort_values('tempo').groupby('id').last()
    
    plt.figure(figsize=(10, 6))
    # Converter diametro para micrometros
    diam_um = ultimos['diametro'] * 1e6
    
    plt.hist(diam_um, bins=30, color='purple', alpha=0.7, edgecolor='black')
    plt.title('Distribuição de Tamanho de Gotas (Final da Simulação)')
    plt.xlabel('Diâmetro (µm)')
    plt.ylabel('Contagem de Partículas')
    plt.grid(True, alpha=0.3)
    plt.savefig('saida/histograma_dsd.png')
    print("Histograma DSD salvo.")

    # --- 2. Perfil Vertical (Dispersão Natural) ---
    # Plotar Profundidade vs Diâmetro (Scatter)
    # Partículas grandes devem estar em Z=0 (superfície), pequenas dispersas em Z > 0
    # Pegar snapshots do tempo final
    
    dispersas = ultimos[ultimos['z'] > 0.01] # Apenas as que não estão perfeitamente na superfície
    
    plt.figure(figsize=(10, 8))
    if len(dispersas) > 0:
        plt.scatter(dispersas['diametro']*1e6, dispersas['z'], alpha=0.6, c='blue')
    else:
        plt.text(0.5, 0.5, "Nenhuma dispersão vertical significativa", ha='center')
        
    plt.gca().invert_yaxis() # Profundidade aumenta para baixo
    plt.title('Perfil Vertical: Profundidade vs Diâmetro (Lei de Stokes)')
    plt.xlabel('Diâmetro (µm)')
    plt.ylabel('Profundidade (m)')
    plt.grid(True)
    plt.savefig('saida/perfil_vertical.png')
    print("Perfil Vertical salvo.")
    
    # --- 3. Mapa 3D (Opcional - Simples) ---
    # Apenas para mostrar a dispersão em Z no mapa
    fig = plt.figure(figsize=(12, 10))
    ax = fig.add_subplot(111, projection='3d')
    
    # Subamostra
    subset = ultimos.sample(n=min(500, len(ultimos)))
    
    # Inverter Z para visualização (0 no topo)
    ax.scatter(subset['lon'], subset['lat'], -subset['z'], c=-subset['z'], cmap='viridis', depthshade=True)
    
    ax.set_title('Visualização 3D da Mancha (Profundidade)')
    ax.set_xlabel('Longitude')
    ax.set_ylabel('Latitude')
    ax.set_zlabel('Profundidade (m)')
    plt.savefig('saida/mapa_3d_dispersao.png')
    print("Mapa 3D salvo.")

if __name__ == "__main__":
    gerar_analise_v3()
