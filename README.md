# Lançador de Dados

Programa em linha de comando (CLI) escrito em C++ para simular rolagens de dados de RPG com suporte a vantagem, desvantagem e modificadores numéricos.

## Funcionalidades

- Suporte aos dados clássicos de RPG: **d4, d6, d8, d10, d12, d20 e d100**
- Geração de números aleatórios usando `std::mt19937` e `std::uniform_int_distribution`
- Mecânica de **vantagem** (`kh`) e **desvantagem** (`kl`), aceitando letras minúsculas ou maiúsculas
- Suporte opcional a modificadores de soma (`+`) e subtração (`-`)
- Validação de entrada com tratamento de erros via exceções (`std::invalid_argument`)

## Formato de uso

Ao executar o programa, informe a jogada nos seguintes formatos:

*Para jogadas com vantagem ou desvantagem:* `XdYk(h/l)(+/-)Z`

*Para jogadas normais:* `XdY(+/-)Z`

- `X`: quantidade de dados lançados (maior que zero)
- `Y`: quantidade de lados do dado (`4`, `6`, `8`, `10`, `12`, `20` ou `100`)
- `k(h/l)`: `h` (highest / vantagem) mantém o maior resultado; `l` (lowest / desvantagem) mantém o menor
- `(+/-)Z`: modificador inteiro somado ou subtraído do resultado final *(opcional)*

### Exemplos
- `4d12` — rola 4 dados de 12 lados e soma os resultados de cada um
- `3d8+3` — rola 3 dados de 8 lados, soma os resultados de cada um e adiciona 3 ao resultado final
- `2d20kh` — rola 2 dados de 20 lados e mantém o maior valor
- `2d20kl` — rola 2 dados de 20 lados e mantém o menor valor
- `3d6kh+4` — rola 3 dados de 6 lados, mantém o maior valor e soma 4 ao resultado
- `2d10kl-2` — rola 2 dados de 10 lados, mantém o menor valor e subtrai 2 do resultado

## Estrutura do projeto

- `main.cpp` — interface no terminal, leitura da entrada e lógica de interpretação da jogada (`ResultFinder`)
- `dados.hpp` — declarações das funções de rolagem de dados
- `dados.cpp` — implementação do gerador aleatório (`roll_dice`) e funções auxiliares (`d4` a `d100`)

## Bibliotecas utilizadas
### Em main.cpp:
- `<iostream>`
- `<cstdio>`
- `<string>`
- `<vector>`
- `<stdexcept>`

### Em dados.cpp:
- `<random>`

## Como compilar e executar

Certifique-se de ter um compilador C++ (como o `g++`) instalado e rode no terminal dentro da pasta do projeto:

```bash
g++ main.cpp dados.cpp -Wall -o lancador
./lancador
