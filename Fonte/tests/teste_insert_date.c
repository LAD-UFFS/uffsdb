// Testes do INSERT DATE omitida, sem precisar do banco.
// Pra rodar, dentro da pasta Fonte: make teste_insert_date

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "../date.h"
#include "../types.h"
#include "../dictionary.h"
#include "../memoryContext.h"
#include "../sqlcommands.h"

db_connected connected;
buffer_pool bp;
buffer_manager bm;

int testes = 0;
int erros = 0;

void confere(int deuCerto, const char *descricao) {
    testes++;
    if (!deuCerto) {
        erros++;
        printf("ERRO: %s\n", descricao);
    }
}

int main(void)
{
    tp_table date_column = {.tipo = 'T', .tam = sizeof(int32_t), .nome = "data"};
    table tabela = {.esquema = &date_column};
    char *names[] = {"outra"};
    char *values[] = {"valor"};
    char types[] = {'S'};
    rc_insert insert = {.columnName = names, .values = values, .type = types, .N = 1};

    char *value = getInsertedValue(&insert, "data", &tabela);
    confere(getInsertedType(&insert, "data", &tabela) == 'T' && value == COLUNA_NULL,
            "DATE omitida deve receber COLUNA_NULL");

    if (value == COLUNA_NULL)
    {
        column *result = insereValor(&tabela, NULL, "data", value);
        confere(result && result != ERRO_DE_ALOCACAO && result->valorCampo == COLUNA_NULL,
                "insereValor deve preservar o indicador de NULL");
    }
    else
    {
        confere(0, "nao foi possivel testar a insercao de DATE omitida");
    }

    names[0] = "data";
    values[0] = "2000-01-01";
    value = getInsertedValue(&insert, "data", &tabela);
    confere(getInsertedType(&insert, "data", &tabela) == 'S' &&
            value != NULL && value != COLUNA_NULL && strcmp(value, "2000-01-01") == 0,
            "DATE informada deve preservar o valor e tipo originais");

    destroyMemoryContext();
    printf("\n%d de %d testes passaram\n", testes - erros, testes);
    return erros > 0;
}
