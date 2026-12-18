#include <stdint.h>
#ifndef ENVIRONNEMENT_H
#define ENVIRONNEMENT_H
#include "memoire.h"
#include "erreurs.h"
#include "allocateur.h"
#include "couleurs.h"
#include "primitives.h"
#include "lib_memoire.h"
sexpr environnement_global(void);
void initialiser_memoire(void);
int trouver_variable(sexpr env, sexpr variable, sexpr *resultat); 
int modifier_variable(sexpr env, sexpr variable, sexpr valeur);
void definir_variable_globale(sexpr variable, sexpr valeur);
void charger_primitives();
sexpr defvar_valisp(sexpr liste, sexpr env);
sexpr setq_valisp(sexpr liste, sexpr env);
#endif