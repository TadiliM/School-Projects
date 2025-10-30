#include <stdlib.h>
#include <stdio.h>
#include "pictures.h"
#include <string.h>

int main(int argc, char* argv[]) { 
    if (argc == 1) {
        printf("Usage: %s <file.p[g|p]m>\n", argv[0]);
        return 0;
    }

    char* filename;

    //on va compter le nombre de fichier crée en tous
    int som = 0;
    
    //on parcours tout les fichiers donnés en arguments
    for (int i = 1; i < argc; i++) {
        char* dir = dir_from_path(argv[i]);
        char* name = name_from_path(argv[i]);
        char* extension = ext_from_path(argv[i]);
    
        //vérification de l'extention de l'image
        int couleur;

        //si l'image na pas d'extension
        if (extension == NULL) {
            printf("Le fichier '%s' n'a pas d'extension.\n",argv[i]);
            continue;
        }
        if (strcmp(extension,"pgm") == 0 ) { couleur = 0; }
        else if (strcmp(extension,"ppm") == 0 ) couleur = 1; 
        else {
            //on ne traite pas le fichier si ce n'est pas un pgm ou ppm
            printf("le fichier '%s' n'est ni un .ppm, ni un .pgm, mais un .%s.\n",argv[i],extension);
            continue;   
        } 
        
        //on lit le fichiet
        picture p = read_picture(argv[i]);

        //on va compter le nombre de fichier crée pour le fichier en cours
        int n = 0;

    
    //1)  création de la conversion en couleur ou en gris
        if (couleur == 0) {
            picture to_color = convert_to_color_picture(p);

            //on écrit le fichier
            filename = concat_parts(dir,name,"convert_color","ppm");
            write_picture(to_color,filename);

            //on libère la mémoire
            clean_picture(&to_color);

        }
        else if (couleur == 1) {
            picture to_gray = convert_to_gray_picture(p);

            //on écrit le fichier
            filename = concat_parts(dir,name,"convert_gray","pgm");
            write_picture(to_gray,filename);

            //on libère la mémoire
            clean_picture(&to_gray);
            
        }
        n++;

    //2)  création des composantes RGB
        if (couleur == 1) {
            picture* RGB = split_picture(p);

            //on écrit les fichiers
            filename = concat_parts(dir,name,"red","pgm");
            write_picture(RGB[0],filename);

            filename = concat_parts(dir,name,"green","pgm");
            write_picture(RGB[1],filename);

            filename = concat_parts(dir,name,"blue","pgm");
            write_picture(RGB[2],filename);

            //on libère la mémoire
            clean_picture(&RGB[0]); clean_picture(&RGB[1]); clean_picture(&RGB[2]);
            free(RGB);

        }
        n++;

    //3)  création de l'image éclaircie d'un facteur 1.5
        picture brighten = brighten_picture(p,1.5);

        //on écrit le fichier
        filename = concat_parts(dir,name,"brighten",extension);
        write_picture(brighten,filename);        

        clean_picture(&brighten);

        n++;

    //4)  création de l'image "fondu"  
        picture melted = melt_picture(p, p.w*p.h*p.canaux*5);

        //on écrit le fichier
        filename = concat_parts(dir,name,"melted",extension);
        write_picture(melted,filename);        

        clean_picture(&melted);

        n++;

    //5)  création de l'image dynamic
        if (couleur == 0) {            
            picture dynamic = normalize_dynamic_picture(p);

            //on écrit le fichier
            filename = concat_parts(dir,name,"dynamic",extension);
            write_picture(dynamic,filename);    

            clean_picture(&dynamic);
            n++;

        } else if (couleur == 1) {
            //on prend les 3 composantes RGB
            picture* RGB = split_picture(p);

            //on prend les images dynamiques des 3 composantes
            picture dynamic_red = normalize_dynamic_picture(RGB[0]);
            picture dynamic_green = normalize_dynamic_picture(RGB[1]);
            picture dynamic_blue = normalize_dynamic_picture(RGB[2]);

            //on assemble ces 3 images dynamiques
            picture mixed_dynamic = merge_picture(dynamic_red, dynamic_green, dynamic_blue);

            //on écrit le fichier
            filename = concat_parts(dir,name,"dynamic",extension);
            write_picture(mixed_dynamic, filename);

            //on libère la mémoire
            clean_picture(&RGB[0]); clean_picture(&RGB[1]); clean_picture(&RGB[2]);
            free(RGB);
            clean_picture(&dynamic_blue); clean_picture(&dynamic_green); clean_picture(&dynamic_red);
            clean_picture(&mixed_dynamic);

            n++;
        }

    //6)  créations de l'image limité à 8 niveaux par composantes
        picture set_level = set_levels_picture(p,8);

        //on écrit le fichier
        filename = concat_parts(dir,name,"levels",extension);
        write_picture(set_level,filename);        

        clean_picture(&set_level);
        n++;

    //7)  création d'une image plus petite d'un facteur 1.36 avec la politique du plus proche voisin
        picture smaller_nearest = resample_picture_nearest(p, p.w/1.36, p.h/1.36);    
        
        //on écrit le fichier
        filename = concat_parts(dir,name,"smaller_nearest",extension);
        write_picture(smaller_nearest,filename);        

        clean_picture(&smaller_nearest);
        n++;

    //8)  création d'une image plus petite d'un facteur 1.36 avec la politique d'interpolation bi-linéaire
        picture smaller_bilinear = resample_picture_bilinear(p, p.w/1.36, p.h/1.36);    
        
        //on écrit le fichier
        filename = concat_parts(dir,name,"smaller_bilinear",extension);
        write_picture(smaller_bilinear,filename);        

        clean_picture(&smaller_bilinear);
        n++;


    //9)  création d'une image plus grande d'un facteur 1.36 avec la politique du plus proche voisin
        picture larger_nearest = resample_picture_nearest(p, p.w*1.36, p.h*1.36);    
        
        //on écrit le fichier
        filename = concat_parts(dir,name,"larger_nearest",extension);
        write_picture(larger_nearest,filename);        

        n++;

    //10)  création d'une image plus grande d'un facteur 1.36 avec la politique d'interpolation bi-linéaire
        picture larger_bilinear = resample_picture_bilinear(p, p.w*1.36, p.h*1.36);    
        
        //on écrit le fichier
        filename = concat_parts(dir,name,"larger_bilinear",extension);
        write_picture(larger_bilinear,filename);        

        n++;

    //11)  création de la différence normalisée des 2 images rétrécie
        picture difference = diff_picture(larger_bilinear, larger_nearest);

        //on normalise l'image
        picture normalised = normalize_dynamic_picture(difference);

        //on écrit le fichier
        filename = concat_parts(dir,name,"difference",extension);
        write_picture(normalised,filename);        

        //on libère la mémoire
        clean_picture(&normalised);
        clean_picture(&difference);
        clean_picture(&larger_bilinear);
        clean_picture(&larger_nearest);
        n++;
                

        printf("%d fichiers ont été crées pour %s.\n",n,argv[i]);
        clean_picture(&p);
        som += n;
    }


    printf("%d fichiers ont été crées en tous.\n",som);
    return 0;
}

