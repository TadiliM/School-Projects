#include "lut.h"
#include "pictures.h"
#include <fcntl.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>       //pour la fonction melt_picture



picture read_picture(char* filename) {
//on verifie si le fichier est bien un ppm ou pgm
    int canaux;
    char* extention = ext_from_path(filename);

    if (strcmp(extention,"pgm")==0) {
        canaux = 1; }  //fichier image noir et blanc ou niveaux de gris donc 1 composante par pixel
    else if (strcmp(extention,"ppm")==0) {
        canaux = 3; }  //fichier image couleur donc 3 composantes par pixel
    else {
        printf("le fichier donné n'est ni un .ppm ni un .pgm\n");
        exit(2);
    }
//ouverture du fichier
    FILE* f=fopen(filename, "r");
    if (f==NULL) {
        perror("[open file]");
        exit(1);
    } 

//on lit le contenue du fichier:
    //on vérifie le "magic number"
    char buffer[128];
    char* r=fgets(buffer,128,f);
    if (r==NULL) {perror("[read1]"); fclose(f); exit(1); } 
    
    if (strcmp(buffer, "P6\n")==0) {
        if (strcmp(extention,"ppm")!=0) {    //pour une image couleur
            perror("Le magic number est mal initialisé.\n"); 
            fclose(f);
            exit(1);
        }
    } else if (strcmp(buffer, "P5\n")==0) {
        if(strcmp(extention,"pgm")!=0) {    //pour une image noir et blanc
            perror("Le magic number est mal initialisé.\n"); 
            fclose(f);
            exit(1);
        }
    } else {
        printf("Le fichier n'est ni un P5, ni un P6.\n");
        fclose(f);
        exit(2);
    }
    
 
//on prend les dimensions de l'image
    r=fgets(buffer,128,f);
    if (r==NULL) { perror("[read dimensions]"); fclose(f); exit(1); }

    //on ignore les potentiels commentaires
    while (buffer[0]=='#') {
        r=fgets(buffer,128,f);
        if (r==NULL) { perror("[read dimensions]"); fclose(f); exit(1); }
    }
    
    //on met les dimensions dans 2 variable h et w pour la hauteur et la largeur
    int h,w;
    sscanf(buffer, "%d %d", &w, &h);

    //on vérifie les valeurs des dimensions
    if (h <= 0 || w <= 0) {
        printf("Les dimensions sont mal initialisées.\n");
        fclose(f);
        exit(2);
    }

//on prend la valeur max des bytes
    r=fgets(buffer,128,f);
    if (r==NULL) { perror("[read max value for byte]"); fclose(f); exit(1); }

    //on ignore les potentiels commentaires
    while (buffer[0]=='#') {
        r=fgets(buffer,128,f);
        if (r==NULL) {perror("[read max value for byte]"); fclose(f); exit(1); }
    }

    //on stock la valeur dans une variable 
    int maxbyte;
    if (sscanf(buffer,"%d",&maxbyte) != 1 ) {
        perror("[read max value for byte]");
        fclose(f);
        exit(1);
    }

//on prend le contenu de l'image dans une matrice
    int taille=h*w*canaux;
    byte* matrix=malloc(sizeof(byte)*taille);     
    if (matrix==NULL) {             //on vérifie si l'allocation s'est bien passé
        perror("[malloc]");
        fclose(f);
        exit(1);
    }
    
    int s=fread(matrix, sizeof(byte), taille, f);
    //on ignore les potentiels commentaires et saut de lignes
    while (matrix[0]=='#' || matrix[0] == '\n') {
        s=fread(matrix, sizeof(byte), taille, f);
        
        //on vérifie si on atteint la fin du fichier
        if (s==0) {
            printf("Le fichier ne contient pas de contenu.\n");
            fclose(f);
            free(matrix);
            exit(3);
        }
    }

    if (s != taille) {
        printf("Les dimensions ne correspondent pas aux contenu de l'image donné dans le fichier.\n");
        fclose(f);
        free(matrix);
        exit(1);
    }
    
//on normalise les valeurs des pixels si maxbyte != 255
    if (maxbyte != 255) 
        for (int i=0; i<taille; i++) 
            matrix[i] *= 255/maxbyte;

//on créer la structure picture à retourner
    picture p;

    p.h = h;
    p.w = w;
    p.canaux = canaux;
    p.contenu = matrix;

    fclose(f);
    return p;
} 

