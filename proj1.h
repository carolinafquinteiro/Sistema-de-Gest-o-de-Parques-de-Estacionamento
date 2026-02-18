// Ficheiro com a declaração  funções principais e estruturas utilizadas do projeto
// ist1110223 - Carolina Quinteiro

#ifndef _PROJ1_
#define _PROJ1_
// Estruturas


#define MAX_PARQUES 20
char *vetor[MAX_PARQUES];

typedef struct Faturacao{
    char *nome;
    int mes;
    int ano;
    int dia;
}Faturacao;


typedef struct Parque{
    char *nome; 
    int capacidade;
    float valor_15;
    float valor_15_apos_1hora;
    float valor_max_diario;
    int lugares_disponiveis;
} Parque;

typedef struct Entrada {
    char *nome;  // Nome da pessoa
    char matricula[9]; // Matricula do veículo
    int dia;        // Dia da entrada
    int mes;        // Mês da entrada
    int ano;        // Ano da entrada
    int hora;       // Hora da entrada
    int minuto;     // Minuto da entrada
} Entrada;
typedef struct Saida {
    char *nome;   // Nome da pessoa
    char matricula[9]; // Matricula do veículo
    int dia_s;        // Dia da entrada
    int mes_s;        // Mês da entrada
    int ano_s;        // Ano da entrada
    int hora_s;       // Hora da entrada
    int minuto_s;
    int dia_e;        // Dia da entrada
    int mes_e;        // Mês da entrada
    int ano_e;        // Ano da entrada
    int hora_e;       // Hora da entrada
    int minuto_e; 
    float pagamento;        // Minuto da entrada
} Saida;


// Definição da estrutura ListaParques para a lista encadeada
typedef struct ListaParques {
    Parque *parque;      // Parque armazenado no nó
    struct ListaParques *next;  // Ponteiro para o próximo nó na lista
} ListaParques;


typedef struct ListaEntradas{
    Entrada *entrada;
    struct ListaEntradas *next;
} ListaEntradas;
 

typedef struct ListaSaidas{
    Saida *saida;
    struct ListaSaidas *next;
} ListaSaidas;




//Declaração de Funções do proj1.c

int calcula_dias(Saida *saida);
int diferencaMinutos(Saida  *saida);
int veiculo_entrou(ListaEntradas *head, char *matricula);
int veiculo_saiu(ListaSaidas *head, char *matricula);
int ehMaisRecente_Entrada(ListaEntradas *head, int dia, int mes, int ano, 
int hora, int minuto);
int valida_parque(Parque* novoParque);
void imprimeInvertido(ListaParques*h);
int ehSaidaMaisRecente(ListaSaidas *head, int dia,  int mes, int ano, 
        int hora, int minuto);
char* memoria(char buffer[BUFSIZ]);
int parque_existe(ListaParques *head, char *nome);
int veiculo_existe_no_parque(ListaEntradas *head, char *matricula, char *nome);
ListaSaidas* inverterLista(ListaSaidas* head);
ListaParques* ParqueNovo(Parque *novoParque);
ListaSaidas* SaidaNova(Saida *novaSaida);
ListaEntradas* NovaEntrada(Entrada *novaEntrada);
void listar_parques();
int verificarEntradaValida(Entrada *novaEntrada, int disponiveis);
void adicionarEntrada(Entrada *novaEntrada);
void adicionarParque(Parque *novoParque);
void apagaumaentrada(char* nome);
void apagadasEntradas(char* nome);
void apagadosParques(char* nome);
void apagaumasaida( char * nome);
void apagadasSaidas(char* nome);
void imprimirHistoricoVeiculo(char *matricula, char **vetor, int num_parques,
ListaEntradas *head_entradas, ListaSaidas *head_saidas);
void imprimirentradadoveiculo(char *matricula, char *nome_vetor, ListaEntradas *head_entradas);
void verhistoricoveiculo(char * matricula);
void faturacaodiaria(Faturacao* faturacao);
void atualizar_e_imprimir_faturacao(Faturacao *faturacao, float valor);
void atualizar_data_faturacao(Faturacao* faturacao, int dia, int mes, int ano);
void faturacaototal(Faturacao* faturacao);
void apagaEntrada_veiculo( char* matricula);
int verificarValidacoes(Saida *novaSaida);
void processarSaida(Saida *novaSaida, ListaParques *current);
void adicionarSaida(Saida *novaSaida);
void casoe(char *linha);
void casop(char *linha);
void casos(char *linha);
void casov(char *linha);
void casof(char *linha);
void retiraparque(char * nome);
void casor(char *linha);
void liberarMemoria();
void liberarMemoriaEntradas();
void liberarMemoriaSaidas();
void casoq();
int comandos();



#endif