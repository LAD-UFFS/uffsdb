#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <readline/history.h>

#include "memoryContext.h"
#include "macros.h"
#include "types.h"
#include "buffer.h"
#include "dictionary.h"

int cabecalho(tp_table *s, int num_reg)
{
    int count, aux = 0;

    for (count = 0; count < num_reg; count++)
    {
        cria_campo(s[count].tam, 1, s[count].nome, 0); // O segundo parâmetro significa se = 1 Cabecalho se = 0 é valor daquele campo
        aux += s[count].tam;
    }
    printf("\n");
    return aux;
}
///////
int drawline(tp_pagina *pagina, tp_table *s, struct fs_objects objeto, int p, int num_page)
{

    // printf("drawline: num_page=%d p=%d\n", num_page, p);
    /*if (num_page > PAGES || p > SIZE)
    {
        return ERRO_DE_PARAMETRO;
    }*/
   ///isso fazia com que a página deixasse de ser impressa e como num_page pode ser maior que PAGES, pois pode ser inserido pela 2º vez naquela página um bloco pq foi feita a troca de páginas, então num_page vai ser maior que PAGES

    // ao fazer a inserção de uma tupla, o sistema faz  char *bufferTuple = (char *)uffslloc(tamTupla);  e bufferTuple[0] = 0; isso significa que a tupla é válida (quando a tupla é inválida o valor é 1). Depois bufferTuple[offsetNull++] recebe 0 se a coluna étem algum valor e 1 se a coluna for NULL e faz isso para cada coluna
    //  int *pos_ini, aux = (p * tamTuplaSemByteControle(s, objeto)), num_reg = objeto.qtdCampos;
    // antes aux recebendo tamTuplaSemByteControle que retorna o tamanho total da tupla na tabela, e aux iniciava com a multiplicação de p (posição da tupla na página) por tamTuplaSemByteControle, desconsiderando o byte de controle (posição de bufferTuple), por isso ele começava a ler um byte antes, que era o header sobre a validade da coluna ou não
    int tamTupla = tamTuplaSemByteControle(s, objeto) + 1 + objeto.qtdCampos; // agora, antes de atribuir aux, o tamTupla recebe o tamanho total da tupla por meio de tamTuplaSemByteControle (tamanho da tupla total - só considerando as colunas) + 1 (para o byte de controle) + a quantidade de colunas da tabela (para os bytes de controle de cada coluna)

    int num_reg = objeto.qtdCampos; // refere-se a qtd de colunas da tabela
    int aux = p * tamTupla;         // multiplica o a posição da tupla na página pelo tamanho total da tupla (tamTupla) para obter a posição inicial da tupla na página
    aux += 1 + objeto.qtdCampos;    // como não quero ler as flags de controle se o elemento é válido ou não (pq na impressão deixa o campo vazio), pulo elas (+1) e pulo objeto.qtdCampos pq quero iniciar já no valor da primeira coluna da tupla
    int *pos_ini = &aux;            // pega o endereço de início e percorre a tupla
    int count, pos_aux, bit_pos;
    union c_double cd;
    union c_int ci;
    int x = 0;
    // exemplo pra entnder melhor: na página está assim----> flag | id | nome | id (dado) | nome (dado)
    //                                                         1B   1B     1B      4B          10B
    // tamTuplaSemByte = 14B (nome(dado) + id(dado))
    // tamTupla = 17B (flag, id, nome, id (dado), nome (dado))
    // num_reg = 2
    // aux = 2 * 17B = 34 B (endereço da tupla da vez - 2 foi numero exemplo da posição)
    // aux += 1 + 2 = 37B (endereço do dado da primeira coluna da tupla da vez)

    // printf("DRAWLINE bloco=%d tupla=%d\n", pagina->id, p);
    // printf("drawline: pagina = %p\n", (void *)pagina);

    // o nome das colunas é impresso em cria_campo
    count = pos_aux = bit_pos = 0;

    for (count = 0; count < num_reg; count++)
    {
        pos_aux = *(pos_ini);
        bit_pos = 0;

        switch (s[count].tipo)
        {
        case 'S':
            x = 0;
            while (pagina->data[pos_aux] != '\0')
            {

                printf("%c", pagina->data[pos_aux]);
                if ((pagina->data[pos_aux++] & 0xc0) != 0x80)
                    bit_pos++; // Conta apenas bits que possam ser impressos (UTF8)
                x++;
            }

            cria_campo((TAMANHO_NOME_CAMPO - (bit_pos)), 0, (char *)' ', (30 - x));
            break;

        case 'I':
            while (pos_aux < *(pos_ini) + s[count].tam)
            {
                ci.cnum[bit_pos++] = pagina->data[pos_aux++];
            }
            printf("%d", ci.num); // Controla o número de casas até a centena
            cria_campo((TAMANHO_NOME_CAMPO - (bit_pos)), 0, (char *)' ', 28);
            break;

        case 'D':
            while (pos_aux < *(pos_ini) + s[count].tam)
            {
                cd.double_cnum[bit_pos++] = pagina->data[pos_aux++]; // Cópias os bytes do double para área de memória da union
            }
            printf("%.3lf", cd.dnum);
            cria_campo((TAMANHO_NOME_CAMPO - (bit_pos)), 0, (char *)' ', 24);
            break;

        case 'C':
            printf("%c", pagina->data[pos_aux]);
            if (s[count].tam < strlen(s[count].nome))
            {
                bit_pos = strlen(s[count].nome);
            }
            else
            {
                bit_pos = s[count].tam;
            }
            cria_campo((bit_pos - 1), 0, (char *)' ', 29);
            break;

        case 'T':
            x = 0;
            while (x < s[count].tam && pagina->data[pos_aux] != '\0')
            {
                printf("%c", pagina->data[pos_aux++]);
                x++;
            }
            cria_campo((TAMANHO_NOME_CAMPO - x), 0, (char *)' ', (30 - x));
            break;

        default:
            return ERRO_IMPRESSAO;
            break;
        }
        *(pos_ini) += s[count].tam;
    }
    printf("\n");
    return SUCCESS;
}
////
void printHistory()
{
    HIST_ENTRY **comands_list = history_list();
    if (!comands_list)
        return;

    for (int i = 0; comands_list[i]; i++)
    {
        printf("%d    %s\n", i, comands_list[i]->line);
    }
}

