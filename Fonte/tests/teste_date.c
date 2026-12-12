// Testes do parseDate e formatDate, sem precisar do banco.
// Pra rodar, dentro da pasta Fonte:  make teste_date

#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "../date.h"

int testes = 0;
int erros = 0;

void confere(int deuCerto, const char *descricao) {
    testes++;
    if (!deuCerto) {
        erros++;
        printf("ERRO: %s\n", descricao);
    }
}

// a data tem que ser aceita e virar esse numero de dias
void dataValida(const char *texto, int32_t esperado) {
    int32_t dias = 0;
    int resultado = parseDate(texto, &dias);

    if (resultado != DATA_OK || dias != esperado)
        printf("  %s: esperava %d dias, veio retorno %d e %d dias\n", texto, esperado, resultado, dias);
    confere(resultado == DATA_OK && dias == esperado, texto);
}

// a data tem que ser recusada com esse erro, sem mexer na variavel
void dataInvalida(const char *texto, int erroEsperado) {
    int32_t dias = 777;
    int resultado = parseDate(texto, &dias);

    if (resultado != erroEsperado)
        printf("  \"%s\": esperava erro %d, veio %d\n", texto, erroEsperado, resultado);
    confere(resultado == erroEsperado, texto);
    confere(dias == 777, "quando da erro nao pode mudar a variavel");
}

// texto -> dias -> texto tem que voltar igual
void idaEVolta(const char *texto) {
    int32_t dias;
    char volta[11];

    parseDate(texto, &dias);
    formatDate(dias, volta, sizeof(volta));
    if (strcmp(texto, volta) != 0)
        printf("  %s voltou como %s\n", texto, volta);
    confere(strcmp(texto, volta) == 0, texto);
}

int main() {
    int32_t d, a, b;
    char texto[11];
    int todosVoltaram;

    printf("datas validas\n");
    dataValida("2000-01-01", 0);
    dataValida("2000-01-02", 1);
    dataValida("1999-12-31", -1);
    dataValida("2001-01-01", 366);     // 2000 tem 366 dias
    dataValida("0001-01-01", -730119); // menor data
    dataValida("9999-12-31", 2921939); // maior data

    printf("bissextos\n");
    dataValida("2000-02-29", 59);      // 2000 e bissexto (divisivel por 400)
    dataValida("2024-02-29", 8825);
    dataInvalida("1900-02-29", DATA_ERRO_CALENDARIO); // 1900 nao e
    dataInvalida("2025-02-29", DATA_ERRO_CALENDARIO);
    dataInvalida("2024-02-30", DATA_ERRO_CALENDARIO);

    printf("mes e dia fora da faixa\n");
    dataInvalida("0000-01-01", DATA_ERRO_INTERVALO);
    dataInvalida("2024-00-10", DATA_ERRO_CALENDARIO);
    dataInvalida("2024-13-01", DATA_ERRO_CALENDARIO);
    dataInvalida("2024-01-00", DATA_ERRO_CALENDARIO);
    dataInvalida("2024-01-32", DATA_ERRO_CALENDARIO);
    dataInvalida("2024-04-31", DATA_ERRO_CALENDARIO); // abril tem 30

    printf("formato errado\n");
    dataInvalida("2024-1-01", DATA_ERRO_FORMATO);
    dataInvalida("2024-01-1", DATA_ERRO_FORMATO);
    dataInvalida("2024-01-011", DATA_ERRO_FORMATO);
    dataInvalida("20240101", DATA_ERRO_FORMATO);
    dataInvalida("2024/01/01", DATA_ERRO_FORMATO);
    dataInvalida("2024-01-0a", DATA_ERRO_FORMATO);
    dataInvalida("+024-01-01", DATA_ERRO_FORMATO);
    dataInvalida(" 024-01-01", DATA_ERRO_FORMATO);
    dataInvalida("'2024-01-01'", DATA_ERRO_FORMATO); // com aspas nao, quem chama tira antes
    dataInvalida("", DATA_ERRO_FORMATO);
    confere(parseDate(NULL, &d) == DATA_ERRO_FORMATO, "texto NULL");

    printf("ida e volta\n");
    idaEVolta("0001-01-01");
    idaEVolta("1900-02-28");
    idaEVolta("1900-03-01");
    idaEVolta("2000-02-29");
    idaEVolta("2024-02-29");
    idaEVolta("2025-12-31");
    idaEVolta("9999-12-31");

    // testa todas as datas de 0001-01-01 ate 9999-12-31 (demora uns segundos)
    todosVoltaram = 1;
    for (d = MENOR_DATA; d <= MAIOR_DATA; d++) {
        int32_t deVolta;
        formatDate(d, texto, sizeof(texto));
        if (parseDate(texto, &deVolta) != DATA_OK || deVolta != d) {
            printf("  %d virou %s e nao voltou certo\n", d, texto);
            todosVoltaram = 0;
            break;
        }
    }
    confere(todosVoltaram, "ida e volta de todas as datas");

    printf("formatDate\n");
    confere(formatDate(0, texto, sizeof(texto)) == DATA_OK && strcmp(texto, "2000-01-01") == 0, "formatDate(0)");
    confere(formatDate(MENOR_DATA - 1, texto, sizeof(texto)) == DATA_ERRO_INTERVALO, "antes da menor data");
    confere(formatDate(MAIOR_DATA + 1, texto, sizeof(texto)) == DATA_ERRO_INTERVALO, "depois da maior data");
    confere(formatDate(0, texto, 10) == DATA_ERRO_BUFFER, "buffer sem lugar pro \\0");
    confere(formatDate(0, NULL, 11) == DATA_ERRO_BUFFER, "buffer NULL");

    // data maior tem que dar numero maior
    parseDate("2023-12-31", &a);
    parseDate("2024-01-01", &b);
    confere(b - a == 1, "virada de ano");

    printf("\n%d de %d testes passaram\n", testes - erros, testes);
    return erros > 0;
}
