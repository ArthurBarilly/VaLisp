#include <stdint.h>
#ifndef TYPES_H
#define TYPES_H

typedef int bool;

typedef enum {
    entier,
    chaine,
    symbole,
    couple,
    prim,
    spec
} valisp_type;

struct valisp_object;
typedef struct valisp_object *sexpr;
typedef sexpr (*primitive)(sexpr, sexpr);

/* ENTIERS */
sexpr new_integer(int32_t i);
bool integer_p(sexpr val);
int32_t get_integer(sexpr val);

/* CHAINES */
sexpr new_string(char *c);
bool string_p(sexpr val);
char *get_string(sexpr val);

/* SYMBOLES */
sexpr new_symbol(char *c);
bool symbol_p(sexpr val);
char *get_symbol(sexpr val);
bool symbol_match_p(sexpr val, const char *chaine);
/* CONS / COUPLES */
sexpr cons(sexpr e1, sexpr e2);
bool cons_p(sexpr s);
sexpr car(sexpr s);
sexpr cdr(sexpr s);
void set_car(sexpr e, sexpr nouvelle);
void set_cdr(sexpr e, sexpr nouvelle);

/* PRIMITIVES */
sexpr new_primitive(char *nom, primitive p);
sexpr new_speciale(char *nom, primitive p);
bool prim_p(sexpr s);
bool spec_p(sexpr s);
char* get_name(sexpr p);
sexpr run_prim(sexpr p, sexpr liste, sexpr env);

bool sexpr_equal(sexpr e1, sexpr e2);
/* AFFICHAGE */
void afficher(sexpr s);

#endif