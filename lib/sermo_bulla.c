/* sermo_bulla.c - vide sermo_bulla.h */

#include "sermo_bulla.h"
#include "delineare_mandata.h"
#include "filum.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PI            3.14159265f


/* ==================================================
 * Initium et finis
 * ================================================== */

b32
sermo_bullam_incipere (
    SermoBulla* b,
        chorda  fons,
       Piscina* piscina)
{
    memset(b, ZEPHYRUM, magnitudo(*b));
    si (!fons.datum || !loquela_initiare(&b->loquela, fons, piscina))
    {
        redde FALSUM;
    }
    b->tabulae    = piscina_generare_dynamicum("sermo_bulla.tabulae",
        LXIV * M);
    b->officina   = piscina_generare_dynamicum("sermo_bulla.officina",
        LXIV * M);
    b->modulus  = SERMO_BULLAE_MAGNITUDO;
    b->valet    = VERUM;
    redde VERUM;
}

b32
sermo_bullam_ligare (
    SermoBulla* b,
       Pictrix* pictrix)
{
    b->machina = b->valet && lamina_initiare(&b->lamina, pictrix);
    redde b->machina;
}

b32
sermo_bullam_restituere (
    SermoBulla* b)
{
    si (!b->machina)
    {
        redde VERUM;
    }
    b->gradus   = ZEPHYRUM;        /* nullius picturae: renovatur */
    b->machina  = lamina_restituere(&b->lamina);
    redde b->machina;
}

vacuum
sermo_bullam_claudere (
    SermoBulla* b)
{
    si (!b->valet)
    {
        redde;
    }
    si (b->machina)
    {
        lamina_solvere(&b->lamina);
    }
    loquela_destruere(&b->loquela);
    piscina_destruere(b->tabulae);
    piscina_destruere(b->officina);
    memset(b, ZEPHYRUM, magnitudo(*b));
}


/* ==================================================
 * Linea
 * ================================================== */

/* Memoriae duae alternant: loquela textum priorem cum novo confert */
vacuum
sermo_bullam_dicere (
    SermoBulla* b,
        chorda  textus,
           s32  numerus)
{
    character* t;
          i32  n = ZEPHYRUM;
          i32  k;

    si (!b->valet)
    {
        redde;
    }
    loquela_claudere(&b->loquela);
    b->textus_currens  ^= I;
    t                  = b->textus[b->textus_currens];
    per (k = ZEPHYRUM; k < textus.mensura
        && n + XVI < SERMONIS_LITTERAE; k++)
    {
        si (textus.datum[k] == '@')
        {
            n += (i32)sprintf(t + n, "%d", (integer)numerus);
        }
        alioquin
        {
            t[n++] = (character)textus.datum[k];
        }
    }
    t[n]           = '\0';
    b->patet       = VERUM;
    b->componenda  = VERUM;
    b->evanescit   = ZEPHYRUM;
}

vacuum
sermo_bullam_vacare (
    SermoBulla* b)
{
    si (!b->patet)
    {
        redde;
    }
    loquela_claudere(&b->loquela);
    b->patet       = FALSUM;
    b->componenda  = FALSUM;
    b->evanescit   = ZEPHYRUM;
}

vacuum
sermo_bullam_solvere (
    SermoBulla* b)
{
    si (b->patet && b->evanescit == ZEPHYRUM)
    {
        /* linea nondum picta: nihil est quod pallescat */
        si (b->componenda)
        {
            sermo_bullam_vacare(b);
            redde;
        }
        b->evanescit = SERMO_BULLAE_EVANESCENS;
    }
}

vacuum
sermo_bullam_gradui (
    SermoBulla* b,
           i32  ms)
{
    si (!b->patet)
    {
        redde;
    }
    si (b->evanescit == ZEPHYRUM)
    {
        loquela_gradui(&b->loquela, ms);
        redde;
    }
    si (ms >= b->evanescit)
    {
        sermo_bullam_vacare(b);
        redde;
    }
    b->evanescit -= ms;
}

b32
sermo_bulla_finita (
    constans SermoBulla* b)
{
    redde b->patet && b->evanescit == ZEPHYRUM && !b->componenda
        && loquela_finita(&b->loquela);
}

constans character*
sermo_bullae_textus (
    constans SermoBulla* b)
{
    redde b->patet ? b->textus[b->textus_currens] : "";
}


/* ==================================================
 * Pictura
 * ================================================== */

