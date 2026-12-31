/* runae_linea_generare.c - tabulam classium UAX #14 GENERARE
 *
 * Usus: runae_linea_generare <LineBreakEx.txt> <exitus.c>
 * Vide tools/runae_linea_generare.sh. */
#include "latina.h"
#include "runae_linea_tabulae.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RUNARUM  0x110000
#define TRUNCI_MAXIMI  CCLVI

/* ordo RunaeLineaClassis */
hic_manens constans character* constans TITULI[] = {
    "AL", "AK", "AP", "AS", "B2", "BA", "BB", "BK", "CB", "CJ", "CL",
    "CM", "CP", "CR", "EB", "EM", "EX", "GL", "H2", "H3", "HL", "HY",
    "ID", "IN", "IS", "JL", "JT", "JV", "LF", "NL", "NS", "NU", "OP",
    "PO", "PR", "QU", "RI", "SP", "SY", "VF", "VI", "WJ", "ZW", "ZWJ"
};

hic_manens i8 classes[RUNARUM];
hic_manens i8 trunci[TRUNCI_MAXIMI][CCLVI];
hic_manens i8 primus[RUNAE_LINEA_PRIMI];

/* proprietates lineae unius -> classis resoluta; -I: ignota */
interior s32
_classis (
    constans character* lb,
    constans character* ea,
    constans character* gc,
                   b32  pictographum)
{
    b32 lata = strcmp(ea, "W") == ZEPHYRUM
        || strcmp(ea, "F") == ZEPHYRUM
        || strcmp(ea, "H") == ZEPHYRUM;
    i32 k;

    si (   strcmp(lb, "AI") == ZEPHYRUM || strcmp(lb, "SG") == ZEPHYRUM
        || strcmp(lb, "XX") == ZEPHYRUM)
    {
        redde LINEA_AL;
    }
    si (strcmp(lb, "SA") == ZEPHYRUM)
    {
        redde strcmp(gc, "Mn") == ZEPHYRUM || strcmp(gc, "Mc")
            == ZEPHYRUM ? LINEA_CM : LINEA_AL;
    }
    si (strcmp(lb, "QU") == ZEPHYRUM && strcmp(gc, "Pi") == ZEPHYRUM)
    {
        redde LINEA_QU_INITIALIS;
    }
    si (strcmp(lb, "QU") == ZEPHYRUM && strcmp(gc, "Pf") == ZEPHYRUM)
    {
        redde LINEA_QU_FINALIS;
    }
    si (strcmp(lb, "OP") == ZEPHYRUM && lata)
    {
        redde LINEA_OP_LATA;
    }
    si (strcmp(lb, "CP") == ZEPHYRUM && lata)
    {
        redde LINEA_CP_LATA;
    }
    si (   strcmp(lb, "ID") == ZEPHYRUM && pictographum
        && strcmp(gc, "Cn") == ZEPHYRUM)
    {
        redde LINEA_ID_FUTURA;
    }
    per (k = ZEPHYRUM; k < magnitudo(TITULI) / magnitudo(TITULI[0]);
        k++)
    {
        si (strcmp(lb, TITULI[k]) == ZEPHYRUM)
        {
            redde (s32)k;
        }
    }
    redde -I;
}

interior b32
_legere (
    constans character* via)
{
                 FILE* f = fopen(via, "rb");
            character  linea[CCLVI];
    insignatus longus  finis = ZEPHYRUM;

    si (!f)
    {
        redde FALSUM;
    }
    dum (fgets(linea, (integer)magnitudo(linea), f))
    {
        insignatus longus a;
        insignatus longus b;
                character lb[VIII];
                character ea[VIII];
                character gc[VIII];
                character pictographum;
                      s32 classis;

        si (linea[ZEPHYRUM] == '#')
        {
            perge;
        }
        si (   sscanf(linea, "%lx..%lx;%7[^;];%7[^;];%7[^;];%c", &a, &b,
                lb, ea, gc, &pictographum) != VI
            || a != finis || b < a || b >= RUNARUM)
        {
            fclose(f);
            redde FALSUM;
        }
        classis = _classis(lb, ea, gc, pictographum == 'Y');
        si (classis < ZEPHYRUM)
        {
            fprintf(stderr, "classis ignota: %s\n", lb);
            fclose(f);
            redde FALSUM;
        }
        memset(classes + a, classis, (memoriae_index)(b - a + I));
        finis = b + I;
    }
    fclose(f);
    classes[0x25CC] = (i8)LINEA_CIRCULUS;
    redde finis == RUNARUM;
}

interior b32
_scribere (
    constans character* via)
{
    FILE* f;
     i32  numerus = ZEPHYRUM;
     i32  k;
     i32  j;

    per (k = ZEPHYRUM; k < RUNAE_LINEA_PRIMI; k++)
    {
        per (j = ZEPHYRUM; j < numerus; j++)
        {
            si (memcmp(trunci[j], classes + k * CCLVI, CCLVI)
                == ZEPHYRUM)
            {
                frange;
            }
        }
        si (j == numerus)
        {
            si (numerus == TRUNCI_MAXIMI)
            {
                redde FALSUM;
            }
            memcpy(trunci[numerus], classes + k * CCLVI, CCLVI);
            numerus++;
        }
        primus[k] = (i8)j;
    }
    f = fopen(via, "wb");
    si (!f)
    {
        redde FALSUM;
    }
    fprintf(f, "/* runae_linea_tabulae.c - GENERATUM:"
        " tools/runae_linea_generare.sh (NE EDITA MANU)\n *\n"
        " * Classes UAX #14 resolutae, Unicode 15.1.0;"
        " %u trunci unici. */\n\n#include \"runae_linea_tabulae.h\"\n\n"
        "constans i8 RUNAE_LINEA_PRIMUS[RUNAE_LINEA_PRIMI] = {",
        numerus);
    per (k = ZEPHYRUM; k < RUNAE_LINEA_PRIMI; k++)
    {
        fprintf(f, "%s%u%s", k % XVI ? " " : "\n    ",
            (insignatus integer)primus[k],
            k + I < RUNAE_LINEA_PRIMI ? "," : "");
    }
    fprintf(f, "\n};\n\nconstans i8 RUNAE_LINEA_SECUNDUS[][256] = {\n");
    per (j = ZEPHYRUM; j < numerus; j++)
    {
        fprintf(f, "    {");
        per (k = ZEPHYRUM; k < CCLVI; k++)
        {
            fprintf(f, "%s%u%s", k % XVI ? " " : "\n        ",
                (insignatus integer)trunci[j][k], k < CCLV ? "," : "");
        }
        fprintf(f, "\n    }%s\n", j + I < numerus ? "," : "");
    }
    fprintf(f, "};\n");
    redde fclose(f) == ZEPHYRUM;
}

s32
principale (
      integer   argc,
    character** argv)
{
    si (argc != III || !_legere(argv[I]) || !_scribere(argv[II]))
    {
        fprintf(stderr, "runae_linea_generare: fractum\n");
        redde II;
    }
    redde ZEPHYRUM;
}
