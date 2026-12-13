#pragma once

#include "types.h"

int cabecalho(tp_table *, int );
int drawline(tp_pagina *, tp_table *, struct fs_objects, int , int);
void help();
void implement();
void contr();
int objcmp(char *, char *);
void strcpylower(char *, char *);
void strncpylower(char *, char *, int);
/* ----------------------------------------------------------------------------------------------
    Objetivo:   Verifica se o nome da tabela 'nomeTabela' está nos primeiros bytes de 'linha'
    Parametros: Nome da tabela, char linha.
    Retorno:    INT(1 - Está contido, 0 - Não está)
   ---------------------------------------------------------------------------------------------*/
int TrocaArquivosObj(char *nomeTabela, char *linha);
///
int pot10(int );

int strtam(char []);

int convertI(char []);

double get_decimal(char []);

double get_inteiro(char []);

double convertD(char c[]);

void clear();

/*
* printa o histórico de comandos
*/
void printHistory();

/*
* limpa o histórico de comandos
*/
void deleteHistory();

//func data
// Funções para manipulação de datas
int anoBissexto(int ano);
int validarData(Date data);
int converterParaData(const char *texto, Date *data);
int compararDatas(Date data1, Date data2);