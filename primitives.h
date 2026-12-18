#ifndef PRIMITIVES_H
#define PRIMITIVES_H

#include <stdint.h>
#include "types.h"
#include "erreurs.h"

/* test */
void test_nb_parametres(sexpr liste, char *fonction, int taille);

/* opérations arithmétiques */
sexpr add_valisp(sexpr liste, sexpr env);
sexpr mul_valisp(sexpr liste, sexpr env);
sexpr sub_valisp(sexpr liste, sexpr env);
sexpr div_valisp(sexpr liste, sexpr env);
sexpr mod_valisp(sexpr liste, sexpr env);

/* comparaisons */
sexpr less_than_valisp(sexpr liste, sexpr env);
/*sexpr more_than_valisp(sexpr liste, sexpr env);*/

/* manipulation de liste */
sexpr car_valisp(sexpr liste, sexpr env);
sexpr cdr_valisp(sexpr liste, sexpr env);
sexpr cons_valisp(sexpr liste, sexpr env);

/* general */
sexpr equal_valisp(sexpr liste, sexpr env);
sexpr print_valisp(sexpr liste, sexpr env);
sexpr type_of_valisp(sexpr liste, sexpr env);

#endif