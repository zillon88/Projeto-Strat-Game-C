#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>


//QUESTION 1 — Board Creation and Display

#define ROWS 17
#define COLS 26

char board[ROWS][COLS];

//Função para imprimir o tabuleiro de jogo
void printBoard(char board[ROWS][COLS]) {
    int numcols = 0, numrows = 0;

    printf("    "); //Coloca os espaços antes de imprimir a primeira linha
    //Imprime as linhas
    for (int i = 0; i < ROWS; i++) {

        //Imprime os numeros das colunas
        if (i == 0) {
            for (int l = 0; l < COLS; l++) {
                printf("%d ", numcols);
                numcols++;
            }
            printf("\n");
        }

        //Ajusta os espaços dos nº com 1 algarismo ou 2
        if (i >= 0 && i < 10) {
            printf("%d | ", numrows);
            numrows++;
        }
        else {
            printf("%d| ", numrows);
            numrows++;
        }

        //Imprime os "." (posições) do tabuleiro de jogo
        for (int j = 0; j < COLS; j++) {
            if (j < 9) {
                printf("%c ", board[i][j]); //Imprime pontos com 1 espaço de distânica
            }
            else {
                printf("%c  ", board[i][j]); //Imprime pontos com 2 espaço de distânica
            }
        }
        printf("\n");
    }
    printf("\n");
}

//QUESTION 2 — Main Menu and Player Setup

// Implement a menu that loops until the user selects Exit
#define MAX_NAME 10
#define MAX_BUILDINGS 200

typedef enum { //enumera a escolha das facções
    FREE_PEOPLES_Gondor_Rivendell = 1,
    FACTION_MORDOR_Saurons_forces = 2
} Facção;


//Questão 3 - Building Definitions and Placement

//Q3 - Task 1 - Buildings data structures
typedef struct buildings {
    int type; // Unique building identifier (0 = Base, ...)
    char name[30]; //Name of the Bulding
    int width; // Building width on the board (in grid cells)
    int height; // Building height on the board (in grid cells)
    int cost; // Coin cost required to construct the building
    int health; // Total health points before destruction
    char symbol; // Character to draw the building on the board
    int row, col; // Upper-left position on the board
    int owner; // -1 for catalog, 0 or 1 for players’ buildings
} Building;


//Questão 4 - Unit Definitions and Placement

//Q4 - Task 1 - Unit data structure
typedef struct unidades {
    int type; // Unique unit identifier (0 = Swordsman, ...)
    char name[30]; //Unit Name
    int attackPower; // Damage caused on enemy units and buildings
    int health; // Health points before destruction
    int moveCost; // Coins spent per cell of movement
    int range; // Attack range in cells (Manhattan distance)
    int cost; // Recruitment cost in coins
    char symbol; // Character to draw the unit on the board
    int row, col; // Current board position
    int owner; // -1 for catalog, 0 or 1 for players’ units
} Unit;

//Q4 - Task 2 - Create a catalog of units types
#define UNIT_TYPE_COUNT 5

Unit unitsCatalog[UNIT_TYPE_COUNT] = {
    //Tipo, Nome, Ataque, Saúde, Custo para Mover, Alcance, Custo, Símbolo, Linha, Coluna, Dono
    {0, "Swordsman", 15, 40, 1, 1, 20, 'O', -1, -1, -1},
    {1, "Spearman", 18, 45, 1, 1, 25, 'P', -1, -1, -1},
    {2, "Archer", 12, 35, 1, 2, 30, 'H', -1, -1, -1},
    {3, "Knight", 20, 70, 2, 1, 40, 'K', -1, -1, -1},
    {4, "Catapult", 35, 50, 3, 3, 60, 'C', -1, -1, -1}
};

typedef struct players {
    char name[MAX_NAME];
    Facção faction;
    int coins;

    Building buildings[MAX_BUILDINGS];//lista dos buildings construídos
    int buildingCount;//Conta quantos buidings o jogador tem
} Jogador;

