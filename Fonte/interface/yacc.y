%{
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#ifndef FMACROS
   #include "../macros.h"
#endif
#ifndef FTYPES
   #include "../types.h"
#endif
#ifndef FMISC
   #include "../misc.h"
#endif
#ifndef FDICTIONARY
   #include "../dictionary.h"
#endif
#ifndef FSQLCOMMANDS
   #include "../sqlcommands.h"
#endif
#ifndef FDATABASE
   #include "../database.h"
#endif
#ifndef FPARSER
   #include "parser.h"
#endif

extern char* yytext[];
extern FILE * yyin;
extern FILE* outFile_p;

int yywrap() {
    return 1;
}

%}

%union {
    int intval;
    double floatval;
    int subtok;
    char *strval;
}

%token        
        TABLE       DATABASE        OBJECT      INDEX 
        CREATE      SELECT          INSERT      UPDATE      DELETE      DROP      
        FROM        WHERE           INTO        VALUES      ON          SET                
        INTEGER     DOUBLE          NUMBER      CHAR        VARCHAR     STRING      VALUE       DATE        
        KEY         PRIMARY         FOREIGN     REFERENCES                                            
        CONNECT     CLEAR           CONTR       IMPLEMENT   HELP        QUIT
        HISTORY     DELETE_HISTORY
        LIST_TABLES LIST_TABLE      LIST_DBASES
        OPERADOR    RELACIONAL      LOGICO      ASTERISCO   SINAL       FECHA_P     ABRE_P;

%%
start: insert | select | delete | update | create_table | create_database | drop_table | drop_database
     | table_attr | list_tables | connection | exit_program | semicolon {GLOBAL_PARSER.consoleFlag = 1; return 0;}
     | help_pls | list_databases | clear | contributors | create_index | history_pls | delete_history_pls
     | qualquer_coisa | implement | /*epsilon*/;


/*--------------------------------------------------*/
/**************** GENERAL FUNCTIONS *****************/
/*--------------------------------------------------*/

/* CONNECTION */
connection: CONNECT OBJECT {connect(*yytext); GLOBAL_PARSER.consoleFlag = 1; return 0;};

qualquer_coisa: OBJECT {GLOBAL_PARSER.consoleFlag = 1; GLOBAL_PARSER.noerror = 0; return 0;};

/* EXIT */
exit_program: QUIT {quit(0);};

clear: CLEAR {clear(); GLOBAL_PARSER.consoleFlag = 1; return 0;};

parentesis_open: ABRE_P {GLOBAL_PARSER.parentesis++;};

parentesis_close: FECHA_P {GLOBAL_PARSER.parentesis--;};

/* TABLE ATTRIBUTES */
table_attr: LIST_TABLE OBJECT {
    if(connected.conn_active) {
        printTable(yylval.strval);
        GLOBAL_PARSER.consoleFlag = 1;
    } else
        notConnected();
    return 0;
};

/* LIST TABLES */
list_tables: LIST_TABLES {
    if(connected.conn_active) {
        printTable(NULL);
        GLOBAL_PARSER.consoleFlag = 1;
    } else
        notConnected();
    return 0;
};

/* LIST DATABASES */
list_databases: LIST_DBASES {
    showDB();
    GLOBAL_PARSER.consoleFlag = 1;
    return 0;
}

/* HELP */
help_pls: HELP {help(); GLOBAL_PARSER.consoleFlag = 1; return 0;}


/* IMPLEMENT */
implement: IMPLEMENT {implement(); GLOBAL_PARSER.consoleFlag = 1; return 0;}

/* HELP */
history_pls: HISTORY {printHistory(); GLOBAL_PARSER.consoleFlag = 1; return 0;};

delete_history_pls: DELETE_HISTORY {deleteHistory(); GLOBAL_PARSER.consoleFlag = 1; return 0;};

/* CONTRIBUTORS */
contributors: CONTR {contr(); GLOBAL_PARSER.consoleFlag = 1; return 0;}

/*--------------------------------------------------*/
/****************** SQL STATEMENTS ******************/
/*--------------------------------------------------*/

/* INSERT */
insert: INSERT INTO {setMode(OP_INSERT);} table opt_column_list VALUES parentesis_open value_list parentesis_close semicolon {
    if (GLOBAL_PARSER.col_count == GLOBAL_PARSER.val_count || GLOBAL_DATA.columnName == NULL)
        GLOBAL_DATA.N = GLOBAL_PARSER.val_count;
    else {
        printf("ERROR: The column counter doesn't match the value counter.\n");
        GLOBAL_PARSER.noerror=0;
    }
    return 0;
};

semicolon: ';';

table: OBJECT {setObjName(yytext);};

opt_column_list: /*optional*/ | parentesis_open column_list parentesis_close;

column_list: column | column ',' column_list;

column: OBJECT {setColumnInsert(yytext);};

value_list: value | value ',' value_list;

value: VALUE {setValueInsert(yylval.strval, 'D');}
     | NUMBER {setValueInsert(yylval.strval, 'I');}
     | STRING {setValueInsert(yylval.strval, 'S');};

