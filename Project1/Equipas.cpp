#define _CRT_SECURE_NO_WARNINGS
#include "Equipas.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void carregarEquipas(Equipa equipas[], int* numEquipas) {
    FILE* ficheiro = fopen("equipas.txt", "r");
    if (!ficheiro) {
        perror("Erro ao abrir ficheiro de equipas");
        return;
    }

    *numEquipas = 0;
    while (fscanf(ficheiro, "%s %s %d %d %f %f %s",
        equipas[*numEquipas].nome,
        equipas[*numEquipas].estadio,
        &equipas[*numEquipas].NumlugaresEstadio,
        &equipas[*numEquipas].NumSocios,
        &equipas[*numEquipas].fundos,
        &equipas[*numEquipas].despesasEstadio,
        equipas[*numEquipas].treinador) == 7) {

        
        equipas[*numEquipas].numJogadores = 0;  // Inicializa o contador de jogadores
        equipas[*numEquipas].estatisticas.jogosRealizados = 0;
        equipas[*numEquipas].estatisticas.vitorias = 0;
        equipas[*numEquipas].estatisticas.empates = 0;
        equipas[*numEquipas].estatisticas.derrotas = 0;
        equipas[*numEquipas].estatisticas.golosMarcados = 0;
        equipas[*numEquipas].estatisticas.golosSofridos = 0;
        equipas[*numEquipas].estatisticas.pontos = 0;
        equipas[*numEquipas].estatisticas.diferencaGolos = 0;
        (*numEquipas)++;
    }

    fclose(ficheiro);
}

void carregarJogadores(Equipa equipas[], int numEquipas) {
    FILE* file = fopen("jogadores.txt", "r");
    if (!file) {
        printf("Erro ao abrir o ficheiro de jogadores.\n");
        return;
    }

    char equipaNome[50];
    char jogadorNome[50];
    int numero, anosContrato, i, encontrado;
    float salario, forca[4];
    char dataInicioContrato[11];

    while (fscanf(file, "%49s %49s %d %f %10s %d %f %f %f %f",
        equipaNome, jogadorNome, &numero, &salario,
        dataInicioContrato, &anosContrato,
        &forca[0], &forca[1], &forca[2], &forca[3]) == 10) {
        encontrado = 0;

        for (i = 0; i < numEquipas; i++) {
            if (strcmp(equipas[i].nome, equipaNome) == 0) {
                encontrado = 1;

                // Adicionar jogador à equipa
                int idx = equipas[i].numJogadores;
                if (idx < MAX_JOGADORES) {
                    Jogador* j = &equipas[i].jogadores[idx];
                    strcpy(j->nome, jogadorNome);
                    j->numero = numero;
                    j->salario = salario;
                    strcpy(j->dataInicioContrato, dataInicioContrato);
                    j->anosContrato = anosContrato;
                    memcpy(j->forcaPosicoes, forca, 4 * sizeof(float));
                    equipas[i].numJogadores++;
                }
                else {
                    printf("A equipa %s já atingiu o numero maximo de jogadores.\n", equipaNome);
                }
                break;
            }
        }

        if (!encontrado) {
            printf("Equipa %s nao encontrada para o jogador %s.\n", equipaNome, jogadorNome);
        }
    }

    fclose(file);
}

void mostrarEquipasDetalhadas(Equipa* equipas, int numEquipas) {
    for (int i = 0; i < numEquipas; i++) {
        printf("\n=== Equipa %d: %s ===\n", i + 1, equipas[i].nome);
        printf("Treinador: %s\n", equipas[i].treinador);

        // Exibindo as informações adicionais da equipe
        printf("Estadio: %s\n", equipas[i].estadio);
        printf("Numero de lugares no estadio: %d\n", equipas[i].NumlugaresEstadio);
        printf("Numero de socios: %d\n", equipas[i].NumSocios);
        printf("Fundos: %.2f\n", equipas[i].fundos);
        printf("Despesas com estadio: %.2f\n", equipas[i].despesasEstadio);

        printf("Jogadores:\n");
        for (int j = 0; j < equipas[i].numJogadores; j++) {
            printf("\n  - Nome: %s\n", equipas[i].jogadores[j].nome);
            printf("    Numero: %d\n", equipas[i].jogadores[j].numero);
            printf("    Salario: %.2f\n", equipas[i].jogadores[j].salario);
            printf("    Data de inicio do contrato: %s\n", equipas[i].jogadores[j].dataInicioContrato);
            printf("    Anos de contrato: %d\n", equipas[i].jogadores[j].anosContrato);
            printf("    Forca nas posicoes:\n");
            printf("      Guarda-redes: %.1f\n", equipas[i].jogadores[j].forcaPosicoes[0]);
            printf("      Defesa: %.1f\n", equipas[i].jogadores[j].forcaPosicoes[1]);
            printf("      Medio: %.1f\n", equipas[i].jogadores[j].forcaPosicoes[2]);
            printf("      Avancado: %.1f\n", equipas[i].jogadores[j].forcaPosicoes[3]);
        }
    }
}




void mostrarEquipas(const Equipa* equipas, int numEquipas) {
    if (numEquipas == 0) {
        printf("Nenhuma equipa carregada.\n");
        return;
    }

    printf("Equipas:\n");
    for (int i = 0; i < numEquipas; i++) {
        printf("%d. %s\n", i + 1, equipas[i].nome);
    }
}


void mostrarJogadores(const Equipa* equipa) {
    if (equipa->numJogadores == 0) {
        printf("  Nao ha jogadores na equipa %s.\n", equipa->nome);
    }
    else {
        printf("Jogadores da equipa %s:\n", equipa->nome);
        for (int i = 0; i < equipa->numJogadores; i++) {
            const Jogador* j = &equipa->jogadores[i];
            printf("  Nome: %s, Numero: %d, Salario: %.2f, Contrato: %s (%d anos)\n",
                j->nome, j->numero, j->salario,
                j->dataInicioContrato, j->anosContrato);
            printf("  Forca [GR: %.1f, Defesa: %.1f, Medio: %.1f, Avancado: %.1f]\n",
                j->forcaPosicoes[0], j->forcaPosicoes[1],
                j->forcaPosicoes[2], j->forcaPosicoes[3]);
        }
    }
}


void selecionarTreinador(Equipa equipas[], int numEquipas) {
    int escolha;
    printf("Selecione uma equipa para treinar:\n");
    for (int i = 0; i < numEquipas; i++) {
        printf("%d. %s\n", i + 1, equipas[i].nome);
    }

    printf("Escolha a equipa (1-%d): ", numEquipas);
    scanf("%d", &escolha);

    if (escolha < 1 || escolha > numEquipas) {
        printf("Selecao invalida.\n");
        return;
    }

    
    printf("Digite seu nome como treinador: ");
    char nomeTreinador[50];
    scanf("%s", nomeTreinador);

    strcpy(equipas[escolha - 1].nomeUtilizador, nomeTreinador);
    strcpy(equipas[escolha - 1].treinador, nomeTreinador);
    printf("Treinador %s agora treina a equipa %s.\n", nomeTreinador, equipas[escolha - 1].nome);
}
