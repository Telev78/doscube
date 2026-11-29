#include <dos.h>
#include <mem.h>
#include "egagfx.h"

#define HIWORD16(v) (((short *)&(v))[1])

/* 1 : copie des latches par REP MOVSB (rapide) ; 0 : boucle C (secours) */
#define LATCH_MOVSB 1

#define CUR_BYTES 4 /* largeur du curseur en octets */

/* Geometrie du mode courant, fixee par egaInit() */
static int bpl = 80;               /* octets par ligne et par plan             */
static int lines = EGA_H;          /* lignes de l'ecran                        */
static int width = EGA_W;          /* pixels par ligne                         */
static unsigned backPage = 0x8000U; /* debut de la page cachee                 */
static unsigned saveArea;          /* fond sous le curseur (memoire libre)     */

#ifdef EGA_HOST
#include "hostsim.h" /* simulation des registres, hors DOS */
#else
#define VMEM(off) ((volatile unsigned char far *)MK_FP(0xA000, (off)))
#define OUTB(port, val) outportb((port), (val))

/* Lecture (charge les latches) puis ecriture de d : seuls les bits du masque
   changent. La valeur lue est rangee dans une variable volatile, sinon le
   compilateur supprime la lecture. */
static volatile unsigned char latchSink;
#define VRAM_RMW(off, d)                           \
    {                                              \
        volatile unsigned char far *p = VMEM(off); \
        latchSink = *p;                            \
        *p = (d);                                  \
    }
#define VRAM_RUN(off, n, d)                        \
    {                                              \
        volatile unsigned char far *p = VMEM(off); \
        int k = (n);                               \
        do                                         \
            *p++ = (d);                            \
        while (--k);                               \
    }
typedef long FIXED;
#define VRAM_FILL(off, n) _fmemset(MK_FP(0xA000, (off)), 0xFF, (n))

/* Copie en mode d'ecriture 1 : OBLIGATOIREMENT octet par octet */
static void latchCopy(unsigned src, unsigned dst, unsigned n)
{
#if LATCH_MOVSB
    _ES = 0xA000;
    _CX = n;
    _SI = src;
    _DI = dst;
    /* push ds / push es / pop ds / cld / rep movsb / pop ds */
    __emit__(0x1E, 0x06, 0x1F, 0xFC, 0xF3, 0xA4, 0x1F);
#else
    volatile unsigned char far *s = VMEM(src);
    volatile unsigned char far *d = VMEM(dst);
    while (n--)
        *d++ = *s++;
#endif
}
#endif

static int edgeL[EGA_H], edgeR[EGA_H];
static unsigned rowBack[EGA_H]; /* debut de chaque ligne de la page cachee */

static const unsigned char leftMask[8] = {0xFF, 0x7F, 0x3F, 0x1F, 0x0F, 0x07, 0x03, 0x01};
static const unsigned char rightMask[8] = {0x80, 0xC0, 0xE0, 0xF0, 0xF8, 0xFC, 0xFE, 0xFF};

/* Octet envoye par le CPU, selon la parite de la ligne (voir beginFill) */
static unsigned char pattern[2] = {0xFF, 0xFF};

/* Les registres EGA ne sont pas relisibles : on les fixe nous-memes */
static void gcReg(unsigned char index, unsigned char value)
{
    OUTB(0x3CE, index);
    OUTB(0x3CF, value);
}

/* Prepare le remplissage et laisse l'index sur Bit Mask.
   Couleur unie : Set/Reset sur les 4 plans, la donnee du CPU est ignoree.
   Damier rouge (4 = 0100) / jaune (14 = 1110) : les plans 0 et 2 sont communs
   (Set/Reset), les plans 1 et 3 recoivent la donnee du CPU, un bit sur deux. */
static void beginFill(unsigned char color)
{
    if (color == EGA_DITHER)
    {
        gcReg(0, 4);
        gcReg(1, 0x05);
        pattern[0] = 0x55;
        pattern[1] = 0xAA;
    }
    else
    {
        gcReg(0, color);
        gcReg(1, 0x0F);
        pattern[0] = 0xFF;
        pattern[1] = 0xFF;
    }
    OUTB(0x3CE, 8);
}

/* Ligne horizontale dans la page cachee (0 <= l <= r < largeur), apres beginFill().
   Les segments sont courts : une boucle coute moins qu'un appel a _fmemset. */