/* CREATE TABLE */
create_table: CREATE TABLE {setMode(OP_CREATE_TABLE);} table parentesis_open table_column_attr parentesis_close semicolon {
    if (!applyForeignKeys()) {
        GLOBAL_PARSER.noerror = 0;
    }
    GLOBAL_DATA.N = GLOBAL_PARSER.col_count;
    return 0;
};

table_column_attr: table_element | table_element ',' table_column_attr;

table_element: column_create type attribute
             | foreign_key;

foreign_key: FOREIGN KEY ABRE_P fk_source_column FECHA_P REFERENCES fk_target_table ABRE_P fk_target_column FECHA_P {
    addForeignKeySeparate();
};

fk_source_column: OBJECT {setFKSourceColumn(yytext);};

fk_target_table: OBJECT {setFKTableCreate(yytext);};

fk_target_column: OBJECT {setFKColumnCreate(yytext);};

type: INTEGER {setColumnTypeCreate('I');}
    | VARCHAR {setColumnTypeCreate('S');} parentesis_open NUMBER {setColumnSizeCreate(yylval.strval);} parentesis_close
    | DOUBLE {setColumnTypeCreate('D');};
    | CHAR {setColumnTypeCreate('C');};
    | DATE {setColumnTypeCreate('T');}

column_create: OBJECT {setColumnCreate(yytext);};

attribute: /*optional*/
         | PRIMARY KEY {setColumnPKCreate();}
         | REFERENCES table_fk ABRE_P column_fk FECHA_P
         | FOREIGN KEY REFERENCES table_fk ABRE_P column_fk FECHA_P;

table_fk: OBJECT {setColumnFKTableCreate(yytext);};

column_fk: OBJECT {setColumnFKColumnCreate(yytext);};

/* DROP TABLE */
drop_table: DROP TABLE {setMode(OP_DROP_TABLE);} OBJECT {setObjName(yytext);} semicolon  {return 0;};

/* CREATE DATABASE */
create_database: CREATE DATABASE {setMode(OP_CREATE_DATABASE);} OBJECT {setObjName(yytext);} semicolon {return 0;};

/* DROP DATABASE */
drop_database: DROP DATABASE {setMode(OP_DROP_DATABASE);} OBJECT {setObjName(yytext);} semicolon {return 0;};

/* SELECT */
select: SELECT {setMode(OP_SELECT); resetQuery();} projecao
        FROM table_query where semicolon {return 0;};

table_query: OBJECT {adcTabelaQuery(yylval.strval, getMode() == OP_SELECT ? 'S' : (getMode() == OP_UPDATE ? 'U' : 'D'));};

projecao: ASTERISCO {adcProjSelect(yylval.strval);}
        |  OBJECT {adcProjSelect(yylval.strval);} projecao2
        |  ABRE_P OBJECT {adcProjSelect(yylval.strval);} projecao2 FECHA_P

projecao2: /* epsilon */
          | ',' OBJECT {adcProjSelect(yylval.strval);} projecao2

where:  /* epsilon */
      | WHERE logicos

logicos: relacoes repLogicos
        |  adc_abre_p logicos FECHA_P {adcTokenWhere(yylval.strval,6);} repLogicos

adc_abre_p: ABRE_P {adcTokenWhere(yylval.strval,5);}

repLogicos: /* epsilon */
          | LOGICO {adcTokenWhere(*yytext,1);} logicos

relacoes: operacao RELACIONAL {adcTokenWhere(yylval.strval,2);} operacao

operacao: STRING {adcTokenWhere(yylval.strval,7);}
        | operando operacao2
        | OBJECT {adcTokenWhere(yylval.strval,8);} operacao2
        | adc_abre_p operacao {adcTokenWhere(yylval.strval,6);} FECHA_P operacao2

operacao2: /* epsilon */
          | operador operacao

operador: ASTERISCO {adcTokenWhere(yylval.strval,4);}
        | OPERADOR {adcTokenWhere(yylval.strval,4);}
        | sinal

sinal: '-' {adcTokenWhere(*yytext,3);} | '+' {adcTokenWhere(*yytext,3);}

operando: sinal VALUE {adcTokenWhere(yylval.strval,9);} | sinal NUMBER {adcTokenWhere(yylval.strval,9);}
        | VALUE {adcTokenWhere(yylval.strval,9);} | NUMBER {adcTokenWhere(yylval.strval,9);}

/* CREATE TABLE */
create_index: CREATE INDEX ON {setMode(OP_CREATE_INDEX);} table parentesis_open atributo parentesis_close semicolon {
    return 0;
};

atributo: OBJECT {setColumnBtreeCreate(yytext);}

/* DELETE */
delete: DELETE FROM {setMode(OP_DELETE); resetQuery();} table_query where semicolon { return 0; };

/* UPDATE */
update: UPDATE {setMode(OP_UPDATE); resetQuery();} table_query 
        SET update_list where semicolon {return 0;};

update_list: update_assignment 
           | update_assignment ',' update_list;

update_assignment: OBJECT {adcUpdateColumn(yylval.strval);} 
                   RELACIONAL update_value;

update_value: VALUE {adcUpdateValue(yylval.strval);}
            | NUMBER {adcUpdateValue(yylval.strval);}
            | STRING {adcUpdateValue(yylval.strval);};

/* END */
%%
