// Ficheiro com as  funções auxiliares do projeto
// ist1110223 - Carolina Quinteiro

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "auxiliar.h"

/**
 * @brief Troca os valores de duas strings.
 * 
 * Esta função recebe dois ponteiros para strings e troca os valores
 * das strings apontadas por esses ponteiros.
 * 
 * @param a Ponteiro para o primeiro ponteiro de string.
 * @param b Ponteiro para o segundo ponteiro de string.
 */

void trocar_strings(char **a, char **b) {
    char *temp = *a; 
    *a = *b;
    *b = temp; 
}

/**
 * @brief Verifica se uma hora é válida.
 * 
 * @param hora A hora a ser verificada.
 * @param minuto O minuto a ser verificado.
 * @return 1 se a hora é válida, 0 caso contrário.
 */
int ehHoraValida(int hora, int minuto) {
    return (hora >= 0 && hora <= 23 && minuto >= 0 && minuto <= 59);
}

/**
 * @brief Verifica se uma data é válida.
 * 
 * @param dia O dia a ser verificado.
 * @param mes O mês a ser verificado.
 * @param ano O ano a ser verificado.
 * @return 1 se a data é válida, 0 caso contrário.
 */
int ehDataValida(int dia, int mes, int ano) {
    if (ano < 0 || mes < 1 || mes > 12 || dia < 1)
        return 0;

    switch (mes) {
        case 2:
            return (dia <= 28); // Fevereiro tem 28 dias 
        case 4:
        case 6:
        case 9:
        case 11:
            return (dia <= 30); // Meses com 30 dias
        default:
            return (dia <= 31); // Meses com 31 dias
    }
}


/**
 * @brief Ordena um vetor de strings usando o algoritmo Bubble Sort.
 * 
 * @param vetor O vetor de strings a ser ordenado.
 * @param tamanho O tamanho do vetor.
 */
void bubble_sort(char **vetor, int tamanho) {
    int i, j;
    for (i = 0; i < tamanho-1; i++) {
        for (j = 0; j < tamanho-i-1; j++) {
            if (strcmp(vetor[j], vetor[j+1]) > 0) {
                trocar_strings(&vetor[j], &vetor[j+1]);
            }
        }
    }
}

/**
 * @brief Valida uma matrícula de veículo.
 *
 * Esta função verifica se uma matrícula de veículo está em um formato válido.
 * O formato válido consiste em três letras maiúsculas seguidas de um hífen,
 *  seguido de quatro dígitos.
 * Por exemplo, "ABC-1234".
 *
 * @param matricula A string contendo a matrícula a ser validada.
 * @return Retorna 0 se a matrícula estiver em um formato válido, 
 * caso contrário, retorna 1.
 */
int validarMatricula(char *matricula) {
    int i, letras = 0, digitos = 0;
    int tamanho = strlen(matricula);
    if (tamanho != 8)
        return 1;
    for (i = 0; i < tamanho; i++) { 
        // Verifica se o caractere é um hífen na posicao correta
        if (matricula[i] == '-') { 
            if (i != 2 && i != 5)
                return 1;
        } else { // Verifica se o caractere é uma letra maiúscula
            if (isupper(matricula[i])) {
                letras++;
                // Verifica se um par é composto por uma letra e um dígito
                if (isdigit(matricula[i+1]))
                    return 1;
            } // Verifica se o caractere é um dígito
            else if (isdigit(matricula[i])) {
                digitos++; // Verifica se um par é composto por um dígito e uma letra
                if (isupper(matricula[i+1]))
                    return 1;
            } // Se não é nem letra maiúscula nem dígito, é inválido
            else
                return 1;
        }
    } // Verifica se há pelo menos um par de letras e um par de dígitos
    if (letras > 0 && digitos > 0)
        return 0;
    else
        return 1;
}

/**
 * @brief Remove um elemento de um vetor de strings.
 * 
 * @param vetor O vetor de strings.
 * @param tamanho Um ponteiro para o tamanho do vetor.
 * @param nome O nome do elemento a ser removido.
 */
void removeElemento(char **vetor, int *tamanho, char *nome) {
    for (int i = 0; i < *tamanho; i++) {
        if (strcmp(vetor[i], nome) == 0) {
            free(vetor[i]);
            // Desloca os elementos à direita do elemento removido 
            for (int j = i; j < (*tamanho) - 1; j++) {
                vetor[j] = vetor[j + 1];
            }
            (*tamanho)--; // Decrementa o tamanho do vetor
            break; // Sai do loop após remover o primeiro elemento encontrado
        }
    }
}

