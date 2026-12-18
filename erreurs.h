#include <setjmp.h>

#ifndef VALISP_ERREUR_H
#define VALISP_ERREUR_H
#define ERREUR_FATALE(CAUSE) erreur_fatale(__FILE__, __LINE__, CAUSE)

void erreur_fatale(char  *fichier, int ligne, char* causes);

void erreur_parseur(char *explication);

jmp_buf *jump_buffer(void);
#include "types.h"

enum erreurs {
    ERR_TYPE,
    ERR_NOMBRE_ARGUMENTS,
    ERR_NON_FONCTION,
    ERR_SYMBOLE_INCONNU,
    ERR_MEMOIRE,
    ERR_SYNTAXE,
    ERR_DIVISION_ZERO,
    ERR_AUTRE
};
void erreur(enum erreurs type, char *fonction, char *message, sexpr donnees);
#endif