int write_picture(picture p, char* filename) {
    //on vérifie si l'image est en accord avec l'extention du fichier
    char* extention = ext_from_path(filename);
    if (strcmp(extention,"pgm") == 0 && p.canaux != 1) {
        printf("L'image et le fichier ne sont pas de même type.\n");
        exit(1);
    } else if (strcmp(extention, "ppm")==0 && p.canaux != 3) {
        printf("L'image et le fichier ne sont pas de même type.\n");
        exit(1);   
    }
    
    //ouverture du fichier
    FILE* f=fopen(filename, "w+");  
    if (f==NULL) {
        perror("[open]");
        exit(1);
    }

    //mise en place du "magic number"
    char* MagicNumber;
    if (p.canaux == 1) MagicNumber = "P5";
    else if (p.canaux == 3) MagicNumber = "P6";
    
    //ecriture du magic number, dimensions et nombre max des pixels
    fprintf(f,"%s\n%d %d\n255\n", MagicNumber, p.w, p.h);

    //ecriture du contenu du fichier
    int taille=p.h*p.w*p.canaux;
    size_t staille=(size_t)taille;       //pour changer le type de "taille" et ne pas avoir de Warning dans la prochaine comparaison
    size_t s=fwrite(p.contenu, sizeof(byte), taille, f);
    if (s != staille) { 
        perror("[write pixels]");
        fclose(f);
        exit(1);
    }
    
    fclose(f);
    return 0;
}

picture create_picture(unsigned int width, unsigned int height,unsigned int channels) {
    picture p;
    //on initialise les composante de p
    p.h=height;
    p.w=width;
    p.canaux=channels;
    int taille= p.h * p.w * p.canaux;
    p.contenu = malloc(sizeof(byte) *taille);

    //on vérifie que l'allocation s'est bien passée
    if (p.contenu == NULL) {
        perror("[malloc]");
        exit(1);
    }

    //on met une image blanche
    for (int i=0; i<taille; i++)
        p.contenu[i]=255;
    return p;
}

void clean_picture(picture * p) {
    free(p->contenu);
    p->h=0;
    p->w=0;
    p->canaux=0;
    p->contenu=NULL;
}

picture copy_picture(picture p) {
    int taille=p.h*p.w*p.canaux;
    picture q={p.h, p.w, p.canaux, malloc(sizeof(byte)*taille)};
    
    //on vérifie que l'allocation s'est bien passée
    if (q.contenu == NULL) {
        perror("[malloc]");
        exit(1);
    }

    //pour ne pas que les 2 contenu pointe vers le même tableau, on copie pixel par pixel
    for (int i=0; i<taille; i++)
        q.contenu[i] = p.contenu[i];
    return q;
}

int is_empty_picture(picture p) {
    
    //on vérifie si un de ses champs est nul
    if (p.h == 0 || p.w == 0 || p.canaux == 0 || p.contenu == NULL)
        return 1;
    return 0;
}

int is_gray_picture(picture p) {
    if (p.canaux == 1) return 1;
    return 0;
}

int is_color_picture(picture p) {
    if (p.canaux == 3) return 1;
    return 0; 
}

void info_picture(picture p) {
    printf("<%d> x <%d> x <%d>\n", p.w, p.h, p.canaux); 
}

picture convert_to_color_picture(picture p) {
    //si p est déjà en couleur, on renvoie une copie de p
    picture q;
    if (is_color_picture(p)) { q=copy_picture(p); return q; }

    q=create_picture(p.w, p.h, 3);

    //on copie chaque composante de p dans les 3 couleurs de chaque pixels respectifs
    for (int i=0; i<p.h; i++)
        for (int j=0; j<p.w; j++) {
            q.contenu[(i*q.w + j)*3 + 0] = p.contenu[i*p.w + j];    //composante rouge
            q.contenu[(i*q.w + j)*3 + 1] = p.contenu[i*p.w + j];    //composante verte
            q.contenu[(i*q.w + j)*3 + 2] = p.contenu[i*p.w + j];    //composante bleu
        }
    return q;
}

