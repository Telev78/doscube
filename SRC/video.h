#ifndef VIDEO_H
#define VIDEO_H

/* Tampon d'image (back-buffer) du mode 13h : 320 x 200 = 64 000 octets, alloue en
   memoire lointaine (far) pour eviter tout depassement de segment. Defini dans video.cpp. */
extern unsigned char far backBuffer[];

/* Numero du mode video courant (INT 10h, fonction 0Fh) */
int getVideoMode();

/* Cartes reconnues par detectAdapter() */
#define ADAPTER_NONE 0      /* CGA, MDA, EGA monochrome                      */
#define ADAPTER_VGA 1       /* modes 13h, 10h et 0Dh                         */
#define ADAPTER_MCGA 2      /* mode 13h seul                                 */
#define ADAPTER_EGA 3       /* EGA 256 Ko avec ecran 350 lignes : 10h et 0Dh */
#define ADAPTER_EGA_NOECD 4 /* EGA 256 Ko, ecran 350 lignes non signale      */
#define ADAPTER_EGA_SMALL 5 /* EGA de moins de 256 Ko : mode 0Dh seul        */

/* Resultats de chooseVideo() */
#define VIDEO_13H 0
#define VIDEO_10H 1
#define VIDEO_0DH 2
#define VIDEO_NONE (-1)        /* carte insuffisante                        */
#define VIDEO_UNAVAILABLE (-2) /* mode demande par /V: impossible ici       */

/* Fixes par initVideo() */
extern int videoPlanar; /* 1 : memoire en 4 plans (10h ou 0Dh)             */
extern int videoHigh;   /* 1 : mode 10h (640x350), sinon ecran 320x200     */

int detectAdapter();

/* request : VID_AUTO, VID_13H, VID_10H ou VID_0DH (options.h) ;
   fastCpu : 486 ou plus (et pas /C:SLOW).
   En automatique : 10h pour un CPU rapide ; sinon 13h sur VGA et 0Dh sur EGA. */
int chooseVideo(int adapter, int request, int fastCpu);

/* Passe dans le mode video (VIDEO_13H, VIDEO_10H ou VIDEO_0DH) et verifie que le
   BIOS l'a accepte. Memorise le mode d'origine. Retourne 1 si le mode est actif. */
int initVideo(int video);

/* Restaure le mode video d'origine (sans effet si initVideo() n'a rien active) */
void closeVideo();

/* Attend le prochain retour de balayage vertical de l'ecran */
void waitVSync();

#endif