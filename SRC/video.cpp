#include <dos.h>
#include <alloc.h>
#include <mem.h>
#include "video.h"
#include "egagfx.h"
#include "options.h"

/* Alloue seulement en mode 13h : un tableau statique far serait stocke dans l'EXE */
unsigned char far *backBuffer = 0;

#define BACKBUFFER_SIZE 64000U /* 320 x 200 */

static int savedMode = 3;  /* mode video d'origine, a restaurer en sortant */
static int modeActive = 0; /* 1 une fois le mode graphique active          */

int videoPlanar = 0;
int videoHigh = 0;

int getVideoMode()
{
    _AH = 0x0F;
    geninterrupt(0x10);
    return _AL & 0x7F;
}

/* La fonction BIOS 1A00h (code de combinaison d'affichage) n'existe que sur
   VGA/MCGA : elle renvoie AL = 1Ah. BL = 07h/08h : VGA, 0Ah a 0Ch : MCGA.
   Sinon, INT 10h AH=12h BL=10h identifie une EGA : BL = memoire (3 = 256 Ko),
   BH = 1 en monochrome, CL = interrupteurs (3 ou 9 : ecran 350 lignes). */
int detectAdapter()
{
    union REGS r;
    int sw;

    r.x.ax = 0x1A00;
    r.x.bx = 0;
    int86(0x10, &r, &r);
    if (r.h.al == 0x1A)
    {
        if (r.h.bl == 0x07 || r.h.bl == 0x08)
            return ADAPTER_VGA;
        if (r.h.bl >= 0x0A && r.h.bl <= 0x0C)
            return ADAPTER_MCGA;
    }

    r.h.ah = 0x12;
    r.h.bl = 0x10;
    r.h.bh = 0xFF;
    int86(0x10, &r, &r);
    if (r.h.bl == 0x10 || r.h.bh != 0)
        return ADAPTER_NONE;
    if (r.h.bl < 3)
        return ADAPTER_EGA_SMALL;
    sw = r.h.cl & 0x0F;
    return (sw == 3 || sw == 9) ? ADAPTER_EGA : ADAPTER_EGA_NOECD;
}

int chooseVideo(int adapter, int request, int fastCpu)
{
    int has13 = (adapter == ADAPTER_VGA || adapter == ADAPTER_MCGA);
    int has10 = (adapter == ADAPTER_VGA || adapter == ADAPTER_EGA ||
                 adapter == ADAPTER_EGA_NOECD); /* force : interrupteurs ignores */
    int has0D = (has10 || adapter == ADAPTER_EGA_SMALL);

    if (request == VID_13H)
        return has13 ? VIDEO_13H : VIDEO_UNAVAILABLE;
    if (request == VID_10H)
        return has10 ? VIDEO_10H : VIDEO_UNAVAILABLE;
    if (request == VID_0DH)
        return has0D ? VIDEO_0DH : VIDEO_UNAVAILABLE;

    switch (adapter)
    {
    case ADAPTER_VGA:
        return fastCpu ? VIDEO_10H : VIDEO_13H;
    case ADAPTER_MCGA:
        return VIDEO_13H;
    case ADAPTER_EGA:
        return fastCpu ? VIDEO_10H : VIDEO_0DH;
    case ADAPTER_EGA_NOECD:
    case ADAPTER_EGA_SMALL:
        return VIDEO_0DH;
    default:
        return VIDEO_NONE;
    }
}

int initVideo(int video)
{
    int mode = (video == VIDEO_10H) ? 0x10 : (video == VIDEO_0DH) ? 0x0D
                                                                  : 0x13;
    union REGS r;

    if (video == VIDEO_13H && !backBuffer)
    {
        backBuffer = (unsigned char far *)farmalloc((unsigned long)BACKBUFFER_SIZE);
        if (!backBuffer)
            return 0; /* memoire insuffisante : on reste en mode texte */
        _fmemset(backBuffer, 0, BACKBUFFER_SIZE);
    }

    savedMode = getVideoMode();
    r.x.ax = mode;
    int86(0x10, &r, &r);
    modeActive = (getVideoMode() == mode);
    videoPlanar = (video != VIDEO_13H);
    videoHigh = (video == VIDEO_10H);

    if (modeActive && videoPlanar)
    {
        if (videoHigh) /* les modes 200 lignes d'une EGA ont une palette fixe */
        {
            r.x.ax = 0x1000; /* BL = registre, BH = couleur (0..63) */
            r.h.bl = EGA_ORANGE;
            r.h.bh = 0x34;
            int86(0x10, &r, &r);
        }
        egaInit(videoHigh);
    }
    return modeActive;
}

void closeVideo()
{
    if (modeActive)
    {
        modeActive = 0;
        _AX = savedMode; /* AH = 0 (fixer le mode), AL = ancien mode */
        geninterrupt(0x10);
    }
}

void waitVSync()
{
    unsigned long far *ticks = (unsigned long far *)MK_FP(0x40, 0x6C);
    unsigned long t0 = *ticks;

    while (inportb(0x3DA) & 0x08)
        if (*ticks - t0 > 2)
            return;
    while (!(inportb(0x3DA) & 0x08))
        if (*ticks - t0 > 2)
            return;
}