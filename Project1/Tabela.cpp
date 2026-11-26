#define _CRT_SECURE_NO_WARNINGS
#include "Tabela.h"
#include "Jogos.h"
#include "Equipas.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void mostrarTabelaResultados(Equipa equipas[], int numEquipas) {
    printf("\n==== Tabela Classificativa ====\n");
    printf("Equipa | J | V | E | D | GM | GS | DG | Pontos\n");
    for (int i = 0; i < numEquipas; i++) {
        printf("%s | %d | %d | %d | %d | %d |%d |%d | %d\n",
            equipas[i].nome,
            equipas[i].estatisticas.jogosRealizados,
            equipas[i].estatisticas.vitorias,
            equipas[i].estatisticas.empates,
            equipas[i].estatisticas.derrotas,
            equipas[i].estatisticas.golosMarcados,
            equipas[i].estatisticas.golosSofridos,
            equipas[i].estatisticas.diferencaGolos,
            equipas[i].estatisticas.pontos);
    }
}

void atualizarTabela(Equipa equipas[], int numEquipas) {
    for (int i = 0; i < numEquipas; i++) {
        equipas[i].estatisticas.pontos = equipas[i].estatisticas.vitorias * 3 + equipas[i].estatisticas.empates;
    }
}

void ordenarTabela(Equipa equipas[], int n) {
    Equipa temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (equipas[j].estatisticas.pontos > equipas[i].estatisticas.pontos ||
                (equipas[j].estatisticas.pontos == equipas[i].estatisticas.pontos && equipas[j].estatisticas.diferencaGolos > equipas[i].estatisticas.diferencaGolos) ||
                (equipas[j].estatisticas.pontos == equipas[i].estatisticas.pontos && equipas[j].estatisticas.diferencaGolos == equipas[i].estatisticas.diferencaGolos && equipas[j].estatisticas.golosMarcados > equipas[i].estatisticas.golosMarcados)) {
                temp = equipas[i];
                equipas[i] = equipas[j];
                equipas[j] = temp;
            }
        }
    }
}

void mostrarResultadosJornada(const Jogo jogos[], int numJogos, const Equipa equipas[]) {
    printf("\nResultados da Jornada:\n");
    for (int i = 0; i < numJogos; i++) {
        if (jogos[i].golosCasa != -1) { // Jogo já realizado
            printf("%s %d - %d %s\n",
                equipas[jogos[i].equipaCasa].nome, jogos[i].golosCasa,
                jogos[i].golosFora, equipas[jogos[i].equipaFora].nome);
        }
    }
}

