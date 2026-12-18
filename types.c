#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "types.h"
#include "memoire.h"
#include "erreurs.h"
/* GLOBALE*/
/* 
typedef enum {
    entier,
    chaine,
    symbole,
    couple,
    prim,
    spec
} valisp_type;
*/
struct cons {
    sexpr car;
    sexpr cdr;
};

struct prim{
    char *nom;
    primitive f;
};

typedef union {
    int32_t i;
    char *s;
    struct cons c;
    struct prim p;
} valisp_data;

struct valisp_object {
    valisp_type type;
    valisp_data data;
};
/* ENTIERS */

sexpr new_integer(int32_t i){
    sexpr ent = valisp_malloc(sizeof(struct valisp_object));
    ent->type = entier;
    ent->data.i = i;
    return ent;
}

bool integer_p(sexpr s){
    return s != NULL && s->type == entier;
}

int32_t get_integer(sexpr s){
    if (!integer_p(s)){
        ERREUR_FATALE("ceci n'est pas un entier");
    }
    return s->data.i;
}
/* CHAINES */

char *chaine_vers_memoire(const char *c){
    size_t taille;
    char *res;
    if (c == NULL) return NULL;
    taille = strlen(c);
    res = valisp_malloc((taille +1) * sizeof(char));
    strcpy(res, c);
    return res;
}

sexpr new_string(char *c){
    sexpr ch = valisp_malloc(sizeof(struct valisp_object));
    ch->type = chaine;
    ch->data.s = chaine_vers_memoire(c);
    return ch;
}

bool string_p(sexpr s){
    return s != NULL && s->type == chaine;
}

char *get_string(sexpr s){
    if (s == NULL) return "nil";
    if (!string_p(s) && !symbol_p(s)){
        ERREUR_FATALE("ceci n'est pas une chaine");      
    }
    return s->data.s;
}

/* SYMBOLES */

sexpr new_symbol(char *c){
    sexpr s;
    /* Cas ou c est nil */
    if(c == NULL || strcmp(c,"nil") == 0){
        return NULL;
    }
    s = valisp_malloc(sizeof(struct valisp_object));
    s->type = symbole;
    s->data.s = chaine_vers_memoire(c);
    return s;
}

bool symbol_p(sexpr s){
    return s == NULL || s->type == symbole;
}

char *get_symbol(sexpr s){
    if(s == NULL) return "nil";
    if (!symbol_p(s)){
        ERREUR_FATALE("ceci n'est pas un symbole");
    }
    return s->data.s;
}

bool symbol_match_p(sexpr val, const char *chaine){
    /* cas nil */
    if (val == NULL){
        return strcmp(chaine, "nil") == 0;
    }
    if (!symbol_p(val)){
        ERREUR_FATALE("Pas le bon type");
    }
    /* Cas avec un symbole et une chaine*/
    return strcmp(val->data.s, chaine) == 0;
}

/* CONS */

sexpr cons(sexpr e1, sexpr e2){
    sexpr s = valisp_malloc(sizeof(struct valisp_object));
    s->type = couple;
    s->data.c.car = e1;
    s->data.c.cdr = e2;
    return s;
}

bool cons_p(sexpr s){
    return s != NULL && s->type == couple;
}

sexpr car(sexpr s){
    if(!cons_p(s)){
        ERREUR_FATALE("ceci n'ets pas un cons");
    }
    return s->data.c.car;
}

sexpr cdr(sexpr s){
    if(!cons_p(s)){
        ERREUR_FATALE("ceci n'ets pas un cons");
    }
    return s->data.c.cdr;
}

void set_car(sexpr e, sexpr nouvelle){
    if(!cons_p(e)){
        ERREUR_FATALE("ceci n'ets pas un cons");
    } 
    e->data.c.car = nouvelle;
}

void set_cdr(sexpr e, sexpr nouvelle){
    if(!cons_p(e)){
        ERREUR_FATALE("ceci n'ets pas un cons");       
    }
    e->data.c.cdr = nouvelle;
}

void afficher_liste(sexpr e){
    printf("(");
    while(cons_p(e)){
        afficher(car(e));
        e = cdr(e);
        if(e!=NULL){
            if(cons_p(e)){
                printf(" ");
            }else{
                printf(" . ");
                afficher(e);
                break;
            }
        }
    }
    printf(")");
}

/* Primitives */

sexpr new_primitive(char *nom, primitive p){
    sexpr s = valisp_malloc(sizeof(struct valisp_object));
    s->type = prim;
    s->data.p.nom = chaine_vers_memoire(nom);/* /!\ ne pas oublier de mettre en mémoire*/
    s->data.p.f = p;
    return s;
}

sexpr new_speciale(char *nom, primitive p){
    sexpr s = valisp_malloc(sizeof(struct valisp_object));
    s->type = spec;
    s->data.p.nom = chaine_vers_memoire(nom);/* /!\ ne pas oublier de mettre en mémoire*/
    s->data.p.f = p;
    return s;
}

bool prim_p(sexpr s){
    return s != NULL && s->type == prim;
}

bool spec_p(sexpr s){
    return s != NULL && s->type == spec;
}

char* get_name(sexpr p){
    if(!prim_p(p) && !spec_p(p)){
        ERREUR_FATALE("ceci n'est ni une primitive ni un spec");
    }
    return p->data.p.nom;
    
}

primitive get_prim(sexpr p){
    if(!prim_p(p) && !spec_p(p)){
        ERREUR_FATALE("ceci n'est ni une primitive ni un spec");  
    }
    return p->data.p.f;
}

sexpr run_prim(sexpr p, sexpr liste, sexpr env){
    primitive f;
    if(!prim_p(p) && !spec_p(p)){
        ERREUR_FATALE("ceci n'est ni une primitive ni un spec");
    }
    f = get_prim(p);
    return f(liste, env);
}

/* EGALITÉ */
bool sexpr_equal(sexpr e1, sexpr e2) {
    if (e1 == e2) return 1; /* Même adresse ou deux NIL */
    if (e1 == NULL || e2 == NULL) return 0;
    if (e1->type != e2->type) return 0;

    switch (e1->type) {
        case entier:  return e1->data.i == e2->data.i;
        case chaine:  
        case symbole: return strcmp(e1->data.s, e2->data.s) == 0;
        case couple:  return sexpr_equal(car(e1), car(e2)) && sexpr_equal(cdr(e1), cdr(e2));
        case prim:
        case spec:    return e1->data.p.f == e2->data.p.f;
        default:      return 0;
    }
}
/* AFFICHER */
void afficher(sexpr s){
    /* /!\ cas du nil qui n'est pas une sexpr*/
    if (s == NULL) {
        printf("nil");
        return;
    }
    
    switch(s->type){
        case entier :
        printf("%d",s->data.i);
        break;
        
        case chaine :
        printf("%s",s->data.s);
        break;

        case symbole:
        printf("%s",s->data.s);
        break;

        case couple:
        afficher_liste(s);
        break;

        case prim:
        printf("#p<%s>", s->data.p.nom);
        break;

        case spec:
        printf("#s<%s>", s->data.p.nom);
        break;

        default:
        printf("<?? \?>");
        break;
    }
}
