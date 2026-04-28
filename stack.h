/* 
 * Gestion d'une pile LIFO (Last-In First-Out)
 */
 #ifndef _STACK_H_
 #define _STACK_H_
 
 typedef struct  {
     int capacity;        /* nombre maximum d'éléments */
     int used;            /* nombre d'éléments actuellement empilés */
     void *values;        /* tableau générique d'éléments */
     int iterator_pos;    /* position pour l'itérateur */
 } my_stack_t;
 
 
 /* 
  * Création de pile (macro + fonction)
  */
 #define STACK_CREATE(nbMaxElement, type) stack_create(nbMaxElement, sizeof(type))
 my_stack_t * stack_create(int nbMaxElement, int elementSize);
 
 
 /* 
  * Suppression de pile
  */
 #define STACK_REMOVE(stack) stack_remove(stack)
 void stack_remove(my_stack_t *stack);
 

 #define STACK_CAPACITY(stack)        ((stack)->capacity)
 #define STACK_IS_EMPTY(stack)        ((stack)->used == 0)
 #define STACK_VALUE_AVAILABLE(stack) ((stack)->used > 0)
 #define STACK_MEM_USED(stack)        ((stack)->used)
 #define STACK_MEM_AVAILABLE(stack)   ((stack)->capacity - (stack)->used)
 
 
 /* 
  * PUSH : empile une valeur
  * Retourne 1 si OK, 0 si pile pleine
  * 
  */
 #define STACK_PUSH(stack, val, type)                            \
 ( (stack)->used < (stack)->capacity ?                           \
     (((type *)(stack)->values)[ (stack)->used++ ] = (type)(val), 1) : \
     0 )
 
 /*
  * POP : dépile une valeur 
  * Retourne la valeur, ou 0 si pile vide
  * 
  */
 #define STACK_POP(stack, type)                                  \
 ( (stack)->used > 0 ?                                           \
     ((type *)(stack)->values)[ --((stack)->used) ] :            \
     (type)0 )
 
 /* 
  * POP2 : version qui stocke dans une variable 
  */
 #define STACK_POP2(stack, var, type)                            \
 ( (stack)->used > 0 ?                                           \
     ( (var) = ((type *)(stack)->values)[ --((stack)->used) ], 1 ) : \
     0 )
 
 
 /* 
  * Itérateur
  */
 #define STACK_INIT_ITERATOR(stack)   ((stack)->iterator_pos = 0)
 
 #define STACK_ITERATE(stack, var, type)                         \
 ( (stack)->iterator_pos < (stack)->used ?                       \
     ( (var) = ((type *)(stack)->values)[ (stack)->iterator_pos++ ], 1) : \
     0 )
 
 
 #endif
 