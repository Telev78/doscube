#include <dos.h>
#include "cpu.h"

/* Test classique des bits 12..15 du registre d'etat (flags) :
     8086/8088/80186 : ces bits valent toujours 1
     80286 (mode reel) : ces bits valent toujours 0
     80386+ (mode reel) : les bits 12..14 (IOPL, NT) sont modifiables, le bit 15 reste a 0
   Sous un gestionnaire de memoire (EMM386, QEMM, Windows) le processeur est en mode
   virtuel 8086 : le test peut alors donner "286" a tort. L'utilisateur peut dans ce
   cas forcer la vitesse avec /C:FAST. */
/* 386 seulement ou plus : le bit 18 des EFLAGS (AC, controle d'alignement)
   n'est modifiable qu'a partir du 486. Retourne les bits 16 a 31 des EFLAGS qui
   ont change. Instructions 32 bits ecrites en octets (le code est compile 286) :
     pushfd / pop eax / mov ecx,eax / xor eax,40000h / push eax / popfd
     pushfd / pop eax / push ecx / popfd / xor eax,ecx / shr eax,16        */
static unsigned toggleAC()
{
    __emit__(0x66, 0x9C, 0x66, 0x58, 0x66, 0x8B, 0xC8);
    __emit__(0x66, 0x35, 0x00, 0x00, 0x04, 0x00);
    __emit__(0x66, 0x50, 0x66, 0x9D, 0x66, 0x9C, 0x66, 0x58);
    __emit__(0x66, 0x51, 0x66, 0x9D, 0x66, 0x33, 0xC1);
    __emit__(0x66, 0xC1, 0xE8, 0x10);
    return _AX;
}

int detectCpuClass()
{
    unsigned orig, v, ac;

    orig = _FLAGS;

    _FLAGS = orig & 0x0FFF; /* essaie de mettre les bits 12..15 a 0 */
    v = _FLAGS;
    if ((v & 0xF000U) == 0xF000U)
    {
        _FLAGS = orig;
        return CPU_CLASS_8086;
    }

    _FLAGS = orig | 0xF000U; /* essaie de mettre les bits 12..15 a 1 */
    v = _FLAGS;
    _FLAGS = orig;
    if ((v & 0xF000U) == 0)
        return CPU_CLASS_286;

    disable();
    ac = toggleAC();
    enable();
    return (ac & 0x0004) ? CPU_CLASS_486 : CPU_CLASS_386;
}

const char *cpuClassName(int cpuClass)
{
    switch (cpuClass)
    {
    case CPU_CLASS_8086:
        return "8086/186";
    case CPU_CLASS_286:
        return "286";
    case CPU_CLASS_386:
        return "386";
    default:
        return "486+";
    }
}