#define _CRT_SECURE_NO_WARNINGS
#include "Jogos.h"
#include "Tabela.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "Equipas.h"
#include "Calendario.h"

#define DURACAO_JOGO 90  
#define NUM_TATICAS 4
#define DURACAO_PARTE 45
#define MAX_SUBSTITUICOES 3

float gerarFatorAleatorio() {
    return (rand() % 100) / 100.0f;  
}

void selecionarJogadores(Equipa* equipa) {
    printf("Selecione os 11 jogadores para a equipa %s.\n", equipa->nome);
    for (int i = 0; i < equipa->numJogadores; i++) {
        printf("%d. %s\n", i + 1, equipa->jogadores[i].nome);
    }

    printf("\nInsira os numeros dos 11 jogadores (separados por espaco):\n");
    for (int i = 0; i < 11; i++) {
        int numero;
        scanf("%d", &numero);

        if (numero > 0 && numero <= equipa->numJogadores) {
            equipa->jogadoresIniciais[i] = &equipa->jogadores[numero - 1];
            printf("Selecionado: %s\n", equipa->jogadores[numero - 1].nome);
        }
        else {
            printf("Numero invalido. Tente novamente.\n");
            i--; // Repete o índice
        }
    }

    printf("\nOs 11 jogadores iniciais para %s foram definidos.\n", equipa->nome);
}

float calcularPoderAtaque(const Jogador jogadores[], int numJogadores) {
    float poderAtaque = 0.0f;
    for (int i = 0; i < numJogadores; i++) {
        poderAtaque += jogadores[i].forcaPosicoes[3];  // Força como avançado
    }
    return poderAtaque;
}

float calcularPoderDefesa(const Jogador jogadores[], int numJogadores) {
    float poderDefesa = 0.0f;
    for (int i = 0; i < numJogadores; i++) {
        poderDefesa += jogadores[i].forcaPosicoes[1]; 
    }
    return poderDefesa;
}

const char* determinarLocalPerdaBola() {
    const char* locais[] = { "defesa", "meio-campo", "ataque" };
    return locais[rand() % 3];
}

int gerirAtaque(const Jogador equipa[], int numJogadores, const Jogador adversarios[], int numAdversarios) {
    float poderAtaque = calcularPoderAtaque(equipa, numJogadores);
    float poderDefesa = calcularPoderDefesa(adversarios, numAdversarios);
    float fatorAleatorio = gerarFatorAleatorio();

    float resultado = poderAtaque * fatorAleatorio - poderDefesa;

    if (resultado > 5.0f) {
        return 1;  
    }
    else if (resultado > 0.0f) {
        return 0;  
    }
    else {
        return -1;  
    }
}

void substituirJogadores(Equipa* equipa) {
    int substituicoes = 0;
    int jogadoresSubstituidos[MAX_SUBSTITUICOES] = { -1 };

    printf("\nIntervalo! Realize ate %d substituicoes usando apenas os jogadores nao iniciais.\n", MAX_SUBSTITUICOES);

    while (substituicoes < MAX_SUBSTITUICOES) {
        printf("Deseja fazer uma substituicao? (1-Sim, 0-Nao): ");
        int opcao;
        scanf("%d", &opcao);
        if (opcao == 0) break;

        printf("Escolha o jogador para sair (1-11):\n");
        for (int i = 0; i < 11; i++) {
            printf("%d: %s\n", i + 1, equipa->jogadoresIniciais[i]->nome);
        }
        int sair;
        scanf("%d", &sair);

        if (sair < 1 || sair > 11 || jogadoresSubstituidos[sair - 1] == 1) {
            printf("Jogador invalido ou ja substituido.\n");
            continue;
        }

        printf("Escolha o jogador para entrar (não inicial):\n");
        for (int i = 0; i < equipa->numJogadores; i++) {
            int inicial = 0;
            for (int j = 0; j < 11; j++) {
                if (&equipa->jogadores[i] == equipa->jogadoresIniciais[j]) {
                    inicial = 1;
                    break;
                }
            }
            if (!inicial) {
                printf("%d: %s\n", i, equipa->jogadores[i].nome);
            }
        }

        int entrar;
        scanf("%d", &entrar);

        if (entrar < 0 || entrar >= equipa->numJogadores) {
            printf("Escolha invalida.\n");
            continue;
        }

        
        int inicial = 0;
        for (int j = 0; j < 11; j++) {
            if (&equipa->jogadores[entrar] == equipa->jogadoresIniciais[j]) {
                inicial = 1;
                break;
            }
        }
        if (inicial) {
            printf("O jogador ja está no 11 inicial.\n");
            continue;
        }

        printf("Substituicao realizada: Saiu %s, Entrou %s\n", equipa->jogadoresIniciais[sair - 1]->nome, equipa->jogadores[entrar].nome);
        equipa->jogadoresIniciais[sair - 1] = &equipa->jogadores[entrar];
        jogadoresSubstituidos[substituicoes] = sair - 1;
        substituicoes++;
    }
}

