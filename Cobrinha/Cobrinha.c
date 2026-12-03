#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <time.h>

#define X_INICIAL 15
#define Y_INICAL 8

#define LINHAS 15
#define COLUNAS 30 
char tabuleiro[LINHAS][COLUNAS];

int recorde = 0;

struct COBRA
{
    char bolinha;
    struct COBRA *ant, *prox;
    int x, y;
}; typedef struct COBRA cobra;

struct PONTAS
{
    struct COBRA *cabeca, *rabo;
}; typedef struct PONTAS ponta;


void criacao_cobra(ponta *p);
void cobra_corpo(ponta *p, int x, int y);
void inverter_cobra(ponta *p);
int tamanho_cobra(ponta *p);
void apagar(ponta *p);


void criar_tabuleiro();
void mostrar_tabuleiro(int *pontoss);
void cursor_no_topo();
void frutas(int passos);
int andar_direita(ponta *p, int *pontoss);
int andar_esquerda(ponta *p, int *pontoss);
int andar_cima(ponta *p, int *pontoss);
int andar_baixo(ponta *p, int *pontoss);

void pontuacao(int *pontoss);
void you_win();
void game_over();
void jogo();

void regras();
void encerramento();


int main()
{
    srand(time(NULL));
    regras();
    _getch();
    jogo();
    char querounao;
    printf("Deseja jogar de novo? (s/n): ");
    scanf(" %c", &querounao);

    while (querounao == 's')
        {
            jogo();
            printf("Deseja jogar de novo? (s/n): ");
            scanf(" %c", &querounao);
        }

    system("cls");
    encerramento();
    _getch();

    return 0;  
}

void jogo()
{
    system("cls");
    criar_tabuleiro();
    ponta minha_cobra;
    criacao_cobra(&minha_cobra);
    cobra_corpo(&minha_cobra, X_INICIAL, Y_INICAL);
    
    int passos = 0;
    int vitoria = 1;
    char direcao;  
    int tamanho = 0;
    int pontos = 0;
    while (1)
    {
        frutas(passos);
        mostrar_tabuleiro(&pontos);          
        direcao = _getch(); 
        
        if (direcao == 'd') vitoria = andar_direita(&minha_cobra, &pontos);
        else if (direcao == 'w') vitoria = andar_cima(&minha_cobra, &pontos);
        else if(direcao == 's') vitoria = andar_baixo(&minha_cobra, &pontos);
        else if(direcao == 'a') vitoria = andar_esquerda(&minha_cobra, &pontos);
        else mostrar_tabuleiro(&pontos);
        tamanho = tamanho_cobra(&minha_cobra);

        if (vitoria == 0) 
        {
            system("cls");
            game_over();
            if (pontos > recorde)
                recorde = pontos;
            apagar(&minha_cobra);
            break;
        }
        if (tamanho == (LINHAS - 1) * (COLUNAS - 1)) 
        {
            system("cls");
            you_win(); 
            if (pontos > recorde)
                recorde = pontos;
            apagar(&minha_cobra);
            break;
        }

        cursor_no_topo();
        passos++;
    }
}


void criacao_cobra(ponta *p)
{
    p->cabeca = p->rabo = NULL;
}


void cobra_corpo(ponta *p, int x, int y)
{
    cobra *novo = (cobra*) malloc(sizeof(cobra));
    
    novo->bolinha = 'o';
    novo->x = x;
    novo->y = y;
    novo->ant = novo->prox = NULL;

    if (!p->cabeca)
    {
        p->cabeca = p->rabo = novo;
        novo->bolinha = 'O';
        tabuleiro[y][x] = novo->bolinha;
    }
    else
    {
        p->rabo->prox = novo;
        novo->ant = p->rabo;
        p->rabo = novo;
        tabuleiro[y][x] = novo->bolinha;
    }
}


void inverter_cobra(ponta *p)
{
    cobra *aux = p->cabeca;
    while (aux)
    {
        cobra *proximo = aux->prox;
        aux->prox = aux->ant;
        aux->ant = proximo;
        aux = proximo; 
    }

    aux = p->cabeca;
    p->cabeca->bolinha = 'o';
    p->rabo->bolinha = 'O';
    p->cabeca = p->rabo;
    p->rabo = aux;

    tabuleiro[p->cabeca->y][p->cabeca->x] = p->cabeca->bolinha;
    tabuleiro[p->rabo->y][p->rabo->x] = p->rabo->bolinha;
}

