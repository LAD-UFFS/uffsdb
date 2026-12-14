#include <stdio.h>

#include "date.h"

/*
    Ideia geral: conto quantos dias tem desde 0001-01-01 ate a data, e depois
    subtraio quantos dias tem de 0001-01-01 ate 2000-01-01. O resultado e
    quantos dias a data esta antes ou depois de 2000-01-01.

    Nao usamos time_t nem mktime porque eles dependem de fuso horario
    e nao funcionam bem com anos muito antigos.
*/

#define DIAS_ATE_2000 730119  // dias de 0001-01-01 ate 2000-01-01

static int anoBissexto(int ano) {
    // divisivel por 4, menos os seculos que nao sao divisiveis por 400 (1900 nao e, 2000 e)
    return (ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0;
}

static int diasDoMes(int ano, int mes) {
    int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (mes == 2 && anoBissexto(ano))
        return 29;
    return dias[mes - 1];
}

// quantos dias tem de 0001-01-01 ate o primeiro dia do ano
static int diasAntesDoAno(int ano) {
    int anosCompletos = ano - 1;
    int bissextos = anosCompletos / 4 - anosCompletos / 100 + anosCompletos / 400;

    return anosCompletos * 365 + bissextos;
}

// le 'quantidade' digitos do texto e devolve o numero, ou -1 se tiver algo que nao e digito
static int lerNumero(const char *texto, int quantidade) {
    int i, numero = 0;

    for (i = 0; i < quantidade; i++) {
        if (texto[i] < '0' || texto[i] > '9')
            return -1;
        numero = numero * 10 + (texto[i] - '0');
    }
    return numero;
}

int parseDate(const char *texto, int32_t *dias) {
    int i, ano, mes, dia, total;

    if (texto == NULL || dias == NULL)
        return DATA_ERRO_FORMATO;

    // tem que ter exatamente 10 caracteres (cuidado pra nao ler depois do '\0')
    for (i = 0; i < TAM_TEXTO_DATA; i++) {
        if (texto[i] == '\0')
            return DATA_ERRO_FORMATO;
    }
    if (texto[TAM_TEXTO_DATA] != '\0')
        return DATA_ERRO_FORMATO;

    // YYYY-MM-DD: hifen nas posicoes 4 e 7 (contando do zero)
    if (texto[4] != '-' || texto[7] != '-')
        return DATA_ERRO_FORMATO;

    ano = lerNumero(texto, 4);
    mes = lerNumero(texto + 5, 2);
    dia = lerNumero(texto + 8, 2);
    if (ano == -1 || mes == -1 || dia == -1)
        return DATA_ERRO_FORMATO;

    if (ano == 0)  // nao existe ano zero
        return DATA_ERRO_INTERVALO;
    if (mes < 1 || mes > 12)
        return DATA_ERRO_CALENDARIO;
    if (dia < 1 || dia > diasDoMes(ano, mes))
        return DATA_ERRO_CALENDARIO;

    // soma os dias dos anos anteriores, dos meses anteriores e do proprio mes
    total = diasAntesDoAno(ano);
    for (i = 1; i < mes; i++)
        total += diasDoMes(ano, i);
    total += dia - 1;

    *dias = total - DIAS_ATE_2000;
    return DATA_OK;
}

int formatDate(int32_t dias, char *saida, size_t tamSaida) {
    int ano, mes, resto;

    if (saida == NULL || tamSaida < TAM_TEXTO_DATA + 1)
        return DATA_ERRO_BUFFER;
    if (dias < MENOR_DATA || dias > MAIOR_DATA)
        return DATA_ERRO_INTERVALO;

    // volta a contar a partir de 0001-01-01
    resto = dias + DIAS_ATE_2000;

    // chuta um ano um pouco antes do certo (dividindo por 366) e vai avancando
    ano = resto / 366 + 1;
    while (diasAntesDoAno(ano + 1) <= resto)
        ano++;
    resto -= diasAntesDoAno(ano);

    // agora resto e o dia dentro do ano (0 = 1 de janeiro), entao tiro mes por mes
    mes = 1;
    while (resto >= diasDoMes(ano, mes)) {
        resto -= diasDoMes(ano, mes);
        mes++;
    }

    snprintf(saida, tamSaida, "%04d-%02d-%02d", ano, mes, resto + 1);
    return DATA_OK;
}
