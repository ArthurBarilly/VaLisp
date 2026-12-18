#include <stdlib.h>
#include "memoire.h"
#include "allocateur.h"
#include "erreurs.h"
#include "types.h"

void *valisp_malloc(size_t size){
    void *ptr = allocateur_malloc(size);
    if (ptr == NULL) {
        erreur(ERR_MEMOIRE, "malloc", "Plus de mémoire", NULL);
    }
    return ptr;
}

void ramasse_miettes_parcourir_et_marquer(sexpr s) {
    /* si NULL ou déjà marqué on arrete*/
    if (s == NULL || ramasse_miettes_lire_marque(s)) return;
    ramasse_miettes_poser_marque(s);
    if (cons_p(s)) {
        ramasse_miettes_parcourir_et_marquer(car(s));
        ramasse_miettes_parcourir_et_marquer(cdr(s));
    }
}

void valisp_ramasse_miettes(sexpr env){
    ramasse_miettes_parcourir_et_marquer(env);
    ramasse_miettes_liberer();
}