void simularJogo(Equipa* equipaJogador, Equipa* adversario, Equipa* equipas, int numEquipas) {
    srand(time(NULL));
    int tempoRestante = DURACAO_PARTE * 2;  
    int golosEquipa = 0, golosAdversario = 0;
    char taticas[NUM_TATICAS][10] = { "5-3-2", "4-5-1", "4-4-2", "4-3-3" };
    int taticaEscolhida = 2;  
  

  
    printf("Escolha a tatica para este jogo:\n");
    for (int i = 0; i < NUM_TATICAS; i++) {
        printf("%d. %s\n", i + 1, taticas[i]);
    }
    printf("Sua escolha (1-4): ");
    scanf("%d", &taticaEscolhida);
    taticaEscolhida = (taticaEscolhida > 0 && taticaEscolhida <= NUM_TATICAS) ? taticaEscolhida - 1 : 2;
    printf("Voce escolheu a tatica %s.\n", taticas[taticaEscolhida]);
    selecionarJogadores(equipaJogador);

    
    printf("Jogo iniciado: %s vs %s\n", equipaJogador->nome, adversario->nome);
    while (tempoRestante > DURACAO_PARTE) {
        
        printf("\nTempo restante: %d minutos\n", tempoRestante);
        int resultado = gerirAtaque(equipaJogador->jogadores, equipaJogador->numJogadores,
            adversario->jogadores, adversario->numJogadores);

        if (resultado == 1) {
            golosEquipa++;
            printf("Golo da equipa %s!\n", equipaJogador->nome);
        }
        else if (resultado == 0) {
            printf("Ataque sem golo da equipa %s.\n", equipaJogador->nome);
        }
        else {
            printf("Perda de bola no %s.\n", determinarLocalPerdaBola());
        }

        tempoRestante -= 5;
    }

    
    printf("\nIntervalo! Placar: %s %d - %d %s\n", equipaJogador->nome, golosEquipa, golosAdversario, adversario->nome);
    substituirJogadores(equipaJogador);

    
    while (tempoRestante > 0) {
        printf("\nTempo restante: %d minutos\n", tempoRestante);
        int resultado = gerirAtaque(equipaJogador->jogadores, equipaJogador->numJogadores,
            adversario->jogadores, adversario->numJogadores);

        if (resultado == 1) {
            golosEquipa++;
            printf("Golo da equipa %s!\n", equipaJogador->nome);
        }
        else if (resultado == 0) {
            printf("Ataque sem golo da equipa %s.\n", equipaJogador->nome);
        }
        else {
            printf("Perda de bola no %s.\n", determinarLocalPerdaBola());
        }

        tempoRestante -= 5;
    }

   
    printf("\nFim do jogo! Placar final: %s %d - %d %s\n", equipaJogador->nome, golosEquipa, golosAdversario, adversario->nome);

    
    if (golosEquipa > golosAdversario) {
        equipaJogador->estatisticas.vitorias++;
        equipaJogador->estatisticas.pontos += 3;
        adversario->estatisticas.derrotas++;
    }
    else if (golosEquipa < golosAdversario) {
        adversario->estatisticas.vitorias++;
        adversario->estatisticas.pontos += 3;
        equipaJogador->estatisticas.derrotas++;
    }
    else {
        equipaJogador->estatisticas.empates++;
        equipaJogador->estatisticas.pontos += 1;
        adversario->estatisticas.empates++;
        adversario->estatisticas.pontos += 1;
    }

    
    equipaJogador->estatisticas.golosMarcados += golosEquipa;
    equipaJogador->estatisticas.golosSofridos += golosAdversario;
    equipaJogador->estatisticas.diferencaGolos = equipaJogador->estatisticas.golosMarcados - equipaJogador->estatisticas.golosSofridos;
    equipaJogador->estatisticas.jogosRealizados++;

    adversario->estatisticas.golosMarcados += golosAdversario;
    adversario->estatisticas.golosSofridos += golosEquipa;
    adversario->estatisticas.diferencaGolos = adversario->estatisticas.golosMarcados - adversario->estatisticas.golosSofridos;
    adversario->estatisticas.jogosRealizados++;

  
    
    printf("\nTabela apoWs o jogo:\n");
    mostrarTabelaResultados(equipas, numEquipas);
}

