#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

#include "calcul.h"
#include "stack.h"
#include "formule.h"
#include "operation.h"
#include "list.h"
#include "cell.h"

/* ------------------------------------------------------------------
 * Module calcul : gestion de l'etat global du tableur
 * ------------------------------------------------------------------ */

/* Definition de la variable globale du tableur */
calcul_t g_calcul;

/* ------------------------------------------------------------------
 * calcul_init
 * ------------------------------------------------------------------ */
void calcul_init(int rows, int cols, const char *filename)
{
    /* Informations generales du tableur */
    g_calcul.filename   = filename;
    g_calcul.rows       = rows;
    g_calcul.cols       = cols;
    g_calcul.used_cells = NULL;

    /* Mise a NULL de toutes les cases de la grille */
    for (int i = 0; i < MAX_ROWS; ++i) {
        for (int j = 0; j < MAX_COLS; ++j) {
            g_calcul.grid[i][j] = NULL;
        }
    }
}

/* ------------------------------------------------------------------
 * calcul_register_cell
 * ------------------------------------------------------------------ */
void calcul_register_cell(s_cell *c)
{
    g_calcul.used_cells = list_append(g_calcul.used_cells, c);
}

/* ------------------------------------------------------------------
 * calcul_get_cell_rc
 * ------------------------------------------------------------------ */
s_cell *calcul_get_cell_rc(int row, int col)
{
    /* Verification des bornes en lignes et colonnes */
    if (row < 0 || row >= g_calcul.rows) {
        return NULL;
    }
    if (col < 0 || col >= g_calcul.cols) {
        return NULL;
    }

    /* Creation a la demande si la cellule n'existe pas encore */
    if (g_calcul.grid[row][col] == NULL) {
        g_calcul.grid[row][col] = creer_cell();
        calcul_register_cell(g_calcul.grid[row][col]);
    }

    return g_calcul.grid[row][col];
}

/* ------------------------------------------------------------------
 * calcul_get_cell_from_ref
 * ------------------------------------------------------------------ */
s_cell *calcul_get_cell_from_ref(const char *ref)
{
    if (ref == NULL || ref[0] == '\0') {
        return NULL;
    }

    /* Colonne = 1er caractere, doit etre une lettre majuscule A..Z */
    char col_char = ref[0];
    if (col_char < 'A' || col_char > 'Z') {
        return NULL;
    }

    int col = col_char - 'A';

    /* Ligne = partie numerique de la chaine, commence a ref+1 */
    int row = atoi(ref + 1) - 1;  /* "1" -> 0, "2" -> 1, etc. */

    return calcul_get_cell_rc(row, col);
}

/* ------------------------------------------------------------------
 * eval_cell  (Jalon 2)
 * ------------------------------------------------------------------ */
double eval_cell(s_cell *cell)
{
    if (cell == NULL) {
        return 0.0;
    }

    /* Cas sans formule : pas de tokens, on renvoie la valeur brute */
    if (cell->tokens == NULL) {
        return cell->value;
    }

    /* Creation d'une pile pour l'evaluation en NPI */
    my_stack_t *st = STACK_CREATE(128, double);
    if (!st) {
        fprintf(stderr, "Erreur : creation de pile echouee.\n");
        return 0.0;
    }

    /* Parcours de la liste de tokens de la cellule */
    node_t *n = cell->tokens;

    while (n != NULL) {
        s_token *tok = (s_token *) list_get_data(n);

        switch (tok->type) {

        case TOKEN_VALUE:
            /* Token = constante numerique : on empile la valeur */
            STACK_PUSH(st, tok->data.cst, double);
            break;

        case TOKEN_REF: {
            /* Token = reference de cellule */
            double v = eval_cell(tok->data.ref);
            STACK_PUSH(st, v, double);
            break;
        }

        case TOKEN_OPERATOR:
            /* Token = operateur, applique sur la pile */
            if (tok->data.op != NULL) {
                tok->data.op(st);
            }
            break;
        }

        /* Token suivant dans la liste */
        n = list_next(n);
    }

    /* Resultat final = dernier element de la pile */
    double result = STACK_POP(st, double);

    /* On libere la pile */
    STACK_REMOVE(st);

    /* On met a jour la valeur numerique de la cellule */
    cell->value = result;

    return result;
}

/* ==================================================================
 *  JALON 3 : Evaluation via le graphe de dependances
 * ================================================================== */

