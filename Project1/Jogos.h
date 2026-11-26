#ifndef JOGOS_H
#define JOGOS_H

#include "Equipas.h"


float gerarFatorAleatorio();

void selecionarJogadores(Equipa* equipa);

float calcularPoderAtaque(const Jogador jogadores[], int numJogadores);

float calcularPoderDefesa(const Jogador jogadores[], int numJogadores);

const char* determinarLocalPerdaBola();

int gerirAtaque(const Jogador equipa[], int numJogadores, const Jogador adversarios[], int numAdversarios);

void substituirJogadores(Equipa* equipa);

void simularJogo(Equipa* equipaJogador, Equipa* adversario, Equipa* equipas, int numEquipas);

void simularJogos(Equipa* equipas, int numEquipas, Equipa* equipaTreinador);

void transferirJogadores(Equipa* equipaJogador, Equipa* equipas, int numEquipas);

#endif
// JOGOS_H
