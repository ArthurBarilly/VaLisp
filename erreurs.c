#include <stdio.h>
#include <setjmp.h>
#include <stdlib.h>
#include "couleurs.h"
#include "erreurs.h"


/**********************/
/*                    */
/*  Erreurs Fatales   */
/*                    */
/**********************/

/* Pour s’arrêter lorsque le développeur tombe sur cas qui ne devrait
   jamais arriver. Normalement, si le programme est écrit sans bugs,
   les erreurs fatales ne devrait jamais être rencontrées.

   La variable TEST_ERREUR_FATALE permet l’écriture de test pour
   intercepter l’erreur lors des tests
*/

int TEST_ERREUR_FATALE = 0;

sexpr SEXPR_ERREUR;
char *FONCTION_ERREUR;
char *MESSAGE_ERREUR;
enum erreurs TYPE_ERREUR;

void afficher_erreur(void){
    printf("%sErreur [%d]\n", couleur_rouge, TYPE_ERREUR);
    printf("Fonction : %s\n", FONCTION_ERREUR);
    printf("Message  : %s\n", MESSAGE_ERREUR);
    printf("Sexpr    : ");
    afficher(SEXPR_ERREUR);
    printf("%s\n",couleur_defaut);
}

void erreur_fatale(char  *fichier, int ligne, char *causes) {
    if (TEST_ERREUR_FATALE--) return;
    fprintf(stderr,"%s", couleur_rouge);
    fprintf(stderr,"\n   /!\\ Erreur fatale /!\\");
    fprintf(stderr,"%s", couleur_defaut);
    fprintf(stderr,"   %s ligne %d\n\n", fichier, ligne);
    fprintf(stderr,"%s\n", causes);
    exit(1);
}



/**************************/
/*                        */
/*  Gestion du long jump  */
/*                        */
/**************************/

/* Merci de lire le cours pour comprendre ce que fait le type
   jmp_buf. Rapidement, c’est une structure qui sauvegarde l’état du
   programme que l’on pourra restaurer en cas d’erreur. On l’utilisera
   lors de l’exercice 11 */

jmp_buf buf;

jmp_buf *jump_buffer(void) {
    return &buf;
}

void erreur(enum erreurs type, char *fonction, char *explication, sexpr s){
    TYPE_ERREUR = type;
    FONCTION_ERREUR = fonction;
    MESSAGE_ERREUR = explication;
    SEXPR_ERREUR = s;

    longjmp(*jump_buffer(), 1);
}



/************************/
/*                      */
/*  Erreur du parseur   */
/*                      */
/************************/

void erreur_parseur(char *explication) {
    /*fprintf(stderr, "%sErreur parseur%s\n", couleur_rouge, couleur_defaut);
    exit(1);*/
    erreur(ERR_SYNTAXE,"parseur vaλisp", explication, NULL);

}
