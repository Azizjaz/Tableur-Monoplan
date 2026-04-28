#include "list.h"

/* Creation d'une liste vide */
node_t * list_create(void)
{
    return NULL;
}

/* Lire la donnee d'un noeud */
void * list_get_data(const node_t *node)
{
    if (node == NULL){
        return NULL;
    }    
    return node->data;
}

/* Ecrire la donnee dans un noeud */
void list_set_data(node_t *node, void *data)
{
    if (node != NULL){
        node->data = data;
    }
}

/* Obtenir le noeud suivant */
node_t * list_next(node_t *node)
{
    if (node == NULL){
        return NULL;
    }
    return node->next;
}

/* Insertion en tete */
node_t * list_insert(node_t *head, void *data)
{
    node_t *new = malloc(sizeof(node_t));
    if (new == NULL){
        return head;
    }
    new->data = data;
    new->next = head;

    return new;
}

/* Ajout en queue */
node_t * list_append(node_t *head, void *data)
{
    node_t *new = malloc(sizeof(node_t));
    node_t *pt;

    if (new == NULL){
        return head;
    }
    new->data = data;
    new->next = NULL;

    if (head == NULL){
        return new;
    }
    pt = head;
    while (pt->next != NULL){
        pt = pt->next;
    }
    pt->next = new;
    return head;
}

/* Suppression de la tete */
node_t * list_headRemove(node_t *head)
{
    node_t *tmp;

    if (head == NULL){
        return NULL;
    }
    tmp = head->next;
    free(head);

    return tmp;
}

/* Suppression de la premiere occurrence */
node_t * list_remove(node_t *head, void *data)
{
    node_t *pt = head;
    node_t *prev = NULL;

    while (pt != NULL) {
        if (pt->data == data) {
            if (prev == NULL) {
                head = pt->next;
            } else {
                prev->next = pt->next;
            }
            free(pt);
            return head;
        }
        prev = pt;
        pt = pt->next;
    }
    return head;
}

/* Destruction complete */
void list_destroy(node_t *head)
{
    node_t *tmp;

    while (head != NULL) {
        tmp = head->next;
        free(head);
        head = tmp;
    }
}
void list_print(node_t *head, void (*fct)(void *))
{
    node_t *pt = head;

    while (pt != NULL) {
        (*fct)(list_get_data(pt));
        pt = list_next(pt);
    }
}