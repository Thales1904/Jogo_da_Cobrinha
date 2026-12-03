// SEPAREI TODO O CODIGO POR BLOCOS DE COMENTÁRIO
// LINK DO GITHUB: https://github.com/Thales1904/Jogo_da_Cobrinha/tree/main


//BLOCO DAS IMPORTAÇÕES:

// Todas as importações usadas
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <time.h>



//BLOCO DO TABULEIRO:

// Aqui eu defini as corrdenadas da  cobra quando ela nasce (mais ou menos o meio do tabuleiro)
#define X_INICIAL 15
#define Y_INICAL 8

// Aqui eu defini o tamanho do tabuleiro
#define LINHAS 15
#define COLUNAS 30 

// Criei o tabuleiro de forma global
char tabuleiro[LINHAS][COLUNAS];

// O recorde também é global enquanto o usuário estiver jogando
int recorde = 0;



// BLOCO DAS STRUCTS:

// Por se tratar de uma lista duplamente encadeada, eu criei o NÓ da cobra 
struct COBRA
{
    char bolinha; // A bolinha é a cabeça ou o corpo
    struct COBRA *ant, *prox; // ponteiro pra proxima parte 
    int x, y; // coordenadas dela no mapa
}; typedef struct COBRA cobra; // Apelido

// E como é uma lista encadeada, criei uma struct pro inicio e fim
struct PONTAS
{
    struct COBRA *cabeca, *rabo;
}; typedef struct PONTAS ponta;



// BLOCO DAS CHAMADAS DAS FUNÇÕES:

// Aqui eu eu separei as chamadas por sub-blocos, esse seria o sub-bloco da cobra
void criacao_cobra(ponta *p); // eu crio a cobra inicializando os ponteiros = NULL
void cobra_corpo(ponta *p, int x, int y); //aqui eu crio o nó da cobra que pode ser a cabeça ou só o corpo
void inverter_cobra(ponta *p); // função pra fruta especial de inverter a cobra
int tamanho_cobra(ponta *p); //calculo o tamanho da cobra pra checagem de vitoria
void apagar(ponta *p); // Aqui eu apago a cobra liberando memoria alocada

// Aqui o sub-bloco do funcionamento do jogo
void criar_tabuleiro(); //crio o tabuleiro
void mostrar_tabuleiro(int *pontoss); //printo o tabuleiro
void frutas(int passos); // frutas com função rand()

// Aqui as funções de andar que so diferem na mudanças das coordenadas, são praticamente iguais, mas optei por separar cada uma
int andar_direita(ponta *p, int *pontoss); 
int andar_esquerda(ponta *p, int *pontoss);
int andar_cima(ponta *p, int *pontoss);
int andar_baixo(ponta *p, int *pontoss);

// Aqui é o print de tela de inicio, game over, pontuação, etc
// destacando que essas telas elaboradas como a de inicio foi feito com auxilio de IA
void pontuacao(int *pontoss);
void you_win();
void game_over();
void regras();
void encerramento();

//função jogo
void jogo();



// BLOCO DAS FUNÇÕES EM SI:
int main()
{
    srand(time(NULL)); // usei essa função pra impedir que as frutas nasçam nos mesmos lugares 
    regras(); // chamo a tela de inicio
    _getch(); // peço pra ele digitar alguma tecla para o jogo seguir
    jogo(); // chamo meu jogo 
    char querounao; // crio minha variavel de jogar de novo
    printf("Deseja jogar de novo? (s/n): "); // pergunta
    scanf(" %c", &querounao); // resposta

    while (querounao == 's') // laço while pra ele continuar jogando enquanto a resposta for sim
        {
            jogo();
            printf("Deseja jogar de novo? (s/n): ");
            scanf(" %c", &querounao);
        }

    system("cls"); // limpo a tela
    encerramento(); // chamo o encerramento
    _getch(); // clica qualquer tecla para fechar o programa

    return 0;  
}