picture convert_to_gray_picture(picture p) {
    picture q;
    
    //si p est déjà en noir et blanc, on retourne une copie de p
    if (is_gray_picture(p)) { q = p; return q; }

    q = create_picture(p.w, p.h, 1);
    
    //on convertie les couleurs en niveau de gris en utilisant la règle: G = (0.299*R) + (0.587*V) + (0.144*B) 
    for (int i=0; i<p.h; i++)
        for (int j=0; j<p.w; j++) {
            q.contenu[i*q.h + j] = 0.299*p.contenu[(i*q.h + j)*3 + 0] + 0.587*p.contenu[(i*q.h + j)*3 +1] +  0.114*p.contenu[(i*q.h + j)*3 + 2];
        }
    return q;
}

picture * split_picture(picture p) {
    
    //si p est déjà en niveau de gris, on renvoie un tableau avec une copie de p seulement
    if (is_gray_picture(p)) {
        picture* resultat = malloc(sizeof(picture));
        picture q=copy_picture(p);
        *resultat=q; 
        return resultat;
    }
    
    //on initialise les picture de chaque couleur
    picture r=create_picture(p.w, p.h, 1);     //rouge
    picture g=create_picture(p.w, p.h, 1);     //vert
    picture b=create_picture(p.w, p.h, 1);     //bleu

    //on creer les variable de longueur et largeur pour ne pas les répéter
    int h=p.h;
    int w=p.w;

    for (int i=0; i<h; i++)
        for (int j=0; j<w; j++) {
            r.contenu[i*w + j] = p.contenu[(i*w + j)*3 + 0];    //composante rouge
            g.contenu[i*w + j] = p.contenu[(i*w + j)*3 + 1];    //composante verte
            b.contenu[i*w + j] = p.contenu[(i*w + j)*3 + 2];    //composante bleu
        }
    
    picture* resultat = malloc(sizeof(picture)*3);
    //on vérifie que l'allocation s'est bien passée
    if (resultat == NULL) {
        perror("[malloc]");
        exit(1);
    }
    resultat[0] = r;
    resultat[1] = g;
    resultat[2] = b;
    return resultat;
} 

picture merge_picture(picture red, picture green, picture blue) {
    picture resultat = create_picture(red.w, red.h, 3);
    
    //on vérifie que les paramètres ont les même dimensions et qu'ils ne sont pas des images couleurs ou des images vides
    if (is_empty_picture(red) || is_empty_picture(green) || is_empty_picture(blue))
        return resultat;     //on retourne une image vide
    
    if (red.canaux != 1 || blue.canaux != 1 || green.canaux != 1)
        return resultat;
    
    if (red.h != green.h || red.h != blue.h || green.h != blue.h )
        return resultat;
    
    if (red.w != green.w || red.w != blue.w || green.w != blue.w )
        return resultat;

    //on creer les variable de longueur et largeur pour ne pas les répéter
    int h=resultat.h;
    int w=resultat.w;

    //on copie chaque composante de red, green et blue dans les 3 couleurs de chaque pixels respectifs de resultat
    for (int i=0; i<h; i++)
        for (int j=0; j<w; j++) {
            resultat.contenu[(i*w + j)*3 + 0] = red.contenu[i*w + j];    //composante rouge
            resultat.contenu[(i*w + j)*3 + 1] = green.contenu[i*w + j];    //composante verte
            resultat.contenu[(i*w + j)*3 + 2] = blue.contenu[i*w + j];    //composante bleu
        }
    
    return resultat;
    
}

