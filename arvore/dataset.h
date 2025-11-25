/*
 * dataset.h
 *
 *  Created on: 25 de nov. de 2025
 *      Author: vn092
 */

#ifndef DATASET_H_
#define DATASET_H_

typedef struct {
    double **dadosEntradaMatriz;   // matriz n x d
    double *dadosReaisSaida;    // vetor alvo
    int qtdRegistros;        // número de linhas
    int qtdColunasEntrada;        // número de features
} Dataset;

Dataset loadCSV(const char *filename, int d, int temCabecalho);

#endif /* DATASET_H_ */
