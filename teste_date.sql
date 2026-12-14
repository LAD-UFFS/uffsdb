CREATE TABLE eventos (id INTEGER PRIMARY KEY, nome VARCHAR(20), data_evento DATE);
\t eventos

INSERT INTO eventos VALUES (1, 'Prova BD2', '2026-12-05');
INSERT INTO eventos VALUES (2, 'Bissexto', '2024-02-29');
INSERT INTO eventos VALUES (3, 'Invalida', '2026-02-29');
INSERT INTO eventos VALUES (4, 'Mes invalido', '2026-13-01');
INSERT INTO eventos VALUES (5, 'Formato errado', '05-12-2026');
INSERT INTO eventos (id, nome) VALUES (6, 'Sem data');
INSERT INTO eventos (id, data_evento, nome) VALUES (7, '2025-01-15', 'Ano passado');

SELECT * FROM eventos;
SELECT * FROM eventos WHERE data_evento >= '2026-01-01';
SELECT * FROM eventos WHERE data_evento >= '2024-01-01' AND data_evento <= '2025-12-31';
SELECT * FROM eventos WHERE data_evento = '2024-02-29';
SELECT * FROM eventos WHERE data_evento = '2026-02-29';
SELECT * FROM eventos WHERE data_evento = 'abc';
SELECT * FROM eventos WHERE data_evento = nome;
SELECT * FROM eventos WHERE data_evento = 2026;

UPDATE eventos SET data_evento = '2026-12-10' WHERE id = 6;
UPDATE eventos SET data_evento = '2026-04-31' WHERE id = 1;
DELETE FROM eventos WHERE data_evento < '2025-01-01';
SELECT * FROM eventos;

CREATE TABLE feriados (dia DATE PRIMARY KEY, desc VARCHAR(20));
INSERT INTO feriados VALUES ('2026-12-25', 'Natal');
INSERT INTO feriados VALUES ('2026-12-25', 'Duplicado');
SELECT * FROM feriados;

CREATE TABLE agenda (id INTEGER PRIMARY KEY, dia_feriado DATE, FOREIGN KEY (dia_feriado) REFERENCES feriados(dia));
INSERT INTO agenda VALUES (1, '2026-12-25');
INSERT INTO agenda VALUES (2, '2026-01-01');
SELECT * FROM agenda;

\q
