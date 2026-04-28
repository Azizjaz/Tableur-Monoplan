#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "formule.h"
#include "calcul.h"
#include "operation.h"
#include "list.h"
#include "cell.h"

/* 
 * Libère tous les tokens d'une liste, puis la liste elle-même
*/
void free_tokens(node_t *list)
{
    node_t *n = list;

    while (n != NULL) {
        s_token *t = (s_token *) list_get_data(n);
        free(t);
        n = list_next(n);
    }

    list_destroy(list);
}

/* 
 * Nettoie les anciennes dépendances + les anciens tokens
 * d'une cellule avant de ré-analyser une nouvelle formule
  */
void reset_cell_formula(s_cell *cell)
{
    if (cell == NULL || cell->tokens == NULL) {
        return;
    }

    /* Retirer "cell" des listes dependents des anciennes références */
    node_t *n = cell->tokens;
    while (n != NULL) {
        s_token *t = (s_token *) list_get_data(n);

        if (t->type == TOKEN_REF && t->data.ref != NULL) {
            s_cell *old_ref = t->data.ref;
            /* old_ref->dependents contient un pointeur vers cell */
            old_ref->dependents = list_remove(old_ref->dependents, cell);
        }

        n = list_next(n);
    }

    /* Libérer la liste de tokens */
    free_tokens(cell->tokens);
    cell->tokens = NULL;
}

/* 
 * Teste si une chaîne représente un nombre (simplifié)
 * ex: "12", "-3", "+4.5", "3.14"
  */
static int is_number_token(const char *tok)
{
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }

    int i = 0;

    /* Signe éventuel */
    if (tok[i] == '+' || tok[i] == '-') {
        i++;
    }

    if (!isdigit((unsigned char)tok[i])) {
        return 0;
    }

    for (; tok[i] != '\0'; i++) {
        if (!isdigit((unsigned char)tok[i]) && tok[i] != '.') {
            return 0;
        }
    }

    return 1;
}

/* 
 * Analyse le texte d'une cellule :
 *  - si vide -> value = 0, pas de tokens
 *  - si nombre simple -> value = ce nombre, pas de tokens
 *  - si texte non numérique -> value = 0, pas de tokens
 *  - si commence par '=' -> formule en NPI à analyser
 */
void analyse_formule(s_cell *cell)
{
    if (cell == NULL) {
        return;
    }

    /* Nettoyer les anciens tokens + dépendances */
    reset_cell_formula(cell);

    /* Si pas de texte → valeur 0 et aucun token */
    if (cell->str == NULL || cell->str[0] == '\0') {
        cell->value  = 0.0;
        cell->tokens = NULL;
        return;
    }

    /* Si ce n'est PAS une formule (pas de '=') :
     *  - si c'est un nombre → on le stocke en value
     *  - sinon → chaîne "texte", value=0, pas de tokens
     */
    if (cell->str[0] != '=') {
        double val;
        if (sscanf(cell->str, "%lf", &val) == 1) {
            cell->value  = val;
            cell->tokens = NULL;
        } else {
            cell->value  = 0.0;
            cell->tokens = NULL;
        }
        return;
    }

    /* Ici, on sait que c'est une formule :
     * on enlève le premier caractère '='
     */
    char buffer[256];
    strncpy(buffer, cell->str + 1, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';

    /* Liste de tokens vide au départ */
    cell->tokens = list_create();

    /* Découpage par espaces */
    char *tok = strtok(buffer, " ");
    while (tok != NULL) {

        /* ----------- 1. Nombre ------------ */
        if (is_number_token(tok)) {
            double num = atof(tok);

            s_token *t = (s_token *) malloc(sizeof(s_token));
            if (!t) {
                fprintf(stderr, "Erreur : allocation token (nombre)\n");
                return;
            }

            t->type      = TOKEN_VALUE;
            t->data.cst  = num;

            cell->tokens = list_append(cell->tokens, t);
            tok = strtok(NULL, " ");
            continue;
        }

        /* ----------- 2. Référence de cellule (A1, B3, ...) ------------ */
        if (tok[0] >= 'A' && tok[0] <= 'Z' &&
            isdigit((unsigned char)tok[1])) {

            s_cell *ref = calcul_get_cell_from_ref(tok);
            if (!ref) {
                fprintf(stderr, "Référence invalide : %s\n", tok);
                tok = strtok(NULL, " ");
                continue;
            }

            s_token *t = (s_token *) malloc(sizeof(s_token));
            if (!t) {
                fprintf(stderr, "Erreur : allocation token (ref)\n");
                return;
            }

            t->type     = TOKEN_REF;
            t->data.ref = ref;

            /* La cellule 'ref' dépend maintenant de 'cell' */
            ref->dependents = list_append(ref->dependents, cell);

            cell->tokens = list_append(cell->tokens, t);
            tok = strtok(NULL, " ");
            continue;
        }

        /* ----------- 3. Opérateur ------------ */
        operation_t *op = get_operation(tok);
        if (op != NULL) {
            s_token *t = (s_token *) malloc(sizeof(s_token));
            if (!t) {
                fprintf(stderr, "Erreur : allocation token (op)\n");
                return;
            }

            t->type    = TOKEN_OPERATOR;
            t->data.op = op->apply;

            cell->tokens = list_append(cell->tokens, t);
            tok = strtok(NULL, " ");
            continue;
        }

        /* ----------- 4. Erreur : token inconnu ------------ */
        fprintf(stderr, "Erreur dans la formule : token inconnu [%s]\n", tok);
        tok = strtok(NULL, " ");
    }
}
