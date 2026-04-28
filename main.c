#include <stdio.h>
#include <stdlib.h>
#include "calcul.h"
#include "cell.h"
#include "formule.h"

int main(void)
{
    /* Initialisation du tableur : 10 lignes, 5 colonnes */
    calcul_init(10, 5, "feuille_test.txt");

    printf("=== CONFIGURATION INITIALE ===\n");
    printf("A1 = 10\n");
    printf("B1 = 5\n");
    printf("C1 = = A1 B1 +     (depend de A1 et B1)\n");
    printf("A2 = = C1 2 *      (depend de C1)\n");
    printf("B2 = = A1 4 -      (depend de A1)\n");
    printf("C2 = = A2 B2 +     (depend de A2 et B2)\n");
    printf("A3 = 100           (constante)\n");
    printf("B3 = = C2 A3 -     (depend de C2 et A3)\n");
    printf("C3 = 42            (independante)\n\n");

    /* Definition des cellules + texte brut (str) */
    s_cell *A1 = calcul_get_cell_from_ref("A1"); A1->str = "10";
    s_cell *B1 = calcul_get_cell_from_ref("B1"); B1->str = "5";
    s_cell *C1 = calcul_get_cell_from_ref("C1"); C1->str = "= A1 B1 +";

    s_cell *A2 = calcul_get_cell_from_ref("A2"); A2->str = "= C1 2 *";
    s_cell *B2 = calcul_get_cell_from_ref("B2"); B2->str = "= A1 4 -";
    s_cell *C2 = calcul_get_cell_from_ref("C2"); C2->str = "= A2 B2 +";

    s_cell *A3 = calcul_get_cell_from_ref("A3"); A3->str = "100";
    s_cell *B3 = calcul_get_cell_from_ref("B3"); B3->str = "= C2 A3 -";
    s_cell *C3 = calcul_get_cell_from_ref("C3"); C3->str = "42";

    /* Construit les tokens + les dependances (graphe) */
    analyse_formule(A1);
    analyse_formule(B1);
    analyse_formule(C1);

    analyse_formule(A2);
    analyse_formule(B2);
    analyse_formule(C2);

    analyse_formule(A3);
    analyse_formule(B3);
    analyse_formule(C3);

    printf("Graphe de dependances construit.\n\n");

    /* =========================================================
       SCENARIO 1 : A1 = 10
       ========================================================= */
    printf("=== SCENARIO 1 : A1 = 10 ===\n");
    printf("Appel de eval_depuis_cellule(A1)...\n\n");

    /*
     * ⬇️ TRi TOPOLOGIQUE (Jalon 3)
     * Cette fonction :
     *   - construit le sous-graphe
     *   - calcule les degres negatifs
     *   - effectue le tri topologique
     *   - evalue les cellules dans l'ordre correct
     */
    eval_depuis_cellule(A1);

    printf("Resultats scenario 1 :\n");
    printf("A1 : attendu = 10.00, obtenu = %.2f\n", A1->value);
    printf("B1 : attendu = 5.00,  obtenu = %.2f\n", B1->value);
    printf("C1 : attendu = 15.00, obtenu = %.2f\n", C1->value);
    printf("A2 : attendu = 30.00, obtenu = %.2f\n", A2->value);
    printf("B2 : attendu = 6.00,  obtenu = %.2f\n", B2->value);
    printf("C2 : attendu = 36.00, obtenu = %.2f\n", C2->value);
    printf("A3 : attendu = 100.00, obtenu = %.2f\n", A3->value);
    printf("B3 : attendu = -64.00, obtenu = %.2f\n", B3->value);
    printf("C3 : attendu = 42.00,  obtenu = %.2f\n\n", C3->value);

    /* =========================================================
       SCENARIO 2 : A1 change -> re-calcul seulement le sous-graphe
       ========================================================= */
    printf("=== SCENARIO 2 : A1 = 20 ===\n");

    A1->str = "20";      /* nouvelle valeur dans A1 */
    analyse_formule(A1); /* re-analyse (tokens + dependances) */

    printf("Appel de eval_depuis_cellule(A1)... (tri + eval)\n\n");
    eval_depuis_cellule(A1);

    printf("Resultats scenario 2 :\n");
    printf("A1 : attendu = 20.00, obtenu = %.2f\n", A1->value);
    printf("B1 : attendu = 5.00,  obtenu = %.2f\n", B1->value);
    printf("C1 : attendu = 25.00, obtenu = %.2f\n", C1->value);
    printf("A2 : attendu = 50.00, obtenu = %.2f\n", A2->value);
    printf("B2 : attendu = 16.00, obtenu = %.2f\n", B2->value);
    printf("C2 : attendu = 66.00, obtenu = %.2f\n", C2->value);
    printf("A3 : attendu = 100.00, obtenu = %.2f\n", A3->value);
    printf("B3 : attendu = -34.00, obtenu = %.2f\n", B3->value);
    printf("C3 : attendu = 42.00,  obtenu = %.2f\n", C3->value);

    printf("\nFin des tests Jalon 3.\n");
    return 0;
}