b32
sermo_in_schirmum (
    constans StatuaOculus* oculus,
       StereometriaVector  punctum,
                      i32  latitudo,
                      i32  altitudo,
                      s32* x,
                      s32* y)
{
    StereometriaVector p = stereometria_punctum_transformare(
        statua_oculi_matrix(oculus), punctum, NIHIL);
                   f32 scala;

    si (-p.z <= oculus->prope || -p.z <= 0.01f)
    {
        redde FALSUM;
    }
    scala  = 0.5f * (f32)altitudo / ((f32)tan((f64)(oculus->campus
        * 0.5f * PI / 180.0f)) * -p.z);
    *x = (s32)floor((f64)(0.5f * (f32)latitudo + p.x * scala));
    *y = (s32)floor((f64)(0.5f * (f32)altitudo - p.y * scala));
    redde VERUM;
}

interior s32
_coercere (
    s32 v,
    s32 maximum)
{
    v = v > maximum ? maximum : v;
    redde v < ZEPHYRUM ? ZEPHYRUM : v;
}

vacuum
sermo_bullam_locare (
    s32  caput_x,
    s32  caput_y,
    s32  os_x,
    s32  os_y,
    i32  lata,
    i32  alta,
    i32  latitudo,
    i32  altitudo,
    s32* x,
    s32* y)
{
    *x = _coercere(caput_x - os_x, (s32)latitudo - (s32)lata);
    *y = _coercere(caput_y - os_y, (s32)altitudo - (s32)alta);
}

