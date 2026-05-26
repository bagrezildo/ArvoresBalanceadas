"""
Módulo responsável por ler os resultados estatísticos gerados pelo C++ e plotar
gráficos comparativos de desempenho entre a Árvore AVL e a Árvore Rubro-Negra.
Requer pandas e matplotlib.
"""

import pandas as pd
import matplotlib.pyplot as plt
import os

def plotar_graficos():
    """
    Lê o arquivo 'resultados_arvores.csv', processa os dados de tempo e desvio padrão
    de nanosegundos para milissegundos, e plota gráficos de Inserção, Busca e Remoção.
    Os gráficos são salvos como imagens .png na pasta 'resultados/'.
    """
    arquivo_csv = 'resultados/resultados_arvores.csv'
    try:
        df = pd.read_csv(arquivo_csv)
    except FileNotFoundError:
        print(f"Erro: O arquivo {arquivo_csv} não foi encontrado.")
        return

    # Garante que as colunas têm os nomes corretos (para o caso do Printer gerar o CSV sem header)
    if 'tempo_medio_ns' not in df.columns:
        df.columns = ['nome_algoritmo', 'tipo_operacao', 'N', 'tempo_medio_ns', 'desvio_padrao']

    # Converte o tempo e desvio de nanossegundos para milissegundos
    df['tempo_ms'] = df['tempo_medio_ns'] / 1_000_000.0
    df['desvio_padrao_ms'] = df['desvio_padrao'] / 1_000_000.0

    # Configuração dos três cenários
    operacoes = [
        ('Insercao', 'Comparativo de Inserção', 'resultados/grafico_insercao.png'),
        ('Busca', 'Comparativo de Busca', 'resultados/grafico_busca.png'),
        ('Remocao', 'Comparativo de Remoção', 'resultados/grafico_remocao.png')
    ]

    for op, titulo, arquivo_saida in operacoes:
        # Filtra pelo tipo de operação e algoritmo, ordenando por N
        df_op = df[df['tipo_operacao'] == op]
        
        df_avl = df_op[df_op['nome_algoritmo'] == 'AVL'].sort_values(by='N')
        df_rb = df_op[df_op['nome_algoritmo'] == 'Rubro-Negra'].sort_values(by='N')
        
        # Cria a figura
        plt.figure(figsize=(10, 6))
        
        # Plota as curvas com barras de erro (desvio padrão)
        plt.errorbar(df_avl['N'], df_avl['tempo_ms'], yerr=df_avl['desvio_padrao_ms'], 
                     marker='o', linestyle='-', color='blue', label='AVL', capsize=5, capthick=1.5, alpha=0.85)
        plt.errorbar(df_rb['N'], df_rb['tempo_ms'], yerr=df_rb['desvio_padrao_ms'], 
                     marker='s', linestyle='-', color='red', label='Rubro-Negra', capsize=5, capthick=1.5, alpha=0.85)
        
        # Estilização Corporativa e Limpa
        plt.title(titulo, fontsize=16, fontweight='bold', pad=15)
        plt.xlabel('Tamanho da Entrada (N)', fontsize=12)
        plt.ylabel('Tempo (ms)', fontsize=12)
        plt.grid(True, linestyle='--', alpha=0.6)
        plt.legend(fontsize=12, loc='upper left')
        
        # Ajusta as margens e salva como PNG (300 DPI, fundo branco)
        plt.tight_layout()
        
        # Assegura que o diretório de destino existe antes de salvar
        os.makedirs(os.path.dirname(arquivo_saida), exist_ok=True)
        
        plt.savefig(arquivo_saida, dpi=300, facecolor='white', edgecolor='none')
        plt.close()
        
        print(f"Gráfico gerado com sucesso: {arquivo_saida}")

if __name__ == '__main__':
    plotar_graficos()