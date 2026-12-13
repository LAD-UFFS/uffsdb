// Testes do UPDATE DATE em uma pagina simulada, sem precisar do banco.
// Pra rodar, dentro da pasta Fonte: make teste_update_date

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "../types.h"
#include "../date.h"
#include "../memoryContext.h"
#include "../sqlcommands.h"

db_connected connected;
static tp_pagina page;
static tp_table schema[3];
static int page_reads;

struct fs_objects leObjeto(char *name)
{
    struct fs_objects object = {.qtdCampos = 3};
    (void)name;
    return object;
}

tp_table *leSchema(struct fs_objects object)
{
    (void)object;
    return schema;
}

int retornaTamanhoValorCampo(char *name, table *tabela)
{
    for (tp_table *col = tabela->esquema; col; col = col->next)
        if (strcmp(col->nome, name) == 0)
            return col->tam;
    return 0;
}

tp_pagina *bm_getBlock(int table_id, int page_id, char *filename)
{
    (void)table_id;
    (void)page_id;
    (void)filename;
    page_reads++;
    return &page;
}

void bm_marcarDirtyBit(tp_pagina *p) { (void)p; }
void bm_despinarPagina(tp_pagina *p) { (void)p; }
void bm_printHeaderBufferPool(void) {}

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
    schema[0] = (tp_table){.nome = "antes", .tipo = 'I', .tam = sizeof(int), .next = &schema[1]};
    schema[1] = (tp_table){.nome = "data", .tipo = 'T', .tam = sizeof(int32_t), .next = &schema[2]};
    schema[2] = (tp_table){.nome = "depois", .tipo = 'C', .tam = sizeof(char)};
    column columns[3] = {
        {.nomeCampo = "antes", .tipoCampo = 'I'},
        {.nomeCampo = "data", .tipoCampo = 'T'},
        {.nomeCampo = "depois", .tipoCampo = 'C'}
    };
    tupla row = {.offset = 7, .ncols = 3, .column = columns};
    Lista *rows = novaLista(NULL);
    Lista *names = novaLista(NULL);
    Lista *values = novaLista(NULL);
    Lista *types = novaLista(NULL);
    char type = 'N';
    adcNodo(types, NULL, &type);
    adcNodo(rows, NULL, &row);
    adcNodo(names, NULL, "data");
    adcNodo(values, NULL, COLUNA_NULL);
    inf_query query = {.tabela = "tabela", .proj = names, .values = values, .types = types};

    size_t flag = row.offset + 2;
    size_t payload = row.offset + 1 + row.ncols + sizeof(int);
    int number = 42;
    int32_t days = 1;
    memcpy(page.data + row.offset + 1 + row.ncols, &number, sizeof(number));
    memcpy(page.data + payload, &days, sizeof(days));
    page.data[payload + sizeof(days)] = 'X';

    op_update(rows, &query);
    confere(page.data[flag] == 1, "UPDATE NULL deve marcar o indicador");
    memcpy(&days, page.data + payload, sizeof(days));
    confere(days == 0 && page.data[payload + sizeof(days)] == 'X',
          "UPDATE NULL deve preservar a coluna seguinte");

    type = 'S';
    values->prim->inf = "1999-12-31";
    op_update(rows, &query);
    memcpy(&days, page.data + payload, sizeof(days));
    confere(page.data[flag] == 0 && days == -1, "gravar data anterior a epoca");

    values->prim->inf = "2000-01-01";
    op_update(rows, &query);
    memcpy(&days, page.data + payload, sizeof(days));
    confere(page.data[flag] == 0 && days == 0,
          "ordinal zero deve ser uma data nao nula");
    confere(page.data[payload + sizeof(days)] == 'X', "preservar coluna seguinte");
    int restored;
    memcpy(&restored, page.data + row.offset + 1 + row.ncols, sizeof(restored));
    confere(restored == number, "preservar coluna anterior");

    char snapshot[sizeof(page.data)];
    memcpy(snapshot, page.data, sizeof(snapshot));
    int reads_before = page_reads;
    values->prim->inf = "2025-02-29";
    op_update(rows, &query);
    confere(page_reads == reads_before && memcmp(snapshot, page.data, sizeof(snapshot)) == 0,
          "data invalida nao deve modificar a pagina");

    type = 'I';
    values->prim->inf = "20000101";
    op_update(rows, &query);
    confere(page_reads == reads_before && memcmp(snapshot, page.data, sizeof(snapshot)) == 0,
          "DATE sem aspas deve ser rejeitada antes da escrita");

    names->prim->inf = "antes";
    type = 'S';
    values->prim->inf = "5";
    op_update(rows, &query);
    confere(page_reads == reads_before && memcmp(snapshot, page.data, sizeof(snapshot)) == 0,
          "texto entre aspas nao vale como inteiro");
    names->prim->inf = "data";

    type = 'N';
    values->prim->inf = COLUNA_NULL;
    schema[1].tam = 1;
    op_update(rows, &query);
    confere(page_reads == reads_before && memcmp(snapshot, page.data, sizeof(snapshot)) == 0,
          "tamanho DATE invalido deve ser rejeitado antes da escrita");

    schema[1].tam = sizeof(int32_t);
    schema[1].chave = PK;
    op_update(rows, &query);
    confere(page_reads == reads_before && memcmp(snapshot, page.data, sizeof(snapshot)) == 0,
          "nao atualizar coluna DATE de chave primaria");

    destroyMemoryContext();
    printf("\n%d de %d testes passaram\n", testes - erros, testes);
    return erros > 0;
}
