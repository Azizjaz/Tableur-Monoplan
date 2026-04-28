#include <stdlib.h>
#include <stdio.h>
#include "stack.h"

/* 
 * Création d'une pile
 */
my_stack_t * stack_create(int nbMaxElement, int elementSize)
{
    my_stack_t *stack = malloc(sizeof(my_stack_t));
    if (!stack) {
        fprintf(stderr, "Erreur : allocation stack échouée\n");
        return NULL;
    }

    stack->capacity = nbMaxElement;
    stack->used = 0;
    stack->iterator_pos = 0;

    stack->values = malloc(nbMaxElement * elementSize);
    if (!stack->values) {
        fprintf(stderr, "Erreur : allocation stack->values échouée\n");
        free(stack);
        return NULL;
    }

    return stack;
}

/* 
 * Suppression d'une pile
 */
void stack_remove(my_stack_t *stack)
{
    if (!stack) return;

    free(stack->values);
    free(stack);
}