/* Teste si une cellule est deja presente dans la liste X */
static int list_contains_cell(node_t *X, s_cell *cell)
{
    node_t *n = X;
    while (n != NULL) {
        s_cell *c = (s_cell *) list_get_data(n);//on récupère la cellule stock dans le nœud couran.
        if (c == cell) {
            return 1;   /* trouve */
        }
        n = list_next(n);//noeud suivnt
    }
    return 0;          
}

/* construit récursivement le sous-grraphe des successeurs en partant de start. Ajoute start dans X si absent, puis fait de même pour tous ses successeurs. */
static void collect_sous_graphe_rec(s_cell *start, node_t **X)
{
    if (start == NULL || X == NULL) {//param invalid
        return;
    }

    /* Si la cellule est deja dans X */
    if (list_contains_cell(*X, start)) {
        return;
    }

    /* Ajout de la cellule courante au sous-graphe X */
    *X = list_append(*X, start);

    /* Pour chaque successeur (cellule dependante) */
    node_t *n = start->dependents;//on récupère la liste de successeurs"dependant"puis on parcours tous les sucss .
    while (n != NULL) {
        s_cell *succ = (s_cell *) list_get_data(n);//succcourant
        collect_sous_graphe_rec(succ, X);
        n = list_next(n);
    }
}

/* point d’entrée pour construire la liste des cellules du sous-grraphe (successeurs + cellinit) en appelant la récursion.  */
static node_t *build_sous_graphe(s_cell *cellinit)
{
    node_t *X = NULL;
    collect_sous_graphe_rec(cellinit, &X);
    return X;
}

/* ,incrémente le deg_neg du successeur. Cela correspond au nombre de prédécesseurs dans X */
static void compute_degres_negatifs(node_t *X)
{
    node_t *n;


    /* 2) Pour chaque arc S -> Sj dans X, on incremente deg_neg de Sj */
    n = X;
    while (n != NULL) {
        s_cell *S = (s_cell *) list_get_data(n);//On récupère la cellule correspondante au nœud n.Ici on l’appelle S = cellule “source” des arcs (prédécesseur).

        node_t *arc = S->dependents;//pour chaque cellule S, on parcourt ses successeurs.
        while (arc != NULL) {
            s_cell *Sj = (s_cell *) list_get_data(arc);//On récupère la cellule successeur Sj (celle qui dépend de S).

            /* On vérifie que Sj appartient bien au sous-graphe X.*/
            if (list_contains_cell(X, Sj)) {
                Sj->deg_neg += 1;
            }

            arc = list_next(arc);
        }

        n = list_next(n);
    }
}

/* ------------------------------------------------------------------
 * évalue toutes les cellules du sous-grraphe accessible depuis cellinit dans un ordre topologique
  Construit le sous-grraphe,
   calcule les degrés négatifs,
  démarre une file avec cellinit, 
  évalue chaque cellule (via eval_cell),
  décrémente les deg_neg de ses successeurs et ajoute en file ceux qui atteignent 0,
  jusqu’à traiter tout le sous-grraphe, puis libère la liste X (pas les cellules).
 * ------------------------------------------------------------------ */
void eval_depuis_cellule(s_cell *cellinit)
{
    if (cellinit == NULL) {
        return;
    }

    /* 1) Construire le sous-graphe X de cellinit */
    node_t *X = build_sous_graphe(cellinit);

    /* 2) Calculer les degres negatifs deg_neg pour toutes les cellules de X */
    compute_degres_negatifs(X);

    /* 3) Liste de travail (file) : on commence par cellinit */
    node_t *liste = list_create();
    liste = list_append(liste, cellinit);

    /* 4) Boucle principale de tri topologique + evaluation */
    while (liste != NULL) {

        /* On prend une cellule S dans la liste (ici la tete) */
        s_cell *S = (s_cell *) list_get_data(liste);
        liste = list_headRemove(liste);

        /* On evalue S en utilisant eval_cell (Jalon 2) */
        eval_cell(S);

        
        node_t *arc = S->dependents;//on prend les cellules qui dépendent de S.
        while (arc != NULL) {
            s_cell *Sj = (s_cell *) list_get_data(arc);//On récupère une cellule successeur Sj à partir du nœud courant arc

            /* On ne traite que les cellules appartenant au sous-graphe X */
            if (list_contains_cell(X, Sj)) {

                /* On decremente le degre negatif de Sj */
                Sj->deg_neg -= 1;

                /* Si tous ses predecesseurs ont ete traites,
                 * on peut ajouter Sj a la liste de travail.
                 */
                if (Sj->deg_neg == 0) {
                    liste = list_append(liste, Sj);
                }
            }

            arc = list_next(arc);
        }
    }

    /* On libere uniquement la liste X (les cellules restent valides) */
    list_destroy(X);
}