void deleteHistory()
{
    clear_history();
    remove("data/hisroty.txt");
}
////
void contr()
{
    printf("Who is helping to developing uffsdb:\n");
    printf("\t Gabrielle Almeida de Souza e Lais Borin (14-1)\n");
    printf("\t Natan J. Mai, Ricardo Zanuzzo, Rogerio T. Schmidt (14-2)\n");
    printf("\t Igor Beilner, Eliton Traverssini, Régis T. Feyh (15-1)\n");
    printf("\t Matheus A. V. Dall'Rosa (16-1)\n");
    printf("\t Jefferson Coppini, Jonathan Rauber, Nicholas Brutti, Ricardo Müller (16-2)\n\n");
}
////
void help()
{
    printf("Você está utilizando o DBMS-Interface\n");
    printf("-------------------------- Comandos gerais --------------------------\n");
    printf("Digite:");
    printf("\t\\c NOME\t\t- Para conectar-se no banco NAME\n");
    printf("\t\\q\t\t- Para sair do programa\n");
    printf("\t\\exit\t\t- Para sair do programa\n");
    printf("\t\\help\t\t- Para ter mais informações sobre o que está implementado\n");
    printf("----------------- Comandos válidos quando conectado -----------------\n");
    printf("Digite:");
    printf("\t\\d\t\t- Para listar as tabelas do banco\n");
    printf("\t\\l\t\t- Para listar os bancos de dados existentes\n");
    printf("\t\\t NOME\t\t- Para listar os atributos de uma tabela\n\n");
    printf("------------------------------------------------ Sintaxe SQL ------------------------------------------------\n");
    printf("CREATE DATABASE NOME;\t\t\t\t- Cria um novo banco de dados\n");
    printf("\nDROP DATABASE NOME;\t\t\t\t- Exclui um banco de dados\n");
    printf("\nCREATE TABLE NOME (\t\t\t\t- O comando CREATE TABLE define uma nova tabela com as seguintes características:\n");
    printf("\tcolumn1 type [attribute][,\t\t  1. Um tipo de dado especificado por 'type', que pode ser um dos seguintes valores:\n");
    printf("\t...][,\t\t\t\t\t     {int, integer, double, varchar(SIZE), char, date}.\n");
    printf("\tcolumnN type [attribute]]\t\t  2. Um ou mais atributos opcionais, representados por 'attribute', que podem incluir:\n");
    printf(");\t\t\t\t\t\t     • PRIMARY KEY: Define a coluna como chave primária (PK)\n");
    printf("\t\t\t\t\t\t     • REFERENCES NOME(COLUMN) ou FOREIGN KEY (COLUMN) REFERENCES NOME(COLUMN):\n");
    printf("\t\t\t\t\t\t       Define uma chave estrangeira (FK), especificando a tabela (NOME) e a\n");
    printf("\t\t\t\t\t\t       coluna (COLUMN) que está sendo referenciada.\n");
    printf("\t\t\t\t\t\t  Não é possível definir restrições de integridade (como not null, unique ou\n");
    printf("\t\t\t\t\t\t  constraint para pk).\n");
    printf("\nDROP TABLE NOME;\t\t\t\t- Exclui uma tabela do banco de dados\n");
    printf("\nINSERT INTO NOME [(column1, ..., columnN)]\t- Insere um novo registro na tabela seguindo o padrão SQL,\n");
    printf("VALUES (1, 'text value', 1.11);\t\t\t  mas aceita apenas um único conjunto de valores por vez. Caso as\n");
    printf("\t\t\t\t\t\t  colunas não sejam explicitamente especificadas, o número de valores fornecidos deve\n");
    printf("\t\t\t\t\t\t  corresponder exatamente ao número de colunas da tabela.\n");
    printf("\nSELECT * FROM NOME;\t\t\t\t- Essa não é a implementação padrão do comando SELECT, mas permite\n");
    printf("\t\t\t\t\t\t  exibir todos os valores de uma tabela. No entanto, não é\n");
    printf("\t\t\t\t\t\t  possível filtrar os dados por uma coluna específica.\n");
    printf("\nCREATE INDEX ON tabela (atributo);\t\t- Cria um índice B+ para o atributo especificado.\n");
    printf("\t\t\t\t\t\t  Não é possível fazer DROP deste índice.\n");
    printf("\nDELETE FROM NOME;\t\t\t\t- Serve para deletar todas as tuplas da tabela desejada\n");
    printf("\nUPDATE NOME SET coluna = valor[colunaN = valorN] [WHERE condicao];\t- Atualiza valores de uma ou mais colunas na(s) tupla(s) que satisfazem a condicao.\n");
    printf("\t\t\t\t  Se o WHERE for omitido, todas as tuplas da tabela serão atualizadas.\n");
}
////
void implement()
{
    printf("\nComandos SQL implementados no UFFSDB\n");
    printf("----------------------------------------------------\n");
    printf("CREATE DATABASE\n");
    printf("CREATE TABLE\n");
    printf("CREATE INDEX\n");
    printf("INSERT\n");
    printf("SELECT\n");
    printf("DROP DATABASE\n");
    printf("DROP TABLE\n");
    printf("UPDATE\n");
    printf("Sintaxe dos itens acima podem ser visualizadas através do comando 'help'\n");
    printf("----------------------------------------------------\n");
    printf("\nComandos SQL não implementados no UFFSDB\n");
    printf("----------------------------------------------------\n");
    printf("ALTER TABLE\n");
    printf("DROP INDEX\n");
    printf("NOT NULL\n");
    printf("JOIN\n");
    printf("GROUP BY\n");
    printf("HAVING\n");
    printf("ORDER BY\n");
    printf("LIMIT\n");
    printf("DISTINCT\n");
    printf("IN\n");
    printf("EXISTS\n");
    printf("BETWEEN\n");
    printf("COUNT\n");
    printf("MAX/MIN\n");
    printf("AVG/SUM\n");
    printf("CREATE VIEW\n");
    printf("CREATE PROCEDURE\n");
    printf("Subconsultas\n");
}
////
int objcmp(char *obj, char *str)
{
    int i;
    char a, b;
    for (i = 0; obj[i] && str[i]; i++)
    {
        a = tolower(obj[i]), b = tolower(str[i]);
        if (a != b)
            return a - b;
    }
    return tolower(obj[i]) - tolower(str[i]);
}

