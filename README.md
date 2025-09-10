# Jokenpô - Jogo de Pedra, Papel e Tesoura em C    |    2023

Este projeto é uma implementação do clássico jogo Jokenpô (Pedra, Papel e Tesoura) desenvolvido em linguagem C com o auxílio da biblioteca multimídia **Allegro 5**.

## Demonstração

Assista ao vídeo abaixo para ver o jogo em ação:

[![Demonstração do Jogo Jokenpô](https://img.youtube.com/vi/YmMp_M5sl9w/0.jpg)](https://www.youtube.com/watch?v=YmMp_M5sl9w)

*(Clique na imagem para ver o vídeo no YouTube)*

## Funcionalidades

-   **Jogabilidade Clássica:** A diversão atemporal de Pedra, Papel e Tesoura em uma interface gráfica intuitiva.
-   **Intuitivo:** O jogador clica na opção desejada (pedra, papel ou tesoura) para jogar contra a CPU.
-   **Seleção Aleatória da CPU:** O computador escolhe sua jogada de forma aleatória a cada rodada.
-   **Sistema de Placar:**
    -   Exibe os pontos do jogador e da CPU.
    -   O placar é persistente, ou seja, ele é salvo em um arquivo de texto (`.txt`) e carregado toda vez que o jogo é iniciado.
-   **Botão de Reset:** Permite zerar o placar a qualquer momento.
-   **Feedback Visual e Sonoro:**
    -   As opções mudam de aparência quando o mouse passa por cima.
    -   Efeitos sonoros de clique para interações.
-   **Desenvolvido em C e Allegro 5:** Um projeto clássico feito com ferramentas de programação robustas, ideal para estudos e portfólio.

## Tecnologias Utilizadas

-   **Linguagem:** C
-   **Compilador:** GCC (MinGW-w64)
-   **Biblioteca Gráfica:** Allegro 5
    -   `allegro` (core)
    -   `allegro_font` e `allegro_ttf` (fontes)
    -   `allegro_image` (imagens)
    -   `allegro_primitives` (formas básicas)
    -   `allegro_audio` e `allegro_acodec` (áudio)

## Como Compilar e Executar

Para compilar este projeto, você precisará ter o compilador **GCC (MinGW)** e a biblioteca **Allegro 5** configurados no seu ambiente.

### 1. Pré-requisitos

-   **Compilador C:** [MinGW-w64](https://www.mingw-w64.org/downloads/) (Recomendado)
-   **Biblioteca Allegro 5:** Baixe a versão correspondente ao seu compilador em [liballeg.org](https://liballeg.org/download.html).

### 2. Configuração

1.  Extraia a biblioteca Allegro 5 em uma pasta de sua preferência.
2.  Certifique-se de que o caminho para a pasta `bin` do seu compilador MinGW esteja adicionado às variáveis de ambiente (PATH) do Windows.

### 3. Compilação (Linha de Comando)

Abra um terminal (Prompt de Comando ou PowerShell) e navegue até a pasta onde o arquivo `main.c` está localizado. Use o comando abaixo para compilar, substituindo `C:\caminho\para\allegro` pelo caminho real da sua pasta do Allegro 5.

```bash
gcc main.c -o JOKENPO.exe -I"C:\caminho\para\allegro\include" -L"C:\caminho\para\allegro\lib" -lallegro -lallegro_font -lallegro_ttf -lallegro_image -lallegro_primitives -lallegro_audio -lallegro_acodec -static-libgcc
