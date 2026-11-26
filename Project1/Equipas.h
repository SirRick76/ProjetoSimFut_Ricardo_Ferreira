#ifndef EQUIPAS_H
#define EQUIPAS_H

#define MAX_EQUIPAS 20
#define MAX_JOGADORES 23


typedef struct {
    int jogosRealizados;
    int vitorias;
    int empates;
    int derrotas;
    int golosMarcados;
    int golosSofridos;
    int diferencaGolos;
    int pontos;     
} Estatisticas;


typedef struct {
    char nome[50];             
    int numero;                
    float salario;             
    char dataInicioContrato[11]; 
    int anosContrato;         
    float forcaPosicoes[4];   
} Jogador;

// Definir a estrutura de Equipa
typedef struct {
    char nome[50];             
    char estadio[50];         
    int NumlugaresEstadio;    
    int NumSocios;            
    float fundos;              
    float despesasEstadio;     
    char treinador[50];        
    Jogador jogadores[MAX_JOGADORES]; 
    Jogador* jogadoresIniciais[11];
    int numJogadores;   
    int jogos;          
    
    char nomeUtilizador[50]; 
    Estatisticas estatisticas; 
} Equipa;

void carregarEquipas(Equipa equipas[], int* numEquipas);

void carregarJogadores(Equipa equipas[], int numEquipas);

void mostrarEquipas(const Equipa* equipas, int numEquipas);

void mostrarJogadores(const Equipa* equipa);

void mostrarEquipasDetalhadas(Equipa* equipas, int numEquipas);

void selecionarTreinador(Equipa equipas[], int numEquipas);
#endif // EQUIPAS_H
