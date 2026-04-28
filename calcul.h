#ifndef _CALCUL_H_
#define _CALCUL_H_

#include "list.h"
#include "cell.h"

#define MAX_ROWS 50
#define MAX_COLS 26

/* --------------------------------------------------------------
 * STRUCTURE PRINCIPALE : État global du tableur
 * -------------------------------------------------------------- */
typedef struct {
    const char *filename;                 /* nom du fichier associé */
    int rows;                             /* nombre de lignes utiles */
    int cols;                             /* nombre de colonnes utiles */
    s_cell *grid[MAX_ROWS][MAX_COLS];     /* matrice des cellules */
    node_t *used_cells;                   /* liste des cellules réellement utilisées */
} calcul_t;

/* --------------------------------------------------------------
 * VARIABLE GLOBALE DÉFINIE DANS calcul.c
 * -------------------------------------------------------------- */
extern calcul_t g_calcul;

/* --------------------------------------------------------------
 * FONCTIONS PUBLIQUES (utilisables par tout le programme)
 * -------------------------------------------------------------- */

/* Initialisation du tableur */
void calcul_init(int rows, int cols, const char *filename);

/* Ajout d'une cellule dans la liste used_cells */
void calcul_register_cell(s_cell *c);

/* Accès à une cellule via (ligne, colonne) */
s_cell *calcul_get_cell_rc(int row, int col);

/* Accès à une cellule via une référence "A1", "B3", ... */
s_cell *calcul_get_cell_from_ref(const char *ref);

/* JALON 2 : évalue une cellule via ses tokens (NPI + pile) */
double eval_cell(s_cell *cell);

/* JALON 3 : évalue Sinit et toutes les cellules qui en dépendent */
void eval_depuis_cellule(s_cell *Sinit);

/* --------------------------------------------------------------
 * NOTE (Jalon 3) :
 * Les fonctions suivantes sont INTERNES à calcul.c :
 *   - list_contains_cell()
 *   - collect_sous_graphe_rec()
 *   - build_sous_graphe()
 *   - compute_degres_negatifs()
 * Elles restent static dans calcul.c et ne doivent PAS être
 * appelées directement par d'autres modules.
 * -------------------------------------------------------------- */

#endif
