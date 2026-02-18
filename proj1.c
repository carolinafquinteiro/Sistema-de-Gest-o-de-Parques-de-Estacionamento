// Ficheiro com as funções principais do projeto
// ist1110223 - Carolina Quinteiro

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "proj1.h"
#include "auxiliar.h"
int num_parques;
 

// Definição das heads das listas como nulas
ListaParques *head_parques = NULL;
ListaEntradas *head_entradas = NULL;
ListaSaidas *head_saidas = NULL;

/**
 * @brief Função principal do programa.
 *
 * A função principal inicia o loop para processar os comandos inseridos pelo usuário
 * até que o comando de saída seja inserido.
 *
 * @return Retorna 0 quando o programa é encerrado com sucesso.
 */
int main() {
    while (comandos());
    return 0;
}

/**
 * @brief Processa comandos inseridos pelo usuário.
 *
 * Esta função lê um comando da entrada padrão e executa a ação correspondente.
 *
 * @return Retorna 0 se o comando 'q' for inserido, indicando a saída do programa.
 *         Retorna 1 caso contrário.
 */
int comandos() {
    char input[BUFSIZ];
    int c;
    fgets(input, BUFSIZ, stdin);
    c = input[0];  // Processa o comando
    switch (c) {
        case 'q':
            casoq();  
            return 0;
        case 'p':
            casop(input);
            break;
        case 'e':
            casoe(input);
            break;
        case 's':
            casos(input);
            break;
        case 'v':
            casov(input);
            break;
        case 'f':
            casof(input);
            break;
        case 'r':
            casor(input);
            break;
    }
    return 1;
}

// Caso Q

/**
 * @brief Executa o caso de teste Q.
 *
 * Executa as operações necessárias para liberar a memória
 * alocada para parques, entradas e saídas.
 */
void casoq() {
    
    liberarMemoriaEntradas();
    
    liberarMemoriaSaidas();
    
    liberarMemoria();
}
/**
 * @brief Libera toda a memória alocada dinamicamente.
 *
 * Esta função libera a memória alocada dinamicamente para o vetor de nomes dos parques,
 * o vetor em si e a lista encadeada de parques.
 */
void liberarMemoria() {
    // Libera a memória alocada para os nomes dos parques
    for (int i = 0; i < num_parques; i++) {
        free(vetor[i]);
    }

    // Libera a memória alocada para o vetor em si

    // Libera a memória alocada para a lista encadeada de parques
    ListaParques *current = head_parques;
    ListaParques *temp;
    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp->parque->nome);
        free(temp->parque);
        free(temp);
    }
}

/**
 * @brief Libera toda a memória alocada dinamicamente para a lista de entradas.
 *
 * Esta função percorre a lista de entradas e libera a memória alocada dinamicamente
 * para cada nó da lista, incluindo a memória alocada para a estrutura de entrada e
 * para a matrícula.
 *
 * 
 */
void liberarMemoriaEntradas() {

    ListaEntradas *current = head_entradas;
    ListaEntradas *temp;
    while (current != NULL) {
        temp = current;
        current = current->next;
        // Libera a memória alocada para a matrícula
        // Libera a memória alocada para o nome do parque
        free(temp->entrada->nome);
        // Libera a memória alocada para a estrutura de entrada
        free(temp->entrada);
        // Libera a memória alocada para o nó da lista
        free(temp);
    }
}

/**
 * @brief Libera a memória alocada para uma lista encadeada de saídas.
 *
 * Esta função libera a memória alocada para uma lista encadeada de saídas,
 * incluindo a memória alocada para os nomes dos parques associados.
 */
void liberarMemoriaSaidas() {
    ListaSaidas *current = head_saidas; 
    ListaSaidas *temp; 

    // Percorre a lista e libera a memória para cada nó
    while (current != NULL) {
        temp = current;
        current = current->next;
        
        // Verifica se o nome do parque não é NULL antes de liberar a memória
        if (temp->saida->nome != NULL) {
            free(temp->saida->nome);
        }
        
        // Libera a memória alocada para a estrutura de saída
        free(temp->saida);
        
        // Libera a memória alocada para o nó da lista
        free(temp);
    }
}

// Caso P 
/**
 * @brief Função para processar uma linha de entrada e adicionar informações sobre um parque.
 * 
 * Esta função analisa a linha de entrada fornecida e adiciona informações sobre um parque
 * à estrutura de dados correspondente.
 * 
 * @param linha A linha de entrada contendo informações sobre o parque.
 */
void casop(char *linha) {
    char c; 
    char buffer[BUFSIZ]; 
    int n = strlen(linha); 

    // Verifica se a linha de entrada tem mais de 3 caracteres
    if (n > 3) {
        Parque* novoParque = (Parque*)malloc(sizeof(Parque)); 

        // Tenta fazer a leitura dos dados do parque
        if (sscanf(linha, "%c \"%[^\"]\" %d %f %f %f", &c, buffer, 
        &novoParque->capacidade, 
               &novoParque->valor_15, &novoParque->valor_15_apos_1hora, 
               &novoParque->valor_max_diario) == 6 ||
            sscanf(linha, " %c %s %d %f %f %f", &c, buffer,
             &novoParque->capacidade, 
               &novoParque->valor_15, &novoParque->valor_15_apos_1hora,
                &novoParque->valor_max_diario) == 6) {
             
            novoParque->nome = memoria(buffer); ///< Atribui o nome do parque.

            // Remove as aspas do nome, se presentes
            removerAspas(novoParque->nome);
            //Define os lugares disponíveis.
            novoParque->lugares_disponiveis = novoParque->capacidade; 
            adicionarParque(novoParque); ///< Adiciona o parque.
        }
    }
    else {
        listar_parques(); ///< Lista todos os parques existentes.
    }
}
/**
 * @brief Adiciona um novo parque ao sistema.
 *
 * Esta função verifica se o número máximo de parques foi atingido,
 * se o parque com o mesmo nome já existe, se a capacidade do parque é válida
 * (maior que zero) e se os valores associados ao estacionamento são válidos.
 * Em seguida, adiciona o parque à lista encadeada de parques.
 *
 * @param novoParque Ponteiro para a estrutura que contém os detalhes do novo parque.
 */