picture brighten_picture(picture p, double factor) {
    //si l'image est vide, on retourne directement celle-ci
    if (is_empty_picture(p)) return p;

    int taille = p.w*p.h*p.canaux;

    //on vérifie que l'image n'est pas toute noir si le facteur est un facteur d'assombrissement
    //car cela bloque le programme sinon

    if (factor < 1) {
        int flag = 1;
        for (int i=0; i<taille; i++)
            if (p.contenu[i] != 0) {
                flag = 0;
                break;
            }
        if (flag) return copy_picture(p);
    }

    picture q = create_picture(p.w, p.h, p.canaux);

    for (int i=0; i<taille; i++) {
        
        //on vérifie que le byte ne dépasse pas 255 pour que les pixels blanc de dépasse pas 255 pour devenir noir
        double new = (int)p.contenu[i] * factor;  //on convertie en int pour ne pas avoir toujours false pour "new > 255"
        if (new > 255) q.contenu[i] = 255;
        else q.contenu[i] = (byte)new;         //on remet en byte
        
    }
    return q;
}

picture melt_picture(picture p, int number) {
    //on vérifie si p est vide
    if (is_empty_picture(p)) return copy_picture(p);

    picture q = copy_picture(p); 
    
    srandom(time(NULL));
    for (int i=0; i<number; i++) {
        int h = random() % (q.h);   //hauteur au hasard
        int w = random() % (q.w);   //largeur au hasard

        //on ne pourra pas comparé avec le pixel du haut si on se trouve à la première ligne
        while (h == 0) h = random() % (q.h);
        
        //on compare avec le pixel du haut
        if (q.contenu[(h*q.w + w)*q.canaux] < q.contenu[((h-1)*q.w + w)*q.canaux] ) 
            q.contenu[(h*q.w + w)*q.canaux] = q.contenu[((h-1)*q.w + w)*q.canaux];

    }
    return q;
}

picture inverse_picture(picture p) {

    lut l = create_lut(255);

    //on définie l.val inversant chaque i 
    for (int i=0; i<255; i++)
        l.val[i] = 255 - i;
    
    picture q = apply(p,l);
    clean_lut(&l);

    return q;
} 

picture normalize_dynamic_picture(picture p) {
    //on cherche les pixels min et max
    byte min = 255;
    byte max = 0;

    int taille = p.w*p.h*p.canaux;

    for (int i=0; i<taille; i++) {
        if (p.contenu[i] < min)
            min = p.contenu[i];
        if (p.contenu[i] > max)
            max = p.contenu[i];
    }

    lut l = create_lut(255);

    //on met les valeurs du lut < min à 0 et les valeurs > à max à 255
    for (int i = 0; i<=min; i++)
        l.val[i] = 0;
    for (int i = max; i<255; i++)
        l.val[i] = 255;
    
    //on normalise les valeurs de lut entre 0 et 255 pour i entre min et max
    for (int i=min; i<max; i++)
        //le coefficient directeur de lut entre min et max est 255/(max-min)
        l.val[i] = (i-min)*255/(max - min);

    picture q = apply(p,l);
    clean_lut(&l);
    return q;
}

picture set_levels_picture(picture p, byte nb_levels) {
    lut l = create_lut(nb_levels);
    picture q = copy_picture(p);
    int taille = p.h*p.w*p.canaux;

    //on discrétise [0,255] par nb_levels niveaux
    //on cherche le niveau de chaque pixels avec le pas de la discrétisation
    int pas = 255/(nb_levels-1);

    for (int i = 0; i<taille; i++) {

        int niveau = q.contenu[i]/pas;
        q.contenu[i] = l.val[niveau]*pas;

    }
    clean_lut(&l);

    return q;
}

