#pragma once

#include <stddef.h>
#include <stdint.h>

/*
    Tipo DATE (codigo 'T' no esquema)

    A data fica guardada como um int32_t com a quantidade de dias desde 2000-01-01.
    Ex: 2000-01-01 = 0, 2000-01-02 = 1, 1999-12-31 = -1.
    Assim comparar duas datas e so comparar dois inteiros.

    So aceitamos o formato YYYY-MM-DD, de 0001-01-01 ate 9999-12-31.
*/

#define TIPO_DATE 'T'
#define TAM_TEXTO_DATA 10   // "YYYY-MM-DD" sem o '\0'

#define MENOR_DATA -730119  // 0001-01-01
#define MAIOR_DATA 2921939  // 9999-12-31

// retornos do parseDate e do formatDate
#define DATA_OK               0
#define DATA_ERRO_FORMATO    -1  // nao esta no formato YYYY-MM-DD
#define DATA_ERRO_CALENDARIO -2  // mes ou dia que nao existe, tipo 2025-02-29
#define DATA_ERRO_INTERVALO  -3  // fora de 0001-01-01 ate 9999-12-31
#define DATA_ERRO_BUFFER     -4  // buffer nulo ou pequeno demais

/* ----------------------------------------------------------------------------------------------
    Objetivo:   Converte o texto de uma data (sem as aspas) para dias desde 2000-01-01.
    Parametros: Texto no formato YYYY-MM-DD, ponteiro onde vai o resultado.
    Retorno:    DATA_OK ou um dos DATA_ERRO. Se der erro, *dias nao e alterado.
   ---------------------------------------------------------------------------------------------*/
int parseDate(const char *texto, int32_t *dias);

/* ----------------------------------------------------------------------------------------------
    Objetivo:   Faz o contrario do parseDate: transforma os dias em texto YYYY-MM-DD.
    Parametros: Dias desde 2000-01-01, buffer de saida, tamanho do buffer (pelo menos 11).
    Retorno:    DATA_OK, DATA_ERRO_INTERVALO ou DATA_ERRO_BUFFER.
   ---------------------------------------------------------------------------------------------*/
int formatDate(int32_t dias, char *saida, size_t tamSaida);
