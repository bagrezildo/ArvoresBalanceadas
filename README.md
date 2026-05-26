# Trabalho Prático: Árvores Balanceadas (AVL vs Rubro-Negra)

Este repositório contém a implementação em C++ de duas das principais estruturas de dados de busca balanceadas: **Árvore AVL** e **Árvore Rubro-Negra**. O projeto foi desenvolvido como parte de um estudo comparativo de desempenho e comportamento durante operações críticas (inserção, remoção e busca) para um ambiente simulado de alta performance.

## 🚀 Funcionalidades

- **Implementação Completa**: Inserção, remoção e busca para ambas as árvores.
- **Modos de Execução**:
  - **Menu Interativo**: Explore passo a passo o comportamento das árvores.
  - **Benchmark**: Teste de estresse com geração de métricas estatísticas (tempo médio e desvio padrão).
  - **Visualizador Expresso**: Inserção rápida via linha de comando para gerar visualizações.
- **Visualização Gráfica**: Geração automática de arquivos `.dot` (Graphviz) para desenhar e animar (via Python) o estado das árvores.
- **Análise de Dados**: Script em Python para gerar gráficos comparativos baseados nos benchmarks.

## 🛠 Pré-requisitos

Certifique-se de ter os seguintes pacotes instalados em seu ambiente:

- **Compilador C++**: Suporte ao padrão C++17 (ex: `g++`).
- **Make**: Automação de compilação.
- **Graphviz**: Necessário para renderizar as visualizações (`.dot` para imagem/GIF).
- **Python 3**: Para rodar os scripts de gráficos e animações.
  - **Dependências Python**: `pip install pandas matplotlib imageio graphviz`
- **Doxygen** (Opcional): Para gerar a documentação em HTML/PDF a partir dos códigos-fonte.

## ⚙️ Compilação

Na raiz do projeto, utilize o `Makefile` para compilar todo o código automaticamente:

```bash
make
```
O executável gerado estará localizado em `bin/benchmark_arvores`.

Outros comandos úteis:
- `make clean`: Limpa os arquivos objeto, binários e a pasta de resultados.
- `make test`: Compila (se necessário) e executa um benchmark predefinido com N = 10000, 50000, 100000, 250000, 500000.
- `make express`: Compila e executa o modo expresso para gerar visualizações de uma árvore de teste.

## 🕹 Como Executar

### 1. Menu Interativo
Para acessar o menu iterativo de testes manuais, execute o programa sem argumentos:
```bash
./bin/benchmark_arvores
```
No menu, você poderá escolher o tipo de árvore e as operações que deseja fazer.

### 2. Modo Benchmark
Para rodar os testes de estresse, passe os tamanhos (N) desejados via argumento:
```bash
./bin/benchmark_arvores 10000 50000 100000
```
Isso fará o teste para os "N" informados, medindo tempo de inserção, busca e remoção, e salvará os dados em `resultados/resultados_arvores.csv`.

### 3. Modo Visualizador Expresso
Para injetar rapidamente valores e gerar os arquivos para a árvore:
```bash
./bin/benchmark_arvores --insert 50 30 70 20 40 60 80
```
O estado da árvore será exportado em `resultados/` nos formatos `.dot`.

### 4. Menu de Ajuda
Para visualizar as opções de linha de comando:
```bash
./bin/benchmark_arvores --help
```

## 📊 Gráficos e Animações

Após rodar o benchmark ou o modo expresso, os scripts Python podem ser utilizados:

- **Gerar Gráficos**: Lê o CSV de resultados gerado pelo benchmark e plota gráficos na pasta `resultados/`.
  ```bash
  python plot_graficos.py
  ```

- **Gerar Animações (GIFs)**: Compila as dezenas de arquivos `.dot` exportados durante as operações do modo expresso em belos GIFs animados das rotações.
  ```bash
  python gerar_animacao.py
  ```

## 📖 Documentação Doxygen

O código fonte está totalmente documentado de acordo com o padrão Doxygen. Para extrair a documentação técnica (gerar páginas HTML ou PDF):

1. Gere um arquivo de configuração inicial do Doxygen (caso não tenha):
   ```bash
   doxygen -g
   ```
2. Abra o arquivo `Doxyfile` e certifique-se de configurar `INPUT = include/` (e opcionalmente `src/`).
3. Execute o Doxygen:
   ```bash
   doxygen Doxyfile
   ```
A documentação será gerada em pastas como `html/` e `latex/`. Abra o arquivo `html/index.html` em seu navegador para ler a documentação das classes e dos métodos.

---
Desenvolvido como projeto prático para a disciplina de Estruturas de Dados Básicas II.