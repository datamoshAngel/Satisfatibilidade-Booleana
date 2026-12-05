#include <stdio.h>
#include <stdlib.h>
#include "formula.h"

// Cria a formula
Formula* criaFormula(int n, int m) {
    /* Verificação inicial dos parâmetros:
       - n deve ser maior que 0 e não ultrapassar MAX_TAM
       - m não pode ser negativo */
    if (n <= 0 || n > MAX_TAM || m < 0) {
        return NULL; // Parâmetros inválidos
    }

    // Alocando memória para Formula
    Formula *f = (Formula*) malloc(sizeof(Formula));
    /* verifica falha de alocação */
    if (!f) {
        printf("Erro ao alocar memória!\n");
        return NULL;
    }

    /* Inicializa os campos básicos:
       - número de variáveis
       - número de cláusulas
       - próxima posição livre para inserção (usada por adicionaClausula) */
    f->numVar = n;
    f->numClau = m;
    f->proxLivre = 0;

    /* Se existir pelo menos uma cláusula, aloca o vetor de cláusulas */
    if (m > 0) {
        // Alocando memória para Clausula
        f->formulaCompleta = (Clausula*) malloc(sizeof(Clausula) * m);

        /* Se existir pelo menos uma cláusula, aloca o vetor de cláusulas */
        if (!f->formulaCompleta) {
            free(f);
            return NULL;
        }

        /* Inicializa todas as cláusulas com zeros*/
        for (int i = 0; i < f->numClau; i++) {
            f->formulaCompleta[i].clausula[0] = 0;
            f->formulaCompleta[i].clausula[1] = 0;
            f->formulaCompleta[i].clausula[2] = 0;
        }
    } else {
        /* Se m == 0, não alocamos o vetor */
        f->formulaCompleta = NULL;
    }

    /* Aloca o vetor de valoração.
       O tamanho é n+1 porque indexamos variáveis de 1 até n.
       Índice 0 é ignorado para facilitar mapeamento 1->'a', 2->'b', 3->'c' */
    f->valoracao = (int*) malloc(sizeof(int) * (n+1));

    if (!f->valoracao) {
        /* Se falhou, liberar o vetor de cláusulas (se existir) */
        if (f->formulaCompleta) {
            free(f->formulaCompleta);
        }

        /* Libera a própria estrutura fórmula*/
        free(f);

        printf("Erro ao alocar memória!\n");

        return NULL;
    }

    // Inicializando valoracao com -1 (nenhum valor atribuído)
    for (int i = 0; i <= n; i++) {
        f->valoracao[i] = -1;
    }

    /* Retorna formula*/
    return f;
}

// Destroi a formula
void destroiFormula(Formula* f) {
    /* Verifica se o ponteiro é nulo — se for, nada precisa ser destruído */
    if (!f) {
        return;
    }

    /* Libera o vetor de cláusulas, caso tenha sido alocado */
    if (f->formulaCompleta) {
        free(f->formulaCompleta);
    }

    /* Libera o vetor de valoração, se tiver sido alocado */
    if (f->valoracao) {
        free(f->valoracao);
    }

    /* Libera a própria estrutura Formula */
    free(f);
}

// Adiciona a formula a clausula
void adicionaClausula(Formula* f) {
    /* Se o ponteiro é nulo, não há fórmula válida*/
    if (!f) {
        return;
    }

    /* idx representa a posição onde a nova cláusula será armazenada */
    int idx = f->proxLivre;

    /* Verifica se o índice está dentro dos limites válidos:
       - não pode ser negativo
       - não pode ultrapassar o número total de cláusulas reservadas */
    if (idx < 0 || idx >= f->numClau) {
        return; // Índice inválido
    }

    /* Atualiza proxLivre para apontar para a próxima posição ainda não preenchida */
    f->proxLivre++;

    /* Variáveis para receber os três literais da entrada */
    int a, b, c;
    scanf("%d %d %d", &a, &b, &c);

    /* Armazena os literais lidos dentro da cláusula correspondente */
    f->formulaCompleta[idx].clausula[0] = a;
    f->formulaCompleta[idx].clausula[1] = b;
    f->formulaCompleta[idx].clausula[2] = c;
}

// Imprime a formula
void imprimeFormula(Formula *f) {
    /* Se o ponteiro for nulo, não há fórmula para imprimir */
    if (!f) {
        return;
    }

    printf("Formula:\n");

    /* Percorre todas as cláusulas armazenadas */
    for (int i = 0; i < f->numClau; i++) {
        /* Abre parênteses da cláusula */
        printf("(");

        /* Cada cláusula contém exatamente 3 literais */
        for (int j = 0; j < 3; j++) {
            /* Obtém o literal (positivo ou negativo) da posição j */
            int clau = f->formulaCompleta[i].clausula[j];

            /* Extrai o índice da variável correspondente (1, 2, 3, ...) */
            int var = abs(clau);

            /* Se o literal for negativo, significa ¬variável */
            if (clau < 0) {
                printf("¬%c", 'a' + var - 1);
            } else {
                /* literal positivo → imprime apenas a variável */
                printf("%c", 'a' + var - 1);
            }

            /* imprime o símbolo "∨" entre os literais, exceto após o último */
            if (j < 2) {
                printf(" ∨ ");
            }
        }

        /* Fecha parênteses da cláusula */
        printf(")");

        /* Imprime " ∧ " entre as cláusulas, exceto após a última */
        if (i < f->numClau - 1) {
            printf(" ∧ ");
        }
    }
    printf("\n");
}