//Vai criar o jogo atual, para ter acesso a coins atuais
typedef struct game {
    Jogador players[2];
    int currentPlayer;
} GameState;


//Q4 - Task 3 - Building requirements for unit recruitment.
//Buildings Types
#define BUILDING_BARRACKS 2
#define BUILDING_ARCHERY 3
#define BUILDING_STABLE 4
#define BUILDING_SIEGE 5

typedef struct unit_requirement {
    int unitType;
    int requiredBuildingType;
} UnitRequirement;

#define UNIT_REQUIREMENTS_COUNT UNIT_TYPE_COUNT

UnitRequirement unitRequirements[UNIT_REQUIREMENTS_COUNT] = {
    {0, BUILDING_BARRACKS}, //Swordsman
    {1, BUILDING_BARRACKS}, //Spearman
    {2, BUILDING_ARCHERY}, //Archer
    {3, BUILDING_STABLE}, //Knight
    {4, BUILDING_SIEGE} //Catapult
};

//Função para verificar se o Player já tem o Building necessário para adquirir a Unidade desejada
int playerHasBuilding(Jogador *player, int buildingType) {
    for (int i = 0; i < player->buildingCount; i++) {
        if (player->buildings[i].type == buildingType) {
            return 1; //SIM
        }
    }

    return 0; //NÃO
}

//Função para verificar se o Player pode recrutar a Unit
int canRecruitUnit(Jogador *player, int unitType) {
    int required_building = unitRequirements[unitType].requiredBuildingType;

    if (playerHasBuilding(player, required_building)) {
        return 1; //Pode recrutar
    }
    return 0; //Falta o Building, não pode recrutar a Unidade
}


//Q3 - Task 2 - Create a catalog of building types
#define BUILDING_TYPE_COUNT 6

Building buildingCatalog[BUILDING_TYPE_COUNT] = {
    //Tipo, Nome, Size(WxH), Cost, Health, Symbol, Row, Col ,Owner
    {0, "Base",           3, 3,  0, 200, 'B', -1, -1, -1},
    {1, "Mine",           2, 2, 30,  60, 'M', -1, -1, -1},
    {2, "Barracks",       3, 2, 50, 100, 'R', -1, -1, -1},
    {3, "Archery Range",  3, 2, 40,  80, 'A', -1, -1, -1},
    {4, "Stable",         3, 2, 60, 120, 'S', -1, -1, -1},
    {5, "Siege Workshop", 3, 2, 70, 140, 'W', -1, -1, -1}
};


//Q3 Task 3 - Extend the game interaction menu
//Função quando o player escolhe a opção Build do Menu
void printBuidingCatalog() {
    printf("\n             === Building Catalog ===\n");
    printf("ID | Name            | Size | Cost | Health | Symbol\n");
    printf("----------------------------------------------------\n");

    //Ciclo for para percorrer e imprimir todo o array do catálogo
    for (int i = 0; i < BUILDING_TYPE_COUNT; i++) {
        Building b = buildingCatalog[i];
        printf("%2d | %-15s | %dx%d  | %4d | %6d |   %c\n",
            b.type, b.name, b.width, b.height, b.cost, b.health, b.symbol);
    }
    printf("\n");
}


//Q3 - Task 4 - Place Buildings
//Função para colocar o building no tabuleiro
int placeBuilding(char board[ROWS][COLS], Building* b, int row, int col) {
    for (int i = 0; i < b->height; i++) {
        for (int j = 0; j < b->width; j++) {
            board[row + i][col + j] = b->symbol;
        }
    }
    return 1;
}