void jogo()
{
    system("cls"); //começo limpando a tela para tirar as regras
    criar_tabuleiro(); // crio o tabuleiro
    ponta minha_cobra; // crio a cobra
    criacao_cobra(&minha_cobra);
    cobra_corpo(&minha_cobra, X_INICIAL, Y_INICAL); //crio a cabeça com minhas coordenadas iniciais (BLOCO 2)
    
    int passos = 0; // aqui eu gravo quantos passos ele deu para saber se posso ou não colocar uma fruta especial a tela
    int vitoria = 1; //vitoria = 1, cada função de passo (sub-bloco 4) retorna 1 ou 0
    char direcao;  //direção que ele quer
    int tamanho = 0; //tamanho da cobra pra saber se ele ganhou
    int pontos = 0; //pontuação (cada vez que a cobra cresce)

    while (1) //cada repetição desse while é um passo da cobra 
    {
        frutas(passos); //se não tiver nenhuma fruta no tabuleiro, ele coloca uma (essa condição se encontra na função)
        mostrar_tabuleiro(&pontos); // mostro o tabuleiro
        direcao = _getch(); //ele para o jogo até receber alguma informação 

        //aqui são todas as direções
        if (direcao == 'd') vitoria = andar_direita(&minha_cobra, &pontos);
        else if (direcao == 'w') vitoria = andar_cima(&minha_cobra, &pontos);
        else if(direcao == 's') vitoria = andar_baixo(&minha_cobra, &pontos);
        else if(direcao == 'a') vitoria = andar_esquerda(&minha_cobra, &pontos);
        else mostrar_tabuleiro(&pontos); // se for uma direção inválida ele so refaz o mapa
        
        tamanho = tamanho_cobra(&minha_cobra); //calculo do tamanho da cobra
        if (!vitoria) // se qualquer uma das funções de andar retornar 0, o jogo acaba
        {
            system("cls"); //limpa a tela do tabuleiro
            game_over(); // chama a tela de game over
            if (pontos > recorde) //atualiza o recorde se preciso 
                recorde = pontos;
            apagar(&minha_cobra); //apaga a cobra
            break; //termina o loop
        }
        if (tamanho == (LINHAS - 1) * (COLUNAS - 1)) //se a cobra ocupar o tamanho do tabuleiro todo, ele vence
        {
            system("cls"); //mesma logica da derrota
            you_win(); // chama a tela de vitoria 
            if (pontos > recorde)
                recorde = pontos; // atualiza o recorde
            apagar(&minha_cobra); // apaga a cobra
            break; //termina o loop
        }

        system("cls"); // se ele nem perder e nem vencer, eu apago a tela antiga
        passos++; // incremento os passos
    }
}


void criacao_cobra(ponta *p)
{
    p->cabeca = p->rabo = NULL; // inicializo a cabeça e o rabo
}


void cobra_corpo(ponta *p, int x, int y)
{
    cobra *novo = (cobra*) malloc(sizeof(cobra)); // aloco memoria 
    
    // preencho o nó
    novo->bolinha = 'o';
    novo->x = x;
    novo->y = y;
    novo->ant = novo->prox = NULL;

    if (!p->cabeca) // se não existe cabeça, esse nó vai ser a cabeça
    {
        p->cabeca = p->rabo = novo;
        novo->bolinha = 'O';
        tabuleiro[y][x] = novo->bolinha;
    }
    else // se já houver cabeça, vai ser o novo rabo
    {
        p->rabo->prox = novo;
        novo->ant = p->rabo;
        p->rabo = novo;
        tabuleiro[y][x] = novo->bolinha;
    }
}