void adicionarParque(Parque *novoParque) {
    // Verifica se o número máximo de parques foi atingido
    if (!valida_parque(novoParque)) {
        free(novoParque->nome);
        free(novoParque);
        return;
    }
    // Aloca memória para o nome do parque e copia o nome
    vetor[num_parques] = malloc(strlen(novoParque->nome) + 1);
    strcpy(vetor[num_parques], novoParque->nome);
    //Adiciona Parque á lista de Parques
    ListaParques *newNode = ParqueNovo(novoParque);
    newNode->next = head_parques;
    head_parques = newNode;
    num_parques++;
}

int valida_parque(Parque* novoParque){
    if (num_parques >= MAX_PARQUES) {
        printf("too many parks.\n");
        return 0;
    } // Verifica se o parque com o mesmo nome já existe
    if (parque_existe(head_parques, novoParque->nome)) {
        printf("%s: parking already exists.\n", novoParque->nome);
        return 0;
    }// Verifica se a capacidade do parque é válida (maior que zero)
    if (novoParque->capacidade <= 0) {
        printf("%d: invalid capacity.\n", novoParque->capacidade);
        return 0;
    }// Verifica se os valores associados ao estacionamento são válidos
    if (novoParque->valor_15 <= 0 || novoParque->valor_15_apos_1hora <= 0 
    || novoParque->valor_max_diario <= 0 
    || novoParque->valor_15_apos_1hora <= novoParque->valor_15 
    || novoParque->valor_max_diario <= novoParque->valor_15_apos_1hora) {
        printf("invalid cost.\n");
        return 0;
    }
    return 1;

}
/**
 * @brief Cria um novo nó na lista encadeada de parques.
 * 
 * Aloca memória para um novo nó, copia as informações do parque fornecido
 * e define o próximo nó como NULL.
 * 
 * @param novoParque O parque a ser copiado para o novo nó.
 * @return Um ponteiro para o novo nó criado.
 */

ListaParques* ParqueNovo(Parque *novoParque) {
    ListaParques *parque = (ListaParques*)malloc(sizeof(ListaParques));
    parque->parque = novoParque;
    parque->next = NULL;
    return parque;
}

/**
 * @brief Lista os parques em ordem reversa.
 * 
 * @param head A cabeça da lista de parques.
 */
void listar_parques() {
    imprimeInvertido(head_parques);
}

/**
 * @brief Imprime os elementos de uma lista encadeada de parques em ordem inversa.
 *
 * Esta função imprime os elementos da lista encadeada de parques em ordem inversa,
 * utilizando recursão.
 *
 * @param h O ponteiro para o primeiro nó da lista encadeada de parques.
 */
void imprimeInvertido(ListaParques*h) {
    // Caso base: se o nó atual for NULL, retorna
    if (h == NULL)
        return;
    // Chama recursivamente a função para o próximo nó
    imprimeInvertido(h->next);
    // Imprime o nome e a capacidade do parque do nó atual
    printf("%s %d %d\n", h->parque->nome, h->parque->capacidade,
     h->parque->lugares_disponiveis);
}




// Caso E 

/**
 * @brief Função para processar uma linha de entrada e
 *  adicionar informações de estacionamento.
 * 
 * Esta função analisa a linha de entrada fornecida e adiciona as informações 
 * de estacionamento à estrutura de dados de entrada.
 * 
 * @param linha A linha de entrada contendo informações sobre o estacionamento.
 */
void casoe(char *linha) {
    char c; ///< Caractere para análise de formato.
    char buffer[BUFSIZ]; 
    Entrada* novaEntrada = (Entrada*)malloc(sizeof(Entrada)); 

    // Verificamos se o nome do estacionamento está entre aspas
    if(sscanf(linha, "%c \"%[^\"]\" %s %d-%d-%d %d:%d", &c, buffer, 
    novaEntrada->matricula, &novaEntrada->dia, 
    &novaEntrada->mes, &novaEntrada->ano, &novaEntrada->hora, 
    &novaEntrada->minuto ) == 8) {
        novaEntrada->nome = memoria(buffer);
        removerAspas(novaEntrada->nome);
    }
    // Se não estiver entre aspas, deixamos o nome do estacionamento como está
    else if (sscanf(linha, "%c %s %s %d-%d-%d %d:%d", &c, buffer ,
     novaEntrada->matricula, &novaEntrada->dia, 
    &novaEntrada->mes, &novaEntrada->ano, &novaEntrada->hora, 
    &novaEntrada->minuto ) == 8) {
        novaEntrada->nome = memoria(buffer);
    }
    
    adicionarEntrada(novaEntrada); 
}



/**
 * @brief Adiciona uma nova entrada de veículo ao sistema.
 *
 * Esta função adiciona uma nova entrada de veículo ao sistema, verificando se o 
 * parque associado à entrada existe e 
 * se há lugares disponíveis no parque. Também verifica a validade da matrícula,
 * se o veículo já entrou no parque na mesma data e hora, e se a data e hora 
 * fornecidas são válidas.
 *
 * @param novaEntrada Ponteiro para a estrutura que contém os detalhes da nova entrada.
 */
void adicionarEntrada(Entrada *novaEntrada) {
    ListaParques *current = head_parques;
    int lugaresDisponiveis = 0;
    while (current != NULL) {
        if (strcmp(current->parque->nome, novaEntrada->nome) == 0) {
            // Parque encontrado, armazena o número de lugares disponíveis antes da entrada
            lugaresDisponiveis = current->parque->lugares_disponiveis - 1;
            // Verifica se há lugares disponíveis no parque
        
                // Verifica se a entrada é válida utilizando a função auxiliar
            if (!verificarEntradaValida(novaEntrada, current->parque->lugares_disponiveis)) {
                    free(novaEntrada->nome);
                    free(novaEntrada);
                    // A entrada não é válida, retornamos
                    return;
            }
                
            
            else {
                // Atualiza o número de lugares disponíveis no parque
                current->parque->lugares_disponiveis--;

                break;
            }
        }
        current = current->next;
    } // Se o parque não foi encontrado na lista de parques
    if (!parque_existe(head_parques, novaEntrada->nome)) {
        printf("%s: no such parking.\n", novaEntrada->nome);
        free(novaEntrada->nome);
        free(novaEntrada);

    } else { // Adiciona á lista de entradas
        ListaEntradas *newNode = NovaEntrada(novaEntrada); 
        newNode->next = head_entradas;
        head_entradas = newNode;
        printf("%s %d\n", novaEntrada->nome, lugaresDisponiveis);
    }
}