void simularJogos(Equipa* equipas, int numEquipas, Equipa* equipaJogador) {
    if (numEquipas < 2) {
        printf("Numero insuficiente de equipas para simulacao.\n");
        return;
    }

    int totalJornadas = numEquipas - 1; 
    int jogosPorJornada = numEquipas / 2;

    printf("\n=== Inicio da Temporada ===\n");

    transferirJogadores(equipaJogador, equipas, numEquipas);

    
    for (int jornada = 1; jornada <= totalJornadas; jornada++) {
        printf("\n=== Jornada %d ===\n", jornada);

        for (int jogo = 0; jogo < jogosPorJornada; jogo++) {
            Equipa* equipaCasa = &equipas[(jogo + jornada - 1) % numEquipas];
            Equipa* equipaFora = &equipas[(numEquipas - 1 - jogo + jornada - 1) % numEquipas];

            if ((equipaCasa == equipaJogador || equipaFora == equipaJogador)) {
                
                simularJogo(equipaCasa == equipaJogador ? equipaCasa : equipaFora,
                    equipaCasa == equipaJogador ? equipaFora : equipaCasa,
                    equipas, numEquipas);
            }
            else {
                
                int golosCasa = rand() % 5;
                int golosFora = rand() % 5;

                printf("Jogo CPU: %s (%d) vs %s (%d)\n", equipaCasa->nome, golosCasa, equipaFora->nome, golosFora);

                
                if (golosCasa > golosFora) {
                    equipaCasa->estatisticas.vitorias++;
                    equipaCasa->estatisticas.pontos += 3;
                    equipaFora->estatisticas.derrotas++;
                }
                else if (golosFora > golosCasa) {
                    equipaFora->estatisticas.vitorias++;
                    equipaFora->estatisticas.pontos += 3;
                    equipaCasa->estatisticas.derrotas++;
                }
                else {
                    equipaCasa->estatisticas.empates++;
                    equipaCasa->estatisticas.pontos += 1;
                    equipaFora->estatisticas.empates++;
                    equipaFora->estatisticas.pontos += 1;

                }
                equipaCasa->estatisticas.golosMarcados += golosCasa;
                equipaCasa->estatisticas.golosSofridos += golosFora;
                equipaCasa->estatisticas.diferencaGolos = equipaCasa->estatisticas.golosMarcados - equipaFora->estatisticas.golosSofridos;
                equipaCasa->estatisticas.jogosRealizados++;
                equipaFora->estatisticas.golosMarcados += golosFora;
                equipaFora->estatisticas.golosSofridos += golosCasa;
                equipaFora->estatisticas.diferencaGolos = equipaFora->estatisticas.golosMarcados - equipaCasa->estatisticas.golosSofridos;
                equipaFora->estatisticas.jogosRealizados++;

            }
        }

        
        printf("\n=== Resultados da Jornada %d ===\n", jornada);
        


        
        printf("\nPressione Enter para avançar para a proxima jornada...\n");
        getchar();
    }

    printf("\n=== Fim da Temporada ===\n");
}

