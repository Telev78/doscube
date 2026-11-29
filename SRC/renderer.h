#ifndef RENDERER_H
#define RENDERER_H

#include "cube.h"

/* Toutes les coordonnees de cette interface sont LOGIQUES (320x200), quel que
   soit le mode (13h, 0Dh, 10h). En 10h (640x350), le rendu convertit :
   X * 2, Y * 7/4. */

/* Zone rectangulaire (incluse) qui contient tout le cube, meme en rotation */
#define VIEW_X0 80
#define VIEW_Y0 30
#define VIEW_X1 240
#define VIEW_Y1 170

/* Zone du texte (compteur de coups) */
#define HUD_X0 0
#define HUD_Y0 0
#define HUD_X1 239
#define HUD_Y1 23

/* Ligne du chrono (sous le compteur de coups, a l'interieur de la zone HUD) */
#define CHRONO_X0 0
#define CHRONO_Y0 12
#define CHRONO_X1 95
#define CHRONO_Y1 23

/* Bouton "Melanger" en bas a droite */
#define BTN_X0 244
#define BTN_Y0 178
#define BTN_X1 315
#define BTN_Y1 195
#define IN_BUTTON(x, y) ((x) >= BTN_X0 && (x) <= BTN_X1 && (y) >= BTN_Y0 && (y) <= BTN_Y1)

/* Boutons carres "annuler" / "refaire", centres en bas de l'ecran */
#define UNDO_X0 138
#define UNDO_Y0 178
#define UNDO_X1 155
#define UNDO_Y1 195
#define REDO_X0 164
#define REDO_Y0 178
#define REDO_X1 181
#define REDO_Y1 195
#define NAV_X0 UNDO_X0
#define NAV_Y0 UNDO_Y0
#define NAV_X1 REDO_X1
#define NAV_Y1 REDO_Y1
#define IN_UNDO(x, y) ((x) >= UNDO_X0 && (x) <= UNDO_X1 && (y) >= UNDO_Y0 && (y) <= UNDO_Y1)
#define IN_REDO(x, y) ((x) >= REDO_X0 && (x) <= REDO_X1 && (y) >= REDO_Y0 && (y) <= REDO_Y1)

/* Boutons "?" (a propos / aide) et "X" (quitter) dans le coin superieur droit */
#define HELP_X0 276
#define HELP_Y0 4
#define HELP_X1 293
#define HELP_Y1 21
#define QUIT_X0 298
#define QUIT_Y0 4
#define QUIT_X1 315
#define QUIT_Y1 21
#define TOP_X0 HELP_X0
#define TOP_Y0 HELP_Y0
#define TOP_X1 QUIT_X1
#define TOP_Y1 QUIT_Y1
#define IN_HELP(x, y) ((x) >= HELP_X0 && (x) <= HELP_X1 && (y) >= HELP_Y0 && (y) <= HELP_Y1)
#define IN_QUIT(x, y) ((x) >= QUIT_X0 && (x) <= QUIT_X1 && (y) >= QUIT_Y0 && (y) <= QUIT_Y1)

void initRenderer();
void fillRect(int x0, int y0, int x1, int y1, unsigned char color);
void drawButton(int x0, int y0, int x1, int y1, const char *text, int pressed);
void drawButtonEx(int x0, int y0, int x1, int y1, const char *text, int pressed, int enabled);
void clearRect(int x0, int y0, int x1, int y1);
void blitRect(int x0, int y0, int x1, int y1);
/* Zone du cube : n'efface et ne copie que le rectangle reellement occupe */
void clearView();
void blitView(int cx, int cy);
/* Couleur orange du mode courant */
unsigned char orangeColor();
/* Taille du curseur en fleche (point chaud = coin haut-gauche) */
#define CURSOR_W 11
#define CURSOR_H 16
void drawCursorVRAM(int x, int y);
void cursorToBuffer(int x, int y);
void cursorFromBuffer(int x, int y);
void blitRectCursor(int x0, int y0, int x1, int y1, int cx, int cy);
void drawText(int x, int y, const char *str, unsigned char color);
void drawTextScaled(int x, int y, const char *str, unsigned char color, int scale);

/* Retrouve la face coloree situee sous le pixel (px, py) */
int pickFace(int px, int py, int &owner, int &faceIdx);

/* Sens des glissements de souris pour la rotation de la vue :
   1 = la face tournee vers nous suit le pointeur, -1 = sens inverse */
#define DRAG_X_SIGN 1
#define DRAG_Y_SIGN 1

/* Orientation de la vue (trackball) */
void resetView(int angleX, int angleY);
void rotateView(int dx, int dy);

/* Projection ecran (y vers le bas) d'un vecteur unite du modele */
void projectDir(int ax, int ay, int az, double &sx, double &sy);

/* Rendu du cube dans le back-buffer (arithmetique entiere) */
void drawCube(const RubikCube &cube, const LayerAnim *anim = 0);

#endif