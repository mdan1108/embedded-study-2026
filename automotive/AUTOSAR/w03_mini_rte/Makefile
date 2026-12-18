CC     = gcc
PYTHON ?= python
CFLAGS = -std=c99 -Wall -Wextra

fan: Rte.c main.c swc.c
	$(CC) $(CFLAGS) Rte.c main.c swc.c -o fan

Rte.c: swc.json rte_gen.py
	$(PYTHON) rte_gen.py swc.json

clean:
	rm -f fan fan.exe Rte.c Rte.h