static void hline(int y, int l, int r)
{
    unsigned off = rowBack[y] + (l >> 3);
    int n = (r >> 3) - (l >> 3);
    unsigned char lm = leftMask[l & 7];
    unsigned char rm = rightMask[r & 7];
    unsigned char d = pattern[y & 1];

    if (n == 0)
    {
        OUTB(0x3CF, lm & rm);
        VRAM_RMW(off, d);
        return;
    }
    if (lm != 0xFF)
    {
        OUTB(0x3CF, lm);
        VRAM_RMW(off, d);
        off++;
        n--;
    }
    if (rm == 0xFF)
        n++; /* le dernier octet est complet */
    if (n > 0)
    {
        OUTB(0x3CF, 0xFF);
        VRAM_RUN(off, n, d);
        off += n;
    }
    if (rm != 0xFF)
    {
        OUTB(0x3CF, rm);
        VRAM_RMW(off, d);
    }
}

void egaFillRect(int x0, int y0, int x1, int y1, unsigned char color)
{
    int y;
    beginFill(color);
    if (color != EGA_DITHER && (x0 & 7) == 0 && (x1 & 7) == 7)
    {
        /* octets entiers (effacement) : directement par blocs */
        unsigned off = rowBack[y0] + (x0 >> 3);
        unsigned n = (x1 - x0 + 1) >> 3;
        OUTB(0x3CF, 0xFF);
        for (y = y0; y <= y1; y++, off += bpl)
            VRAM_FILL(off, n);
        return;
    }
    for (y = y0; y <= y1; y++)
        hline(y, x0, x1);
}

/* Point fixe 16.16 : la partie entiere est le mot de poids fort,
   lu directement (aucun decalage de long dans la boucle). */
static void scanEdge(int x1, int y1, int x2, int y2)
{
    FIXED x, slope;
    int *pl, *pr;
    int n, xi, t;

    if (y1 == y2)
        return;
    if (y1 > y2)
    {
        t = x1;
        x1 = x2;
        x2 = t;
        t = y1;
        y1 = y2;
        y2 = t;
    }
    slope = ((FIXED)(x2 - x1) * 65536L) / (y2 - y1);
    x = (FIXED)x1 * 65536L;

    if (y1 < 0)
    {
        x -= slope * y1;
        y1 = 0;
    }
    if (y2 > lines)
        y2 = lines;

    pl = edgeL + y1;
    pr = edgeR + y1;
    for (n = y2 - y1; n > 0; n--)
    {
        xi = HIWORD16(x);
        if (xi < *pl)
            *pl = xi;
        if (xi > *pr)
            *pr = xi;
        pl++;
        pr++;
        x += slope;
    }
}

void egaFillQuad(const int pts[8], unsigned char color)
{
    int minY = pts[1], maxY = pts[1];
    int i, y, l, r;

    for (i = 1; i < 4; i++)
    {
        if (pts[i * 2 + 1] < minY)
            minY = pts[i * 2 + 1];
        if (pts[i * 2 + 1] > maxY)
            maxY = pts[i * 2 + 1];
    }
    if (minY < 0)
        minY = 0;
    if (maxY > lines - 1)
        maxY = lines - 1;

    for (y = minY; y <= maxY; y++)
    {
        edgeL[y] = 32767;
        edgeR[y] = -32767;
    }

    for (i = 0; i < 4; i++)
        scanEdge(pts[i * 2], pts[i * 2 + 1],
                 pts[((i + 1) % 4) * 2], pts[((i + 1) % 4) * 2 + 1]);

    beginFill(color);
    for (y = minY; y <= maxY; y++)
    {
        l = edgeL[y];
        r = edgeR[y];
        if (l < 0)
            l = 0;
        if (r > width - 1)
            r = width - 1;
        if (l <= r)
            hline(y, l, r);
    }
}

void egaBlitRect(int x0, int y0, int x1, int y1)
{
    unsigned off = (unsigned)y0 * bpl + (x0 >> 3);
    unsigned n = (x1 >> 3) - (x0 >> 3) + 1;
    int y;

    gcReg(8, 0xFF);
    gcReg(5, 1); /* mode d'ecriture 1 : les latches sont recopies */
    for (y = y0; y <= y1; y++)
    {
        latchCopy(backPage + off, off, n);
        off += bpl;
    }
    gcReg(5, 0);
}

