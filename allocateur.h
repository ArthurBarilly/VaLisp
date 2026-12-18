#include <stddef.h>
#include <stdint.h>
#ifndef ALLOCATEUR_H
#define ALLOCATEUR_H

void initialiser_memoire_dynamique(void);
void *allocateur_malloc(size_t size);
void allocateur_free(void *ptr);

int ramasse_miettes_lire_marque(void *ptr);
int ramasse_miettes_poser_marque(void *ptr);
void ramasse_miettes_liberer(void);

#endif