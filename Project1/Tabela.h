#pragma once
#ifndef TABELA_H
#define TABELA_H

#include "Equipas.h"

typedef struct {
    int equipaCasa;
    int equipaFora;
    int golosCasa;
    int golosFora;
} Jogo;

void mostrarTabelaResultados(Equipa equipas[], int numEquipas);

void atualizarTabela(Equipa equipas[], int numEquipas);

void ordenarTabela(Equipa equipas[], int n);

void mostrarResultadosJornada(const Jogo jogos[], int numJogos, const Equipa equipas[]);


#endif