/* Masque d'un point de "dot" pixels a la position "pos" (bit 31 = gauche) */
static unsigned long dotMask(int pos, int dot)
{
    return (dot == 2 ? 0xC0000000UL : 0x80000000UL) >> pos;
}

/* Ecrit les octets non vides d'un masque de 32 pixels a partir de la colonne col */
static void maskRow(unsigned off, int col, unsigned long mask, unsigned char d)
{
    unsigned char m;
    int i;

    for (i = 0; i < CUR_BYTES; i++)
    {
        m = (unsigned char)(mask >> (24 - i * 8));
        if (m && col + i >= 0 && col + i < bpl)
        {
            OUTB(0x3CF, m);
            VRAM_RMW(off + col + i, d);
        }
    }
}

void egaDrawGlyph(int x, int y, const unsigned char far *glyph, int rows, int dot,
                  unsigned char color)
{
    unsigned long bits;
    unsigned char b;
    int row, i, shift = x & 7, col = x >> 3;

    beginFill(color);
    for (row = 0; row < rows; row++)
    {
        if (y + row < 0 || y + row >= lines)
            continue;
        b = glyph[row];
        if (b == 0)
            continue;
        bits = 0;
        for (i = 0; i < 8; i++)
            if (b & (0x80 >> i))
                bits |= dotMask(shift + i * dot, dot);
        maskRow(rowBack[y + row], col, bits, pattern[(y + row) & 1]);
    }
}

void egaDrawCursor(int visible, int x, const int *rowY, const char *const *shape,
                   int w, int h, int dot)
{
    unsigned long black, white;
    unsigned off;
    int row, i, y, col = x >> 3, shift = x & 7;
    char c;

    for (row = 0; row < h; row++)
    {
        black = 0;
        white = 0;
        for (i = 0; i < w; i++)
        {
            c = shape[row][i];
            if (c == 'X')
                black |= dotMask(shift + i * dot, dot);
            else if (c != ' ')
                white |= dotMask(shift + i * dot, dot);
        }
        for (y = rowY[row]; y < rowY[row + 1] && y < lines; y++)
        {
            off = (unsigned)y * bpl + (visible ? 0U : backPage);
            beginFill(0);
            maskRow(off, col, black, 0xFF);
            beginFill(15);
            maskRow(off, col, white, 0xFF);
        }
    }
}

static unsigned saveOff;
static int saveWidth, saveRows = 0;

/* Copie entre la page cachee et la zone de sauvegarde, par les latches */
static void copyUnder(int restore)
{
    unsigned a = saveOff, s = saveArea;
    int y;

    gcReg(8, 0xFF);
    gcReg(5, 1);
    for (y = 0; y < saveRows; y++)
    {
        if (restore)
            latchCopy(s, a, saveWidth);
        else
            latchCopy(a, s, saveWidth);
        a += bpl;
        s += CUR_BYTES;
    }
    gcReg(5, 0);
}

void egaSaveUnder(int x, int y0, int y1)
{
    if (y1 > lines - 1)
        y1 = lines - 1;
    saveWidth = bpl - (x >> 3);
    if (saveWidth > CUR_BYTES)
        saveWidth = CUR_BYTES;
    saveRows = y1 - y0 + 1;
    saveOff = backPage + (unsigned)y0 * bpl + (x >> 3);
    copyUnder(0);
}

void egaRestoreUnder()
{
    copyUnder(1);
    saveRows = 0;
}

void egaInit(int high)
{
    int y;

    /* 0Dh : la page 1 (2000h) et la sauvegarde tiennent dans les 16 Ko par plan
       d'une EGA 64 Ko */
    bpl = high ? 80 : 40;
    width = high ? EGA_W : 320;
    lines = high ? EGA_H : 200;
    backPage = high ? 0x8000U : 0x2000U;
    saveArea = backPage + (unsigned)lines * bpl;

    for (y = 0; y < lines; y++)
        rowBack[y] = backPage + (unsigned)y * bpl;

    OUTB(0x3C4, 2); /* Map Mask : les 4 plans */
    OUTB(0x3C5, 0x0F);
    gcReg(3, 0); /* pas de rotation ni d'operation logique */
    gcReg(5, 0); /* mode d'ecriture 0 */
    gcReg(1, 0x0F);
    gcReg(8, 0xFF);

    egaFillRect(0, 0, width - 1, lines - 1, 0);
}
