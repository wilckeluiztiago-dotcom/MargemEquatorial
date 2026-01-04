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

def desenhar_mapa_base(ax):
    # Carregar Geometrias
    json_path = 'data/costa_detalhada.json'
    if os.path.exists(json_path):
        with open(json_path, 'r') as f:
            features = json.load(f)
        
        all_lons = []
        all_lats = []
        
        for feat in features:
            coords = np.array(feat['coords'])
            ax.plot(coords[:,0], coords[:,1], color='#4a4a4a', linewidth=1.2)
            
            if feat['name'] in ['Amapa_Coast', 'French_Guiana_Coast']:
                # Preenchimento de Terra (Truque Visual)
                # Extender para oeste
                poly_lons = np.concatenate([coords[:,0], [coords[-1,0]-4.0, coords[0,0]-4.0]])
                poly_lats = np.concatenate([coords[:,1], [coords[-1,1], coords[0,1]]])
                ax.fill(poly_lons, poly_lats, color='#f2e6d9', alpha=1.0, zorder=0)

    # Cidades / Marcos (Scatter + Annotate)
    cidades = {
        'Macapá (Est.)': (-51.07, 0.04),
        'Cabo Norte': (-49.92, 1.68),
        'Cabo Orange': (-51.51, 4.43),
        'Oiapoque': (-51.83, 3.84),
        'Cayenne': (-52.33, 4.93)
    }
    
    for nome, (lon, lat) in cidades.items():
        ax.scatter(lon, lat, color='black', s=20, zorder=5)
        ax.text(lon + 0.05, lat + 0.05, nome, fontsize=9, fontweight='bold', zorder=6)

    # Rios e Fronteiras Adicionais
    # Foz do Amazonas (Texto)
    ax.text(-49.0, 0.5, 'Foz do Amazonas', fontsize=12, style='italic', color='#004488', ha='center')
    
    # Fronteira Oiapoque (Linha tracejada já desenhada via JSON, reforçar se precisar)
    
    # Configurar Grid e Limites
    ax.set_xlim(-53.5, -48.0)
    ax.set_ylim(0.0, 6.0)
    ax.grid(True, linestyle='--', alpha=0.3, color='gray')
    ax.set_facecolor('#e6f2ff') # Cor do Oceano

def gerar_mapa_final():
    print("Gerando Mapa Geográfico V4 (Final)...")
    csv_path = 'saida/trajetorias.csv'
    if not os.path.exists(csv_path): return

    df = pd.read_csv(csv_path)
    df['lat'], df['lon'] = metros_para_latlon(df['y'].values, df['x'].values)

    plt.figure(figsize=(12, 10))
    ax = plt.gca()
    
    desenhar_mapa_base(ax)
    
    # Plotar Trajetórias (com gradiente de cor por tempo ou status)
    ids_unicos = df['id'].unique()
    ids_plot = np.random.choice(ids_unicos, size=min(200, len(ids_unicos)), replace=False)
    
    # Colormap para idade
    cmap = plt.get_cmap('plasma')
    
    df_plot = df[df['id'].isin(ids_plot)]
    
    # Plotar linhas
    for pid in ids_plot:
        traj = df_plot[df_plot['id'] == pid]
        # Simplificação: cor única por linha baseada no tempo final para performance
        tempo_max = traj['tempo'].max()
        cor = cmap(tempo_max / (15*24*3600))
        ax.plot(traj['lon'], traj['lat'], alpha=0.3, linewidth=0.8, color='blue') # Azul padrão para água

    # Pontos Finais por Status (Overlay Importante)
    ultimos = df.sort_values('tempo').groupby('id').last()
    
    # Superficie
    sup = ultimos[ultimos['status'] == 0]
    ax.scatter(sup['lon'], sup['lat'], c='black', s=5, alpha=0.5, label='Mancha Superficial', zorder=3)
    
    # Costa
    costa = ultimos[ultimos['status'] == 3]
    ax.scatter(costa['lon'], costa['lat'], c='red', s=20, marker='x', label='Toque na Costa', zorder=4)

    plt.legend(loc='lower left')
    plt.title('Modelo de Dispersão de Óleo - Cenário Margem Equatorial (15 dias)', fontsize=14)
    plt.xlabel('Longitude')
    plt.ylabel('Latitude')
    
    plt.savefig('saida/mapa_final_v4.png', dpi=300)
    print("Mapa Final V4 salvo.")

if __name__ == "__main__":
    gerar_mapa_final()
