// ANGELO RESENDE DA SILVA, 25.1.4013
// IVES OLIVEIRA 21.2.4184

#include <stdio.h>
#include "formula.h"

void executaTP();

int main() {
    executaTP();

    return 0;
}

void executaTP() {
    int n, m;

    /* Lê número de variáveis e número de cláusulas */
    scanf("%d %d", &n, &m);

    /* Cria estrutura da fórmula */
    Formula *formula = criaFormula(n, m);

    /* Lê todas as cláusulas */
    for (int i = 0; i < formula->numClau; i++) {
        adicionaClausula(formula);
    }

    /* Imprime a fórmula formatada */
    imprimeFormula(formula);

    /* Resolve (recursivo) e imprime a valoração ou insatisfatibilidade */
    solucaoEImprime(formula);

    /* Libera memória */
    destroiFormula(formula);
}