picture diff_picture(picture p1, picture p2) {
    picture q = create_picture(p1.w, p1.h, p1.canaux);

    //on vérifie si les deux images ne sont pas vides, ont les même dimensions et sont du même type
    if (is_empty_picture(p1) || is_empty_picture(p2)) {
        printf("diff_picture: l'une des images est vide.\n");
        return q;   //on retourne une image vide  
    }

    if (p1.canaux != p2.canaux) {
        printf("diff_picture: les deux images ne sont pas du même type.\n");
        return q;    
    }
    
    if (p1.h != p2.h || p1.w != p2.w ) {
        printf("diff_picture: les 2 images n'ont pas la même dimensions.\n");
        return q;    
    }

    int taille=p1.h*p1.w*p1.canaux;

    for (int i = 0; i<taille; i++) {
        //on fait la valeur absolue des 2 images
        q.contenu[i] = (byte)abs(p1.contenu[i] - p2.contenu[i]);
    }

    return q;
}

picture mult_picture(picture p1, picture p2) {
    picture q = create_picture(p1.w, p1.h, p1.canaux);

    //on vérifie si les deux images ne sont pas vides, ont les même dimensions et sont du même type
    if (is_empty_picture(p1) || is_empty_picture(p2)) {
        printf("mult_picture: l'une des images est vide.\n");
        return q;   //on retourne une image vide  
    }

    if (p1.canaux != p2.canaux) {
        printf("mult_picture: les deux images ne sont pas du même type.\n");
        return q;    
    }
    
    if (p1.h != p2.h || p1.w != p2.w ) {
        printf("mult_picture: les 2 images n'ont pas la même dimensions.\n");
        return q;    
    }

    int taille=p1.h*p1.w*p1.canaux;

    for (int i = 0; i<taille; i++) {
        //on fait le produit des 2 images et on normalise le résultat
        int new = (p1.contenu[i] * p2.contenu[i])/255;

        //on vérifie que new ne dépasse pas 255 pour ne pas avoir des problème de pixel au rendu
        if (new > 255) new = 255;
        q.contenu[i] = (byte)new;
    }

    return q;
}

picture mix_picture(picture p1, picture p2, picture p3) {
    picture q = create_picture(p1.w, p1.h, p1.canaux);

    //on vérifie si les deux images ne sont pas vides et ont les même dimensions 
    if (is_empty_picture(p1) || is_empty_picture(p2)) {
        printf("mix_picture: l'une des images est vide.\n");
        return q;   //on retourne une image vide  
    }
    //on vérifie que p1 et p2 sont du même type, et que p3 est une image grisée
    if (p1.canaux != p2.canaux || is_gray_picture(p3) != 1) {
        printf("mix_picture: les deux images ne sont pas du même type.\n");
        return q;    
    }
    
    if (p1.h != p2.h || p1.w != p2.w || p1.h != p3.h || p1.w != p3.w) {
        printf("mix_picture: les images n'ont pas les même dimensions.\n");
        return q;    
    }

    //on fixe une variable pour le nombre de canneaux de p3
    int n = p1.canaux;

    //on parcourt chaque pixel de p3
    for (int h = 0; h<p3.h; h++) {
        for (int w = 0; w<p3.w; w++) {
            //on prend le pixel de p3
            int i = h*p3.w + w;
            
            //on calcule le coefficient pour le calcul du nouveau pixel
            double aplha = (double)p3.contenu[i]/255;

            //on modifie chaque couleur de chaque pixel de q
            q.contenu[i*n+0] = (byte)(aplha*p2.contenu[i*n+0] + (1-aplha)*p1.contenu[i*n+0]); //rouge
            q.contenu[i*n+1] = (byte)(aplha*p2.contenu[i*n+1] + (1-aplha)*p1.contenu[i*n+1]); //vert
            q.contenu[i*n+2] = (byte)(aplha*p2.contenu[i*n+2] + (1-aplha)*p1.contenu[i*n+2]); //bleu
        }
    }

    return q;
}

