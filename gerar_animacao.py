"""
Módulo para gerar animações em GIF a partir de arquivos .dot gerados pela aplicação em C++.
Requer a instalação do Graphviz e da biblioteca imageio.
"""

import os
import glob
import sys
import imageio.v2 as imageio
import graphviz
import numpy as np
from PIL import Image
from graphviz.backend.execute import ExecutableNotFound

def configurar_graphviz():
    """
    Tenta encontrar o executável do Graphviz e adiciona ao PATH se necessário.
    Suporta instalações padrão do Graphviz no Windows.
    """
    if sys.platform.startswith('win'):
        # Caminhos comuns onde o Graphviz é instalado no Windows
        paths_candidatos = [
            r"C:\Program Files\Graphviz\bin",
            r"C:\Program Files (x86)\Graphviz\bin",
            os.path.expanduser(r"~\AppData\Local\Graphviz\bin"),
        ]
        
        for caminho in paths_candidatos:
            if os.path.exists(caminho):
                os.environ['PATH'] = caminho + os.pathsep + os.environ.get('PATH', '')
                graphviz.backend.GRAPHVIZ_DOT = os.path.join(caminho, 'dot.exe')
                print(f"✓ Graphviz encontrado em: {caminho}")
                return True
        
        print("⚠ Graphviz não encontrado em locais padrão do Windows.")
        print("  Procurando pelo PATH do sistema...")
    
    return False

def normalizar_imagens(lista_png):
    """
    Redimensiona todas as imagens para um tamanho comum com padding branco.
    Evita o erro 'all input arrays must have the same shape' ao criar GIF.
    
    Args:
        lista_png (list): Lista com caminhos das imagens PNG.
    
    Returns:
        list: Lista de arrays numpy normalizados.
    """
    if not lista_png:
        return []
    
    # Encontra as dimensões máximas
    max_width = 0
    max_height = 0
    imagens = []
    
    for png in lista_png:
        img = Image.open(png)
        imagens.append(img)
        max_width = max(max_width, img.width)
        max_height = max(max_height, img.height)
    
    # Redimensiona todas com padding branco
    frames_normalizados = []
    for img in imagens:
        # Cria canvas branco
        canvas = Image.new('RGB', (max_width, max_height), color='white')
        # Calcula posição para centralizar
        offset_x = (max_width - img.width) // 2
        offset_y = (max_height - img.height) // 2
        # Cola a imagem centralizada
        canvas.paste(img, (offset_x, offset_y))
        frames_normalizados.append(np.array(canvas))
    
    return frames_normalizados

def compilar_frames_para_gif(prefixo, nome_saida_gif):
    """
    Localiza os arquivos .dot com o prefixo informado, converte-os para .png
    utilizando o Graphviz, e então cria um arquivo .gif animado com as imagens resultantes.

    Args:
        prefixo (str): O prefixo dos arquivos gerados pelo C++ (ex: 'avl' ou 'rb').
        nome_saida_gif (str): O nome do arquivo final do GIF a ser salvo na pasta resultados.
    """
    print(f"\n--- Processando animacao para: {prefixo} ---")
    arquivos_dot = glob.glob(f"resultados/frame_{prefixo}_*.dot")
    
    if not arquivos_dot:
        print(f"Nenhum frame encontrado para {prefixo}.")
        return

    # Ordenar os arquivos numericamente pelo passo usando os.path.basename
    arquivos_dot.sort(key=lambda x: int(os.path.basename(x).split('_')[2].split('.')[0]))
    
    imagens_png = []
    
    try:
        # Tenta renderizar cada .dot para .png
        for dot_file in arquivos_dot:
            nome_base = dot_file.replace('.dot', '')
            with open(dot_file, 'r') as f:
                dot_code = f.read()
                
            grafo = graphviz.Source(dot_code)
            grafo.format = 'png'
            
            # É aqui que o erro do Windows costuma acontecer
            grafo.render(nome_base, cleanup=True)
            
            png_filename = f"{nome_base}.png"
            imagens_png.append(png_filename)
            print(f"Renderizado: {png_filename}")

        # Juntar os PNGs no GIF
        frames = normalizar_imagens(imagens_png)
        
        caminho_gif = f"resultados/{nome_saida_gif}"
        imageio.mimsave(caminho_gif, frames, duration=1000, loop=0)
        
        # Limpeza dos arquivos temporários
        for png in imagens_png:
            os.remove(png)
        for dot in arquivos_dot:
            os.remove(dot)
            
        print(f"Sucesso! Animação salva como '{caminho_gif}'.")

    except ExecutableNotFound:
        # Degradação Graciosa: Trata o erro amigavelmente sem quebrar o programa
        print("\n[AVISO] O motor do Graphviz nao foi encontrado no PATH do sistema.")
        print(f"Os arquivos estruturais .dot de '{prefixo}' foram gerados pelo C++ com sucesso em resultados/.")
        print("Porem, a conversao automatica para GIF animado foi ignorada.")
        print("-> Para habilitar as animacoes, instale o Graphviz ou use a versao Portable.")
        return

def criar_animacoes():
    """
    Verifica a existência da pasta de resultados e invoca a compilação
    dos GIFs tanto para os frames da AVL quanto para os da Rubro-Negra.
    """
    # Configura Graphviz antes de começar
    configurar_graphviz()
    
    # Assegura que a pasta resultados existe
    if not os.path.exists('resultados'):
        os.makedirs('resultados')
        
    compilar_frames_para_gif("avl", "animacao_avl.gif")
    compilar_frames_para_gif("rb", "animacao_rb.gif")
    print("\nProcesso finalizado!")

if __name__ == '__main__':
    criar_animacoes()