int tamanho_cobra(ponta *p)
{
    cobra *aux = p->cabeca;
    int tam = 0;
    while (aux)
    {
        aux = aux->prox;
        tam++;
    }
    return tam;
}

void apagar(ponta *p)
{
    cobra *aux = p->cabeca, *proximo = NULL;
    while (aux)
    {
        proximo = aux->prox;
        free(aux);
        aux = proximo;
    }
    p->cabeca = p->rabo = NULL;
}

void criar_tabuleiro()
{
    for (int i = 0; i < LINHAS; i++) 
    {
        for (int j = 0; j < COLUNAS; j++) 
        {
            if (i == 0 || i == LINHAS - 1) 
                    tabuleiro[i][j] = '#';

            else 
            {
                if (j == 0 || j == COLUNAS - 1) 
                    tabuleiro[i][j] = '#';
                else 
                    tabuleiro[i][j] = ' ';
            }          
        }
    }
}

void mostrar_tabuleiro(int *pontoss)
{
    cursor_no_topo();
    for (int i = 0; i < LINHAS; i++)
    {
        for(int j = 0; j < COLUNAS; j++)
        {
            if (i == 0 || i == LINHAS - 1)
            {
                if (j == COLUNAS - 1)
                    printf("%c\n", tabuleiro[i][j]);
                else 
                    printf("%c", tabuleiro[i][j]);
            }
            else
            {
                if (j == COLUNAS - 1)
                    printf("%c\n", tabuleiro[i][j]); 
                else 
                    printf("%c", tabuleiro[i][j]);
            }       
        }
    } 
    pontuacao(pontoss);
    printf("Digite a direcao:  ");
}

void cursor_no_topo()
{
    system("cls");
}


void frutas(int passos)
{
    for (int i = 0; i < LINHAS; i++)
        for (int j = 0; j < COLUNAS; j++)
            if (tabuleiro[i][j] == '@' || tabuleiro[i][j] == '$')
                return;       

    if (passos >= 10 && passos % 10 == 0)
    {
        while (1)
        {
            int x = 1 + (rand() % COLUNAS - 1);
            int y = 1 + (rand() % LINHAS - 1);

            if (tabuleiro[y][x] != ' ')
                continue;
            else
            {
                tabuleiro[y][x] = '$';
                break;
            }
        }

        while (1)
        {
            int x = 1 + (rand() % COLUNAS - 1);
            int y = 1 + (rand() % LINHAS - 1);

            if (tabuleiro[y][x] != ' ')
                continue;
            else
            {
                tabuleiro[y][x] = '@';
                break;
            }
        } 
        
    }
    else
    {
        while (1)
        {
            int x = 1 + (rand() % COLUNAS - 1);
            int y = 1 + (rand() % LINHAS - 1);

            if (tabuleiro[y][x] != ' ')
                continue;
            else
            {
                tabuleiro[y][x] = '@';
                break;
            }
        } 
    }
}


int andar_direita(ponta *p, int *pontoss)
{
    int cx = p->cabeca->x + 1;
    int cy = p->cabeca->y;
    char destino = tabuleiro[cy][cx];

    int rabo_x = p->rabo->x;
    int rabo_y = p->rabo->y;

    if (destino == '#' || destino == 'O' || destino == 'o')
        return 0;
    else
    {
        if (destino == ' ')
        {
            cobra *aux = p->cabeca;
            while (aux)
            {
                int x = aux->x, y = aux->y;
                tabuleiro[cy][cx] = aux->bolinha;
                aux->x = cx;
                aux->y = cy;
                cx = x;
                cy = y;
                aux = aux->prox;
            }
            tabuleiro[rabo_y][rabo_x] = ' ';
        }
        else if (destino == '@')
        {
            cobra *aux = p->cabeca;
            while (aux)
            {
                int x = aux->x, y = aux->y;
                tabuleiro[cy][cx] = aux->bolinha;
                aux->x = cx;
                aux->y = cy;
                cx = x;
                cy = y;
                aux = aux->prox;
            }
            cobra_corpo(p, rabo_x, rabo_y);
            *pontoss +=1;
        }
        else if (destino == '$')
        {
            cobra *aux = p->cabeca;
            while (aux)
            {
                int x = aux->x, y = aux->y;
                tabuleiro[cy][cx] = aux->bolinha;
                aux->x = cx;
                aux->y = cy;
                cx = x;
                cy = y;
                aux = aux->prox;
            }
            //tabuleiro[rabo_y][rabo_x] = ' ';
            cobra_corpo(p, rabo_x, rabo_y);
            inverter_cobra(p);
            *pontoss +=1;
        }
    }
    return 1;
}

