#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "types.h"
#include "memoire.h"
#include "erreurs.h"
#include "allocateur.h"
#include "couleurs.h"
#include "primitives.h"
#include "lib_memoire.h"

sexpr ENV = NULL;

sexpr environnement_global(void){
    return ENV;
}

void initialiser_memoire(void){
    sexpr symbole_t;
    initialiser_memoire_dynamique(); 
    symbole_t = new_symbol("t");
    /* le couple (t . t) */
    ENV = cons(cons(symbole_t, symbole_t), NULL);
}

 int longueur_env(sexpr env){
    sexpr expr;
    int n=0;
    for(expr=env;expr != NULL ;expr=cdr(expr)){
        n++;
    }
    return n;
 }

void valisp_stat_memoire(void) {
    afficher_stat_memoire();
    printf(" → %d variables\n", longueur_env(environnement_global()));
}

void afficher_env(sexpr env) {
    while (env != NULL) {
        /* on prend ke cons (symb . val)*/
        sexpr liaison = car(env);
        printf("%s", couleur_bleu);
        afficher(car(liaison));
        printf("%s : ", couleur_defaut);
        afficher(cdr(liaison));
        printf("\n");
        env = cdr(env);
    }
}

/* FORME : [ [var,res] , suivant ]*/
int trouver_variable(sexpr env, sexpr variable, sexpr *resultat){
    sexpr liste, liaison, nom, val;
    for(liste=env; liste != NULL ;liste=cdr(liste)){
        liaison = car(liste);
        nom = car(liaison); /* (nom . valeur) */
        val = cdr(liaison);
        if(sexpr_equal(nom, variable)){
            *resultat = val;
            return 0;
        }
    }
    return -1;
}

int modifier_variable(sexpr env, sexpr variable, sexpr valeur){
    sexpr liste, liaison, nom;
    for(liste=env;liste != NULL ;liste=cdr(liste)){
        liaison = car(liste);
        nom = car(liaison); /* (nom . valeur) */
        if(sexpr_equal(nom, variable)){
            set_cdr(liaison, valeur);
            return 0;
        }
    }
    return -1;
}

void definir_variable_globale(sexpr variable, sexpr valeur) {
    sexpr new_liaison, new_maillon, liste;
    if (modifier_variable(environnement_global(), variable, valeur) == 0){
        return;
    }
    new_liaison = cons(variable, valeur);/* New_liaison [variable, valeur]*/
    new_maillon = cons(new_liaison, NULL);/*New_maillon [ [variable, valeur] , NULL ]*/
    
    if (ENV == NULL) {
        ENV = new_maillon;
    } else {
        /*On parcours pour arriver à la fin pour rajouter le new_maillon en dernier*/
        for(liste = ENV;cdr(liste) != NULL; liste =cdr(liste));
        set_cdr(liste, new_maillon);
    }
}

void charger_une_primitive(char *nom_valisp, char *nom_c, primitive p) {
    definir_variable_globale(new_symbol(nom_valisp), new_primitive(nom_c, p));
}

void charger_une_speciale(char *nom_valisp, char *nom_c, primitive p) {
    definir_variable_globale(new_symbol(nom_valisp), new_speciale(nom_c, p));
}

sexpr defvar_valisp(sexpr liste, sexpr env) {
    sexpr nom, exp, res;
    test_nb_parametres(liste,"defvar",2);
    nom = car(liste); /* (defvar nom exp) */
    exp = car(cdr(liste));
    if (!symbol_p(nom)) {
        erreur(ERR_TYPE,"defvar","Le 1er paramètre doit être un symbole",nom);
    }
    /*res = eval(exp, env);  Il faut évaluer à la main le */
    res = exp;
    /* second paramètre exp */
    definir_variable_globale(nom,res);
    return res;
}

sexpr setq_valisp(sexpr liste, sexpr env){
    sexpr nom, exp, res;
    test_nb_parametres(liste,"setq",2);
    nom = car(liste);
    exp = car(cdr(liste));
    if (!symbol_p(nom)) {
        erreur(ERR_TYPE,"setq","Le 1er paramètre doit être un symbole",nom);
    }
    /*res = eval(exp, env);  Il faut évaluer à la main le */
    res = exp;
    /* Si la variable n'existe pas, setq doit renvoyer une erreur */
    if (modifier_variable(environnement_global(), nom, res) != 0) {       
        erreur(ERR_NON_FONCTION, "setq", "Variable inconnue", nom);
    }
    return res;
}

/* MACRO pour le charger primitives */
#define CHARGER_PRIMITIVE(nom, fct) charger_une_primitive(nom, #fct, fct)
#define CHARGER_SPECIALE(nom, fct) charger_une_speciale(nom, #fct, fct)

void charger_primitives() {
    CHARGER_PRIMITIVE("+", add_valisp);
    CHARGER_PRIMITIVE("*", mul_valisp);
    CHARGER_PRIMITIVE("-", sub_valisp);
    CHARGER_PRIMITIVE("/", div_valisp);
    CHARGER_PRIMITIVE("%", mod_valisp);
    CHARGER_PRIMITIVE("<", less_than_valisp);
    CHARGER_SPECIALE("defvar", defvar_valisp);
    CHARGER_SPECIALE("setq", setq_valisp);
    
}