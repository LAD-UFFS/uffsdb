LDLIBS = -lfl -lm -pthread -lreadline
CFLAGS = -Wall -g -Iinclude

all: uffsdb

debug: interface/y.tab.c interface/y.tab.h interface/lex.yy.c *.c *.h
	gcc -DDEBUG *.c $(CFLAGS) interface/*.c $(LDLIBS) -o uffsdb

uffsdb: interface/y.tab.c interface/y.tab.h interface/lex.yy.c *.c *.h
	gcc *.c $(CFLAGS) interface/*.c $(LDLIBS) -o uffsdb

interface/y.tab.c interface/y.tab.h: interface/lex.l interface/yacc.y
	lex -o interface/lex.yy.c interface/lex.l
	yacc -d -o interface/y.tab.c interface/yacc.y

teste_date: tests/teste_date.c date.c date.h
	gcc $(CFLAGS) tests/teste_date.c date.c -o tests/teste_date
	./tests/teste_date

teste_insert_date: tests/teste_insert_date.c sqlcommands.c dictionary.c misc.c buffer.c memoryContext.c Utility.c bufferManager.c btree.c date.c database.c Expressao.c interface/*.c
	gcc $(CFLAGS) tests/teste_insert_date.c sqlcommands.c dictionary.c misc.c buffer.c memoryContext.c Utility.c bufferManager.c btree.c date.c database.c Expressao.c interface/*.c $(LDLIBS) -o tests/teste_insert_date
	./tests/teste_insert_date

teste_update_date: tests/teste_update_date.c sqlcommands.c date.c Utility.c memoryContext.c
	gcc $(CFLAGS) -ffunction-sections -fdata-sections tests/teste_update_date.c sqlcommands.c date.c Utility.c memoryContext.c -Wl,--gc-sections -o tests/teste_update_date
	./tests/teste_update_date

teste_where_date: tests/teste_where_date.c sqlcommands.c dictionary.c misc.c buffer.c memoryContext.c Utility.c bufferManager.c btree.c date.c database.c Expressao.c interface/*.c
	gcc $(CFLAGS) tests/teste_where_date.c sqlcommands.c dictionary.c misc.c buffer.c memoryContext.c Utility.c bufferManager.c btree.c date.c database.c Expressao.c interface/*.c $(LDLIBS) -o tests/teste_where_date
	./tests/teste_where_date

clean:
	rm uffsdb -f
	rm data/ -RIf
	rm interface/y.tab.c interface/y.tab.h interface/lex.yy.c

