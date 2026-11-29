#ifndef EGAGFX_H
#define EGAGFX_H

/* Primitives des modes a 4 plans : 10h (640x350, EGA 256 Ko ou VGA) et
   0Dh (320x200, toute EGA ou VGA). Coordonnees PHYSIQUES. Le dessin se fait
   dans la page cachee, egaBlitRect() copie une zone vers l'ecran par les
   latches. */

/* Taille de l'ecran en mode 10h */
#define EGA_W 640
#define EGA_H 350

/* Couleur speciale : damier rouge / jaune (orange du mode 0Dh) */
#define EGA_DITHER 16

#define EGA_ORANGE 6 /* registre de palette reprogramme (voir video.cpp) */

/* Registres et tables ; efface la page cachee. A appeler apres le passage en
   mode 10h (high = 1) ou 0Dh (high = 0). */
void egaInit(int high);

void egaFillRect(int x0, int y0, int x1, int y1, unsigned char color);
void egaFillQuad(const int pts[8], unsigned char color); /* quadrilatere convexe */
void egaBlitRect(int x0, int y0, int x1, int y1);        /* X elargi a l'octet   */

/* Caractere de 8 points de large et "rows" lignes, fond transparent.
   dot = 1 ou 2 : largeur en pixels de chaque point. */
void egaDrawGlyph(int x, int y, const unsigned char far *glyph, int rows, int dot,
                  unsigned char color);

/* Curseur : forme de w x h points, chacun large de "dot" pixels. 'X' = noir,
   ' ' = transparent, autre = blanc. rowY[i] est la premiere ligne ecran du
   point de la ligne i (h + 1 valeurs). visible : 1 = ecran, 0 = page cachee. */
void egaDrawCursor(int visible, int x, const int *rowY, const char *const *shape,
                   int w, int h, int dot);

/* Sauvegarde / restaure la zone de la page cachee sous un curseur */
void egaSaveUnder(int x, int y0, int y1);
void egaRestoreUnder();

#endif