/**
 * @brief Realiza todas as verificações necessárias para adicionar uma entrada de veículo.
 *
 * Esta função verifica se a matrícula é válida, se o veículo já entrou no parque na mesma data e hora,
 * se a data e hora fornecidas são válidas, e se a entrada é mais recente que todas as entradas e saídas registradas.
 *
 * @param novaEntrada Ponteiro para a estrutura que contém os detalhes da nova entrada.
 * @param nomeParque Nome do parque associado à entrada.
 * @return Retorna 1 se todas as verificações passarem com sucesso, caso contrário, retorna 0.
 */
int verificarEntradaValida(Entrada *novaEntrada, int disponiveis) {
    if (disponiveis<=0){
        printf("%s: parking is full.\n", novaEntrada->nome);
        return 0;
        
    }
    // Verifica se a matrícula é válida
    if (validarMatricula(novaEntrada->matricula)) {
        printf("%s: invalid licence plate.\n", novaEntrada->matricula);
        return 0;
    }
    // Verifica se o veículo já entrou no parque na mesma data e hora
    if (veiculo_entrou(head_entradas, novaEntrada->matricula)) {
        printf("%s: invalid vehicle entry.\n", novaEntrada->matricula);
        return 0;
    }

    // Verifica se a data e hora fornecidas são válidas
    if (!ehHoraValida(novaEntrada->hora, novaEntrada->minuto) || 
        !ehDataValida(novaEntrada->dia, novaEntrada->mes, novaEntrada->ano)) {
        printf("invalid date.\n");
        return 0;
    }

    // Verifica se a entrada é mais recente que todas as entradas e saídas registradas
    if ((!ehMaisRecente_Entrada(head_entradas, novaEntrada->dia, novaEntrada->mes, 
    novaEntrada->ano, novaEntrada->hora, novaEntrada->minuto))
    || (!ehSaidaMaisRecente(head_saidas, novaEntrada->dia, novaEntrada->mes, 
    novaEntrada->ano, novaEntrada->hora, novaEntrada->minuto))) {
        printf("invalid date.\n");
        return 0;
    }

    return 1; // Todas as verificações passaram com sucesso
}

/**
 * @brief Cria e inicializa um novo nó na lista encadeada de entradas.
 Aloca memória para um novo nó, copia as informações da entrada fornecida
 * e define o próximo nó como NULL.
 * 
 * @param novaEntrada A entrada a ser adicionada à lista.
 * @return Um ponteiro para o novo nó criado.
 */
ListaEntradas* NovaEntrada(Entrada *novaEntrada) {
    ListaEntradas *novaListaEntradas = (ListaEntradas*)malloc(sizeof(ListaEntradas));
    novaListaEntradas->entrada = novaEntrada;
    novaListaEntradas->next = NULL;
    return novaListaEntradas;
}



// Caso s

/**
 * @brief Função para processar uma linha de entrada e adicionar informações sobre uma saída de estacionamento.
 * 
 * Esta função analisa a linha de entrada fornecida e adiciona as informações sobre a saída de um estacionamento
 * à estrutura de dados correspondente.
 * 
 * @param linha A linha de entrada contendo informações sobre a saída de estacionamento.
 */
void casos(char *linha) {
    char c; 
    char buffer[BUFSIZ]; 
    Saida* novaSaida = malloc(sizeof(Saida)); 

    // Verificamos se o nome do estacionamento está entre aspas
    if (sscanf(linha, "%c \"%[^\"]\" %s %d-%d-%d %d:%d", &c, buffer, 
    novaSaida->matricula, &novaSaida->dia_s,
                &novaSaida->mes_s, &novaSaida->ano_s, &novaSaida->hora_s, 
                &novaSaida->minuto_s) == 8) {
        novaSaida->nome = memoria(buffer); ///< Atribui o nome do estacionamento.

        // Remove as aspas do nome, se presentes
        removerAspas(novaSaida->nome);
    }
    // Se não estiver entre aspas, deixamos o nome do estacionamento como está
    else if (sscanf(linha, "%c %s %s %d-%d-%d %d:%d", &c, buffer, 
    novaSaida->matricula, &novaSaida->dia_s,
                &novaSaida->mes_s, &novaSaida->ano_s, &novaSaida->hora_s,
                 &novaSaida->minuto_s) == 8) {
        novaSaida->nome = memoria(buffer); ///< Atribui o nome do estacionamento.
    }

    adicionarSaida(novaSaida); ///< Adiciona a saída à estrutura de dados.
}

/**
 * @brief Adiciona uma nova saída de veículo ao sistema.
 *
 * Esta função verifica se o parque associado à saída existe e realiza as verificações de validação
 * da saída, incluindo a validação da matrícula, a verificação da presença do veículo no parque,
 * a validação da data e hora da saída e a verificação se a saída é mais recente que todas as
 * entradas e saídas registradas. Se todas as verificações passarem, a saída é processada e adicionada
 * à lista encadeada de saídas.
 *
 * @param novaSaida Ponteiro para a estrutura que contém os detalhes da nova saída.
 */
void adicionarSaida(Saida *novaSaida) {
    int parqueEncontrado = 0;
    ListaParques *current = head_parques;
    // Procura pelo parque associado à saída
    while (current != NULL) {
        if (strcmp(current->parque->nome, novaSaida->nome) == 0) {
            parqueEncontrado = 1;
            // Realiza as verificações de validação
            if(!verificarValidacoes(novaSaida)){
                free(novaSaida->nome);
                free(novaSaida);
                return;
            }
            processarSaida(novaSaida, current);
            // Incrementa o número de lugares disponíveis no parque
            current->parque->lugares_disponiveis++;
            break;
        }
        current = current->next;
    }
    // Se o parque não foi encontrado na lista de parques
    if (parqueEncontrado == 0) {
        printf("%s: no such parking.\n", novaSaida->nome);
        free(novaSaida->nome);
        free(novaSaida);
    } else {
        // Adiciona saida á lista de saidas
        ListaSaidas *newNode = SaidaNova(novaSaida);
        newNode->next = head_saidas;
        head_saidas = newNode;
    }
}


/**
 * Remove uma entrada de veículo da lista encadeada com base na matrícula fornecida.
 * @param matricula A matrícula do veículo a ser removido.
 */
