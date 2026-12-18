#ifndef INTERPRETEUR_H
#define INTERPRETEUR_H

#include "types.h"

sexpr eval(sexpr val, sexpr env);
sexpr apply(sexpr fonction, sexpr liste, sexpr env);
sexpr eval_list(sexpr liste, sexpr env);
sexpr bind(sexpr variables, sexpr liste, sexpr env);

#endif