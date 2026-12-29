/* ambulator_iussum.c - iussa portus rogationum (vide
 * ambulator_iussum.h) */

#include "ambulator_iussum.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VERBI_CAPACITAS   XXXII
#define VISUS_MINIMUS     CC     /* capacitas quae semper sufficit */

nomen structura {
    constans character* verbum;
                   s32  genus;
                   s32  numeri_minimi;
                   s32  numeri_maximi;
                   f32  minimum[II];
                   f32  maximum[II];
                   b32  integer_tantum;
    constans character* usus;
} Verbum;

hic_manens constans Verbum VERBA[] = {
    { "i", AMBULATOR_IUSSUM_IRE, II, II,
        { -AMBULATOR_IUSSUM_LOCUS_MAXIMUS,
          -AMBULATOR_IUSSUM_LOCUS_MAXIMUS },
        { AMBULATOR_IUSSUM_LOCUS_MAXIMUS,
          AMBULATOR_IUSSUM_LOCUS_MAXIMUS },
        FALSUM, "error: usus: i X Z (-100000 .. 100000)\n" },
    { "specta", AMBULATOR_IUSSUM_SPECTARE, I, II,
        { 0.0f, AMBULATOR_IUSSUM_INCLINATIO_MINIMA },
        { 359.999f, AMBULATOR_IUSSUM_INCLINATIO_MAXIMA },
        FALSUM, "error: usus: specta GYRUS [INCLINATIO] (gyrus 0 .."
                " 359, inclinatio -80 .. 60)\n" },
    { "hora", AMBULATOR_IUSSUM_HORA, I, I,
        { 0.0f, 0.0f }, { 23.999f, 0.0f },
        FALSUM, "error: usus: hora H (0 .. 23.99)\n" },
    { "tempus-anni", AMBULATOR_IUSSUM_TEMPUS_ANNI, I, I,
        { 0.0f, 0.0f }, { 3.0f, 0.0f },
        VERUM, "error: usus: tempus-anni N (0 ver, 1 aestas, 2"
               " autumnus, 3 hiems)\n" },
    { "aura", AMBULATOR_IUSSUM_AURA, I, II,
        { -1.0f, 0.0f }, { 4.0f, 1.0f },
        VERUM, "error: usus: aura N [1] (-1 ex semine; 0 serena, 1"
               " nubila, 2 pluvia, 3 imber, 4 nix; 1: statim)\n" },
    { "nubes", AMBULATOR_IUSSUM_NUBES, I, I,
        { -1.0f, 0.0f }, { 100.0f, 0.0f },
        VERUM, "error: usus: nubes N (-1 ex aura; 0 .. 100)\n" },
    { "persona", AMBULATOR_IUSSUM_PERSONA, I, I,
        { -1.0f, 0.0f }, { 1.0f, 0.0f },
        VERUM, "error: usus: persona G (1 proxima, -1 prior)\n" },
    { "clavis", AMBULATOR_IUSSUM_CLAVIS, I, I,
        { 32.0f, 0.0f }, { 126.0f, 0.0f },
        VERUM, "error: usus: clavis N (32 .. 126: littera pressa et"
               " soluta, 116 = t)\n" }
};

#define VERBORUM  ((s32)(magnitudo(VERBA) / magnitudo(VERBA[ZEPHYRUM])))

interior b32
_spatium (
    character c)
{
    redde c == ' ' || c == '\t';
}

