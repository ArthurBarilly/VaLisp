#include <stddef.h>
#ifndef MEMOIRE_H
#define MEMOIRE_H
#include "types.h"
void *valisp_malloc(size_t size);
void valisp_ramasse_miettes(sexpr env);
#endif