/**
 * @brief Calcula o valor a ser pago pelo estacionamento com base 
 * no tempo de permanência.
 * 
 * @param minutos O tempo de permanência em minutos.
 * @param X O valor a ser cobrado por cada período de 15 minutos quando o tempo 
 * é inferior a uma hora.
 * @param Y O valor a ser cobrado por cada período de 15 minutos após o 
 * primeiro período de uma hora.
 * @param Z O valor a ser cobrado por dia de estacionamento completo.
 * @return O valor total a ser pago pelo estacionamento.
 */
float calcular_valor(int minutos, float X, float Y, float Z) {
    int dias_completos = 0, num_periodos = 0;
    float total = 0.0, totaldia = 0.0;
    // Calcula o número de dias completos
    while (minutos >= 60 * 24) {
        dias_completos++;
        minutos = minutos - 60 * 24;
    }
    total += dias_completos * Z;
    // Calcula o número de períodos de 15 minutos
    while (minutos >= 15) {
        num_periodos++;
        minutos = minutos - 15;
    }
    if (minutos > 0) {
        num_periodos++;
    }
    // Se o tempo for inferior a uma hora, calcula o valor com base em X
    if (num_periodos <= 4) {
        totaldia += num_periodos * X;
    } 
     // Se o tempo for superior a uma hora, calcula o valor para os primeiros 
    // 4 períodos e os períodos adicionais
    else {
        totaldia += 4 * X;
        totaldia += (num_periodos - 4) * Y;
    }    
    // Se o valor diário for menor que o valor calculado, usa-se o valor diário
    if (Z < totaldia) {
        totaldia = Z;
    }     
    total = total + totaldia; 
    return total;
}




/**
 * @brief Imprime os elementos de um vetor de strings ordenados.
 * 
 * @param vetor O vetor de strings a ser impresso.
 * @param tamanho O tamanho do vetor.
 */
void imprimirVetorordenado(char **vetor, int tamanho) {
    bubble_sort(vetor, tamanho); // Ordena o vetor antes da impressão
    // Percorre o vetor e imprime cada elemento
    for (int i = 0; i < tamanho; i++) {
        printf("%s\n", vetor[i]);
    }
}

/**
 * @brief Retorna o número de dias em um determinado mês.
 * 
 * @param m O número do mês (1 para janeiro, 2 para fevereiro, etc.).
 * @return O número de dias no mês especificado.
 */
int diames(int m) {
    if (m == 2) {
        return 28; // Fevereiro tem 28 dias 
    } else if (m <= 7) {
        if (m % 2 != 0)
            return 31; 
        else
            return 30; 
    } else {

        if (m % 2 == 0)
            return 31; 

        else
            return 30; 
    }
        
}
/**
 * @brief Remove as aspas de uma string.
 * 
 * @param str A string da qual as aspas devem ser removidas.
 */
void removerAspas(char *str) {
    // Verifica se a string começa e termina com aspas
    if (str[0] == '"' && str[strlen(str) - 1] == '"') {
        // Move os caracteres para a esquerda para excluir as aspas
        memmove(str, str + 1, strlen(str) - 2);
        // Adiciona o caractere nulo ao final da string para terminá-la corretamente
        str[strlen(str) - 1] = '\0';
    }
}

/**
 * @brief Verifica se uma data e hora são mais recentes do que outra.
 *
 * Esta função compara duas datas e horas fornecidas como entrada e determina se a primeira
 * data e hora são mais recentes do que a segunda.
 *
 * @param ano1 O ano da primeira data.
 * @param mes1 O mês da primeira data.
 * @param dia1 O dia da primeira data.
 * @param hora1 A hora da primeira hora.
 * @param minuto1 O minuto da primeira hora.
 * @param ano2 O ano da segunda data.
 * @param mes2 O mês da segunda data.
 * @param dia2 O dia da segunda data.
 * @param hora2 A hora da segunda hora.
 * @param minuto2 O minuto da segunda hora.
 * @return Retorna 1 se a primeira data e hora forem mais recentes do 
 * que a segunda, caso contrário, retorna 0.
 */
int dataEHoraMaisRecente(int ano1, int mes1, int dia1, int hora1, int minuto1,
                         int ano2, int mes2, int dia2, int hora2, int minuto2) {
    return (ano1 < ano2 ||
            (ano1 == ano2 && mes1 < mes2) ||
            (ano1 == ano2 && mes1 == mes2 && dia1 < dia2) ||
            (ano1 == ano2 && mes1 == mes2 && dia1 == dia2 && hora1 < hora2) ||
            (ano1 == ano2 && mes1 == mes2 && dia1 == dia2 && hora1 == hora2 
            && minuto1 < minuto2));
}



