# Exercícios - AED III (Algoritmos e Estruturas de Dados III)

**Autor:** Anderson Henrique da Silva
**Instituição:** IFSULDEMINAS - Campus Muzambinho
**Disciplina:** AED III - Algoritmos e Estruturas de Dados III
**Professor:** Ricardo Martins

---

## Estrutura do Projeto

```
exercicios/
├── README.md                          # Este arquivo
├── test_runner.py                     # Interface gráfica para testar exercícios
│
├── hash/                              # Exercícios de Tabela Hash
│   ├── ex01_hash_encadeamento.cpp    # Hash com encadeamento
│   ├── ex02_analise_encadeamento_ordenado.cpp  # Análise de listas ordenadas
│   ├── ex03_hash_multiplicacao.cpp   # Função hash por multiplicação
│   ├── ex04_hash_palavras.cpp        # Hash para palavras (ASCII)
│   ├── ex05_encadeamento_vs_enderecamento.cpp  # Comparação de métodos
│   ├── ex06_rehash_linear.cpp        # Rehashing linear
│   └── ex07_hash_letras.cpp          # Hash com letras do alfabeto
│
├── estruturas/                        # Estruturas C++ STL
│   ├── ex01_operacoes_conjuntos.cpp  # Set: União, Interseção, Diferença
│   ├── ex02_operacoes_logicas_bitset.cpp  # Bitset: AND, OR, XOR
│   ├── ex03_funcionarios_map.cpp     # Map: Nome e Salário
│   ├── ex04_simulacao_banco.cpp      # Queue: Simulação de banco
│   ├── ex05_estacionamento_deque.cpp # Deque: Estacionamento
│   ├── ex06_hospital_priority_queue.cpp  # Priority Queue: Transplante
│   ├── ex07_quadro_medalhas.cpp      # Pair: Quadro de medalhas
│   ├── ex08_renas_papai_noel.cpp     # Pair: Ordenação de renas
│   └── ex09_camisetas_odracir.cpp    # Pair: Pedidos de camisetas
│
├── permutacao/                        # Exercícios de Permutação
│   └── ex01_icosaedros_lagarto.cpp   # Caixeiro Viajante (TSP)
│
├── backtracking/                      # Exercícios de Backtracking
│   ├── ex01_n_rainhas.cpp            # Problema das N-Rainhas
│   ├── ex02_sudoku.cpp               # Resolvedor de Sudoku 9x9
│   └── ex03_labirinto.cpp            # Resolver labirinto (4/8 direções)
│
└── mochila/                           # Problema da Mochila
    ├── ex01_mochila_fracionaria.cpp  # Mochila Fracionária (Guloso)
    └── ex02_mochila_01_dp.cpp        # Mochila 0-1 (Programação Dinâmica)
```

---

## Requisitos

- **Compilador:** g++ com suporte a C++17
- **Python:** Python 3.x (para interface gráfica)
- **Biblioteca Python:** tkinter (geralmente incluído no Python)

### Instalação no Ubuntu/Debian
```bash
sudo apt update
sudo apt install g++ python3 python3-tk
```

---

## Como Usar

### Opção 1: Interface Gráfica (Recomendado)

Execute o testador gráfico:
```bash
cd exercicios
python3 test_runner.py
```

A interface permite:
- Selecionar categoria e exercício
- Compilar individualmente
- Executar com entrada interativa
- Ver saída em tempo real

### Opção 2: Linha de Comando

Compilar um exercício:
```bash
g++ -std=c++17 -o programa hash/ex01_hash_encadeamento.cpp
./programa
```

---

## Descrição dos Exercícios

### 📂 Tabela Hash (7 exercícios)

| Arquivo | Descrição |
|---------|-----------|
| ex01 | Demonstra inserção com encadeamento (h(k) = k mod 9) |
| ex02 | Analisa impacto de listas ordenadas no desempenho |
| ex03 | Implementa função hash por multiplicação (Knuth) |
| ex04 | Hash para palavras usando soma de códigos ASCII |
| ex05 | Compara encadeamento vs endereçamento aberto |
| ex06 | Demonstra rehashing linear |
| ex07 | Hash com letras do alfabeto (h = 11*K mod M) |

