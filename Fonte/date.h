#pragma once

// Valida "YYYY-MM-DD" (com ou sem aspas simples) e grava YYYYMMDD em *out.
// Retorna 1 se válida, 0 se inválida.
int parseDate(const char *str, int *out);

// Converte YYYYMMDD para "YYYY-MM-DD" (out precisa ter pelo menos 11 bytes).
void formatDate(int dateVal, char *out);