b32
ambulator_iussum_legere (
    constans character* linea,
       AmbulatorIussum* iussum)
{
    constans character* p;
       constans Verbum* v = NIHIL;
             character  verbum[VERBI_CAPACITAS];
                   s32  n = ZEPHYRUM;
                   s32  k;

    si (iussum)
    {
        memset(iussum, ZEPHYRUM, magnitudo(*iussum));
    }
    si (!linea || !iussum)
    {
        redde FALSUM;
    }
    p = linea;
    dum (_spatium(*p))
    {
        p++;
    }
    dum (*p && !_spatium(*p) && n < VERBI_CAPACITAS - I)
    {
        verbum[n++] = *p++;
    }
    verbum[n] = '\0';
    si (*p && !_spatium(*p))
    {
        redde FALSUM;       /* verbum longius: nullum nostrum */
    }
    per (k = ZEPHYRUM; k < VERBORUM; k++)
    {
        si (strcmp(verbum, VERBA[k].verbum) == ZEPHYRUM)
        {
            v = &VERBA[k];
        }
    }
    si (!v)
    {
        redde FALSUM;
    }
    iussum->genus = v->genus;
    per (;;)
    {
        character* finis;
           duplex  numerus;

        dum (_spatium(*p))
        {
            p++;
        }
        si (!*p)
        {
            frange;
        }
        numerus = strtod(p, &finis);
        si (   finis             == p || (*finis && !_spatium(*finis))
            || iussum->numerorum >= v->numeri_maximi)
        {
            iussum->error = v->usus;
            redde VERUM;
        }
        k = iussum->numerorum;
        /* forma negata: non numerus (NaN) quoque cadit */
        si (   !(   numerus >= (duplex)v->minimum[k]
                 && numerus <= (duplex)v->maximum[k])
            || (   v->integer_tantum
                && numerus != (duplex)(s32)numerus))
        {
            iussum->error = v->usus;
            redde VERUM;
        }
        iussum->numeri[k] = (f32)numerus;
        iussum->numerorum++;
        p = finis;
    }
    si (iussum->numerorum < v->numeri_minimi)
    {
        iussum->error = v->usus;
    }
    redde VERUM;
}

/* ad integrum proximum (dimidium a zephyro) */
interior s32
_rotundare (
    f32 valor)
{
    redde valor >= 0.0f ? (s32)(valor + 0.5f) : -(s32)(0.5f - valor);
}

s32
ambulator_visus_scribere (
    constans AmbulatorVisus* visus,
                  character* meta,
                        s32  capacitas)
{
    s32 usus;
    s32 gyrus;
    s32 inclinatio;

    si (meta && capacitas > ZEPHYRUM)
    {
        meta[ZEPHYRUM] = '\0';
    }
    si (!visus || !meta || capacitas < VISUS_MINIMUS)
    {
        redde ZEPHYRUM;
    }
    gyrus = _rotundare(visus->gyrus) % CCCLX;
    si (gyrus < ZEPHYRUM)
    {
        gyrus += CCCLX;
    }
    inclinatio = _rotundare(visus->inclinatio);
    usus = sprintf(meta, "-terrenum %ld -initium-x %d -initium-z %d"
        " -gyrus %d -inclinatio %d -tempus-anni %d",
        (longus)visus->semen, (integer)_rotundare(visus->x),
        (integer)_rotundare(visus->z), (integer)gyrus,
        (integer)inclinatio, (integer)visus->tempus_anni);
    si (visus->orbis > ZEPHYRUM)
    {
        usus += sprintf(meta + usus, " -orbis %d",
            (integer)visus->orbis);
    }
    si (visus->horologium)
    {
        s32 minutae = _rotundare(visus->hora * 60.0f) % MCDXL;

        si (minutae < ZEPHYRUM)
        {
            minutae += MCDXL;
        }
        usus += sprintf(meta + usus, " -hora %d -minuta %d",
            (integer)(minutae / LX), (integer)(minutae % LX));
    }
    si (visus->aura_valet)
    {
        s32 nubes = _rotundare(visus->nubes * 100.0f);

        nubes = nubes < ZEPHYRUM ? ZEPHYRUM : nubes > C ? C : nubes;
        usus += sprintf(meta + usus, " -aura %d -nubes %d",
            (integer)visus->aura, (integer)nubes);
    }
    redde usus;
}