int andar_esquerda(ponta *p, int *pontoss)
{
    int cx = p->cabeca->x - 1;
    int cy = p->cabeca->y;
    char destino = tabuleiro[cy][cx];

    int rabo_x = p->rabo->x;
    int rabo_y = p->rabo->y;

    if (destino == '#' || destino == 'O' || destino == 'o')
        return 0;
    else
    {
        if (destino == ' ')
        {
            cobra *aux = p->cabeca;
            while (aux)
            {
                int x = aux->x, y = aux->y;
                tabuleiro[cy][cx] = aux->bolinha;
                aux->x = cx;
                aux->y = cy;
                cx = x;
                cy = y;
                aux = aux->prox;
            }
            tabuleiro[rabo_y][rabo_x] = ' ';
        }
        else if (destino == '@')
        {
            cobra *aux = p->cabeca;
            while (aux)
            {
                int x = aux->x, y = aux->y;
                tabuleiro[cy][cx] = aux->bolinha;
                aux->x = cx;
                aux->y = cy;
                cx = x;
                cy = y;
                aux = aux->prox;
            }
            cobra_corpo(p, rabo_x, rabo_y);
            *pontoss +=1;
        }
        else if (destino == '$')
        {
            cobra *aux = p->cabeca;
            while (aux)
            {
                int x = aux->x, y = aux->y;
                tabuleiro[cy][cx] = aux->bolinha;
                aux->x = cx;
                aux->y = cy;
                cx = x;
                cy = y;
                aux = aux->prox;
            }
            //tabuleiro[rabo_y][rabo_x] = ' ';
            cobra_corpo(p, rabo_x, rabo_y);
            inverter_cobra(p);
            *pontoss +=1;

        }
    }
    return 1;
}

int andar_cima(ponta *p, int *pontoss)
{
    int cx = p->cabeca->x;
    int cy = p->cabeca->y - 1;
    char destino = tabuleiro[cy][cx];

    int rabo_x = p->rabo->x;
    int rabo_y = p->rabo->y;

    if (destino == '#' || destino == 'O' || destino == 'o')
        return 0;
    else
    {
        if (destino == ' ')
        {
            cobra *aux = p->cabeca;
            while (aux)
            {
                int x = aux->x, y = aux->y;
                tabuleiro[cy][cx] = aux->bolinha;
                aux->x = cx;
                aux->y = cy;
                cx = x;
                cy = y;
                aux = aux->prox;
            }
            tabuleiro[rabo_y][rabo_x] = ' ';
        }
        else if (destino == '@')
        {
            cobra *aux = p->cabeca;
            while (aux)
            {
                int x = aux->x, y = aux->y;
                tabuleiro[cy][cx] = aux->bolinha;
                aux->x = cx;
                aux->y = cy;
                cx = x;
                cy = y;
                aux = aux->prox;
            }
            cobra_corpo(p, rabo_x, rabo_y);
            *pontoss +=1;
        }
        else if (destino == '$')
        {
            cobra *aux = p->cabeca;
            while (aux)
            {
                int x = aux->x, y = aux->y;
                tabuleiro[cy][cx] = aux->bolinha;
                aux->x = cx;
                aux->y = cy;
                cx = x;
                cy = y;
                aux = aux->prox;
            }
            //tabuleiro[rabo_y][rabo_x] = ' ';
            cobra_corpo(p, rabo_x, rabo_y);
            inverter_cobra(p);
            *pontoss +=1;

        }
    }
    return 1;
}

