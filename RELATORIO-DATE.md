# Implementação do tipo DATE no uffsdb

Universidade Federal da Fronteira Sul
Ciência da Computação
Banco de Dados II
Prof. Geomar Schreiner

Grupo 3: Alexandre Teixeira dos Santos, Breno Mattiollo, Jan Carles e Lucas Bernart Almeida

Chapecó, 2026

## 1. O que foi pedido

O uffsdb não tinha um tipo para datas. A tarefa era aceitar o tipo `DATE` no `CREATE TABLE` e tratar esse tipo na cláusula `WHERE`. Partimos do branch `feat_26_2` do repositório LAD-UFFS/uffsdb e fizemos o trabalho no branch `feat/tipo-date` do nosso fork.

## 2. Estratégia

### Primeira ideia

A nossa primeira ideia foi guardar a data como um número inteiro, contando os dias a partir de 1/1/1900 (1/1/1900 seria o dia 1). Para isso teríamos uma struct com dia, mês e ano, uma função de validação, uma função de comparação que retorna -1, 0 ou 1 para usar no `WHERE` e funções para converter entre texto e número de dias.

Essa ideia funciona, mas teria que mexer em muitos lugares. O literal do `WHERE` chega como string (`'2026-12-08'`), e o `WHERE` do uffsdb não deixa comparar string com número. Então seria preciso descobrir, em cada comparação, se o outro lado é uma coluna de data para converter o literal. Também seria preciso converter de volta para texto no `SELECT`.

### O que fizemos

Decidimos guardar a data como texto no formato `AAAA-MM-DD`, que é o formato padrão do PostgreSQL. Cada data ocupa 11 bytes no disco (10 caracteres e o `\0`).

O motivo é que, nesse formato, a ordem alfabética é a mesma ordem das datas:

```
'1999-12-31' < '2001-03-15' < '2024-02-29'
```

O `WHERE` do uffsdb já compara strings com `strcmp`, então os operadores `=`, `!=`, `<`, `<=`, `>` e `>=` funcionam com datas sem precisar de uma função de comparação nova. No `SELECT` a data aparece do jeito que foi gravada.

Criamos um tipo novo, identificado pela letra `'T'` no esquema da tabela (`'D'` já era usado pelo `double`). Não usamos simplesmente um `VARCHAR(10)` porque aí o banco não teria como saber que precisa validar a data.

A parte nova de verdade é a validação. Na hora do `INSERT` e do `UPDATE`, a função `leData()` separa o texto em dia, mês e ano (na struct `tp_data`) e confere:

- se o formato é `AAAA-MM-DD`, com o traço nas posições certas e só dígitos no resto;
- se o mês está entre 1 e 12;
- se o dia existe naquele mês, contando o 29 de fevereiro só em ano bissexto (divisível por 4 e não por 100, ou divisível por 400).

Se a data não for válida, o comando é cancelado e aparece uma mensagem de erro.

## 3. Arquivos alterados

Não criamos nenhum arquivo de código novo. As alterações ficaram em 9 arquivos dentro de `Fonte/`:

| Arquivo | O que mudou |
|---|---|
| `interface/lex.l` | Token `DATE`. |
| `interface/yacc.y` | `DATE` na lista de tokens e na regra `type`, que chama `setColumnTypeCreate('T')`. |
| `types.h` | Struct `tp_data` com dia, mês e ano. |
| `macros.h` | `ERRO_NO_TIPO_DATA` (-23) e `TAMANHO_DATA` (11). |
| `misc.h` | Protótipos de `anoBissexto()`, `diasNoMes()` e `leData()`. |
| `misc.c` | Implementação dessas três funções. Em `drawline()`, o tipo `'T'` é impresso igual a string. |
| `sqlcommands.c` | `createTable()`: campo de `TAMANHO_DATA` bytes. `typesCompatible()` e `insert()`: aceitar string em coluna date. `finalizaInsert()`: validar com `leData()` e gravar a data. `validaTypesUpdate()`: validar a data no `UPDATE`. `adcResultado()` e `printConsulta()`: mostrar a data no `SELECT`. Verificação de PK e FK: comparar date como string. |
| `Expressao.c` | `buscaTipoObjecto()`, `substitui()` e `converter()`: a coluna date é tratada como string no `WHERE`. |
| `dictionary.c` | `insereValor()`: tamanho do valor de uma coluna date. `printTable()`: mostrar `date` no `\t`. |

## 4. Como usar

```sql
CREATE TABLE PESSOA (id INTEGER PRIMARY KEY, nome VARCHAR(20), nascimento DATE);
INSERT INTO PESSOA VALUES (1, 'ana', '2001-03-15');
SELECT * FROM PESSOA WHERE nascimento > '2000-01-01';
UPDATE PESSOA SET nascimento = '2000-06-10' WHERE id = 1;
```

A data sempre vai entre aspas e no formato `AAAA-MM-DD`, com zeros à esquerda (`'2026-01-05'`, não `'2026-1-5'`).

## 5. Testes

Compilamos com `make` no Ubuntu (WSL) e rodamos os comandos abaixo com o banco vazio. Tiramos da saída as linhas em branco e a mensagem de abertura do uffsdb.

