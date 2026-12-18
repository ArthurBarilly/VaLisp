#include <stdio.h>
#include <string.h>
#include "primitives.h"
#include "erreurs.h"
#include "types.h"

 void test_nb_parametres(sexpr liste, char* fonction, int taille){
    int compteur =0;
    sexpr expr;
    for(expr=liste;cons_p(expr);expr =cdr(expr)){
        compteur++;
    }
    if(compteur != taille){
        erreur(ERR_NOMBRE_ARGUMENTS, fonction, "mauvais nombre de parametres", liste);
    }
 }

 /* OPERATIONS ARITHMETIQUES */
 sexpr add_valisp(sexpr liste, sexpr env){
    sexpr a, b;
    int r;
    test_nb_parametres(liste, "+", 2);
    a = car(liste);
    b = car(cdr(liste));
    if (!integer_p(a) || !integer_p(b)){
        erreur(ERR_TYPE, "+", "On a besoin de 2 entiers", liste);
    }
    r = get_integer(a) + get_integer(b);
    return new_integer(r);
}

sexpr mul_valisp(sexpr liste, sexpr env){
    sexpr a, b;
    int r;
    test_nb_parametres(liste, "*", 2);
    a = car(liste);
    b = car(cdr(liste));

    if (!integer_p(a) || !integer_p(b)){
        erreur(ERR_TYPE, "*", "On a besoin de 2 entiers", liste);
    }
    r = get_integer(a) * get_integer(b);
    return new_integer(r);
}

sexpr sub_valisp(sexpr liste, sexpr env){
    sexpr a, b;
    int r;
    if (liste == NULL) erreur(ERR_NOMBRE_ARGUMENTS, "-", "aucun parametre", liste);
    a = car(liste);
    if (!integer_p(a)){
        erreur(ERR_TYPE, "-", "On a besoin d'avoir un entier à minima", liste);
    }
    /* On gere le cas avec les nb négatifs*/
    if (cdr(liste) == NULL){
        return new_integer(-get_integer(a));
    }
    test_nb_parametres(liste, "-", 2);
    b = car(cdr(liste));
    if (!integer_p(b)){
        erreur(ERR_TYPE, "-", "On a besoin de 2 entierss", liste);
    }
    r = get_integer(a) - get_integer(b);
    return new_integer(r);
}

sexpr div_valisp(sexpr liste, sexpr env){
    sexpr a, b;
    int r;
    test_nb_parametres(liste, "/", 2);
    a = car(liste);
    b = car(cdr(liste));
    if (!integer_p(a) || !integer_p(b)){
        erreur(ERR_TYPE, "/", "On a besoin de 2 entiers", liste);
    }
    if(get_integer(b) == 0){
        erreur(ERR_DIVISION_ZERO, "/", "DIVISION PAR 0", liste);
    } 
    r = get_integer(a) / get_integer(b);
    return new_integer(r);
}

sexpr mod_valisp(sexpr liste, sexpr env){
    sexpr a, b;
    int r;
    test_nb_parametres(liste, "%", 2);
    a = car(liste);
    b = car(cdr(liste));

    if (!integer_p(a) || !integer_p(b)){
        erreur(ERR_TYPE, "%", "On a besoin de 2 entiers", liste);
    }
    if(get_integer(b) == 0){
        erreur(ERR_DIVISION_ZERO, "%", "DIVISION PAR 0", liste);
    } 
    r = get_integer(a) % get_integer(b);
    return new_integer(r);
}

sexpr less_than_valisp(sexpr liste, sexpr env){
    sexpr a, b;
    test_nb_parametres(liste, "<", 2);
    a = car(liste);
    b = car(cdr(liste));

    if (!integer_p(a) || !integer_p(b)){
        erreur(ERR_TYPE, "<", "On a besoin de 2 entiers", liste);
    }
    if(get_integer(a) < get_integer(b)){
        return new_symbol("t");
    }
    return NULL;
}

sexpr more_than_valisp(sexpr liste, sexpr env){
    sexpr a, b;
    test_nb_parametres(liste, ">", 2);
    a = car(liste);
    b = car(cdr(liste));

    if (!integer_p(a) || !integer_p(b)){
        erreur(ERR_TYPE, ">", "On a besoin de 2 entiers", liste);
    }
    if(get_integer(a) > get_integer(b)){
        return new_symbol("t");
    }
    return NULL;
}

/* MANIPULATION DE LISTE */

sexpr car_valisp(sexpr liste, sexpr env){
    sexpr res;
    test_nb_parametres(liste, "car", 1);
    res=car(liste); /* le car de la liste donne  les els de la liste :(1 2 3)*/
    if(res == NULL) return NULL;
    if (!cons_p(res)) {
        erreur(ERR_TYPE, "car", "On a besoin d'une liste", liste);
    }
    return car(res);
}

sexpr cdr_valisp(sexpr liste, sexpr env){
    sexpr res;
    test_nb_parametres(liste, "cdr", 1);
    res=car(liste); /* le car de la liste donne  les els de la liste :(1 2 3)*/
    if(res == NULL) return NULL;
    if (!cons_p(res)) {
        erreur(ERR_TYPE, "cdr", "On a besoin d'une liste", liste);
    }
    return cdr(res);
}

sexpr cons_valisp(sexpr liste, sexpr env){
    sexpr a, b;
    test_nb_parametres(liste, "cons", 2);
    a = car(liste);
    b = car(cdr(liste));   
    return cons(a, b);
}

/* GENERAMITÉES */

sexpr equal_valisp(sexpr liste, sexpr env){
    sexpr a, b;
    test_nb_parametres(liste, "=", 2);
    a = car(liste);
    b = car(cdr(liste)); 
    if(sexpr_equal(a, b)){
        return new_symbol("t");
    }
    return NULL;
}

sexpr print_valisp(sexpr liste, sexpr env){
    sexpr expr, res;
    res = NULL;
    for(expr=liste; cons_p(expr); expr=cdr(expr)){
        res = car(expr);
        afficher(res);
    }
    return res;
}

sexpr type_of_valisp(sexpr liste, sexpr env) {
    sexpr arg;
    test_nb_parametres(liste, "typeof", 1);
    arg = car(liste);
    /* On gere le cas Nil */
    if (arg == NULL)    return new_symbol("symbol");
    if (integer_p(arg)) return new_symbol("int");
    if (string_p(arg))  return new_symbol("string");
    if (symbol_p(arg))  return new_symbol("symbol");
    if (cons_p(arg))    return new_symbol("cons");
    if (prim_p(arg))    return new_symbol("primitive");
    if (spec_p(arg))    return new_symbol("special");

    return new_symbol("inconnue");
}