void apagaEntrada_veiculo(char* matricula) {
    ListaEntradas *current = head_entradas; // Inicializa o ponteiro 'current' com o início da lista
    ListaEntradas *prev = NULL; // Inicializa o ponteiro 'prev' como NULL

    // Percorre a lista encadeada
    while (current != NULL) {
        // Verifica se a matrícula do veículo na entrada atual corresponde à matrícula fornecida
        if (strcmp(current->entrada->matricula, matricula) == 0) {
            if (prev == NULL) {
                // Se o nó a ser removido é o primeiro da lista, atualiza o início da lista para o próximo nó
                head_entradas = current->next;
            } else {
                // Se o nó a ser removido está no meio ou final da lista, atualiza o ponteiro 'next' do nó anterior para apontar para o próximo nó após o nó atual
                prev->next = current->next;
            }
            free(current->entrada->nome);
            free(current->entrada);
            // Libera a memória alocada para o nó atual
            free(current);
            return; // Sai da função após remover o nó
        }
        
        // Atualiza os ponteiros 'prev' e 'current' para o próximo nó na lista
        prev = current;
        current = current->next;
    }
}



/**
 * @brief Realiza as verificações de validação da nova saída.
 *
 * Esta função verifica se a matrícula do veículo é válida, se o veículo está presente no parque,
 * se a data e hora da saída são válidas e se a saída é mais recente do que todas as
 * entradas e saídas registradas.
 *
 * @param novaSaida Ponteiro para a estrutura que contém os detalhes da nova saída.
 */
int verificarValidacoes(Saida *novaSaida) {
    // Verifica a validade da matrícula
    if (validarMatricula(novaSaida->matricula)) {
        printf("%s: invalid licence plate.\n", novaSaida->matricula);
        return 0;    
    }
    // Verifica se o veículo está presente no parque
    if (!veiculo_existe_no_parque(head_entradas, novaSaida->matricula, 
    novaSaida->nome)) {
        printf("%s: invalid vehicle exit.\n", novaSaida->matricula);
        return 0;
    }
    // Verifica a validade da data e hora da saída
    if (!ehHoraValida(novaSaida->hora_s, novaSaida->minuto_s) || 
        !ehDataValida(novaSaida->dia_s, novaSaida->mes_s, novaSaida->ano_s)) {
        printf("invalid date.\n");

        return 0;
    }
    // Verifica se a saída é mais recente do que todas as entradas e saídas registradas
    if (!ehSaidaMaisRecente(head_saidas, novaSaida->dia_s, novaSaida->mes_s,
     novaSaida->ano_s, novaSaida->hora_s, novaSaida->minuto_s) ||
        !ehMaisRecente_Entrada(head_entradas, novaSaida->dia_s, novaSaida->mes_s, 
        novaSaida->ano_s, novaSaida->hora_s, novaSaida->minuto_s)) {
        printf("invalid date.\n");
        return 0;
    }
    return 1;
}


/**
 * @brief Processa a saída de um veículo do parque.
 *
 * Esta função realiza a lógica de encontrar a entrada correspondente do veículo,
 * calcular o valor a ser pago pelo estacionamento, remover a entrada do veículo
 * do sistema e imprimir os detalhes da saída.
 *
 * @param novaSaida Ponteiro para a estrutura que contém os detalhes da nova saída.
 * @param current Ponteiro para o nó da lista de parques associado ao parque da saída.
 */
void processarSaida(Saida *novaSaida, ListaParques *current) {
    // Procura pela entrada correspondente do veículo
    ListaEntradas *current1 = head_entradas;
    while (current1 != NULL) {
        if (strcmp(current1->entrada->matricula, novaSaida->matricula) == 0) {
            // Calcula o valor a ser pago pelo estacionamento
            novaSaida->ano_e = current1->entrada->ano;
            novaSaida->mes_e = current1->entrada->mes;
            novaSaida->dia_e = current1->entrada->dia;
            novaSaida->minuto_e = current1->entrada->minuto;
            novaSaida->hora_e = current1->entrada->hora;
            int nmin = diferencaMinutos(novaSaida);
            float valor = calcular_valor(nmin, current->parque->valor_15, 
        current->parque->valor_15_apos_1hora, current->parque->valor_max_diario);
            novaSaida->pagamento = valor;

            // Apaga a entrada do veículo do sistema
            apagaEntrada_veiculo(novaSaida->matricula);

            // Imprime os detalhes da saída e o valor a ser pago
            printf("%s %02d-%02d-%04d %02d:%02d %02d-%02d-%04d %02d:%02d %0.2f\n",
             novaSaida->matricula, novaSaida->dia_e, novaSaida->mes_e, 
             novaSaida->ano_e, novaSaida->hora_e, novaSaida->minuto_e,
              novaSaida->dia_s, novaSaida->mes_s, novaSaida->ano_s, 
              novaSaida->hora_s, novaSaida->minuto_s, valor);

            break;
        }
        current1 = current1->next;
    }
}


/**
 * @brief Inverte uma lista encadeada.
 * 
 * Esta função recebe a cabeça de uma lista encadeada como entrada e
 * inverte a ordem dos nós na lista.
 * 
 * @param head A cabeça da lista original a ser invertida.
 * @return A nova cabeça da lista invertida.
 */
ListaSaidas* inverterLista(ListaSaidas* head) {
    ListaSaidas* nova_head = NULL; // Inicializa a nova cabeça da lista invertida
    
    // Percorre a lista original
    while (head != NULL) {
        ListaSaidas* temp = head; 
        head = head->next; 
        
        // Insere o nó no início da lista invertida
        temp->next = nova_head;
        nova_head = temp;
    }
    
    // Retorna a cabeça da lista invertida
    return nova_head;
}



/**
 * @brief Cria um novo nó na lista encadeada de saídas.
 * Aloca memória para um novo nó, copia as informações da saida fornecida
 * e define o próximo nó como NULL.
 * 
 * @param novaSaida A saída a ser adicionada à lista.
 * @return Um ponteiro para o novo nó criado.
 */
ListaSaidas* SaidaNova(Saida *novaSaida) {
    ListaSaidas *novaListaSaidas = (ListaSaidas*)malloc(sizeof(ListaSaidas));
    novaListaSaidas->saida = novaSaida;
    novaListaSaidas->next = NULL;
    return novaListaSaidas;
}


