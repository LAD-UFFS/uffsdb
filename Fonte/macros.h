#pragma once

#define BLOCK_SIZE 8192 // limite em bytes do tamanho do blocos
#define FMACROS 0       // flag para identificar se macros.h já foi incluída

// TIPOS
#define TYPE_INTEGER 'I'
#define TYPE_DOUBLE 'D'
#define TYPE_CHAR 'C'
#define TYPE_STRING 'S'
#define TYPE_DATE 'T' // Escolhido 'T' por conta de 'D' estar sendo usado e para poder fazer associação a 'time'

// TRATAMENTO DE ERROS
// ERROS inteiros
#define SUCCESS 0
#define ERRO_NO_TIPO_INTEIRO -1
#define ERRO_NO_TAMANHO_STRING -2
#define ERRO_NOME_CAMPO -3
#define ERRO_NOME_TABELA -4
#define ERRO_DE_PARAMETRO -5
#define ERRO_ABRIR_ARQUIVO -6
#define ERRO_VAZIO -7
#define ERRO_IMPRESSAO -8
#define ERRO_LEITURA_DADOS -9
#define ERRO_BUFFER_CHEIO -10
#define ERRO_ABRIR_DICIONARIO -11
#define ERRO_NO_TIPO_CHAR -12
#define ERRO_NO_TIPO_DOUBLE -13
#define ERRO_CHAVE_PRIMARIA -14
#define ERRO_CHAVE_ESTRANGEIRA -15
#define ERRO_CRIACAO_TABELA -16
#define ERRO_REMOVER_ARQUIVO -17
#define ERRO_REMOVER_ARQUIVO_OBJECT -18
#define ERRO_REMOVER_ARQUIVO_SCHEMA -19
#define ERRO_NO_TAMANHO_INTEGER -20
#define ERRO_LEITURA_DADOS_DELETADOS -20
#define ERRO_INDEX_NULL -21
#define ERRO_LEITURA_DADOS_ATUALIZADOS -22
#define ERRO_NO_TIPO_DATE -23
#define ERRO_TIPO_NAO_COMPATIVEL -24

// ERROS ponteiro
#define ERRO_NAO_INSERIR_EM_NOT_NULL -20
#define ERRO_DE_ALOCACAO NULL
#define ERRO_ABRIR_ESQUEMA NULL
#define ERRO_NOME_TABELA_INVALIDO NULL
#define ERRO_ESTRUTURA_TABELA_NULA NULL
#define ERRO_INSERIR_VALOR NULL
#define ERRO_PAGINA_INVALIDA NULL
#define ERRO_DE_LEITURA NULL
#define ERRO_PARAMETRO NULL
#define TUPLA_DELETADA ((char *)-1)
#define COLUNA_NULL ((char *)-2)

// tratamento PK e FK
#define NPK 0
#define PK 1
#define FK 2
#define BT 3
////
#define SIZE 1024 // Tamanho da página.
#define PAGES 256 // Número de páginas.

#define TAMANHO_NOME_CAMPO 40      // Tamanho do nome dos campos de uma tabela.
#define TAMANHO_NOME_CONSTRAINT 40 // Tamanho do nome da constraint.
#define TAMANHO_NOME_TABELA 20     // Tamanho do nome da tabela.
#define TAMANHO_NOME_ARQUIVO 20    // Tamanho do nome do arquivo.
#define TAMANHO_NOME_INDICE 40     // Tamanho do nome do arquivo de indice.
#define TAMANHO_DATE 11            // 11 por conta do terminador no disco
#define QTD_DB 100
#define LEN_DB_NAME 20
#define LEN_DB_NAME_IO (LEN_DB_NAME << 1)
#define DB_EXISTS 1
#define DB_NOT_EXISTS 24

#define MEMORY_CONTEXT_SIZE 16384 // 16 KB

// Debugging macros
#ifdef DEBUG
#define DEBUG_PRINT(fmt, ...)                                \
    do                                                       \
    {                                                        \
        fprintf(stdout, "[DEBUG] " fmt "\n", ##__VA_ARGS__); \
    } while (0)
#else
#define DEBUG_PRINT(fmt, ...) \
    do                        \
    {                         \
    } while (0)
#endif