b32
sermo_bullam_pellere (
    constans SermoAreae* areae,
                    s32  x,
                    s32* y,
                    i32  lata,
                    i32  alta,
                    i32  altitudo)
{
    s32 imum = (s32)altitudo - (s32)alta;
    i32 sensus;

    per (sensus = ZEPHYRUM; sensus < II; sensus++)
    {
        s32 v = *y;
        i32 k = ZEPHYRUM;

        /* mota areas iam praeteritas iterum tangere potest: ab initio */
        dum (k < areae->numerus && v >= ZEPHYRUM && v <= imum)
        {
            constans SermoArea* a = &areae->areae[k];

            si (   x < a->x + (s32)a->latitudo
                && a->x < x + (s32)lata
                && v < a->y + (s32)a->altitudo
                && a->y < v + (s32)alta)
            {
                v  = sensus == ZEPHYRUM ? a->y - (s32)alta
                    : a->y + (s32)a->altitudo;
                k  = ZEPHYRUM;
                perge;
            }
            k++;
        }
        si (v >= ZEPHYRUM && v <= imum)
        {
            *y = v;
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* linea in tabulam suam componitur: litterae spatium suum circa se
 * habent, caput sub medio stat */
b32
sermo_bullam_componere (
               SermoBulla* b,
    constans DictumVerbum* verba,
                      i32  verborum,
                      i32  latitudo,
                      i32  altitudo)
{
    chorda textus;
       i32 em;
       i32 lata;
       i32 alta;

    textus.datum    = (i8*)b->textus[b->textus_currens];
    textus.mensura  = (i32)strlen(b->textus[b->textus_currens]);
    b->componenda   = FALSUM;
    b->latitudo     = latitudo;
    b->altitudo     = altitudo;
    si (!loquela_dicere(&b->loquela, textus, verba, verborum, latitudo,
        altitudo * b->modulus / SERMO_BULLAE_MAGNITUDO))
    {
        redde FALSUM;
    }
    em    = b->loquela.dictum.forma.pixela;
    lata  = b->loquela.dictum.latitudo + em * IV;
    alta  = b->loquela.dictum.altitudo + em * III;
    piscina_vacare(b->tabulae);
    b->tabula  = tabula_pixelorum_creare_nuda(b->tabulae, lata, alta);
    b->os_x    = (s32)lata / II;
    b->os_y    = (s32)alta - II;
    redde b->tabula != NIHIL;
}

/* quantum nunc videatur, I .. SERMO_BULLAE_PLENA */
interior i32
_gradus_palloris (
    constans SermoBulla* b)
{
    redde b->evanescit == ZEPHYRUM ? SERMO_BULLAE_PLENA
        : (b->evanescit * SERMO_BULLAE_PLENA + SERMO_BULLAE_EVANESCENS
            - I) / SERMO_BULLAE_EVANESCENS;
}

interior b32
_bullam_renovare (
    SermoBulla* b,
           i32  gradus)
{
    memoriae_index n;
    memoriae_index k;
               i32 lata;
               i32 alta;

    tabula_pixelorum_vacare(b->tabula, ZEPHYRUM);
    loquela_pingere(&b->loquela, b->tabula, b->os_x, b->os_y);
    si (gradus < SERMO_BULLAE_PLENA)
    {
        /* alpha: octetus ultimus pixeli RGBA */
        n = (memoriae_index)b->tabula->latitudo * b->tabula->altitudo;
        per (k = ZEPHYRUM; k < n; k++)
        {
            i8* alpha = (i8*)&b->tabula->pixela[k] + III;

            *alpha = (i8)((i32)*alpha * gradus / SERMO_BULLAE_PLENA);
        }
    }
    b->gradus = gradus;
    piscina_vacare(b->officina);
    redde loquela_area(&b->loquela, &b->area_x, &b->area_y, &lata,
            &alta)
        && lamina_renovare(&b->lamina, b->tabula, b->area_x, b->area_y,
            lata, alta, b->officina);
}

b32
sermo_bullam_pingere (
               SermoBulla* b,
    constans DictumVerbum* verba,
                      i32  verborum,
    constans StatuaOculus* oculus,
       StereometriaVector  caput,
                      i32  x,
                      i32  y,
                      i32  latitudo,
                      i32  altitudo,
               SermoAreae* areae)
{
    s32 caput_x;
    s32 caput_y;
    s32 b_x;
    s32 b_y;
    i32 gradus;

    si (   !b->machina || !b->patet
        || !sermo_in_schirmum(oculus, caput, latitudo, altitudo,
            &caput_x, &caput_y)
        || caput_x < ZEPHYRUM || caput_x >= (s32)latitudo
        || caput_y >= (s32)altitudo)
    {
        redde VERUM;
    }
    si (   b->componenda || b->latitudo != latitudo
        || b->altitudo != altitudo)
    {
        si (!sermo_bullam_componere(b, verba, verborum, latitudo,
            altitudo))
        {
            sermo_bullam_vacare(b);
            redde FALSUM;
        }
    }
    gradus = _gradus_palloris(b);
    si (   (loquela_mutata(&b->loquela, b->os_x, b->os_y)
        || gradus != b->gradus) && !_bullam_renovare(b, gradus))
    {
        sermo_bullam_vacare(b);
        redde FALSUM;
    }
    si (   b->lamina.latitudo > latitudo
        || b->lamina.altitudo > altitudo)
    {
        redde VERUM;                   /* fenestra nimis parva */
    }
    sermo_bullam_locare(caput_x, caput_y, b->os_x - b->area_x,
        b->os_y - b->area_y, b->lamina.latitudo, b->lamina.altitudo,
        latitudo, altitudo, &b_x, &b_y);
    si (areae)
    {
        SermoArea* a;

        si (!sermo_bullam_pellere(areae, b_x, &b_y, b->lamina.latitudo,
            b->lamina.altitudo, altitudo))
        {
            redde VERUM;               /* locus nullus: hoc quadro latet */
        }
        si (areae->numerus < SERMO_AREAE_MAXIMAE)
        {
            a            = &areae->areae[areae->numerus++];
            a->x         = b_x;
            a->y         = b_y;
            a->latitudo  = b->lamina.latitudo;
            a->altitudo  = b->lamina.altitudo;
        }
    }
    lamina_locare(&b->lamina, x + (i32)b_x, y + (i32)b_y);
    lamina_pingere(&b->lamina);
    redde VERUM;
}


/* ==================================================
 * Sarcina linguae
 * ================================================== */

chorda
sermo_plagulam_legere (
    constans character* sarcina,
    constans character* titulus,
               Piscina* piscina)
{
    character via[DXII];
       chorda nulla;

    nulla.datum    = NIHIL;
    nulla.mensura  = ZEPHYRUM;
    si (strlen(sarcina) + strlen(titulus) + II > magnitudo(via))
    {
        redde nulla;
    }
    sprintf(via, "%s/%s", sarcina, titulus);
    redde filum_existit(via) ? filum_legere_totum(via, piscina) : nulla;
}

constans character*
sermo_sarcinam_invenire (
    constans character* sarcina,
    constans character* programma,
               Piscina* piscina)
{
    hic_manens constans character* constans MEDIA[]  = { "", "../" };
    memoriae_index  directorium                      = ZEPHYRUM;
    memoriae_index  mensura;
         character* via;
               i32  k;

    per (k = ZEPHYRUM; programma && programma[k]; k++)
    {
        si (programma[k] == '/' || programma[k] == '\\')
        {
            directorium = (memoriae_index)k + I;
        }
    }
    mensura  = directorium + strlen(sarcina) + XXXII;
    via      = (character*)piscina_allocare(piscina, mensura);
    si (!via)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k <= II; k++)
    {
        memoriae_index finis;

        si (k > ZEPHYRUM && directorium == ZEPHYRUM)
        {
            frange;
        }
        via[ZEPHYRUM] = '\0';
        si (k > ZEPHYRUM)
        {
            memcpy(via, programma, directorium);
            strcpy(via + directorium, MEDIA[k - I]);
        }
        strcat(via, sarcina);
        finis = strlen(via);
        strcat(via, "/verba.tsv");
        si (filum_existit(via))
        {
            via[finis] = '\0';
            redde via;
        }
    }
    redde NIHIL;
}