// Caso v



/**
 * @brief Função para verificar o histórico de um veículo.
 * 
 * Esta função analisa a linha de entrada fornecida e verifica o histórico de um veículo
 * com base na matrícula fornecida.
 * 
 * @param linha A linha de entrada contendo a matrícula do veículo.
 */
void casov(char *linha) {
    char c; ///< Caractere para análise de formato.
    char matricula[9]; ///< Matrícula do veículo a ser verificado.

    // Tenta fazer a leitura da matrícula do veículo
    if (sscanf(linha, "%c %s", &c, matricula) == 2) {
        verhistoricoveiculo(matricula); //< Chama a função para verificar o histórico do veículo.
    }
}

/**
 * @brief Visualiza o histórico de estacionamento de um veículo.
 *
 * @param matricula A matrícula do veículo.
 */
void verhistoricoveiculo(char *matricula) {
    bubble_sort(vetor, num_parques);
    if (validarMatricula(matricula)) {
        printf("%s: invalid licence plate.\n", matricula);
        return;
    }
    if (!veiculo_entrou(head_entradas, matricula) && 
    !veiculo_saiu(head_saidas, matricula)) {
        printf("%s: no entries found in any parking.\n", matricula);
        return;
    }
    imprimirHistoricoVeiculo(matricula, vetor, num_parques, head_entradas, head_saidas);
}

/**
 * @brief Imprime as entradas do veículo com a matrícula e o nome do parque especificados.
 *
 * @param matricula A matrícula do veículo.
 * @param nome_vetor O nome do parque.
 * @param head_entradas A cabeça da lista de entradas.
 */
void imprimirentradadoveiculo(char *matricula, char *nome_vetor,
  ListaEntradas *head_entradas) {
    ListaEntradas *current1 = head_entradas;
    while (current1 != NULL) {
        if (strcmp(current1->entrada->matricula, matricula) == 0 &&
            strcmp(current1->entrada->nome, nome_vetor) == 0) {
            printf("%s %02d-%02d-%04d %02d:%02d\n", current1->entrada->nome,
             current1->entrada->dia, current1->entrada->mes,
              current1->entrada->ano, current1->entrada->hora, 
              current1->entrada->minuto);
        }
        current1 = current1->next;
    }
}

/**
 * @brief Imprime o histórico de estacionamento de um veículo.
 *
 * @param matricula A matrícula do veículo.
 * @param vetor Um vetor de nomes de parques.
 * @param num_parques O número de parques no vetor.
 * @param head_entradas A cabeça da lista de entradas.
 * @param head_saidas A cabeça da lista de saídas.
 */
void imprimirHistoricoVeiculo(char *matricula, char **vetor, int num_parques, 
          ListaEntradas *head_entradas,
                              ListaSaidas *head_saidas) {
    ListaSaidas *head_nova = inverterLista(head_saidas);
    ListaSaidas *current = head_nova;

    for (int i = 0; i < num_parques; i++) {
        current = head_nova;
        while (current != NULL) {
            if (strcmp(current->saida->matricula, matricula) == 0 &&
                strcmp(current->saida->nome, vetor[i]) == 0) {
                printf("%s %02d-%02d-%04d %02d:%02d %02d-%02d-%04d %02d:%02d\n", 
                current->saida->nome, current->saida->dia_e, 
                current->saida->mes_e, current->saida->ano_e, 
                current->saida->hora_e, current->saida->minuto_e, 
                current->saida->dia_s, current->saida->mes_s, 
                current->saida->ano_s, current->saida->hora_s, 
                current->saida->minuto_s);
            }
            current = current->next;
        }
        imprimirentradadoveiculo(matricula, vetor[i], head_entradas);
    }
    head_saidas = inverterLista(head_nova);
}

// Caso f 


/**
 * @brief Função para processar uma linha de entrada e calcular a faturação 
 * diária ou total.
 * 
 * Esta função analisa a linha de entrada fornecida e calcula 
 * a faturação diária ou total, dependendo dos dados fornecidos.
 * 
 * @param linha A linha de entrada contendo informações sobre a faturação.
 */
void casof(char *linha) {
    char c; 
    char buffer[BUFSIZ]; 
    Faturacao* fatura = malloc(sizeof(Faturacao));
    
    // Verifica se o formato da linha corresponde ao padrão com nome e data completa
    if(sscanf(linha, "%c \"%[^\"]\" %d-%d-%d",  &c, buffer ,&fatura->dia, 
    &fatura->mes, &fatura->ano) == 5) {
        fatura->nome = memoria(buffer); ///< Atribui o nome da fatura.
        removerAspas(fatura->nome); ///< Remove as aspas do nome, se presentes
        faturacaodiaria(fatura); ///< Calcula a faturação diária.
    }
    // Verifica se o formato da linha corresponde ao padrão com nome e data
    else if(sscanf(linha, "%c %s %d-%d-%d",  &c, buffer ,&fatura->dia, 
    &fatura->mes, &fatura->ano) == 5) {
        fatura->nome = memoria(buffer); ///< Atribui o nome da fatura.
        faturacaodiaria(fatura); ///< Calcula a faturação diária.
    }
    // Verifica se o formato da linha corresponde ao padrão com apenas o nome 
    else if (sscanf(linha, "%c \"%[^\"]\" ",  &c, buffer) == 2) {
        fatura->nome = memoria(buffer); ///< Atribui o nome da fatura.
        removerAspas(fatura->nome); ///< Remove as aspas do nome, se presentes
        faturacaototal(fatura); ///< Calcula a faturação total.
    }
    // Verifica se o formato da linha corresponde ao padrão com apenas o nome 
    else if (sscanf(linha, "%c %s",  &c, buffer) == 2) {
        fatura->nome = memoria(buffer); ///< Atribui o nome da fatura.
        faturacaototal(fatura); ///< Calcula a faturação total.
    }
}


/**
 * @brief Calcula a faturação diária para um determinado parque de estacionamento.
 * 
 * Esta função verifica se o parque de estacionamento existe e se a data fornecida é válida.
 * Em seguida, imprime as informações de saída para o parque de estacionamento na data especificada.
 * 
 * @param faturacao Um ponteiro para a estrutura Faturacao contendo as informações sobre a faturação.
 */
