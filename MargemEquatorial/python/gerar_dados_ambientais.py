import numpy as np
import pandas as pd
import os

# Configurações da Grid de Dados
# Domínio da Foz do Amazonas (aprox.)
# Lat: 2N a 2S (aprox 4.5 graus)
# Lon: 52W a 46W (aprox 6 graus)
# Convertendo para metros locais (x, y) centrados em (0,0)
# 1 grau ~ 111km -> 111000m

def gerar_dados_ambientais():
    print("Gerando dados ambientais sintéticos de alta fidelidade (Baseados na CNB e Alísios)...")
    
    # Resolução da grid: 10km
    dx = 10000.0
    dy = 10000.0
    
    x_min, x_max = -300000.0, 300000.0 # 600km
    y_min, y_max = -200000.0, 200000.0 # 400km
    
    x_coords = np.arange(x_min, x_max + dx, dx)
    y_coords = np.arange(y_min, y_max + dy, dy)
    
    xx, yy = np.meshgrid(x_coords, y_coords)
    shape = xx.shape
    
    # --- 1. Correntes (CNB) ---
    # CNB flui forte para NW (u negativo, v positivo)
    # Velocidade base ~1.5 m/s
    # Adicionando meandros e variabilidade espacial com funções senoidais e ruído
    
    u_base = -1.2 # m/s (Oeste)
    v_base = 1.2  # m/s (Norte)
    
    # Perturbações (Eddies / Vórtices)
    # Vórtice centrado em (100km, 50km)
    eddy_x = 100000.0
    eddy_y = 50000.0
    dist_sq = (xx - eddy_x)**2 + (yy - eddy_y)**2
    eddy_mask = np.exp(-dist_sq / (2 * 50000.0**2))
    
    # Vórtice gera rotação anti-horária
    u_eddy = -1.0 * (yy - eddy_y) / 50000.0 * eddy_mask
    v_eddy = +1.0 * (xx - eddy_x) / 50000.0 * eddy_mask
    
    # Ruído aleatório coerente (simplificado como random uniform aqui)
    noise_u = np.random.normal(0, 0.1, shape)
    noise_v = np.random.normal(0, 0.1, shape)
    
    u_final = u_base + u_eddy + noise_u
    v_final = v_base + v_eddy + noise_v
    
    # --- 2. Ventos (Alísios) ---
    # Ventos de NE constantes
    u_vento = np.full(shape, -6.5) # m/s
    v_vento = np.full(shape, -3.0) # m/s
    
    # Adicionar pequena variabilidade espacial
    u_vento += np.random.normal(0, 0.5, shape)
    v_vento += np.random.normal(0, 0.5, shape)
    
    # --- Exportar para CSV ---
    # Formato: x,y,u_curr,v_curr,u_wind,v_wind
    # Flatten arrays
    df = pd.DataFrame({
        'x': xx.flatten(),
        'y': yy.flatten(),
        'u_curr': u_final.flatten(),
        'v_curr': v_final.flatten(),
        'u_wind': u_vento.flatten(),
        'v_wind': v_vento.flatten()
    })
    
    output_path = 'data/dados_ambientais.csv'
    if not os.path.exists('data'):
        os.makedirs('data')
        
    df.to_csv(output_path, index=False)
    print(f"Dados salvos em {output_path} ({len(df)} pontos de grid).")

if __name__ == "__main__":
    gerar_dados_ambientais()
