#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Equipas.h"
#include "Jogos.h"
//#include "Calendario.h"  // Inclusão da função de simulação de jogos
#include "Tabela.h"      // Inclusão da função de exibição da tabela

int main() {
    Equipa equipas[MAX_EQUIPAS];
    int numEquipas = 0;
    srand(time(NULL));
    // Carregar equipas e jogadores
    carregarEquipas(equipas, &numEquipas);
    carregarJogadores(equipas, numEquipas);

    int opcao;
    Equipa* equipaTreinador = NULL;

    do {
        printf("\n=== Menu ===\n");
        printf("1. Ver equipas\n");
        printf("2. Alterar nome do treinador e selecionar equipa\n");
        printf("3. Simular temporada\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
        case 1:
            mostrarEquipasDetalhadas(equipas, numEquipas);
            break;

        case 2: {
            printf("Escolha a equipa que deseja treinar (0-%d): ", numEquipas - 1);
            int indiceEquipa;
            scanf("%d", &indiceEquipa);
            if (indiceEquipa >= 0 && indiceEquipa < numEquipas) {
                equipaTreinador = &equipas[indiceEquipa];
                printf("Insira o novo nome do treinador: ");
                scanf("%s", equipaTreinador->treinador);
                printf("Agora e o treinador da equipa: %s\n", equipaTreinador->nome);
            }
            else {
                printf("Opçao invalida.\n");
            }
            break;
        }

        case 3:
            if (equipaTreinador == NULL) {
                printf("Você precisa ser o treinador de uma equipa antes de simular a temporada.\n");
            }
            else {
                simularJogos(equipas, numEquipas, equipaTreinador);

            }
            break;


        case 0:
            printf("Saindo...\n");
            break;

        default:
            printf("Opção inválida!\n");
        }
    } while (opcao != 0);

    return 0;
}