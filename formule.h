#ifndef _FORMULE_H_
#define _FORMULE_H_

#include "cell.h"
#include "stack.h"
#include "list.h"

/* Types possibles pour un token */
typedef enum {
    TOKEN_VALUE,      /* une constante numérique */
    TOKEN_REF,        /* une référence vers une autre cellule */
    TOKEN_OPERATOR    /* un opérateur (+, -, *, /, mod, ...) */
} token_type_t;

/* Un token de formule */
typedef struct token {
    token_type_t type;
    union {
        double   cst;                 /* valeur numérique */
        s_cell  *ref;                 /* pointeur vers une cellule */
        void   (*op)(my_stack_t *st); /* pointeur de fonction opérateur */
    } data;
} s_token;

/* Analyse le texte de la cellule et crée la liste de tokens */
void analyse_formule(s_cell *cell);

/* Supprime les anciennes dépendances + tokens d'une cellule */
void reset_cell_formula(s_cell *cell);

/* Libère tous les tokens d'une liste + la liste elle-même */
void free_tokens(node_t *list);

#endif