/* Verifica se, com as atribuições atuais em f->valoracao,
 * existe alguma cláusula que já está definitivamente falsa.
 * Retorna 1 se a fórmula ainda pode ser satisfeita,
 * retorna 0 se alguma cláusula já está impossibilitada => poda.
 */
static int checaParcial(const Formula *f) {
    /* percorre cada cláusula da fórmula */
    for (int i = 0; i < f->numClau; ++i) {
        /* indica se já encontramos um literal verdadeiro nessa cláusula */
        int haVerdadeiro = 0;

        /* indica se existe literal cuja variável ainda não foi atribuída */
        int haIndefinido = 0;

        /* percorre os 3 literais da cláusula i */
        for (int j = 0; j < 3; ++j) {
            /* obtém o literal (positivo ou negativo) */
            int literal = f->formulaCompleta[i].clausula[j];

            /* extrai índice da variável */
            int variavel = abs(literal);

            /* -1 indefinido, 1 verdadeiro, 0 falso */
            int valorVar = f->valoracao[variavel]; 

            /* se a variável ainda não recebeu valor (-1),
               significa que a cláusula ainda pode, ser satisfeita */
            if (valorVar == -1) {
                haIndefinido = 1; /* marcamos que existe indefinido */
            } else {
                /* aqui guardaremos se este literal é verdadeiro ou falso */
                int literalVerdadeiro;

                /* caso literal > 0, é variável normal (ex: 'a') */
                if (literal > 0) {
                    /* literal normal é verdadeiro quando valorVar == 1 */
                    if (valorVar == 1) {
                        literalVerdadeiro = 1;
                    } else {
                        literalVerdadeiro = 0;
                    }
                } else {  
                /* caso literal < 0, é variável negada (ex: ¬a) */

                    /* literal negado é verdadeiro quando valorVar == 0 */
                    if (valorVar == 0) {
                        literalVerdadeiro = 1;
                    } else {
                        literalVerdadeiro = 0;
                    }
                }

                /* se o literal é verdadeiro, então a cláusula já está satisfeita */
                if (literalVerdadeiro) {
                    /* marca cláusula como satisfeita */
                    haVerdadeiro = 1;
                    /* pode parar de analisar os outros literais dessa cláusula */
                    break;
                }
            }
        }

        /* Se essa cláusula não tem literal verdadeiro e não tem literal indefinido,
           então ela está definitivamente falsa => poda */
        if (!haVerdadeiro && !haIndefinido) {
            return 0;
        }
    }

    /* se nenhuma cláusula ficou definitivamente falsa,
       então a fórmula ainda pode ser satisfeita */
    return 1;
}

/* Verifica se a fórmula está completamente satisfeita com a valoração atual.
 * Aqui NÃO existe mais indefinido (-1): só é chamada quando todas as variáveis
 * já foram atribuídas. Portanto, basta checar se cada cláusula tem ao menos
 * um literal verdadeiro.
 * Retorna 1 se todas as cláusulas estão satisfeitas.
 * Retorna 0 se alguma cláusula é falsa.
 */
static int formulaTotalmenteSatisfeita(const Formula *f) {
    /* percorre cada cláusula da fórmula */
    for (int i = 0; i < f->numClau; ++i) {
        /* indica se algum literal desta cláusula já foi avaliado como verdadeiro */
        int clausulaSatisfeita = 0;

        /* percorre os 3 literais da cláusula */
        for (int j = 0; j < 3; ++j) {
            /* obtém o literal (positivo ou negativo) */
            int literal = f->formulaCompleta[i].clausula[j];

            /* índice da variável correspondente */
            int variavel = abs(literal);

            /* valor da variável: 1=true, 0=false */
            int valorVar = f->valoracao[variavel];

            /* aqui armazenaremos a avaliação booleana do literal */
            int literalVerdadeiro;

            /* caso literal > 0, literal normal, não negado */
            if (literal > 0) {  
                /* literal normal é verdadeiro se a variável vale 1 */
                if (valorVar == 1) {
                    literalVerdadeiro = 1;
                } else {
                    literalVerdadeiro = 0;
                }
            } else {
                /* caso literal < 0 → literal negado (¬variável) */
                
                /* literal negado é verdadeiro se a variável vale 0 */
                if (valorVar == 0) {
                    literalVerdadeiro = 1;
                } else {
                    literalVerdadeiro = 0;
                }
            }

            /* se encontramos um literal verdadeiro,
               então a cláusula inteira está satisfeita */
            if (literalVerdadeiro) {
                clausulaSatisfeita = 1;
                /* podemos parar de checar os outros literais desta cláusula */
                break;
            }
        }

        /* após checar os três literais:
           se nenhum literal foi verdadeiro, a cláusula é falsa,
           portanto a fórmula é insatisfatível com esta valoração completa */
        if (!clausulaSatisfeita){
            /* fórmula NÃO está totalmente satisfeita */
            return 0;
        }
    }

    /* todas as cláusulas foram satisfeitas */
    return 1;
}

