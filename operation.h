#ifndef _OPERATION_H_
#define _OPERATION_H_

#include "stack.h"

typedef struct {
    const char *name;                    /* symbole opérateur */
    void (*apply)(my_stack_t *stack);    /* fonction associée */
} operation_t;

/* Liste globale d'opérateurs */
extern operation_t operations[];

/* Fonctions opérateurs */
void op_add(my_stack_t *s);
void op_sub(my_stack_t *s);
void op_mul(my_stack_t *s);
void op_div(my_stack_t *s);
void op_mod(my_stack_t *s);

/* Recherche d’un opérateur par son nom */
operation_t *get_operation(const char *symbol);

#endif
