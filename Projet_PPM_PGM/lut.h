#ifndef _LUT_H
#define _LUT_H
#include "pictures.h"

typedef unsigned char byte;

typedef struct lut {
    int n;
    byte* val;
} lut;

/*requires nothing
  assigns nothing
  ensures to create a lut with a length of n and an array of length n*/
lut create_lut(int n);

/*requires l.val != NULL 
  assings *l
  ensures to free(l.val)*/
void clean_lut(lut *l);

/*requires l is not cleaned
  assings nothing
  ensures to create a picture content  of length "taille" modified by l.val[i] for each pixel i in "contenu"*/
picture apply(picture p, lut l);

#endif 