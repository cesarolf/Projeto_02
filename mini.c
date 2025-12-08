#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int dia,mes,ano;
} Data;

typedef struct{
    char nome[100];
    char cpf[20];
    Data data_nascimento;
    char telefone[20];
} Pessoa;

typedef struct{
    int id;
    Pessoa dono;
    Data data_compra;
    float largura, comprimento, area, preco_m2;
} Terrenos;

void inicializarVetor(Terrenos ***terreno);
void criarTerreno (Terrenos **terreno);
void deletarTerreno (Terrenos **terreno);
void mostrarTerreno (Terrenos **terreno, int id);
void editarTerreno (Terrenos **terreno, int id);
double calcularValorTerreno(Terrenos **terreno, int id);
int contarTerrenosOcupados (Terrenos **terreno);
int contarTerrenosLivres (Terrenos **terrenos);
double calcularValorTotal (Terrenos **terreno);
void salvarTerrenos(Terrenos **terreno, const char *nomeArquivo);
void carregarTerrenos(Terrenos **terreno, const char *nomeArquivo);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Uso: %s <arquivo_dados>\n", argv[0]);
        return 1;
    }

    const char *nomeArquivo = argv[1];

    Terrenos **terreno = NULL;

    inicializarVetor(&terreno);

    int opc = -1;
    int id;

    while (opc != 0) {
        printf("\n=========== MENU ===========\n");
        printf("1 - Criar terreno\n");
        printf("2 - Deletar terreno\n");
        printf("3 - Mostrar terreno\n");
        printf("4 - Editar terreno\n");
        printf("5 - Calcular valor de um terreno\n");
        printf("6 - Contar terrenos ocupados\n");
        printf("7 - Contar terrenos livres\n");
        printf("8 - Calcular valor total\n");
        printf("9 - Salvar terrenos\n");
        printf("10 - Carregar terrenos\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opc);

        switch (opc) {
            case 1:
                criarTerreno(terreno);
                break;

            case 2:
                deletarTerreno(terreno);
                break;

            case 3:
                printf("Digite o ID do terreno: ");
                scanf("%d", &id);
                mostrarTerreno(terreno, id);
                break;

            case 4:
                printf("Digite o ID do terreno: ");
                scanf("%d", &id);
                editarTerreno(terreno, id);
                break;

            case 5: {
                printf("Digite o ID do terreno: ");
                scanf("%d", &id);
                double v = calcularValorTerreno(terreno, id);
                printf("Valor: %.2f\n", v);
            } break;

            case 6:
                printf("Ocupados: %d\n", contarTerrenosOcupados(terreno));
                break;

            case 7:
                printf("Livres: %d\n", contarTerrenosLivres(terreno));
                break;

            case 8:
                printf("Valor total dos terrenos: %.2f\n", calcularValorTotal(terreno));
                break;

            case 9:
                salvarTerrenos(terreno, nomeArquivo);
                printf("Terrenos salvos.\n");
                break;

            case 10:
                carregarTerrenos(terreno, nomeArquivo);
                printf("Terrenos carregados.\n");
                break;

            case 0:
                printf("Saindo...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }
    }

    for (int i = 0; i < 100; i++) {
        if (terreno[i] != NULL) {
            free(terreno[i]);
        }
    }
    free(terreno);

    return 0;
}


void inicializarVetor(Terrenos ***terreno){
    int i;

    *terreno = (Terrenos**) malloc(100 * sizeof(Terrenos*));

    for(i=0; i<100; i++){
        (*terreno)[i] = NULL;
    }
}

void criarTerreno(Terrenos **terreno){
    int i, k;
    int novoID;

    printf("ID: ");
    scanf("%d%*c", &novoID);

    for(k = 0; k < 100; k++){
        if(terreno[k] != NULL && terreno[k]->id == novoID){
            printf("ID ja existente!\n");
            return;
        }
    }

    for(i = 0; i < 100; i++){
        if(terreno[i] == NULL)
            break;
    }

    if(i == 100){
        printf("Limite de terrenos atingido!\n");
        return;
    }

    terreno[i] = malloc(sizeof(Terrenos));
    terreno[i]->id = novoID;

    printf("Nome do dono:");
    scanf("%[^\n]%*c", terreno[i]->dono.nome);
    printf("CPF do dono:");        
    scanf("%[^\n]%*c", terreno[i]->dono.cpf);
    printf("Data de nascimento do dono, Dia Mes e Ano:");
    scanf("%d%d%d%*c", &(terreno[i]->dono.data_nascimento.dia),
                       &(terreno[i]->dono.data_nascimento.mes),
                       &(terreno[i]->dono.data_nascimento.ano));
    printf("Numero de telefone do dono:");
    scanf("%[^\n]%*c", terreno[i]->dono.telefone);
    printf("Data de compra do terreno, Dia Mes e Ano:");
    scanf("%d%d%d%*c",&(terreno[i]->data_compra.dia),
                      &(terreno[i]->data_compra.mes),
                      &(terreno[i]->data_compra.ano));
    printf("Largura do terreno:");
    scanf("%f%*c", &(terreno[i]->largura));
    printf("Comprimento do terreno:");
    scanf("%f%*c", &(terreno[i]->comprimento));
    printf("Area do terreno:");
    scanf("%f%*c", &(terreno[i]->area));
    printf("Preco por m2 do terreno:");
    scanf("%f%*c", &(terreno[i]->preco_m2));
         

    printf("\nTerreno criado com sucesso!\n");
}

void deletarTerreno (Terrenos **terreno){
    int id,i;

    printf("ID do terreno para deletar: ");
    scanf("%d", &id);

    for(i=0;i<100;i++){
        if(terreno[i] != NULL && terreno[i]->id==id){
            free(terreno[i]);
            terreno[i]=NULL;
            return;
        }
    }
    printf("Terreno nao encontrado.\n");
}

void mostrarTerreno (Terrenos **terreno, int id){
    int i;

    for(i=0;i<100;i++){
        if(terreno[i] != NULL && terreno[i]->id==id) break;
    }

    if(i==100){
        printf("Terreno nao existe\n");
        return;
    }

    printf("=====================================\n");

    printf("Dados do terreno:\n");
    printf("ID:%d\n", terreno[i]->id);
    printf("Dono:%s\n", terreno[i]->dono.nome);
    printf("Data de compra: %02d/%02d/%04d\n",
                   terreno[i]->data_compra.dia,
                   terreno[i]->data_compra.mes,
                   terreno[i]->data_compra.ano);
    printf("Dimensoes:\n");
    printf("Largura: %.2f\n", terreno[i]->largura);
    printf("Comprimento: %.2f\n", terreno[i]->comprimento);
    printf("Area: %.2f\n", terreno[i]->area);
    printf("Preco por m2: %.2f\n", terreno[i]->preco_m2);

    printf("=====================================\n");
}

void editarTerreno (Terrenos **terreno, int id){
    int i,n;

    for(i=0;i<100;i++){
        if(terreno[i] != NULL && terreno[i]->id==id) break;
    }
    if(i==100){
        printf("Terreno nao existe\n");
        return;
    }

    while(1){
        printf("Qual informacao voce deseja editar:\n");
        printf("1- Dono\n");
        printf("2- Data de Compra\n");
        printf("3- Largura\n");
        printf("4- Comprimento\n");
        printf("5- Area\n");
        printf("6- Preco por m2\n");
        printf("7- Mudar todos os dados\n");
        printf("0- Sair\n");

        scanf("%d%*c", &n);

        switch(n){
        case 1: 
            printf("Nome do dono:");
            scanf("%[^\n]%*c", terreno[i]->dono.nome);
            printf("CPF do dono:");
            scanf("%[^\n]%*c", terreno[i]->dono.cpf);
            printf("Data de nascimento, Dia Mes e Ano:");
            scanf("%d%d%d%*c", &(terreno[i]->dono.data_nascimento.dia),
                               &(terreno[i]->dono.data_nascimento.mes),
                               &(terreno[i]->dono.data_nascimento.ano));
            printf("Numero de telefone:");
            scanf("%[^\n]%*c", terreno[i]->dono.telefone);
            break;
        case 2:
            scanf("%d%d%d%*c", &(terreno[i]->data_compra.dia),
                               &(terreno[i]->data_compra.mes),
                               &(terreno[i]->data_compra.ano));
            break;

        case 3:
            scanf("%f%*c", &(terreno[i]->largura));
            break;

        case 4:
            scanf("%f%*c", &(terreno[i]->comprimento));
            break;

        case 5:
            scanf("%f%*c", &(terreno[i]->area));
            break;

        case 6:
            scanf("%f%*c", &(terreno[i]->preco_m2));
            break;

        case 7:
            printf("Nome do dono:");
            scanf("%[^\n]%*c", terreno[i]->dono.nome);
            printf("CPF do dono:");
            scanf("%[^\n]%*c", terreno[i]->dono.cpf);
            printf("Data de nascimento do dono, Dia Mes e Ano:");
            scanf("%d%d%d%*c", &(terreno[i]->dono.data_nascimento.dia),
                                &(terreno[i]->dono.data_nascimento.mes),
                                &(terreno[i]->dono.data_nascimento.ano));
            printf("Numero de telefone do dono:");
            scanf("%[^\n]%*c", terreno[i]->dono.telefone);
            printf("Data de compra do terreno, Dia Mes e Ano:");
            scanf("%d%d%d%*c",&(terreno[i]->data_compra.dia),
                               &(terreno[i]->data_compra.mes),
                               &(terreno[i]->data_compra.ano));
            printf("Largura do terreno:");
            scanf("%f%*c", &(terreno[i]->largura));
            printf("Comprimento do terreno:");
            scanf("%f%*c", &(terreno[i]->comprimento));
            printf("Area do terreno:");
            scanf("%f%*c", &(terreno[i]->area));
            printf("Preco por m2 do terreno:");
            scanf("%f%*c", &(terreno[i]->preco_m2));
            break;

        case 0:
            return;
        }
    }
}

double calcularValorTerreno(Terrenos **terreno, int id) {
    int i;
    double valor = 0;

    for(i=0;i<100;i++){
        if(terreno[i] != NULL && terreno[i]->id==id) break;
    }
    if(i==100){
        printf("Terreno nao existe\n");
        return 0;
    }
   
    valor = terreno[i]->area * terreno[i]->preco_m2;

    return valor;
} 

int contarTerrenosOcupados (Terrenos **terreno){
    int ocup = 0;
    int i;

    for(i = 0; i < 100; i++){
        if(terreno[i] != NULL) ocup++;
    }

    return ocup;
}

int contarTerrenosLivres (Terrenos **terrenos){
    int livre = 0;
    int i;

    for(i = 0; i < 100; i++){
        if(terrenos[i] == NULL) livre++;
    }

    return livre;
}

double calcularValorTotal (Terrenos **terreno){
    double soma = 0;
    int i;

    for(i = 0; i < 100; i++){
        if(terreno[i] != NULL) soma += (double)(terreno[i]->area)*(terreno[i]->preco_m2);
    }
    return soma;
}

void salvarTerrenos(Terrenos **terreno, const char *nomeArquivo){
    int i;

    FILE *db = fopen(nomeArquivo,"w");

    if(db == NULL) return;

    for(i=0;i<100;i++){
        if(terreno[i]!=NULL){
            fprintf(db,"%d\n", terreno[i]->id);
            fprintf(db,"%s\n", terreno[i]->dono.nome);
            fprintf(db,"%s\n", terreno[i]->dono.cpf);
            fprintf(db,"%d %d %d\n", terreno[i]->dono.data_nascimento.dia,
                                     terreno[i]->dono.data_nascimento.mes,
                                     terreno[i]->dono.data_nascimento.ano);
            fprintf(db,"%s\n", terreno[i]->dono.telefone);
            fprintf(db,"%d %d %d\n", terreno[i]->data_compra.dia,
                                     terreno[i]->data_compra.mes,
                                     terreno[i]->data_compra.ano);
            fprintf(db,"%.2f\n", terreno[i]->largura);
            fprintf(db,"%.2f\n", terreno[i]->comprimento);
            fprintf(db,"%.2f\n", terreno[i]->area);
            fprintf(db,"%.2f\n", terreno[i]->preco_m2);
        }
    }
    fclose(db);
}

void carregarTerrenos(Terrenos **terreno, const char *nomeArquivo){
    int i, idTemp;

    FILE *db = fopen(nomeArquivo,"r");

    if(db == NULL) return;

    for(i=0;i<100;i++){
        if(fscanf(db,"%d%*c", &idTemp) != 1) break;

        if(terreno[i] == NULL){
            terreno[i] = malloc(sizeof(Terrenos));
        }

        terreno[i]->id = idTemp;

        fscanf(db,"%[^\n]%*c", terreno[i]->dono.nome);
        fscanf(db,"%[^\n]%*c", terreno[i]->dono.cpf);
        fscanf(db,"%d %d %d%*c", &(terreno[i]->dono.data_nascimento.dia),
                                 &(terreno[i]->dono.data_nascimento.mes),
                                 &(terreno[i]->dono.data_nascimento.ano));
        fscanf(db,"%[^\n]%*c", terreno[i]->dono.telefone);
        fscanf(db,"%d %d %d%*c", &(terreno[i]->data_compra.dia),
                                 &(terreno[i]->data_compra.mes),
                                 &(terreno[i]->data_compra.ano));
        fscanf(db,"%f", &(terreno[i]->largura));
        fscanf(db,"%f", &(terreno[i]->comprimento));
        fscanf(db,"%f", &(terreno[i]->area));
        fscanf(db,"%f%*c", &(terreno[i]->preco_m2));
    }

    fclose(db);
}