import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os

# --- Configurações Geográficas ---
# Centro da Grade (0,0) em metros corresponde a:
LAT_REF = 1.5  # 1.5 Graus N (Foz do Amazonas approx)
LON_REF = -49.0 # 49.0 Graus W

# Fatores de Conversão (Aproximados para Equador)
M_PER_DEG_LAT = 110574.0
M_PER_DEG_LON = 111320.0 * np.cos(np.deg2rad(LAT_REF)) 

def metros_para_latlon(x, y):
    lon = LON_REF + (x / M_PER_DEG_LON)
    lat = LAT_REF + (y / M_PER_DEG_LAT)
    return lat, lon

import json

def desenhar_costa(ax):
    # Tentar carregar costa de alta resolução
    json_path = 'data/costa_detalhada.json'
    if os.path.exists(json_path):
        with open(json_path, 'r') as f:
            features = json.load(f)
            
        for feat in features:
            coords = np.array(feat['coords'])
            lons = coords[:, 0]
            lats = coords[:, 1]
            ax.plot(lons, lats, color='black', linewidth=1.5, label='Costa (Alta Res)' if feat['name']=='Amapa_Coast' else "")
            
            # Area preenchida (truque visual para "terra")
            # Adicionar borda oeste
            poly_lons = np.concatenate([lons, [lons[-1]-2, lons[0]-2]])
            poly_lats = np.concatenate([lats, [lats[-1], lats[0]]])
            ax.fill(poly_lons, poly_lats, color='#e6d1b3', alpha=0.5)
    else:
        # Fallback manual
        costa_lat = [0.0,  1.0,  2.0,   3.5,   4.5,   5.5]
        costa_lon = [-50.5, -49.8, -49.5, -50.5, -51.5, -52.5] 
        poly_lat = costa_lat + [5.5, 0.0]
        poly_lon = costa_lon + [-54.0, -54.0]
        ax.fill(poly_lon, poly_lat, color='#d2b48c', alpha=0.5, label='Continente (Simples)')
        ax.plot(costa_lon, costa_lat, color='black', linewidth=1)
    
    # Texto
    ax.text(-51.0, 2.0, 'BRASIL\n(Amapá)', fontsize=9, fontweight='bold', ha='center', color='#5c4033')
    ax.text(-53.0, 4.8, 'GUIANA\nFRANCESA', fontsize=9, fontweight='bold', ha='center', color='#5c4033')
    ax.text(-48.0, 0.5, 'Oceano Atlântico', fontsize=12, style='italic', color='blue', alpha=0.3)

def gerar_analise_completa():
    print("Iniciando Análise V2 (Geográfica e Física)...")
    csv_path = 'saida/trajetorias.csv'
    if not os.path.exists(csv_path): return

    df = pd.read_csv(csv_path)
    
    # Converter coordenadas para Lat/Lon
    df['lat'], df['lon'] = metros_para_latlon(df['y'].values, df['x'].values)

    # --- 1. Mapa de Trajetórias Geográfico ---
    plt.figure(figsize=(12, 10))
    ax = plt.gca()
    
    desenhar_costa(ax)
    
    # Subamostrar e plotar
    ids_unicos = df['id'].unique()
    ids_plot = np.random.choice(ids_unicos, size=min(150, len(ids_unicos)), replace=False)
    df_plot = df[df['id'].isin(ids_plot)]
    
    for pid in ids_plot:
        traj = df_plot[df_plot['id'] == pid]
        ax.plot(traj['lon'], traj['lat'], alpha=0.4, linewidth=0.5, color='blue')

    # Pontos finais
    ultimos = df.sort_values('tempo').groupby('id').last()
    ax.scatter(ultimos['lon'], ultimos['lat'], c='red', s=5, label='Posição Final (15 dias)', alpha=0.6)
    
    plt.title('Derramamento de Óleo na Margem Equatorial (V2 - Geográfico)')
    plt.xlabel('Longitude (W)')
    plt.ylabel('Latitude (N)')
    plt.legend()
    plt.grid(True, linestyle='--', alpha=0.3)
    plt.xlim(-53.0, -46.0)
    plt.ylim(0.0, 6.0)
    
    plt.savefig('saida/mapa_v2_geografico.png')
    print("Mapa Geográfico salvo.")

    # --- 2. Balanço de Massa (Stacked Area) ---
    # Calcular contagem de status por tempo
    status_counts = df.groupby(['tempo', 'status']).size().unstack(fill_value=0)
    
    # Mapear colunas para nomes
    # 0=Flutuando, 1=Dispersa, 2=Evaporada, 3=NaCosta, 4=Fundo
    mapa_colunas = {0: 'Superfície', 1: 'Disperso', 2: 'Evaporado', 3: 'Na Costa', 4: 'Sedimentado'}
    status_counts = status_counts.rename(columns=mapa_colunas)
    
    # Garantir que todas colunas existem
    for col in mapa_colunas.values():
        if col not in status_counts.columns:
            status_counts[col] = 0
            
    # Converter para porcentagem
    total = status_counts.sum(axis=1)
    status_pct = status_counts.div(total, axis=0) * 100.0
    
    plt.figure(figsize=(10, 6))
    plt.stackplot(status_pct.index / (3600*24), 
                  status_pct['Evaporado'], status_pct['Superfície'], 
                  status_pct['Disperso'], status_pct['Na Costa'], status_pct['Sedimentado'],
                  labels=['Evaporado', 'Superfície', 'Disperso', 'Na Costa', 'Sedimentado'],
                  colors=['gray', 'blue', 'cyan', 'red', 'brown'], alpha=0.7)
    
    plt.title('Balanço de Massa do Óleo ao Longo do Tempo')
    plt.xlabel('Dias')
    plt.ylabel('Porcentagem (%)')
    plt.legend(loc='center right')
    plt.grid(True)
    plt.savefig('saida/grafico_balanco_massa.png')
    print("Gráfico de Balanço de Massa salvo.")

if __name__ == "__main__":
    gerar_analise_completa()