void faturacaodiaria(Faturacao* faturacao) {
    ListaSaidas* head_nova = inverterLista(head_saidas); ///< Inverte a lista de saídas para facilitar a busca.
    ListaSaidas* current1 = head_nova; ///< Ponteiro para percorrer a lista de saídas.

    // Verifica se o parque de estacionamento existe na lista de parques.
    if (!parque_existe(head_parques, faturacao->nome)) {
        printf("%s: no such parking.\n", faturacao->nome);
        return;
    }

    // Verifica se a data fornecida é válida.
    if (ehSaidaMaisRecente(head_saidas, faturacao->dia, faturacao->mes, faturacao->ano, 0 ,0) || 
        ehMaisRecente_Entrada(head_entradas, faturacao->dia, faturacao->mes, faturacao->ano, 0 ,0)) {
        printf("invalid date.\n");
    }

    // Itera sobre a lista de saídas para encontrar as correspondentes à data fornecida e ao parque de estacionamento.
    while (current1 != NULL) {
        if (strcmp(current1->saida->nome, faturacao->nome) == 0) {
            if ((current1->saida->dia_s == faturacao->dia) && 
                (current1->saida->mes_s == faturacao->mes) && 
                (current1->saida->ano_s == faturacao->ano)) {
                // Imprime as informações da saída.
                printf("%s %02d:%02d %0.2f\n", current1->saida->matricula, 
                       current1->saida->hora_s, current1->saida->minuto_s, 
                       current1->saida->pagamento);
            }
        }
        current1 = current1->next;
    }

    // Reverte a lista de saídas de volta à sua ordem original.
    head_saidas = inverterLista(head_nova);

    // Libera a memória alocada para o nome e a estrutura de faturação.
    free(faturacao->nome);
    free(faturacao);
}


/**
 * @brief Atualiza a data de faturação e imprime a faturação final.
 * 
 * @param faturacao Um ponteiro para a estrutura de dados Faturacao que contém informações sobre a data de faturação.
 * @param valor O valor total da faturação a ser impresso.
 */
void atualizar_e_imprimir_faturacao(Faturacao *faturacao, float valor) {
    // Imprime a faturação final
    printf("%02d-%02d-%04d %0.2f\n", faturacao->dia, faturacao->mes, 
    faturacao->ano, valor);

    // Se o parque não foi encontrado, imprime uma mensagem de erro
    if (!parque_existe(head_parques, faturacao->nome)) {
        printf("%s: no such parking.\n", faturacao->nome);
        return;
    }
}



/**
 * @brief Atualiza a estrutura de dados Faturacao com a data especificada.
 * 
 * @param faturacao Ponteiro para a estrutura de dados Faturacao a ser atualizada.
 * @param dia Dia a ser definido.
 * @param mes Mês a ser definido.
 * @param ano Ano a ser definido.
 */
void atualizar_data_faturacao(Faturacao* faturacao, int dia, int mes, int ano) {
    faturacao->dia = dia;
    faturacao->mes = mes;
    faturacao->ano = ano;
}




/**
 * @brief Calcula o valor total da faturação para um determinado parque de 
 * estacionamento em uma determinada data.
 * 
 * @param faturacao Ponteiro para a estrutura de dados Faturacao.
 */
void faturacaototal(Faturacao* faturacao) {
    float valor = 0.0;
    ListaSaidas* head_nova = inverterLista(head_saidas); 
    ListaSaidas* current = head_nova; 
    atualizar_data_faturacao(faturacao, 0, 0, 0);
    while (current != NULL) {
        if (strcmp(current->saida->nome, faturacao->nome) == 0) { 
            // Se o dia for igual incrementa o valor diario
            if ((faturacao->dia == current->saida->dia_s) && 
                (faturacao->mes == current->saida->mes_s) &&
                (faturacao->ano == current->saida->ano_s)) {
                valor += current->saida->pagamento;
            // Se for a primeira saida do dia atualiza o valor
            } else if (faturacao->dia == 0) {
                atualizar_data_faturacao(faturacao, current->saida->dia_s, 
                        current->saida->mes_s, current->saida->ano_s);
                valor = current->saida->pagamento;
            } else {
                // Se o dia for diferente imprime o valor do dia anterior
                atualizar_e_imprimir_faturacao(faturacao, valor);
                atualizar_data_faturacao(faturacao, current->saida->dia_s, 
                                         current->saida->mes_s, 
                                         current->saida->ano_s);
                valor = current->saida->pagamento;
            }
        }
        current = current->next;
    }
    atualizar_e_imprimir_faturacao(faturacao, valor);
    head_saidas = inverterLista(head_nova);
    free(faturacao->nome);
    free(faturacao);
}



/**
 * Calcula o número de dias entre duas datas.
 *
 * Esta função calcula o número de dias entre a data de início (dia_s, mes_s, ano_s)
 * e a data de término (dia_e, mes_e, ano_e) fornecidas na estrutura Saida.
 *
 * @param saida Ponteiro para a estrutura Saida contendo as datas de início e término.
 * @return O número de dias entre as datas de início e término.
 */
int calcula_dias(Saida *saida) {
    int dias_inc = 0; // Variável para armazenar o contador de dias incrementados
    
    // Loop até que a data de término seja alcançada
    while (saida->dia_s != saida->dia_e || saida->mes_e != saida->mes_s ||
     saida->ano_e != saida->ano_s) {
        saida->dia_e++; // Incrementa o dia de término
        
        // Verifica se o dia de término excede o máximo de dias do mês
        if (saida->dia_e > diames(saida->mes_e)) {
            saida->dia_e = 1; 
            saida->mes_e++;   
            
            // Verifica se o mês de término excede 12 (Dezembro)
            if (saida->mes_e > 12) {
                saida->mes_e = 1; 
                saida->ano_e++;  
            }
        }
        dias_inc++; // Incrementa o contador de dias
    }
    return dias_inc; // Retorna o total de dias
}

/**
 * @brief Calcula a diferença em minutos entre duas horas.
 * 
 * @param saida Ponteiro para a estrutura de dados contendo informações sobre a saída.
 * @return A diferença em minutos entre a hora de saída e a hora de entrada.
 */