### 📂 Estruturas C++ STL (9 exercícios)

| Arquivo | Estrutura | Descrição |
|---------|-----------|-----------|
| ex01 | Set | União, Interseção e Diferença de conjuntos |
| ex02 | Bitset | Operações lógicas (AND, OR, XOR) |
| ex03 | Map | Sistema de funcionários (nome/salário) |
| ex04 | Queue | Simulação de agência bancária |
| ex05 | Deque | Estacionamento com entrada/saída |
| ex06 | Priority Queue | Fila de transplante cardíaco |
| ex07 | Pair | Quadro de medalhas olímpicas |
| ex08 | Pair | Ordenação das renas do Papai Noel |
| ex09 | Pair | Sistema de pedidos de camisetas |

### 📂 Permutação (1 exercício)

| Arquivo | Descrição |
|---------|-----------|
| ex01 | Problema do Caixeiro Viajante (Icosaedros do Lagarto) |

### 📂 Backtracking (3 exercícios)

| Arquivo | Descrição |
|---------|-----------|
| ex01 | Problema das N-Rainhas (mostra todas soluções) |
| ex02 | Resolvedor de Sudoku 9x9 (3 níveis de dificuldade) |
| ex03 | Resolver labirinto (4 ou 8 direções) |

### 📂 Problema da Mochila (2 exercícios)

| Arquivo | Descrição |
|---------|-----------|
| ex01 | Mochila Fracionária (Algoritmo Guloso) |
| ex02 | Mochila 0-1 (Programação Dinâmica) |

---

## Exemplos de Saída

### Tabela Hash com Encadeamento
```
=================================================
  TABELA HASH COM ENCADEAMENTO
=================================================
Inserindo 5 na posicao 5
Inserindo 28 na posicao 1
Inserindo 19 na posicao 1
...
=== Tabela Hash com Encadeamento ===
Posicao 0: 10
Posicao 1: 28 -> 19
Posicao 5: 5
...
```

### Problema das N-Rainhas (N=4)
```
Solucao 1:
  +----------+
0 | . Q . . |
1 | . . . Q |
2 | Q . . . |
3 | . . Q . |
  +----------+

TOTAL DE SOLUCOES PARA N=4: 2
```

### Mochila 0-1
```
SOLUCAO OTIMA (MOCHILA 0-1)
Item    Valor (R$)     Peso (Kg)
2       100            20
3       120            30
---------------------------------
TOTAL   220            50

>>> CONCLUSAO: Guloso NAO garante otimo para mochila 0-1!
```

---

## Notas Técnicas

### Complexidade dos Algoritmos

| Problema | Algoritmo | Complexidade |
|----------|-----------|--------------|
| Hash Encadeamento | Inserção/Busca | O(1) média, O(n) pior caso |
| N-Rainhas | Backtracking | O(n!) |
| Sudoku | Backtracking | O(9^(n²)) pior caso |
| Mochila 0-1 | Prog. Dinâmica | O(n*W) |
| Mochila Fracionária | Guloso | O(n log n) |
| Caixeiro Viajante | Força Bruta | O(n!) |

### Estruturas de Dados Utilizadas

- `vector` - Vetores dinâmicos
- `list` - Listas duplamente encadeadas
- `set` / `multiset` - Conjuntos ordenados (árvore RB)
- `map` - Mapeamento chave-valor ordenado
- `queue` / `deque` - Filas
- `priority_queue` - Fila de prioridade (heap)
- `stack` - Pilha
- `pair` - Pares de valores
- `bitset` - Vetores de bits

---

## Contato

**Anderson Henrique da Silva**
IFSULDEMINAS - Campus Muzambinho
Curso: Ciência da Computação
Disciplina: AED III

---

*Última atualização: Dezembro 2025*