/* função recursiva que tenta atribuir valores (True/False)
 * às variáveis da fórmula para satisfazê-la.
 
 * A cada chamada, atribuímos um valor à variável varAtual.
 * A ordem sempre é: tentar "verdadeiro" primeiro, depois "falso".
 
 * A cada tentativa, chamamos checaParcial() para podar ramos
 * impossíveis antes de explorar recursivamente.
 
 * Retorna 1 se encontrou uma atribuição completa que satisfaz a fórmula.
 * Retorna 0 se todas as tentativas falharam.
 */
int solucaoFormula(Formula *f, int varAtual) {
    /* Caso base:
       Se varAtual ultrapassou o número de variáveis,
       então todas já foram atribuídas.
       Agora verificamos se a fórmula está totalmente satisfeita. */
    if (varAtual > f->numVar) {
        return formulaTotalmenteSatisfeita(f);
    }

    /* PRIMEIRA TENTATIVA: atribuir True (1)*/
    f->valoracao[varAtual] = 1;

     /* Depois de atribuir True, verificamos se essa escolha mantém a fórmula possível.
       Se checaParcial retornar 1, significa que nenhuma cláusula ficou definitivamente falsa. */
    if (checaParcial(f)) {
        /* Se ainda pode dar certo, fazemos recursão para a próxima variável. */
        if (solucaoFormula(f, varAtual + 1)) {
            /* encontramos solução adiante */
            return 1;
        }
    }

    /* SEGUNDA TENTATIVA: atribuir False (0)
       Caso atribuir True não leve à solução, tentamos False. */
    f->valoracao[varAtual] = 0;

    /* Novamente verificamos se manter a variável como False ainda
       deixa a fórmula possível (nenhuma cláusula falsa até agora). */
    if (checaParcial(f)) {
        /* Recursão tentando a próxima variável */
        if (solucaoFormula(f, varAtual + 1)) {
            /* solução encontrada */
            return 1;
        }
    }

    /* BACKTRACK:
       Se nem True nem False funcionaram para essa variável,
       desfazemos a atribuição e retornamos 0, indicando fracasso
       para este ramo de execução. */
    f->valoracao[varAtual] = -1;

    /* não há solução com essa escolha para varAtual */
    return 0;
}

/* Função que inicia o processo de busca por uma valoração que satisfaça a fórmula.
 * Ela prepara a estrutura, reinicializa as variáveis como indefinidas (-1),
 * e chama o algoritmo recursivo de backtracking começando da variável 1.
 *
 * Retorna 1 se uma valoração satisfatória for encontrada.
 * Retorna 0 caso contrário.
 */
int iniciaSolucao(Formula *f) {
    /* Verificação básica: se o ponteiro é nulo*/
    if (!f) {
        return 0;
    }

    /* Inicializa todas as variáveis como "não atribuídas" (-1).
       Isso prepara o vetor valoracao para o algoritmo de backtracking.*/
    for (int i = 1; i <= f->numVar; ++i) {
        f->valoracao[i] = -1;
    }

    /* Chama o algoritmo recursivo a partir da variável 1.
       O backtracking tentará True primeiro, depois False,
       respeitando exatamente a regra definida pela professora. */
    return solucaoFormula(f, 1);
}

int solucaoEImprime(Formula *f) {
    /*Verificação básica, se o ponteiro é valido*/
    if (!f) {
        return 0;
    }

    /*Linha em branco só para formatar a saída*/
    printf("\n");

     /* chama a função inicializadora, que retorna 1 se encontrou solução,
      0 se não encontrou. */
    int achou = iniciaSolucao(f);
    
    /* se a fórmula é satisfazível, imprimimos a valoração encontrada */
    if (achou) {
        printf("Valoracao:\n");

        /* percorre todas as variáveis, da 1 até numVar,
           imprimindo o valor correspondente:
           - 1  → True
           - 0  → False */
        for (int i = 1; i <= f->numVar; ++i) {
            printf("%c = %s\n", 'a' + i - 1, (f->valoracao[i] == 1) ? "True" : "False");
        }
    } else {
        /* caso nenhuma valoração satisfaça todas as cláusulas */
        printf("Formula insatisfazivel!\n");
    }

    /* devolve o valor obtido da iniciaSolucao,
       permitindo que a função chamadora também saiba o resultado */
    return achou;
}