//Função para adicionar os buildings à lista do Player especifico
void addBuildingToPlayer(Jogador* player, Building b, int row, int col) {
    if (player->buildingCount >= MAX_BUILDINGS) {
        printf("Error: Player reached MAX number of buildings!\n");
        return;
    }

    //Atualizar a posição e o dono do Building
    b.row = row;
    b.col = col;
    b.owner = player->faction; //Atribui building à facção 1 ou 0

    player->buildings[player->buildingCount] = b;
    player->buildingCount++;
}


void setupGame(GameState* game) {

    // Inicializar o tabuleiro com '.'
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '.';
        }
    }

    //Cria dois jogadores para o jogo
    game->players[0];
    game->players[1];

    printf("-- Player 1 --\n");
    printf("Name: ");
    scanf("%s", game->players[0].name); // atribuir nome ao primeiro jogador

    printf("Playable Factions:\n- 1. Free Peoples\n- 2. Mordor\n");
    printf("Chose a Faction: ");
    int f;
    scanf("%d", &f);  // escolha de facção para jogador 1 guardada em variavel f

    // verificação da escolha de faccção do jogador 1 para atribuir automaticamente a outra facção ao jogador 2
    if (f == 1) {
        game->players[0].faction = 1;
        game->players[1].faction = 2;
    }
    else {
        game->players[0].faction = 2;
        game->players[1].faction = 1;
    }
    game->players[0].coins = 100; // atribuição das coins inicias do jogador 1

    //Q3 - Task 1 - Buildings data structure
    //Imprime a base do Player 1 no board
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = 'B';
        }
    }

    //Atribui a base à contabilidade de buildings do Player 1
    game->players[0].buildingCount = 1;

    printf("-- Player 2 --\n");
    printf("Name: ");
    scanf("%s", game->players[1].name); // atribuir nome ao segundo jogador

    game->players[1].coins = 100; // atribuição das coins inicias do jogador 2

    //Q3 - Task 1 - Buildings data structure
    //Imprime a base do Player 2 no board
    for (int i = 14; i < 17; i++) {
        for (int j = 23; j < 26; j++) {
            board[i][j] = 'B';
        }
    }

    //Atribui a base à contabilidade de buildings do Player 1
    game->players[1].buildingCount = 1;

    game->currentPlayer = 0; //Inicia jogo com o jogador 1 definido

    printf("Game Start:\n");

    printf("P1: %s ", game->players[0].name); // imprime nome do jogador 1

    // verifica qual facção ficou guardada no jogador 1 e imprime a correspondente
    if (game->players[0].faction == 1) {
        printf("(Free Peoples)");
    }
    else {
        printf("(Mordor)");
    }

    printf(" - %d coins\n", game->players[0].coins); // imprime coins do jogador 1

    printf("P2: %s ", game->players[1].name); // imprime nome do jogador 2

    // verifica qual facção ficou guardada no jogador 2 e imprime a correspondente
    if (game->players[1].faction == 1) {
        printf("(Free Peoples)");
    }
    else {
        printf("(Mordor)");
    }

    printf(" - %d coins\n", game->players[1].coins); // imprime coins do jogador 2

    printf("Game Board:\n");
    printBoard(board);
}



//Função para verificar se o edificio cabe no tabuleiro
int canPlaceBuilding(char board[ROWS][COLS], const Building* b, int x, int y) {
    if (x < 0 || y < 0 || x + b->height > ROWS || y + b->width > COLS) { //Verifica se o Building não ficará fora do tabuleiro
        printf("Invalid position: building would exceed board boundaries\n");
        return 0;
    }

    //Verificar se todas a células estão vazias para colocar o building
    for (int i = 0; i < b->height; i++) {
        for (int j = 0; j < b->width; j++) {
            if (board[x + i][y + j] != '.') {
                printf("Invalid position: one or more cells occupied.\n");
                return 0;
            }
        }
    }

    return 1; // Retorna 1 se a posição para colocar o building é válida.
}


