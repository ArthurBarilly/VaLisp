#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "erreurs.h"
#include "interpreteur.h"
#include "types.h"
/*
sexpr eval_list(sexpr liste, sexpr env) {
    if (liste == NULL) {
        return NULL;
    }
    return cons( eval(car(liste), env) , eval_list(cdr(liste), env) );
}

sexpr bind(sexpr variables, sexpr valeurs, sexpr env) {
    if (variables == NULL) {
        return env;
    }
    return cons( cons(car(variables), car(valeurs)) , bind(cdr(variables), cdr(valeurs), env) );
}

sexpr eval(sexpr val, sexpr env) {
    if (integer_p(val) || string_p(val)) {
        return val;
    }

    if (symbol_p(val)) {
        sexpr e = env;
        while (e != NULL) {
            sexpr paire = car(e);
            if (sexpr_equal(car(paire), val)) {
                return cdr(paire);
            }
            e = cdr(e);
        }
        return NULL;
    }

    if (cons_p(val)) {
        sexpr tete = car(val);
        if (symbol_p(tete) && symbol_match_p(tete, "quote")) {
            if (cons_p(cdr(val))) {
                return car(cdr(val));
            }
            return NULL;
        }
        sexpr f_evaluee = eval(tete, env);
        sexpr args_evalues = eval_list(cdr(val), env);     
        return apply(f_evaluee, args_evalues, env);
    }
}

sexpr apply(sexpr fonction, sexpr arguments, sexpr env) {
    if (prim_p(fonction) || spec_p(fonction)) {
        primitive f = get_prim(fonction);
        return f(arguments, env);
    }
    return NULL;
}*/