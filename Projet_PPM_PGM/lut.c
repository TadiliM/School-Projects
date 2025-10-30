#include "lut.h"
#include "pictures.h"
#include <stdlib.h>
#include <stdio.h>

lut create_lut(int n) {
    lut l;
    l.n = n;
    l.val = malloc(sizeof(int)*n);

    //on vérifie l'allocation
    if (l.val == NULL) {
        printf("[lut allocation]");
        exit(1);
    }

    //on définie le tableau par défaut
    for (int i=0; i<n; i++) l.val[i] = i;

    return l;
}

void clean_lut(lut *l) {
    if (l->val != NULL) free(l->val);
}

picture apply(picture p, lut l) {
    picture q = copy_picture(p);
    int taille = p.w*p.h*p.canaux;

    //on applique chaque byte de p par son image par l.val
    for (int i=0; i<taille; i++)        
        q.contenu[i] = l.val[p.contenu[ i ]];
    
    return q;
}
