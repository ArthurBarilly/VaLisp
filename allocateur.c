#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "erreurs.h"
#define TAILLE_MEMOIRE_DYNAMIQUE (1<<15) /* macro de 15bits, 2^15*/
typedef uint32_t bloc;


bloc MEMOIRE_DYNAMIQUE[TAILLE_MEMOIRE_DYNAMIQUE];
bloc cons_bloc(int rm, int precedant, int libre, int suivant);

void initialiser_memoire_dynamique(){
    /*
    MEMOIRE_DYNAMIQUE[0] = TAILLE_MEMOIRE_DYNAMIQUE-1;
    MEMOIRE_DYNAMIQUE[TAILLE_MEMOIRE_DYNAMIQUE-1] =(TAILLE_MEMOIRE_DYNAMIQUE<<1)-1;
    */
    int dernier = TAILLE_MEMOIRE_DYNAMIQUE - 1;
    /* Bloc 0 : Libre (0), Suivant = dernier */
    MEMOIRE_DYNAMIQUE[0] = cons_bloc(0, 0, 0, dernier); 
    /* Bloc dernier : Occupé (1), Suivant = lui-même (boucle d'arrêt) */
    MEMOIRE_DYNAMIQUE[dernier] = cons_bloc(0, 0, 1, dernier);
}


bloc cons_bloc(int rm,int precedant, int libre, int suivant){
    bloc cons;
    cons = (rm << 31);/*le 1er*/
    cons = cons | (precedant << 16);/*du 2e au 17e */
    cons = cons | (libre << 15);/*le 16e*/
    cons = cons | (suivant);/*les 15 autres*/
    return cons;
}


int bloc_suivant(int indice){
    int suivant = MEMOIRE_DYNAMIQUE[indice];
    suivant = suivant & ((1 << 15) -1);/*on conserve les 15 premiers*/
    return suivant;
}


int bloc_precedant(int indice){
    int precedant = MEMOIRE_DYNAMIQUE[indice];
    precedant = ((precedant & (((1 << 15) -1) << 16)) >> 16);/*on conserve les 15 avant derniers*/
    return precedant;
}


int usage_bloc(int indice){
    int usage = MEMOIRE_DYNAMIQUE[indice];
    return (usage & (1 << 15))>>15; /* on garde me 16e indice*/
}

int rm_bloc(int indice){
    int usage = MEMOIRE_DYNAMIQUE[indice];
    return ((usage & (1 << 31)) >> 31) & 1; /* on garde me 32e indice*/
}


int taille_bloc(int indice){
    int indice_suivant;
    if(bloc_suivant(indice) == indice){
        return 0;
    }
    indice_suivant = bloc_suivant(indice);
    return indice_suivant - indice -1;
}


int rechercher_bloc_libre(int nombre_blocs){
    int i;
    for(i =0;i != TAILLE_MEMOIRE_DYNAMIQUE-1;i = bloc_suivant(i)){
        if (!usage_bloc(i) && taille_bloc(i) >= nombre_blocs){
            return i;
        }
    }
    return -1;
}

int allocateur_balloc(int nombre_blocs){
    int i, suivant, taille, nouvel_indice;
    i = rechercher_bloc_libre(nombre_blocs);
    if (i == -1){
        return -1;
    }

    suivant = bloc_suivant(i);
    taille = taille_bloc(i);
    /*On gere le cas pile poil sans aucun probleme*/
    if (taille == nombre_blocs) {
        MEMOIRE_DYNAMIQUE[i] = cons_bloc(rm_bloc(i),bloc_precedant(i),1,suivant);
        return i;
    }
    /* si plus de place que ce qu'on veut on crée notre bloc plus un autre vide de cee qu'il reste*/
    /*Pour avoir i → nouvel → suivant*/
    nouvel_indice = i + nombre_blocs + 1;
    MEMOIRE_DYNAMIQUE[i] = cons_bloc(rm_bloc(i), bloc_precedant(i), 1, nouvel_indice);/*Notre bloc est occupé et a en suivant un nouveaux pas occupé*/
    MEMOIRE_DYNAMIQUE[nouvel_indice] = cons_bloc(0, i, 0, suivant);/*On initialise le nouveaux au bon endroit*/
    MEMOIRE_DYNAMIQUE[suivant] = cons_bloc(rm_bloc(i), nouvel_indice, usage_bloc(suivant), bloc_suivant(suivant));/*et le suivant à comme precedant le nouveau*/
    return i;
}