void strcpylower(char *dest, char *src)
{
    int i;
    for (i = 0; src[i]; i++)
        dest[i] = tolower(src[i]);
    dest[i] = '\0';
}

void strncpylower(char *dest, char *src, int length)
{
    int i;
    for (i = 0; i < length && src[i]; i++)
        dest[i] = tolower(src[i]);
    dest[i] = '\0';
}
///
/* ----------------------------------------------------------------------------------------------
    Objetivo:   Verifica se o nome da tabela 'nomeTabela' está nos primeiros bytes de 'linha'
    Parametros: Nome da tabela, char linha.
    Retorno:    INT(1 - Está contido, 0 - Não está)
   ---------------------------------------------------------------------------------------------*/

int TrocaArquivosObj(char *nomeTabela, char *linha)
{
    int x = 0, r = 0;
    char *tabela = uffslloc(sizeof(char) * TAMANHO_NOME_TABELA);

    while (x < TAMANHO_NOME_TABELA)
    {
        tabela[x] = linha[x];
        x++;
    }

    if (objcmp(tabela, nomeTabela) == 0)
        r = 1;

    tabela = NULL;
    return r;
}
/////
int pot10(int n)
{
    if (n == 0)
        return 1;
    return 10 * pot10(n - 1);
}

int strtam(char n[])
{
    if (n[0] == 0)
        return 0;
    return 1 + strtam(n + 1);
}