void inverter_cobra(ponta *p)
{
    // aqui é a parte em que eu inverto os prox e os ant
    cobra *aux = p->cabeca; // crio um ponteiro auxiliar para receber a cabeça
    while (aux) // enquanto meu aux existir 
    {
        cobra *proximo = aux->prox; 
        aux->prox = aux->ant;
        aux->ant = proximo;
        aux = proximo; 
    }

    // depois eu mudo o ponteiro da cabeça e do rabo
    aux = p->cabeca; //guardo meu ponteiro pra cabeça na mesma variavel aux

    //mudo as cabeças
    p->cabeca->bolinha = 'o'; 
    p->rabo->bolinha = 'O';
    p->cabeca = p->rabo;
    p->rabo = aux;

    // e agora eu mudo no tabuleiro as imagens
    tabuleiro[p->cabeca->y][p->cabeca->x] = p->cabeca->bolinha; 
    tabuleiro[p->rabo->y][p->rabo->x] = p->rabo->bolinha;
}

int tamanho_cobra(ponta *p) 
{
    cobra *aux = p->cabeca; // crio uma variavel auxiliar para a cabeça
    int tam = 0;
    while (aux) // enquanto meu aux existir 
    {
        aux = aux->prox; // meu aux vai ser o proximo
        tam++; // incremento o tamanho 
    }
    return tam; //retorno o tamanho
}

void apagar(ponta *p)
{
    cobra *aux = p->cabeca, *proximo = NULL; // crio aux e um proximo
    while (aux) // enquanto aux existir 
    {
        proximo = aux->prox; // proximo vai ser o proximo do meu atual
        free(aux); // libero meu atual
        aux = proximo; //meu atual agora será o proximo do que eu apaguei
    }
    p->cabeca = p->rabo = NULL; //coloco cabeça e rabo nulos
}

void criar_tabuleiro() 
{
    // faço um looping para cada linha e depois para cada coluna e vou preenchendo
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
    // mesmo esquema do criar_tabuleiro(), mas em vez de preencher eu vou apenas printar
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
    pontuacao(pontoss); // aqui eu chamo a função de pontuação
    printf("Digite a direcao:  "); //e o print de pedir a direção (como não tem o \n, a instrução vai sair do lado dessa frase)
}


void frutas(int passos)
{
    // aqui a condição que eu citei na função jogo (se já houver alguma fruta eu nao crio mais nenhuma)
    for (int i = 0; i < LINHAS; i++)
        for (int j = 0; j < COLUNAS; j++)
            if (tabuleiro[i][j] == '@' || tabuleiro[i][j] == '$')
                return;       

    if (passos >= 10 && passos % 10 == 0) // aqui eu estabeleço que so vai aparecer uma fruta especial depois de 10 passos e a cada 10 passos
    {
        while (1)
        {
            int x = 1 + (rand() % COLUNAS - 1); // função rand que sortei numeros aleatorios de 1 ate a ultima coluna
            int y = 1 + (rand() % LINHAS - 1); // aqui sorteia do 1 ate a ultima linha

            if (tabuleiro[y][x] != ' ')
                continue;
            else
            {
                tabuleiro[y][x] = '$';
                break;
            }
        }

        while (1) // eu optei por colocar as duas frutas juntas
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
    else  // se não eu so coloco uma fruta normal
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


int andar_direita(ponta *p, int *pontoss)  //todas as funções de andar são iguais, tirando o pra onde a cobra vai andar
{
    int cx = p->cabeca->x + 1; // como eu vou para direita, a linha será a mesma e so a coluna mudará (+1)
    int cy = p->cabeca->y;
    char destino = tabuleiro[cy][cx]; // salvo meu destino 

    int rabo_x = p->rabo->x; // eu salvo a coordenada do rabo da cobra
    int rabo_y = p->rabo->y;

    if (destino == '#' || destino == 'O' || destino == 'o') // se meu destino for qualquer um desses, eu perco e retorno 0
        return 0;
    else
    {
        if (destino == ' ') // se for um espaço vazio, eu so ando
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
        else if (destino == '@') // se for uma maça, eu ando e cresço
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
        else if (destino == '$') // se for uma fruta especial, eu ando, aumento e inverto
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
    return 1; //retorno 1 no final
}

// a partir daqui tudo será igual, tirando para onde a cobra vai andar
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


// aqui as funções de print, com todas as imagens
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
    printf("    * VITORIA : Preencha todos os espaços do tabuleiro para vencer o jogo.                 \n");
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