//Função que faz aparecer o catálogo para construir um novo Building
void buildMenu(GameState* game, char board[ROWS][COLS], int playerToBuild) {
    int choice, x, y;

    //Ciclo While até o player clicar em -1(Exit) ou não tiver mais coins
    while (1) {
        //Cria a variável Player do tipo Jogador e atribui-lhe o número do jogador que quer construir
        Jogador* player = &game->players[playerToBuild - 1];

        printBuidingCatalog(); //Imprime catálogo

        printf("You have %d coins.\n", player->coins);
        printf("Select building ID to construct (-1 to exit): ");
        scanf("%d", &choice);

        if (choice == -1) {
            printBoard(board); // Imprime o board novamente já com os buildings adquiridos pelo jogador
            break;
        }

        //Se o Player quiser construir uma base, imprime que a base já está no Board
        if (choice == 0) {
            printf("Base is already on the board.");
            continue;
        }

        //Mensagem de inválido se o jogador escolher um número que não pertence ao catálogo, que não seja de 0 a 6.
        if (choice < 0 || choice >= BUILDING_TYPE_COUNT) {
            printf("Invalid building type.\n");
            continue;
        }

        //Criado a variável B do tipo building que adquire o elemento do catálogo escolhido pelo Player
        Building b = buildingCatalog[choice];

        //Verifica se o Player tem coins suficientes
        if (player->coins < b.cost) {
            printf("Not enough coins to build '%s'.\n", b.name);
            continue;
        }

        //Pergunta ao Player em que coordenadas quer colocar o Building
        printf("Enter placement coordinates (row col) for upper-left corner: ");
        scanf("%d %d", &x, &y);

        //Funcção dentro do IF vai verificar se o tabuleiro está livre para colocar o novo Building
        if (canPlaceBuilding(board, &buildingCatalog[choice], x, y)) {
            player->coins -= b.cost; //Deduz o preço do novo Building das coins do Player

            placeBuilding(board, &buildingCatalog[choice], x, y); //Coloca o novo Building no board
            addBuildingToPlayer(player, b, x, y);//Guarda na lista do Player
            printf("Building constructed sucessfully!\n\n");

            printBoard(board); //Imprime o board atualizado
        }
        else {
            printf("Building placement failed.\n\n");
        }

        if (player->coins <= 0) {
            printf("You have no more coins.\n");
            break;
        }
    }
}


//INT MAIN porque senão não corre no MAC do Rui
int main() {
    GameState game;

    int choice;
    int running = 1, menuInicial = 0;

    // ciclo que mantem o menu principal a correr até a opção 3. seja selecionada
    while (running) {
        int playerToBuild; //Variável que guarda o jogador que quer construir

        //Este IF vai abrir o Menu a primeira vez sem a opção BUILD
        if (menuInicial == 0) {
            printf("-- MAIN MENU --\n");
            printf("- 1. Start New Game\n");
            printf("- 2. Load Game\n");
            printf("- 3. Exit\n");
            printf("-- Select a option: ");
            scanf("%d", &choice);
        }
        else {
            //menuInical é diferente de zero, logo abre menu a partir daqui com a opção BUILD
            printf("-- MAIN MENU --\n");
            printf("- 1. Start New Game\n");
            printf("- 2. Load Game\n");
            printf("- 3. Exit\n");
            printf("- 4. Build\n");
            printf("-- Select a option: ");
            scanf("%d", &choice);
        }

        menuInicial++;

        switch (choice) {
        case 1:
            setupGame(&game); // vais buscar função para iniciar a estrutura do jogo
            break;
        case 2:
            printf("Load game feature not implemented yet =(\n");
            break;
        case 3:
            printf("Exiting the game...\n");
            running = 0;
            break;
        case 4:
            printf("Which player would like to build (1 or 2)?: ");
            scanf("%d", &playerToBuild);
            buildMenu(&game, board, playerToBuild); //Abre o Build Menu
            break;
        default:
            printf("Chosen option is invalid\n");
        }
    }
}