int convertI(char u[])
{
    if (strtam(u) == 0)
        return 0;
    return (u[0] - 48) * pot10(strtam(u) - 1) + convertI(u + 1);
}

double get_decimal(char u[])
{
    double decimal = 0;
    int i, tamanho = strtam(u);
    for (i = 0; i < tamanho && u[i] != '.'; i++)
        ; // posiciona o indice i encima do ponto
    if (u[i] != '.')
        return 0;
    decimal = convertI(u + i + 1); ///(pot10(tamanho-i-1));
    decimal = (double)convertI(u + i + 1) / (double)(pot10(tamanho - i - 1));
    return decimal;
}

double get_inteiro(char v[])
{
    double inteiro = 0;
    int i, tamanho = strtam(v);
    char u[10];
    strcpy(u, v); // copia o vetor para uma vaiável auxiliar para preservar sua originalidade
    for (i = 0; i < tamanho && u[i] != '.'; i++)
        ;     // posiciona o indice i encima do ponto
    u[i] = 0; // separa a parte inteira da parte decimal, inserindo um null no lugar do ponto
    inteiro = convertI(u);
    return inteiro;
}

double convertD(char u[])
{
    int multiplicador = 1;
    if (u[0] == '-')
    {
        multiplicador = -1;
        u++;
    }
    return get_inteiro(u) + get_decimal(u) * multiplicador;
    // Soma inteiro com decimal.ss
}
///
void clear()
{
    system("clear");
}

static int isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static int isValidDate(int year, int month, int day)
{
    if (year < 1 || year > 9999 || month < 1 || month > 12 || day < 1)
        return 0;

    static const int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[month - 1];
    if (month == 2 && isLeapYear(year))
        maxDay = 29;

    return day <= maxDay;
}

static int parseDigitsSegment(const char *start, int len)
{
    int value = 0;
    for (int i = 0; i < len; i++)
    {
        if (!isdigit((unsigned char)start[i]))
            return -1;
        value = value * 10 + (start[i] - '0');
    }
    return value;
}

int parseDate(const char *str, char *outNormalized)
{
    if (!str || !outNormalized)
        return 0;

    const char *p = str;
    char sep = '\0';
    const char *segStarts[3];
    int segLens[3];
    int segIdx = 0;

    segStarts[0] = p;
    while (*p != '\0')
    {
        if (*p == '-' || *p == '/')
        {
            if (segIdx == 0)
                sep = *p;
            else if (*p != sep)
                return 0;

            segLens[segIdx] = (int)(p - segStarts[segIdx]);
            if (segLens[segIdx] == 0)
                return 0;

            segIdx++;
            if (segIdx > 2)
                return 0;
            segStarts[segIdx] = p + 1;
        }
        else if (!isdigit((unsigned char)*p))
        {
            return 0;
        }
        p++;
    }

    if (segIdx != 2)
        return 0;

    segLens[2] = (int)(p - segStarts[2]);
    if (segLens[2] == 0)
        return 0;

    int year = 0, month = 0, day = 0;
    if (segLens[0] == 4 && (segLens[1] == 1 || segLens[1] == 2) && (segLens[2] == 1 || segLens[2] == 2))
    {
        // YYYY-MM-DD ou YYYY/MM/DD
        year = parseDigitsSegment(segStarts[0], segLens[0]);
        month = parseDigitsSegment(segStarts[1], segLens[1]);
        day = parseDigitsSegment(segStarts[2], segLens[2]);
    }
    else if ((segLens[0] == 1 || segLens[0] == 2) && (segLens[1] == 1 || segLens[1] == 2) && segLens[2] == 4)
    {
        // DD/MM/YYYY ou DD-MM-YYYY
        day = parseDigitsSegment(segStarts[0], segLens[0]);
        month = parseDigitsSegment(segStarts[1], segLens[1]);
        year = parseDigitsSegment(segStarts[2], segLens[2]);
    }
    else
    {
        return 0;
    }

    if (!isValidDate(year, month, day))
        return 0;

    snprintf(outNormalized, 11, "%04d-%02d-%02d", year, month, day);
    return 1;
}

int parseDateQuoted(const char *str, char *outNormalized)
{
    if (!str)
        return 0;

    size_t len = strlen(str);
    if (len < 2 || str[0] != '\'' || str[len - 1] != '\'')
        return 0;

    size_t innerLen = len - 2;
    if (innerLen == 0 || innerLen >= 32)
        return 0;

    char buf[32];
    memcpy(buf, str + 1, innerLen);
    buf[innerLen] = '\0';
    return parseDate(buf, outNormalized);
}

int parseDateFlex(const char *str, char *outNormalized)
{
    if (!str)
        return 0;
    if (str[0] == '\'')
        return parseDateQuoted(str, outNormalized);
    return parseDate(str, outNormalized);
}