int diferencaMinutos(Saida* saida) {
    int h_recente =  saida->hora_s;
    int h_antiga = saida->hora_e;
    int m_antiga = saida->minuto_e;
    int m_recente = saida->minuto_s;
    int a = saida->ano_e;
    int d = saida->dia_e;
    int m = saida->mes_e;
    int dias; // Calcula os dias entre as duas datas
    dias =  calcula_dias(saida);
    saida->ano_e = a;
    saida->mes_e = m;
    saida->dia_e = d;
    // Calcula a diferença em minutos
    int minutos_antiga = h_antiga * 60 + m_antiga;
    int minutos_recente = h_recente * 60 + m_recente;
    int diferenca_minutos = (dias * 24 * 60) + 
    (minutos_recente - minutos_antiga);
    return diferenca_minutos;
}



// Caso r

/**
  *      @brief Remove um parque especificado com base no nome fornecido na linha de entrada.
 * 
 * Esta função analisa a linha de entrada fornecida para determinar o nome do parque a ser removido.
 * Se o nome do parque for fornecido entre aspas, as aspas são removidas antes de chamar a função
 * de remoção do parque. Se o nome do parque for fornecido sem aspas, a função de remoção do parque
 * é chamada diretamente.
 * 
 * @param linha A linha de entrada contendo informações sobre o parque a ser removido.
 */
void casor(char *linha) {
    char c; 
    char buffer[BUFSIZ]; 
    char *nome; 

    // Verifica se o nome do parque está entre aspas
    if (sscanf(linha, "%c \"%[^\"]\" ",&c, buffer) == 2) {
        nome = memoria(buffer); ///< Aloca memória para o nome do parque.
        
        // Remove as aspas do nome, se presentes
        removerAspas(nome);
        
        retiraparque(nome);
        free(nome); ///< Remove o parque .
    } 
    // Se o nome do parque não estiver entre aspas
    else if (sscanf(linha, "%c %s",&c, buffer) == 2) {
        nome = memoria(buffer);
        retiraparque(nome);
        free(nome);
         ///< Remove o parque 
    }
}

/**
 * @brief Remove um parque específico e suas entradas e saídas associadas.
 * 
 * Esta função verifica se o parque especificado existe na lista de parques.
 * Se existir, remove o parque, juntamente com todas as suas entradas e saídas associadas.
 * Além disso, atualiza o vetor de parques e imprime o vetor ordenado após a remoção.
 * 
 * @param nome O nome do parque a ser removido.
  */
void retiraparque(char *nome) {
    // Verifica se a lista de parques está vazia
    if (head_parques == NULL) {
        return;
    }
   
    // Verifica se o parque especificado existe na lista de parques
    if (!parque_existe(head_parques, nome)) {
        printf("%s: no such parking.\n", nome);
        return;
    }

    // Remove todas as entradas e saidas associadas ao parque
    apagadasEntradas(nome);
    apagadasSaidas(nome);
    apagadosParques(nome);
    removeElemento(vetor, &num_parques, nome);
    // Imprime os parques ordenados após a remoção
    imprimirVetorordenado(vetor, num_parques);
}

/**
 * @brief Remove uma entrada de veículo associada a um determinado nome.
 *
 * Esta função percorre a lista de entradas e remove a entrada cujo nome corresponde ao especificado.
 *
 * @param nome O nome da entrada a ser removida.
 */
void apagaumaentrada(char* nome) {
    ListaEntradas* current = head_entradas;
    ListaEntradas* prev = NULL;
    
    // Percorre a lista até encontrar a entrada a ser removida
    while (current != NULL) {
        if (strcmp(current->entrada->nome, nome) == 0) {
            if (current == head_entradas) {
                head_entradas = current->next;
            } else {
                prev->next = current->next;
            }
            free(current->entrada->nome);
            free(current->entrada);
                                              // Libera a memória alocada para o nó removido
            free(current);
            break; // Sai do loop após a remoção
        }
      
        prev = current;
        current = current->next;
    }
}


/**
 * @brief Apaga todas as entradas com um determinado nome.
 * 
 * Esta função percorre a lista de entradas e remove todas as entradas com o nome especificado.
 * 
 * @param nome O nome das entradas a serem apagadas.
 */
void apagadasEntradas(char* nome) {
    int num = 0; /**< Inicializa num para contar ocorrências */
    int i = 0;
    ListaEntradas *current = head_entradas; 

    // Conta as ocorrências
    while (current != NULL) {
        if (strcmp(current->entrada->nome, nome) == 0) {
            num++;
        }
        current = current->next; /**< Move para o próximo nó */
    }

    // Deleta as ocorrências uma a uma
    while (i < num) { 
        apagaumaentrada(nome);
        i++;
    }
}


/**
 * @brief Remove todos os parques com um nome específico da lista.
 * 
 * Esta função percorre a lista de parques e remove todos os parques com o nome especificado.
 * 
 * @param nome O nome dos parques a serem removidos.
 */
void apagadosParques(char* nome) {
    ListaParques* current = head_parques; 
    ListaParques* prev = NULL; 

    // Percorre a lista de parques
    while (current != NULL) {
        // Verifica se o nome do parque atual é igual ao nome especificado
        if (strcmp(current->parque->nome, nome) == 0) {
        
            if (current == head_parques) {
                head_parques = current->next;
            } else {
                prev->next = current->next; 
            }
            free(current->parque->nome);
            free(current->parque);
            // Libera a memória alocada para o nó removido
            free(current);
            return; 
        }

        // Move para o próximo nó
        prev = current;
        current = current->next;
    }
}


/**
 * @brief Apaga uma saída da lista de saídas com o nome especificado.
 *
 * @param nome O nome da saída a ser apagada.
 */
void apagaumasaida(char *nome) {
    ListaSaidas *current = head_saidas;
    ListaSaidas *prev = NULL;

    // Percorre a lista de saídas
    while (current != NULL) {
        // Verifica se o nome da saída atual corresponde ao nome especificado
        if (strcmp(current->saida->nome, nome) == 0) {
            // Atualiza os ponteiros para remover o nó da lista
            if (current == head_saidas) {
                head_saidas = current->next;
            } else {
                prev->next = current->next;
            }
            free(current->saida->nome);
            free(current->saida);
            // Libera a memória alocada para o nó da lista
            free(current);

            break; // Sai do loop após a remoção da saída desejada
        }
        prev = current;
        current = current->next;
    }
}

