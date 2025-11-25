/*
 * dataset.c
 *
 *  Created on: 25 de nov. de 2025
 *      Author: vn092
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "dataset.h"

Dataset carregarCSV(const char *filename, int qtdColunasEntrada, int temCabecalho){
	Dataset dataset;

	//leio arquivo csv aqui ---> dados de entrada
	FILE *f = fopen(filename, "r");

	if(f == NULL){
		printf("Erro ao abrir arquivo.\n");
		exit(1);
	}

	char linha[1024];
	int totalLinha = 0;

	//contar linhas

	while(fgets(linha, sizeof(linha), f))
		totalLinha++;

	if(temCabecalho) totalLinha--;

	//guardo quantas linhas o csv tem
	dataset.qtdRegistros = totalLinha;
	//guardo quantas colunas tem o csv
	dataset.qtdColunasEntrada = qtdColunasEntrada;

	//Alocar memória
	//aloco a quantidade total de linhas
	dataset.dadosEntradaMatriz = malloc(totalLinha * sizeof(double));

	//aloco o total de colunas para cada linha
	for(int i =0; i < totalLinha; i++)
		dataset.dadosEntradaMatriz[i] = malloc(qtdColunasEntrada * sizeof(double));
	dataset.dadosReaisSaida = malloc(totalLinha * sizeof(double));

	//reposiciono o indicador de posicao para o inicio do arquivo
	rewind(f);

	//se tiver cabecalho, leio e descarto essa linha
	if(temCabecalho)
		fgets(linha, sizeof(linha), f);

	int row = 0;
	while(fgets(linha, sizeof(linha), f)){

		//pego o valor da primeira coluna da linha
		char *token = strok(linha, ",");
		for(int col = 0; col < qtdColunasEntrada; col++){

			//converto de string pra double e guardo na minha matriz
			//consumo ate a ultima virgula, pois a ultima coluna e a saida
			dataset.dadosEntradaMatriz[row][col] = atof(token);
			token = strtok(NULL, ",");
		}
		dataset.dadosReaisSaida[row] = atof(token);
		row++;
	}

}
