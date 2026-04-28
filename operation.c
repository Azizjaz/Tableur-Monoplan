#include <string.h>
#include <stdio.h>
#include "operation.h"
#include "stack.h"

            /*  Fonctions opérateurs */

void op_add(my_stack_t *s)
{
    double b = STACK_POP(s, double);
    double a = STACK_POP(s, double);
    STACK_PUSH(s, a + b, double);
}

void op_sub(my_stack_t *s)
{
    double b = STACK_POP(s, double);
    double a = STACK_POP(s, double);
    STACK_PUSH(s, a - b, double);
}

void op_mul(my_stack_t *s)
{
    double b = STACK_POP(s, double);
    double a = STACK_POP(s, double);
    STACK_PUSH(s, a * b, double);
}

void op_div(my_stack_t *s)
{
    double b = STACK_POP(s, double);
    double a = STACK_POP(s, double);

    if (b == 0) {
        fprintf(stderr, "Erreur : division par zéro.\n");
        STACK_PUSH(s, 0.0, double);
        return;
    }

    STACK_PUSH(s, a / b, double);
}

void op_mod(my_stack_t *s)
{
    int b = (int) STACK_POP(s, double);
    int a = (int) STACK_POP(s, double);

    if (b == 0) {
        fprintf(stderr, "Erreur : modulo par zéro.\n");
        STACK_PUSH(s, 0.0, double);
        return;
    }

    STACK_PUSH(s, (double)(a % b), double);
}

            /* Tableau des opérateurs */

operation_t operations[] = {
    { "+",   op_add },
    { "-",   op_sub },
    { "*",   op_mul },
    { "/",   op_div },
    { "mod", op_mod },
    { NULL,  NULL }
};

            /* Recherche d'opération  */

operation_t *get_operation(const char *symbol)
{
    if (!symbol)
        return NULL;

    for (int i = 0; operations[i].name != NULL; i++) {
        if (strcmp(symbol, operations[i].name) == 0)
            return &operations[i];
    }
    return NULL;
}
