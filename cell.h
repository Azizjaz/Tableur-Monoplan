#ifndef _CELL_H_
#define _CELL_H_

#include "list.h"

/* Representation d'une cellule du tableur */
typedef struct cell {
    char *str;             /* contenu brut : nombre, texte ou formule */
    double value;          /* valeur numerique resultat du calcul */
    node_t *tokens;        /* liste des tokens de la formule (NPI) */
    node_t *dependents;    /* liste des cellules qui dependent de moi (successeurs) */
    int deg_neg;           /* degre negatif dans le sous-graphe (Jalon 3) */
} s_cell;

/* Initialise une cellule existante */
void init_cell(s_cell *c);

/* Alloue et initialise une cellule vide */
s_cell *creer_cell(void);

#endif
/*deg_neg est le nombre de dépendances restantes d'une cellule.
Tant qu’il est >0, la cellule ne peut pas être évaluée.
Le tri topologique décrémente deg_neg à chaque fois qu’un prédécesseur est calculé, et lorsqu’il atteint 0, la cellule devient calculable.
C’est ce qui garantit l’ordre correct d’évaluation.*/