int andar_baixo(ponta *p, int *pontoss)
{
    int cx = p->cabeca->x;
    int cy = p->cabeca->y + 1;
    char destino = tabuleiro[cy][cx];

    int rabo_x = p->rabo->x;
    int rabo_y = p->rabo->y;

    if (destino == '#' || destino == 'O' || destino == 'o')
        return 0;
    else
    {
        if (destino == ' ')
        {
            cobra *aux = p->cabeca;
            while (aux)
            {
                int x = aux->x, y = aux->y;
                tabuleiro[cy][cx] = aux->bolinha;
                aux->x = cx;
                aux->y = cy;
                cx = x;
                cy = y;
                aux = aux->prox;
            }
            tabuleiro[rabo_y][rabo_x] = ' ';
        }
        else if (destino == '@')
        {
            cobra *aux = p->cabeca;
            while (aux)
            {
                int x = aux->x, y = aux->y;
                tabuleiro[cy][cx] = aux->bolinha;
                aux->x = cx;
                aux->y = cy;
                cx = x;
                cy = y;
                aux = aux->prox;
            }
            cobra_corpo(p, rabo_x, rabo_y);
            *pontoss +=1;
        }
        else if (destino == '$')
        {
            cobra *aux = p->cabeca;
            while (aux)
            {
                int x = aux->x, y = aux->y;
                tabuleiro[cy][cx] = aux->bolinha;
                aux->x = cx;
                aux->y = cy;
                cx = x;
                cy = y;
                aux = aux->prox;
            }
            //tabuleiro[rabo_y][rabo_x] = ' ';
            cobra_corpo(p, rabo_x, rabo_y);
            inverter_cobra(p);
            *pontoss +=1;

        }
    }
    return 1;
}

void you_win()
{

    printf("\n");
    printf(" ##    ##  #######  ##     ##    ##      ## #### ##    ## \n");
    printf("  ##  ##  ##     ## ##     ##    ##  ##  ##  ##  ###   ## \n");
    printf("   ####   ##     ## ##     ##    ##  ##  ##  ##  ####  ## \n");
    printf("    ##    ##     ## ##     ##    ##  ##  ##  ##  ## ## ## \n");
    printf("    ##    ##     ## ##     ##    ##  ##  ##  ##  ##  #### \n");
    printf("    ##    ##     ## ##     ##    ##  ##  ##  ##  ##   ### \n");
    printf("    ##     #######   #######      ###  ###  #### ##    ## \n");
    printf("                                                          \n");
    printf("            =================================             \n");
    printf("                VOCE TEM UMA COBRA ENORME!                \n");
    printf("            =================================             \n");
    printf("\n");

}

void game_over()
{


    printf("\n");
    printf("  ######      ###    ##     ## ########     #######  ##     ## ######## ########  \n");
    printf(" ##    ##    ## ##   ###   ### ##          ##     ## ##     ## ##       ##     ## \n");
    printf(" ##         ##   ##  #### #### ##          ##     ## ##     ## ##       ##     ## \n");
    printf(" ##   #### ##     ## ## ### ## ######      ##     ## ##     ## ######   ########  \n");
    printf(" ##    ##  ######### ##     ## ##          ##     ##  ##   ##  ##       ##   ##   \n");
    printf(" ##    ##  ##     ## ##     ## ##          ##     ##   ## ##   ##       ##    ##  \n");
    printf("  ######   ##     ## ##     ## ########     #######     ###    ######## ##     ## \n");
    printf("\n");

}