void transferirJogadores(Equipa* equipaJogador, Equipa* equipas, int numEquipas) {
    int jogadoresComprados = 0;

    while (jogadoresComprados < 3) {
        printf("\nPesquisa de jogadores para transferencia (Maximo de %d):\n", 3 - jogadoresComprados);

       
        for (int i = 0; i < numEquipas; i++) {
            if (&equipas[i] != equipaJogador) {
                printf("%d. %s\n", i + 1, equipas[i].nome);
            }
        }

        printf("Escolha a equipa para pesquisar jogadores (0 para sair): ");
        int escolhaEquipa;
        scanf("%d", &escolhaEquipa);

        if (escolhaEquipa == 0) break;
        escolhaEquipa -= 1;  

        if (escolhaEquipa < 0 || escolhaEquipa >= numEquipas || &equipas[escolhaEquipa] == equipaJogador) {
            printf("Escolha invalida. Tente novamente.\n");
            continue;
        }

        Equipa* equipaEscolhida = &equipas[escolhaEquipa];
        printf("\nJogadores disponiveis na equipa %s:\n", equipaEscolhida->nome);

        
        for (int i = 0; i < equipaEscolhida->numJogadores; i++) {
            Jogador jogador = equipaEscolhida->jogadores[i];
            double valorTransferencia = jogador.salario * 5 * jogador.anosContrato;
            printf("%d. %s (Salário: %.2f, Contrato: %d meses, Valor: %.2f)\n",
                i + 1, jogador.nome, jogador.salario, jogador.anosContrato, valorTransferencia);
        }

        printf("Escolha o jogador para contratar (0 para voltar): ");
        int escolhaJogador;
        scanf("%d", &escolhaJogador);

        if (escolhaJogador == 0) continue;
        escolhaJogador -= 1;  

        if (escolhaJogador < 0 || escolhaJogador >= equipaEscolhida->numJogadores) {
            printf("Jogador inválido. Tente novamente.\n");
            continue;
        }

        Jogador* jogadorEscolhido = &equipaEscolhida->jogadores[escolhaJogador];
        double valorTransferencia = jogadorEscolhido->salario * 5 * (jogadorEscolhido->anosContrato * 12);


        if (equipaJogador->fundos >= valorTransferencia) {
            
            printf("Contratando %s por %.2f...\n", jogadorEscolhido->nome, valorTransferencia);
            equipaJogador->fundos -= valorTransferencia;
            jogadorEscolhido->salario *= 1.5;  
            jogadorEscolhido->anosContrato = 2;  

            
            equipaJogador->jogadores[equipaJogador->numJogadores] = *jogadorEscolhido;
            equipaJogador->numJogadores++;

            
            for (int j = escolhaJogador; j < equipaEscolhida->numJogadores - 1; j++) {
                equipaEscolhida->jogadores[j] = equipaEscolhida->jogadores[j + 1];
            }
            equipaEscolhida->numJogadores--;

            jogadoresComprados++;
            printf("Transferencia concluida! Agora tem %d jogador(es) contratado(s).\n", jogadoresComprados);
        }
        else {
            printf("Orcamento insuficiente para contratar %s.\n", jogadorEscolhido->nome);
        }
    }

    printf("\nFim do mercado de transferencias. Voce contratou %d jogador(es).\n", jogadoresComprados);
}
