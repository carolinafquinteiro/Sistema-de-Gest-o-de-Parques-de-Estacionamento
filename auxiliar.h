// Ficheiro com as declarações das funções auxiliares do projeto
// ist1110223 - Carolina Quinteiro

#ifndef _AUXILIAR_
#define _AUXILIAR_

//Declaração de Funções do auxiliar.c
void trocar_strings(char **a, char **b);
int ehHoraValida(int hora, int minuto);
int ehDataValida(int dia, int mes, int ano);
void bubble_sort(char **vetor, int tamanho);
int validarMatricula(char *matricula);
void removeElemento(char **vetor, int *tamanho, char *nome);
float calcular_valor(int minutos, float X, float Y, float Z);
void imprimirVetorordenado(char **vetor, int tamanho);
int diames(int m);
void removerAspas(char*str);
int dataEHoraMaisRecente(int ano1, int mes1, int dia1, int hora1, int minuto1,
                         int ano2, int mes2, int dia2, int hora2, int minuto2);

#endif