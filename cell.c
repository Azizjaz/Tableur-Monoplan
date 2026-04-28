#include <stdlib.h>
#include <stdio.h>
#include "cell.h"

/* 
 * Initialise une cellule déjà allouée
*/
void init_cell(s_cell *c)
{
    if (!c) return;

    c->str = NULL;
    c->value = 0.0;
    c->tokens = list_create();
    c->dependents = list_create();
    c->deg_neg =0 ;
}

/* 
 * Alloue une nouvelle cellule et l'initialise
*/
s_cell *creer_cell(void)
{
    s_cell *cell = malloc(sizeof(s_cell));
    if (!cell) {
        fprintf(stderr, "Erreur : allocation cellule échouée.\n");
        exit(EXIT_FAILURE);
    }

    init_cell(cell);
    return cell;
}
