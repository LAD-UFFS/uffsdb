#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "date.h"

static int ehBissexto(int ano) {
    return (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
}

int parseDate(const char *str, int *out) {
    if (!str) return 0;

    // Se vier com aspas simples do WHERE (ex: '2026-12-07'), pula a primeira aspa
    int len = strlen(str);
    if (len == 12 && str[0] == '\'' && str[11] == '\'') {
        str++;
        len = 10;
    }

    if (len != 10) return 0;
    if (str[4] != '-' || str[7] != '-') return 0;

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit((unsigned char)str[i])) return 0;
    }

    int ano = 0, mes = 0, dia = 0;
    if (sscanf(str, "%4d-%2d-%2d", &ano, &mes, &dia) != 3) return 0;

    if (ano < 1 || mes < 1 || mes > 12 || dia < 1) return 0;

    int diasNoMes[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes == 2 && ehBissexto(ano)) diasNoMes[2] = 29;

    if (dia > diasNoMes[mes]) return 0;

    if (out) *out = ano * 10000 + mes * 100 + dia;
    return 1;
}

void formatDate(int dateVal, char *out) {
    int ano = dateVal / 10000;
    int mes = (dateVal / 100) % 100;
    int dia = dateVal % 100;
    sprintf(out, "%04d-%02d-%02d", ano, mes, dia);
}