picture resample_picture_nearest(picture p, unsigned int new_width, unsigned int new_height) {
    picture q = create_picture(new_width, new_height, p.canaux);

    //on vérifie si p est vide
    if (is_empty_picture(p)) return q;              //on retourne une image vide

//voici le test de même format, mais qui ne fonctionne pas pour n'importe quel changement de taille
/*
    //on vérifie que la nouvelle image a le même rapport que l'ancienne image, pour ainsi ne pas déformer l'image et avoir un résultat erroné.
    if ((double)p.h / p.w != (double)new_height / new_width) {
        printf("La nouvelle image n'est pas de même format.\n");
        exit(1);
    } 
*/

    int h = p.h;
    int w = p.w;

    //on prend les rapports des dimensions
    double Rh = (double)h/new_height;
    double Rw = (double)w/new_width;

    //on calcule chaque pixel de q 
    for (int i = 0; i < (int)new_height; i++ ){
        for (int j = 0; j < (int)new_width; j++ ) {
            //on prend les pixels de p les plus proches avec les rapports des dimensions
            int H = i*Rw;   //coordonnée horizontale
            int W = j*Rh;   //coordonnée verticale

            for (int k = 0; k < p.canaux; k++) {       //on parcours le(s) canal(ux) de chaque pixel 
                
                q.contenu[(i*new_width + j)*q.canaux + k] = p.contenu[(H * p.w + W)*p.canaux + k];

            }
        }
    }    

    return q;
}

picture resample_picture_bilinear(picture p, unsigned int new_width, unsigned int new_height) {
    picture q = create_picture(new_width, new_height, p.canaux);

    //on vérifie si p est vide
    if (is_empty_picture(p)) return q;              //on retourne une image vide

//voici le test de même format, mais qui ne fonctionne pas pour n'importe quel changement de taille
/*
    //on vérifie que la nouvelle image a le même rapport que l'ancienne image, pour ainsi ne pas déformer l'image et avoir un résultat erroné.
    if ((double)p.h / p.w != (double)new_height / new_width) {
        printf("La nouvelle image n'est pas de même format.\n");
        exit(1);
    } 
*/

    int h = p.h;
    int w = p.w;

    //on prend les rapports des dimensions
    double Rh = (double)h/new_height;
    double Rw = (double)w/new_width;

    //on calcule chaque pixel de q 
    for (int i = 0; i < (int)new_height; i++ ) {
        for (int j = 0; j < (int)new_width; j++ ) {
        //on prend les coordonéees des 4 pixels de p autour du pixel courant de q
        //j'arrondi les rapports à l'entier supérieur et inférieur selon les 4 cas pour trouver ceux autours du pixel courant
            //1er pixel
            int h1 = floor(i*Rw);
            int w1 = floor(j*Rh);
            int coordonee1 = h1 * p.w + w1;

            //2eme pixel
            int h2 = ceil(i*Rw);      
            if (h2 >= h) h2 = h-1;      //on vérifie si le pixel dépasse l'image
            int w2 = floor(j*Rh);
            int coordonee2 = h2 * p.w + w2;

            //3eme pixel
            int h3 = floor(i*Rw);
            int w3 = ceil(j*Rh);
            if (w3 >= w) w3 = w-1; 
            int coordonee3 = h3 * p.w + w3;

            //4eme pixel
            int h4 = ceil(i*Rw);
            if (h4 >= h) h4 = h-1; 
            int w4 = ceil(j*Rh);
            if (w4 >= w) w4 = w-1; 
            int coordonee4 = h4 * p.w + w4;

            //on calcule les différence fractionnelle du pixel de q autour des 4 pixels de p

            double x = i * Rw; // Position réelle en x dans l'image source
            double y = j * Rh;  // Position réelle en y dans l'image source
            int x1 = floor(x);    // Indice inférieur en x
            int y1 = floor(y);    // Indice inférieur en y
            double alpha = x - x1;   // Différence fractionnelle en x
            double beta = y - y1;   // Différence fractionnelle en y


        //on remplace 
            for (int k = 0; k < p.canaux; k++) 
                q.contenu[(i * new_width + j) * q.canaux + k] =
                    p.contenu[coordonee1 * p.canaux + k] * (1 - alpha) * (1 - beta) +
                    p.contenu[coordonee2 * p.canaux + k] * alpha * (1 - beta) +
                    p.contenu[coordonee3 * p.canaux + k] * (1 - alpha) * beta +
                    p.contenu[coordonee4 * p.canaux + k] * alpha * beta;
        }
    }

    return q;

}

