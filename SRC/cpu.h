#ifndef CPU_H
#define CPU_H

/* Classes de processeur reconnues */
#define CPU_CLASS_8086 0 /* 8086, 8088, 80186, 80188 */
#define CPU_CLASS_286 1
#define CPU_CLASS_386 2 /* 80386                     */
#define CPU_CLASS_486 3 /* 80486 et suivants         */

/* Detecte la classe du processeur (bits 12 a 15 du registre d'etat, puis bit 18
   des EFLAGS pour distinguer le 486) */
int detectCpuClass();

/* Nom affichable : "8086/186", "286", "386" ou "486+" */
const char *cpuClassName(int cpuClass);

#endif