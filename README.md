# trabalho-grafos
Trabalho com objetivo de desenvolver heuristicamente um problema classico de grafos

TRABALHO 2 - DCC059 - TEORIA DOS GRAFOS
Arvore Geradora com Minimo de Vertices de Ramificacao

## 1. REQUISITOS
- Ambiente Linux
- Compilador g++ com suporte a C++17
- Make

## 2. COMPILACAO

Na raiz do projeto, execute:

```bash
make
```

## 3. EXECUCAO

### 3.1. Testar leitura da instancia

```bash
./grafos instancias/caminho.txt ler
```

### 3.2. Testar verificador

```bash
make test
```

### 3.3. Algoritmo guloso

```bash
./grafos <instancia> guloso [semente]
```

Exemplo:

```bash
./grafos instancias/caminho.txt guloso 42
```

### 3.4. Algoritmo guloso randomizado

```bash
./grafos <instancia> randomizado <alfa> <iteracoes> [semente]
```

Exemplo:

```bash
./grafos instancias/caminho.txt randomizado 0.3 30 42
```

### 3.5. Algoritmo guloso randomizado reativo

```bash
./grafos <instancia> reativo <alfas> <iteracoes> <bloco> [semente]
```

Exemplo:

```bash
./grafos instancias/caminho.txt reativo 0.2,0.3,0.4 300 30 42
```

## 4. PARAMETROS

- `instancia`: caminho do arquivo de entrada.
- `alfa`: valor entre 0 e 1.
- `alfas`: valores de alfa separados por virgula.
- `iteracoes`: minimo de 30 para o randomizado e 300 para o reativo.
- `bloco`: quantidade de iteracoes entre atualizacoes das probabilidades do reativo, entre 30 e 50.
- `semente`: valor inteiro nao negativo e opcional. Caso nao seja informado, sera gerado com base na data e hora.

## 5. EXPERIMENTOS

### 5.1. Instancias

Coloque os arquivos das instancias mbv com n entre 200 e 500 na pasta `instancias_grandes/`. O script roda todas as instancias dessa pasta.

### 5.2. Execucao

Na raiz do projeto, execute:

```bash
./rodar_experimentos.sh
```

Para rodar apenas algumas instancias, informe os caminhos:

```bash
./rodar_experimentos.sh instancias_grandes/mbv_200.txt
```

O script compila o projeto, executa o teste do verificador e roda, para cada instancia: o guloso, o randomizado com 3 valores de alfa e o reativo, todos com 10 sementes. Os logs de cada execucao ficam em `resultados/logs/` e o resumo em `resultados/experimentos.csv`.

Os parametros (alfas, numero de iteracoes, bloco e sementes) estao no inicio do arquivo `rodar_experimentos.sh`.

## 6. LIMPEZA

Para remover o executavel gerado, execute:

```bash
make clean
```