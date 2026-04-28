CC      = gcc
CFLAGS  = -Wall -Wextra -g
LDFLAGS = -lm

# Liste des modules du projet
OBJ = list.o stack.o cell.o operation.o calcul.o formule.o main.o

# Programme final
main : $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o main $(LDFLAGS)

# Règle générique : transforme .c en .o
%.o : %.c
	$(CC) $(CFLAGS) -c $<

# Nettoyage
clean :
	rm -f *.o main