int octets_vers_blocs(size_t size){
    int taille_bloc = sizeof(bloc);
    int n = size / taille_bloc;
    /* si on tombe pas parfaitement on rajoute une case*/
    if (size % taille_bloc != 0)
        n++;
    return n;
}

void *allocateur_malloc(size_t size){
    int nb_blocs, indice;
    nb_blocs = octets_vers_blocs(size);
    indice = allocateur_balloc(nb_blocs);
    /*Cas pas blocs libres*/
    if (indice == -1)
        return NULL;
    /* on renvoie le pointeur vers la zone mémoire*/
    return (void*) &MEMOIRE_DYNAMIQUE[indice + 1];
}

void allocateur_bree(int i){
    int h = bloc_precedant(i);
    int j = bloc_suivant(i);
    /*g -> h -> i -> j -> k*/
    /*g -> h ->   -> j -> k*/
    MEMOIRE_DYNAMIQUE[i] = cons_bloc(rm_bloc(i), h, 0, j);
    /*si le suivant j est vide il se fait absorber avec i*/
    if(j != i && !usage_bloc(j)){
        int k = bloc_suivant(j);
        MEMOIRE_DYNAMIQUE[i] = cons_bloc(rm_bloc(i), h, 0, k);/*
        MEMOIRE_DYNAMIQUE[j] = cons_bloc(rm_bloc(k), i, usage_bloc(k), bloc_suivant(k));*/
        MEMOIRE_DYNAMIQUE[k] = cons_bloc(rm_bloc(k), i, usage_bloc(k), bloc_suivant(k));
        j = k;/*j disparait pour avoir k en suivant*/
    }
    /* si le precedant est vide il se absorber avec i*/
    if(h != i && !usage_bloc(h)){
        int g = bloc_precedant(h);
        MEMOIRE_DYNAMIQUE[h] = cons_bloc(rm_bloc(h), g, 0, j);/* marche mm si absorbe devant*/
        MEMOIRE_DYNAMIQUE[j] = cons_bloc(rm_bloc(j), h, usage_bloc(j), bloc_suivant(j));
    }
}

void allocateur_free(void *ptr){
    int indice;
    bloc *b;
    if (ptr == NULL){
        return;
    }
    b = (bloc*) ptr;
    /* calcul d'indice à partir du bloc moins taille memoire dynamqie*/
    indice = b - MEMOIRE_DYNAMIQUE - 1;
    allocateur_bree(indice);/* on libere via fct precedante*/
}

int pointeur_vers_indice(void *ptr){
    int indice;
    bloc *b;
    b = (bloc*) ptr;
    /* calcul d'indice à partir du bloc moins taille memoire dynamqie*/
    indice = b - MEMOIRE_DYNAMIQUE - 1;
    if (indice < 0 || indice >= TAILLE_MEMOIRE_DYNAMIQUE-1) {
        ERREUR_FATALE("Le pointeur n'appartient pas à la mémoire dynamique");
    }
    return indice;
}

int ramasse_miettes_lire_marque(void *ptr) {
    int indice = pointeur_vers_indice(ptr);
    return rm_bloc(indice);
}

int ramasse_miettes_poser_marque(void *ptr){
    int indice = pointeur_vers_indice(ptr);
    if (rm_bloc(indice) == 1) {
        ERREUR_FATALE("Bloc déjà marqué par le rm");
    }
    MEMOIRE_DYNAMIQUE[indice]=cons_bloc(1,bloc_precedant(indice), usage_bloc(indice), bloc_suivant(indice));
    return 0;
}

int bloc_libre(int i) {
    /* Cas dernier bloc */
    if (bloc_suivant(i) == i) {
        return 0;
    }
    if (rm_bloc(i) == 0){
        return 1;
    }
    return 0;
}

void ramasse_miettes_liberer(void){
    int b,bloc;
    for(b=0; b != bloc_suivant(b); b = bloc_suivant(b)){
        if(bloc_libre(b)){
            for(bloc=bloc_suivant(b); bloc_libre(bloc); bloc = bloc_suivant(bloc));
                /*a -> b -> c -> bloc */
                /*a ->        -> bloc*/
            MEMOIRE_DYNAMIQUE[b] = cons_bloc(0, bloc_precedant(b),0, bloc);
            MEMOIRE_DYNAMIQUE[bloc] = cons_bloc(0, b, 1, bloc_suivant(bloc));
            b= bloc;
        }

        else {
            MEMOIRE_DYNAMIQUE[b] = cons_bloc(0, bloc_precedant(b), 1, bloc_suivant(b));
        }
    }
}

