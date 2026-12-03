# Snake Game em C

Projeto de um jogo Snake desenvolvido em linguagem C, utilizando estruturas de dados dinâmicas para representar e controlar o corpo da cobra.

O jogo funciona diretamente no terminal e possui mecânicas de movimentação, coleta de frutas, crescimento, inversão de direção e condições de vitória e derrota.

## Funcionalidades

- **Movimentação:** controle da cobra em quatro direções..
- **Geração aleatória:** posicionamento de frutas em locais disponíveis no tabuleiro.
- **Detecção de colisões:** identificação de colisões com as paredes e com o próprio corpo.
- **Condições de vitória e derrota:** encerramento da partida conforme o desempenho do jogador.
- **Reinício de partida:** possibilidade de jogar novamente após o término de uma partida.

## Controles

| Tecla | Ação |
|:---:|---|
| `w` | Mover para cima |
| `a` | Mover para a esquerda |
| `s` | Mover para baixo |
| `d` | Mover para a direita |

## Elementos do jogo

| Símbolo | Descrição |
|:---:|---|
| `O` | Cabeça da cobra |
| `o` | Corpo da cobra |
| `@` | Maçã: aumenta o tamanho da cobra |
| `$` | Fruta especial: inverte a cabeça e a cauda |
| `#` | Limite do tabuleiro |

## Estrutura e conceitos utilizados

O desenvolvimento do projeto envolveu a aplicação de conceitos fundamentais da linguagem C, especialmente relacionados à manipulação de memória e estruturas de dados.

- **Lista duplamente encadeada:** representação dinâmica do corpo da cobra, permitindo movimentação e manipulação dos nós.
- **Alocação dinâmica de memória:** utilização de `malloc()` e `free()` para criar e liberar os segmentos da cobra.
- **Ponteiros:** manipulação dos nós e atualização das referências entre os elementos da estrutura.
- **Matrizes:** representação do tabuleiro e controle das posições ocupadas.
- **Funções:** modularização das mecânicas do jogo.
- **Números aleatórios:** utilização de `rand()` e `srand()` para gerar posições das frutas.
- **Bibliotecas da linguagem C:** utilização de `stdio.h`, `stdlib.h`, `conio.h` e `time.h`.

## Execução

O projeto utiliza funções específicas do ambiente Windows, como `_getch()` e `system("cls")`. Portanto, recomenda-se executá-lo em um ambiente compatível.

## Autor

**Thales Trajano**

GitHub: [@Thales1904](https://github.com/Thales1904)



