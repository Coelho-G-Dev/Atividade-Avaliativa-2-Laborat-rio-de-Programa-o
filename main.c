#include <stdio.h>
#include <string.h>

#define MAX_REGISTROS 50
#define MAX_LETRAS    30
    
int main() {

    char banco_dados[MAX_REGISTROS][MAX_LETRAS];
    int i;

    for (i = 0; i < MAX_REGISTROS; i++) {
        banco_dados[i][0] = '\0';
    }

    int opcao;

    printf("Bem-vindo ao Gerenciador de Nomes!\n");

    do {
        printf("\n--- Menu de Opcoes ---\n");
        printf("1 - Incluir nome\n");
        printf("2 - Buscar nome\n");
        printf("3 - Modificar nome\n");
        printf("4 - Apagar nome\n");
        printf("5 - Listar todos\n");
        printf("6 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {

            case 1: {
                char novo_nome[MAX_LETRAS];
                int indice_encontrado;
                int linha_vaga;

                printf("\nDigite o nome a incluir: ");
                scanf("%s", novo_nome);

                indice_encontrado = -1;
                for (i = 0; i < MAX_REGISTROS; i++) {
                    if (banco_dados[i][0] != '\0') {
                        if (strcmp(banco_dados[i], novo_nome) == 0) {
                            indice_encontrado = i;
                            break;
                        }
                    }
                }

                if (indice_encontrado != -1) {
                    printf("Erro: o nome '%s' ja existe! Digite um nome unico.\n", novo_nome);
                    break;
                }

                linha_vaga = -1;
                for (i = 0; i < MAX_REGISTROS; i++) {
                    if (banco_dados[i][0] == '\0') {
                        linha_vaga = i;
                        break;
                    }
                }

                if (linha_vaga == -1) {
                    printf("Erro: banco de dados cheio (%d registros).\n", MAX_REGISTROS);
                    break;
                }

                strcpy(banco_dados[linha_vaga], novo_nome);
                printf("Sucesso! '%s' salvo no indice %d.\n", novo_nome, linha_vaga);
                break;
            }

            case 2: {
                char nome[MAX_LETRAS];
                int indice_encontrado;

                printf("\nDigite o nome a buscar: ");
                scanf("%s", nome);

                indice_encontrado = -1;
                for (i = 0; i < MAX_REGISTROS; i++) {
                    if (banco_dados[i][0] != '\0') {
                        if (strcmp(banco_dados[i], nome) == 0) {
                            indice_encontrado = i;
                            break;
                        }
                    }
                }

                if (indice_encontrado == -1) {
                    printf("Nome nao encontrado.\n");
                } else {
                    printf("Nome '%s' encontrado no indice %d.\n", nome, indice_encontrado);
                }
                break;
            }

            case 3: {
                char nome_atual[MAX_LETRAS];
                char novo_nome[MAX_LETRAS];
                int indice_atual;
                int duplicata;

                printf("\nDigite o nome que deseja alterar: ");
                scanf("%s", nome_atual);

                indice_atual = -1;
                for (i = 0; i < MAX_REGISTROS; i++) {
                    if (banco_dados[i][0] != '\0') {
                        if (strcmp(banco_dados[i], nome_atual) == 0) {
                            indice_atual = i;
                            break;
                        }
                    }
                }

                if (indice_atual == -1) {
                    printf("Erro: nome '%s' nao encontrado.\n", nome_atual);
                    break;
                }

                printf("Nome encontrado no indice %d.\n", indice_atual);
                printf("Digite o novo nome: ");
                scanf("%s", novo_nome);

                duplicata = 0;
                for (i = 0; i < MAX_REGISTROS; i++) {
                    if (banco_dados[i][0] != '\0') {
                        if (strcmp(banco_dados[i], novo_nome) == 0) {
                            duplicata = 1;
                            break;
                        }
                    }
                }

                if (duplicata) {
                    printf("Erro: o nome '%s' ja existe! Escolha um nome unico.\n", novo_nome);
                    break;
                }

                strcpy(banco_dados[indice_atual], novo_nome);
                printf("Sucesso! '%s' alterado para '%s'.\n", nome_atual, novo_nome);
                break;
            }

            case 4: {
                char nome[MAX_LETRAS];
                int indice_encontrado;

                printf("\nDigite o nome que deseja apagar: ");
                scanf("%s", nome);

                indice_encontrado = -1;
                for (i = 0; i < MAX_REGISTROS; i++) {
                    if (banco_dados[i][0] != '\0') {
                        if (strcmp(banco_dados[i], nome) == 0) {
                            indice_encontrado = i;
                            break;
                        }
                    }
                }

                if (indice_encontrado == -1) {
                    printf("Erro: nome '%s' nao encontrado.\n", nome);
                    break;
                }

                banco_dados[indice_encontrado][0] = '\0';
                printf("Sucesso! '%s' removido do indice %d.\n", nome, indice_encontrado);
                break;
            }

            case 5: {
                int encontrou = 0;

                printf("\n=== Lista de Nomes ===\n");

                for (i = 0; i < MAX_REGISTROS; i++) {
                    if (banco_dados[i][0] != '\0') {
                        printf("[%d] %s\n", i, banco_dados[i]);
                        encontrou = 1;
                    }
                }

                if (!encontrou) {
                    printf("Nenhum nome cadastrado.\n");
                }

                printf("======================\n");
                break;
            }

            case 6:
                printf("\nSaindo do programa. Ate logo!\n");
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
                break;
        }

    } while (opcao != 6);

    return 0;
}