/**
 * @brief Apaga todas as saídas com o nome especificado da lista de saídas.
 *
 * @param nome O nome das saídas a serem apagadas.
 */
void apagadasSaidas(char *nome) {
    int num = 0; // Inicializa num para contar as ocorrências
    int i = 0;
    ListaSaidas *current = head_saidas;

    // Conta as ocorrências
    while (current != NULL) {
        if (strcmp(current->saida->nome, nome) == 0) {
            num++;
        }
        current = current->next;
    }

    // Apaga as ocorrências
    while (i < num) {
        apagaumasaida(nome);
        i++;
    }
}


// Funções Gerais
/**
 * @brief Verifica se uma matrícula está presente nas entradas do parque.
 * Esta função percorre a lista de entradas do parque e verifica se a matrícula
 * do veículo corresponde a alguma entrada atual.
 * @param matricula A matrícula a ser verificada.
 * @return 1 se a matrícula está presente, 0 caso contrário.
 */
int veiculo_entrou(ListaEntradas *head, char *matricula) {
    ListaEntradas *current = head;
    while (current != NULL) {
        if (strcmp(current->entrada->matricula, matricula) == 0) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

/**
 * @brief Verifica se um veículo já saiu do parque com base na sua matrícula.
 * 
 * Esta função percorre a lista de saídas do parque e verifica se a matrícula
 * do veículo corresponde a alguma saída registrada.
 * 
 * @param matricula A matrícula do veículo a ser verificada.
 * @return 1 se o veículo já saiu do parque, 0 caso contrário.
 */
int veiculo_saiu(ListaSaidas *head, char *matricula) {
    ListaSaidas *current = head;
    while (current != NULL) {
        if (strcmp(current->saida->matricula, matricula) == 0) {
            return 1; // Veículo encontrado
        }
        current = current->next;
    }
    return 0; // Veículo não encontrado
}


/**
 * @brief Verifica se a data e hora fornecidas são mais recentes do que o primeiro registro de entrada na lista de entradas.
 *
 * @param head Ponteiro para o primeiro elemento da lista de entradas.
 * @param dia O dia da data a ser verificada.
 * @param mes O mês da data a ser verificada.
 * @param ano O ano da data a ser verificada.
 * @param hora A hora do horário a ser verificado.
 * @param minuto O minuto do horário a ser verificado.
 * @return Retorna 1 se a data e hora fornecidas forem mais recentes do que o primeiro registro de entrada na lista, caso contrário, retorna 0.
 */
int ehMaisRecente_Entrada(ListaEntradas *head, int dia, int mes, int ano, 
                                int hora, int minuto) {
    ListaEntradas *current = head;

    // Verifica se a lista de entradas está vazia
    if (current == NULL)
        return 1; // Se estiver vazia, a data e hora fornecidas são consideradas mais recentes

    // Chama a função auxiliar para comparar as datas e horas
    return (!dataEHoraMaisRecente(ano, mes, dia, hora, minuto,
                                 current->entrada->ano, current->entrada->mes,
                                 current->entrada->dia, current->entrada->hora,
                                 current->entrada->minuto));
}

/**
 * @brief Verifica se a data e hora fornecidas são mais recentes do que a primeira saída na lista.
 *
 * Esta função compara a data e hora fornecidas com a primeira saída na lista encadeada de saídas.
 * Se a data e hora fornecidas forem mais recentes do que a primeira saída na lista, a função retorna 1.
 * Caso contrário, retorna 0.
 *
 * @param head Ponteiro para o primeiro elemento da lista de saídas.
 * @param dia O dia da data a ser verificada.
 * @param mes O mês da data a ser verificada.
 * @param ano O ano da data a ser verificada.
 * @param hora A hora do horário a ser verificado.
 * @param minuto O minuto do horário a ser verificado.
 * @return Retorna 1 se a data e hora fornecidas forem mais recentes do que a primeira saída na lista, caso contrário, retorna 0.
 */
int ehSaidaMaisRecente(ListaSaidas *head, int dia, int mes, int ano,
           int hora, int minuto) {
    ListaSaidas *current = head;
    
    // Verifica se a lista de saídas está vazia
    if (current == NULL)
        return 1;
    
    // Chama a função auxiliar para comparar as datas e horas
    return (!dataEHoraMaisRecente(ano, mes, dia, hora, minuto,
                                 current->saida->ano_s, current->saida->mes_s,
                                 current->saida->dia_s, current->saida->hora_s,
                                 current->saida->minuto_s));
}




/**
 * @brief Aloca memória dinamicamente para armazenar uma string.
 * 
 * Esta função aloca memória para uma nova string, copiando o conteúdo
 * da string fornecida para a memória alocada.
 * 
 * @param buffer A string a ser copiada para a memória alocada.
 * @return Um ponteiro para a nova string alocada dinamicamente.
 */
char* memoria(char buffer[BUFSIZ]) {
    char *nome = (char*)malloc(sizeof(char) * (strlen(buffer) + 1));
    strcpy(nome, buffer);
    return nome;
}

/**
 * @brief Verifica se um parque com o nome especificado existe na lista de parques.
 * 
 * @param head A cabeça da lista de parques.
 * @param nome O nome do parque a ser verificado.
 * @return 1 se o parque existe na lista, 0 caso contrário.
 */
int parque_existe(ListaParques *head, char *nome) {
    ListaParques *current = head;
    while (current != NULL) {
        if (strcmp(current->parque->nome, nome) == 0) {
            return 1; // Parque encontrado
        }
        current = current->next;
    }
    return 0; // Parque não encontrado
}

/**
 * @brief Verifica se uma determinada matrícula e nome estão presentes no parque.
 * 
 * @param matricula A matrícula a ser verificada.
 * @param nome O nome a ser verificado.
 * @return 1 se a matrícula e o nome estiverem presentes no parque, 0 caso contrário.
 */
int veiculo_existe_no_parque(ListaEntradas *head, char *matricula, char *nome) {
    ListaEntradas *current = head; // Inicia a partir da cabeça da lista de entradas
    while (current != NULL) { // Percorre a lista de entradas
        // Verifica se a matrícula e o nome correspondem aos da entrada atual
        if (strcmp(current->entrada->matricula, matricula) == 0 
        && strcmp(current->entrada->nome, nome) == 0) {
            return 1; 
        }
        current = current->next;
    }
    return 0; 
}