void regras()
{
    printf("\n");
    printf("   ######  ##    ##    ###    ##    ## ########      ######      ###    ##     ## ######## \n");
    printf("  ##    ## ###   ##   ## ##   ##   ##  ##           ##    ##    ## ##   ###   ### ##       \n");
    printf("  ##       ####  ##  ##   ##  ##  ##   ##           ##         ##   ##  #### #### ##       \n");
    printf("   ######  ## ## ## ##     ## #####    ######       ##   #### ##     ## ## ### ## ######   \n");
    printf("        ## ##  #### ######### ##  ##   ##           ##    ##  ######### ##     ## ##       \n");
    printf("  ##    ## ##   ### ##     ## ##   ##  ##           ##    ##  ##     ## ##     ## ##       \n");
    printf("   ######  ##    ## ##     ## ##    ## ########      ######   ##     ## ##     ## ######## \n");
    printf("\n");
    printf("                             ---_ ......._-_--.                                            \n");
    printf("                            (|\\ /      / /| \\  \\                                           \n");
    printf("                            /  /     .'  -=-'   `.                                         \n");
    printf("                           /  /    .'             )                                        \n");
    printf("                         _/  /   .'        _.)   /                                         \n");
    printf("                        / o   o        _.-' /  .'                                          \n");
    printf("                        \\          _.-'    / .'*|                                          \n");
    printf("                         \\______.-'//    .'.' \\*|                                          \n");
    printf("                          \\|  \\ | //   .'.' _ |*|                                          \n");
    printf("                           `   \\|//  .'.'_ _ _|*|                                          \n");
    printf("                            .  .// .'.' | _ _ \\*|                                          \n");
    printf("                            \\`-|\\_/ /    \\ _ _ \\*\\                                         \n");
    printf("                             `/'\\__/      \\ _ _ \\*\\                                        \n");
    printf("                            /^|            \\ _ _ \\*                                        \n");
    printf("                           '  `             \\ _ _ \\                                        \n");
    printf("\n");
    printf("  =======================================================================================  \n");
    printf("                                     REGRAS E CONTROLES                                    \n");
    printf("  =======================================================================================  \n");
    printf("   [ CONTROLES ]                                                                           \n");
    printf("    w -> Cima   |   s -> Baixo   |   a -> Esquerda   |   d -> Direita                      \n");
    printf("\n");
    printf("   [ ITENS DO MAPA ]                                                                       \n");
    printf("    @ -> Maca: Aumenta o tamanho da cobra em +1.                                           \n");
    printf("    $ -> Fruta Especial: Bonus que inverte a cabeca da cobra com a cauda!                  \n");
    printf("\n");
    printf("   [ CONDICOES DE JOGO ]                                                                   \n");
    printf("    * VITORIA : Alcance o tamanho 50 para vencer o jogo.                                   \n");
    printf("    * DERROTA : Bater nas paredes da arena ou colidir com o proprio corpo.                 \n");
    printf("  =======================================================================================  \n");
    printf("   Desenvolvido por: Thales Trajano Farias                                                 \n");
    printf("  =======================================================================================  \n");
    printf("                         Pressione qualquer tecla para iniciar o jogo...                            \n");
    printf("\n");
    printf("\n");

}

void encerramento()
{
    printf("\n");
    printf("   #######  ########  ########  ####  ######      ###    ########   #######   ## \n");
    printf("  ##     ## ##     ## ##     ##  ##  ##    ##    ## ##   ##     ## ##     ##  ## \n");
    printf("  ##     ## ##     ## ##     ##  ##  ##         ##   ##  ##     ## ##     ##  ## \n");
    printf("  ##     ## ########  ########   ##  ##   #### ##     ## ##     ## ##     ##  ## \n");
    printf("  ##     ## ##     ## ##   ##    ##  ##    ##  ######### ##     ## ##     ##     \n");
    printf("  ##     ## ##     ## ##    ##   ##  ##    ##  ##     ## ##     ## ##     ##  ## \n");
    printf("   #######  ########  ##     ## ####  ######   ##     ## ########   #######   ## \n");
    printf("\n");
    printf("  ============================================================================== \n");
    printf("                       OBRIGADO POR JOGAR SNAKE GAME!                            \n");
    printf("  ============================================================================== \n");
    printf("\n");
    printf("   [ AGRADECIMENTOS ESPECIAIS ]                                                  \n");
    printf("    * A todos que testaram e jogaram este projeto.                               \n");
    printf("    * Ao professor e colegas da disciplina de Programacao em C.                  \n");
    printf("\n");
    printf("  ============================================================================== \n");
    printf("                    Pressione qualquer tecla para encerrar...                    \n");
    printf("\n");
}

void pontuacao(int *pontoss)
{

    printf("+-----------------------------+\n");
    printf("|       ARCADE SCORE          |\n");
    printf("+--------------+--------------+\n");
    printf("|    SCORE     |    RECORD    |\n");
    printf("|     %05d    |     %05d    |\n", *pontoss, recorde);
    printf("+--------------+--------------+\n");

}





