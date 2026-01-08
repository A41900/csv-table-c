# Compilador
CC = cc

# Flags
CFLAGS   = -Wall -Wextra -std=c11 -g -fPIC
CPPFLAGS =
LDFLAGS  =
LDLIBS   = -lcsv

# Biblioteca
LIB = libtable.so

# Detetar sistema operativo
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    SHARED_FLAG = -dynamiclib
    CPPFLAGS += -I/opt/homebrew/include
    LDFLAGS  += -L/opt/homebrew/lib
else
    SHARED_FLAG = -shared
endif

# --------- alvos ---------

all: libtable.so main

# --------- biblioteca ---------

libtable.so: table.o table_csv.o table_filter.o buffer.o
	$(CC) $(SHARED_FLAG) -o libtable.so table.o table_csv.o table_filter.o buffer.o $(LDFLAGS) $(LDLIBS)

table.o: table.c table.h table_priv.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c table.c -o table.o

table_csv.o: table_csv.c table.h table_priv.h buffer.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c table_csv.c -o table_csv.o

table_filter.o: table_filter.c table.h table_priv.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c table_filter.c -o table_filter.o

buffer.o: buffer.c buffer.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c buffer.c -o buffer.o

# --------- main ---------

main: main.o libtable.so
	$(CC) main.o -L. -ltable -o main

main.o: main.c table.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c main.c -o main.o

# --------- limpeza ---------

clean:
	rm -f *.o libtable.so main
