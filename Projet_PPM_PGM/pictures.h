#ifndef _PICTURES_H
#define _PICTURES_H
#include "filename.h"

typedef unsigned char byte;

struct picture {
    int h;
    int w;
    int canaux;
    byte* contenu; 
};

typedef struct picture picture;

/*requires path is a valid adress, *path is a valid path
  assings nothing
  ensures to create a picture of the image in *path*/
picture read_picture(char* filename);

/*requires f is a valid adress
  assings p
  ensures to write the content of p in the filename "filename" 
          and to return 0 if it went well and 1 otherwise */
int write_picture(picture p, char* filename);

/*requires nothing
  assings nothing
  ensures to create an empty white picture with the parameters given in the function */
picture create_picture(unsigned int width,unsigned int height,unsigned int channels);

/*requires p is a valid adress
  assigns *p
  ensures to empty *p*/
void clean_picture(picture * p);

/*requires nothing
  assings nothing
  ensures to create and return a copy of p*/
picture copy_picture(picture p);

/*requires nothing
  assings nothing
  ensures to return 1 if p is empty, 0 otherwise*/ 
int is_empty_picture(picture p);

/*requires nothing
  assigns nothing
  ensures to return 1 if p represent a grayscal image, 0 otherwise*/
int is_gray_picture(picture p);

/*requires nothing
  assigns nothing
  ensures to return 1 if p represent an color image, 0 otherwise*/
int is_color_picture(picture p);

/*requires nothing
  assigns nothing
  ensures to print the main information of the picture p*/
void info_picture(picture p);

/*requires nothing
  assigns nothing
  ensures to return a color copy of p*/
picture convert_to_color_picture(picture p);

/*requires nothing
  assigns nothing
  ensures to return a grayscal copy of p*/
picture convert_to_gray_picture(picture p);

/*requires nothing
  assigns nothing
  ensures to return a grayscal copy of the red, green and blue component of p into an array*/
picture * split_picture(picture p);

/*requires nothing
  assigns nothing
  ensures to return a color picture composed by the pictures red, green and blue*/
picture merge_picture(picture red, picture green, picture blue);

/*requires nothing
  assigns nothing
  ensures to return a brighten copy of p*/
picture brighten_picture(picture p, double factor);

/*requires nothing
  assigns nothing
  ensures to return a "melt" copy of p, where "number" of pixels of p have been replace by it superior pixel if its darker*/
picture melt_picture(picture p, int number);

/*requires nothing
  assigns nothing
  ensures to return a inversed picture of p*/
picture inverse_picture(picture p);

/*requires nothing
  assigns nothing
  ensures to return a normalized picture of p*/
picture normalize_dynamic_picture(picture p);

/*requires nothing
  assigns nothing
  ensures to return a copy of p but with it pixels set in only nb_levels pixels*/
picture set_levels_picture(picture p, byte nb_levels);

/*requires nothing
  assigns nothing
  ensures to return the difference of p1 and p2 in a picture*/
picture diff_picture(picture p1, picture p2);

/*requires nothing
  assigns nothing
  ensures to return the multiplication of p1 and p2 in a picture*/
picture mult_picture(picture p1, picture p2);

/*requires nothing
  assigns nothing
  ensures to return the mix of p1 and p2 according to p3 */
picture mix_picture(picture p1, picture p2, picture p3);

/*requires nothing
  assigns nothing
  ensures to return the nearest neighbor resize of p*/
picture resample_picture_nearest(picture p,  unsigned int new_width, unsigned int new_height); 

/*requires nothing
  assigns nothing
  ensures to return the bilinear interpolation resize of p*/
picture resample_picture_bilinear(picture p, unsigned int new_width, unsigned int new_height);

#endif     