```
uffsdb=# CREATE TABLE PESSOA (id INTEGER PRIMARY KEY, nome VARCHAR(20), nascimento DATE);
CREATE TABLE
uffsdb=# INSERT INTO PESSOA VALUES (1, 'ana', '2001-03-15');
INSERT 0 1
uffsdb=# INSERT INTO PESSOA VALUES (2, 'bia', '1999-12-31');
INSERT 0 1
uffsdb=# INSERT INTO PESSOA VALUES (3, 'caio', '2024-02-29');
INSERT 0 1
uffsdb=# INSERT INTO PESSOA VALUES (4, 'erro', '2023-02-29');
ERROR: invalid date "2023-02-29" for column "nascimento". Expected format: YYYY-MM-DD.
uffsdb=# INSERT INTO PESSOA VALUES (5, 'erro', '15/03/2001');
ERROR: invalid date "15/03/2001" for column "nascimento". Expected format: YYYY-MM-DD.
uffsdb=# INSERT INTO PESSOA VALUES (6, 'erro', '2001-13-01');
ERROR: invalid date "2001-13-01" for column "nascimento". Expected format: YYYY-MM-DD.
uffsdb=# INSERT INTO PESSOA VALUES (7, 'erro', 20010315);
ERROR: data type invalid to column 'nascimento' of relation 'pessoa' (expected: T, received: I).
uffsdb=# INSERT INTO PESSOA (id, nome, nascimento) VALUES (9, 'lista', '2010-10-10');
INSERT 0 1
uffsdb=# INSERT INTO PESSOA (id, nome, nascimento) VALUES (10, 'erro', '2010-10-32');
ERROR: invalid date "2010-10-32" for column "nascimento". Expected format: YYYY-MM-DD.
uffsdb=# SELECT * FROM PESSOA;
 id         | nome                 | nascimento
------------+----------------------+----------------------
 1          | ana                  | 2001-03-15
 2          | bia                  | 1999-12-31
 3          | caio                 | 2024-02-29
 9          | lista                | 2010-10-10
 4 Rows.
uffsdb=# SELECT * FROM PESSOA WHERE nascimento > '2000-01-01';
 id         | nome                 | nascimento
------------+----------------------+----------------------
 1          | ana                  | 2001-03-15
 3          | caio                 | 2024-02-29
 9          | lista                | 2010-10-10
 3 Rows.
uffsdb=# SELECT * FROM PESSOA WHERE nascimento <= '2001-03-15';
 id         | nome                 | nascimento
------------+----------------------+----------------------
 1          | ana                  | 2001-03-15
 2          | bia                  | 1999-12-31
 2 Rows.
uffsdb=# SELECT * FROM PESSOA WHERE nascimento = '1999-12-31';
 id         | nome                 | nascimento
------------+----------------------+----------------------
 2          | bia                  | 1999-12-31
 1 Row.
uffsdb=# SELECT nome FROM PESSOA WHERE nascimento >= '2001-01-01' AND id > 1;
 nome
----------------------
 caio
 lista
 2 Rows.
uffsdb=# UPDATE PESSOA SET nascimento = '2000-06-10' WHERE id = 2;
UPDATED 1 row
uffsdb=# UPDATE PESSOA SET nascimento = '2000-02-30' WHERE id = 2;
ERROR: invalid date "2000-02-30" for column "nascimento". Expected format: YYYY-MM-DD.
UPDATE aborted due to type validation error.
uffsdb=# DELETE FROM PESSOA WHERE nascimento < '2001-01-01';
DELETED 1 row
uffsdb=# SELECT * FROM PESSOA;
 id         | nome                 | nascimento
------------+----------------------+----------------------
 1          | ana                  | 2001-03-15
 3          | caio                 | 2024-02-29
 9          | lista                | 2010-10-10
 3 Rows.
uffsdb=# \t pessoa
	  Table "public.pessoa"
 Column             | Type         | Modifiers
--------------------+--------------+-----------
  id                |  integer     | not null
  nome              |  varchar(20) | null
  nascimento        |  date        | null
Indexes:
	"pessoa_pkey" PRIMARY KEY (id)
uffsdb=# \q
```

Depois saímos e abrimos o uffsdb de novo, sem apagar a pasta `data`, para ver se as datas continuavam gravadas:

```
uffsdb=# SELECT * FROM PESSOA;
 id         | nome                 | nascimento
------------+----------------------+----------------------
 1          | ana                  | 2001-03-15
 3          | caio                 | 2024-02-29
 9          | lista                | 2010-10-10
 3 Rows.
uffsdb=# INSERT INTO PESSOA VALUES (8, 'novo', '2026-12-08');
INSERT 0 1
uffsdb=# SELECT * FROM PESSOA WHERE nascimento > '2020-01-01';
 id         | nome                 | nascimento
------------+----------------------+----------------------
 3          | caio                 | 2024-02-29
 8          | novo                 | 2026-12-08
 2 Rows.
uffsdb=# SELECT nome FROM PESSOA WHERE nascimento != '2024-02-29';
 nome
----------------------
 ana
 lista
 novo
 3 Rows.
uffsdb=# SELECT nome FROM PESSOA WHERE nascimento < '2011-01-01';
 nome
----------------------
 ana
 lista
 2 Rows.
```

## 6. Limitações

- A data precisa estar sempre no formato `AAAA-MM-DD`. Outros formatos, como `DD/MM/AAAA`, são recusados no `INSERT` e no `UPDATE`.
- O valor escrito no `WHERE` não é validado. Uma consulta como `WHERE nascimento > '08/12/2026'` não dá erro, mas compara os textos e retorna um resultado errado.
- Cada data ocupa 11 bytes, contra 4 bytes se fosse guardada como número de dias.
- Não é possível fazer contas com datas, como somar dias ou calcular a diferença entre duas datas. A tarefa não pedia isso, mas, se for preciso no futuro, a ideia de contar os dias a partir de 1900 pode ser feita em cima da struct `tp_data` e da função `leData()` que já existem.

## 7. Conclusão

O uffsdb agora aceita colunas do tipo `DATE`, valida as datas no `INSERT` e no `UPDATE` e permite usar datas no `WHERE` com todos os operadores de comparação. Guardar a data como texto no formato `AAAA-MM-DD` deixou a mudança pequena, porque aproveitamos a comparação de strings que o banco já tinha.
