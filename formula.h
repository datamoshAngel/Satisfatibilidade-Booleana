#ifndef FORMULA_H
#define FORMULA_H

#define MAX_TAM 26

typedef struct {
    int clausula[3];
} Clausula; 

typedef struct {
    int numVar; // Número de variáveis
    int numClau; // Número de cláusulas
    Clausula *formulaCompleta; // Vetor de m Clausulas
    int *valoracao; // Vetor de tamanho numVar+1
    int proxLivre; // Próxima posição disponível no vetor de Clausulas
} Formula;

/*

------------------ Protótipos -------------------


*/ 

Formula* criaFormula(int n, int m); // I
void destroiFormula(Formula* f); // I
void adicionaClausula(Formula* f); // A
void imprimeFormula(Formula *f); // A
int solucaoFormula(Formula *f, int varAtual); // A
int solucaoEImprime(Formula *f);

#endif