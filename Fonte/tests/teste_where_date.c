// Testes das comparacoes com DATE no WHERE, sem precisar do banco.
// Pra rodar, dentro da pasta Fonte: make teste_where_date

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "../date.h"
#include "../types.h"
#include "../memoryContext.h"
#include "../sqlcommands.h"
#include "../Expressao.h"

db_connected connected;
buffer_pool bp;
buffer_manager bm;

#define QTD 5
#define ERRO -1  // WHERE rejeitado

static int testes = 0;
static int erros = 0;

// monta a lista de tokens como o parser faria (tokens separados por espaco)
static Lista *montaWhere(const char *where)
{
    char copia[200];
    snprintf(copia, sizeof(copia), "%s", where);
    Lista *l = novaLista(NULL);

    for (char *t = strtok(copia, " "); t; t = strtok(NULL, " "))
    {
        int id = OBJETO;
        if (!strcmp(t, "(")) id = ABRE_PARENT;
        else if (!strcmp(t, ")")) id = FECHA_PARENT;
        else if (!strcmp(t, "and") || !strcmp(t, "or")) id = LOGICO;
        else if (strchr("=<>!", t[0])) id = RELACIONAL;
        else if (!strcmp(t, "+") || !strcmp(t, "-")) id = SINAL;
        else if (t[0] == '\'') id = STRING;
        else if (isdigit((unsigned char)t[0])) id = VALUE_NUMBER;
        adcNodo(l, l->ult, novoTokenWhere(t, id));
    }
    return l;
}

// avalia o WHERE numa tupla; d == NULL significa data nula
static int avalia(const char *where, const char *d)
{
    tp_table esquema[QTD] = {
        {.nome = "d", .tipo = 'T'}, {.nome = "f", .tipo = 'T'},
        {.nome = "id", .tipo = 'I'}, {.nome = "n", .tipo = 'S'},
        {.nome = "x", .tipo = 'D'}};

    int32_t dias = 0, fim = 0;
    int id = 1;
    double x = 1.5;
    if (d) parseDate(d, &dias);
    parseDate("2023-06-01", &fim);

    column colunas[QTD] = {
        {.nomeCampo = "d", .tipoCampo = 'T', .valorCampo = d ? (char *)&dias : COLUNA_NULL},
        {.nomeCampo = "f", .tipoCampo = 'T', .valorCampo = (char *)&fim},
        {.nomeCampo = "id", .tipoCampo = 'I', .valorCampo = (char *)&id},
        {.nomeCampo = "n", .tipoCampo = 'S', .valorCampo = "a"},
        {.nomeCampo = "x", .tipoCampo = 'D', .valorCampo = (char *)&x}};
    tupla linha = {.ncols = QTD, .column = colunas};

    Lista *tok = montaWhere(where);
    if (!preparaDatasWhere(tok, esquema, QTD))
        return ERRO;
    return logPosfixa(relacoes(resArit(tok, &linha)));
}

static void confere(const char *where, const char *d, int esperado)
{
    int obtido = avalia(where, d);
    testes++;
    if (obtido != esperado)
    {
        erros++;
        printf("ERRO: %s (d = %s): esperado %d, obtido %d\n",
               where, d ? d : "NULL", esperado, obtido);
    }
    destroyMemoryContext(); // libera a memoria de cada caso
}

int main(void)
{
    const char *d = "2023-05-10";

    // os seis operadores
    confere("d = '2023-05-10'", d, 1);
    confere("d = '2023-05-11'", d, 0);
    confere("d != '2023-05-11'", d, 1);
    confere("d != '2023-05-10'", d, 0);
    confere("d < '2024-01-01'", d, 1);
    confere("d < '2023-05-10'", d, 0);
    confere("d <= '2023-05-10'", d, 1);
    confere("d > '2023-05-09'", d, 1);
    confere("d > '2023-05-10'", d, 0);
    confere("d >= '2023-05-10'", d, 1);

    // literal do lado esquerdo e coluna x coluna
    confere("'2024-01-01' > d", d, 1);
    confere("'2024-01-01' < d", d, 0);
    confere("d < f", d, 1);
    confere("d < '2000-01-01'", "1999-12-31", 1);

    // parenteses e AND/OR
    confere("( d ) < '2024-01-01'", d, 1);
    confere("d < ( '2024-01-01' )", d, 1);
    confere("( d < '2024-01-01' )", d, 1);
    confere("d > '2000-01-01' and d < '2024-01-01'", d, 1);
    confere("d > '2000-01-01' and d > '2024-01-01'", d, 0);
    confere("d = '2000-01-01' or d = '2023-05-10'", d, 1);
    confere("( d = '2000-01-01' or n = 'a' ) and d < f", d, 1);

    // NULL: comparacao e falsa
    confere("d = '2023-05-10'", NULL, 0);
    confere("d != '2023-05-10'", NULL, 0);
    confere("'2023-05-10' > d", NULL, 0);

    // rejeicoes (cada uma imprime uma mensagem ERROR)
    confere("d = '2025-02-29'", d, ERRO);
    confere("d = 'abc'", d, ERRO);
    confere("d = n", d, ERRO);
    confere("d = id", d, ERRO);
    confere("x < d", d, ERRO);
    confere("d > 10", d, ERRO);
    confere("d + 1 > '2024-01-01'", d, ERRO);

    printf("\n%d de %d testes passaram\n", testes - erros, testes);
    return erros > 0;
}