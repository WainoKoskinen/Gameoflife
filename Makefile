# --- Makefile for Game of Life project ---

# Kääntäjä ja asetukset
CC = gcc
CFLAGS = -Wall -Wextra -std=c11

# Lähdekoodit ja objektitiedostot
SRCS = main.c gameoflife1.c menuu.c file.c
OBJS = $(SRCS:.c=.o)

# Lopullisen ohjelman nimi
TARGET = gameoflife

# Oletustavoite: käännä ohjelma
all: $(TARGET)

# Linkitys: yhdistää kaikki objektitiedostot
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) -lncurses

# Yleinen sääntö .c -> .o
%.o: %.c Boardsize.h filemenu.h
	$(CC) $(CFLAGS) -c $< -o $@

# Poistaa väliaikaiset tiedostot
clean:
	rm -f $(OBJS) $(TARGET) *.gch
