/* charta_notitia.c - vide charta_notitia.h */

#include "charta_notitia.h"
#include <stdio.h>
#include <string.h>

#define VERSIO       I
#define CAPUT        XLVIII    /* numeri ante quadrata, cum fine */

vacuum
charta_notitiam_vacare (
    ChartaNotitia* notitia)
{
    memset(notitia, ZEPHYRUM, magnitudo(*notitia));
}

vacuum
charta_memoriam_condere (
          ChartaMemoria* m,
    constans ChartaNotitia* notitia,
                    s32  terrenum,
                    s32  orbis)
{
    i32 k;

    memset(m, ZEPHYRUM, magnitudo(*m));
    m->notus     = I;
    m->terrenum  = terrenum;
    m->orbis     = orbis;
    per (k = ZEPHYRUM; k < CHARTA_NOTITIAE_QUADRATA; k++)
    {
        i32 v = (i32)notitia->quadrata[k] & III;

        m->bini[k / IV] = (i8)((i32)m->bini[k / IV]
            | (v << (II * (k % IV))));
    }
}

b32
charta_memoriam_reddere (
    constans ChartaMemoria* m,
                       s32  terrenum,
                       s32  orbis,
             ChartaNotitia* notitia)
{
    i32 k;

    charta_notitiam_vacare(notitia);
    si (!m->notus || m->terrenum != terrenum || m->orbis != orbis)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < CHARTA_NOTITIAE_QUADRATA; k++)
    {
        notitia->quadrata[k] = (i8)(((i32)m->bini[k / IV]
            >> (II * (k % IV))) & III);
    }
    redde VERUM;
}

vacuum
charta_memoriam_scribere (
    constans ChartaMemoria* m,
                 character* linea)
{
    character* p = linea;
          i32  k = ZEPHYRUM;

    *p = '\0';
    si (!m->notus)
    {
        redde;
    }
    p += sprintf(p, "%d %d %d ", (integer)VERSIO, (integer)m->terrenum,
        (integer)m->orbis);
    dum (k < CHARTA_NOTITIAE_QUADRATA)
    {
        i32 v = ((i32)m->bini[k / IV] >> (II * (k % IV))) & III;
        i32 n = I;

        dum (   k + n < CHARTA_NOTITIAE_QUADRATA
             && ((((i32)m->bini[(k + n) / IV] >> (II * ((k + n) % IV)))
                & III) == v))
        {
            n++;
        }
        si (n > I)
        {
            p += sprintf(p, "%u", (insignatus integer)n);
        }
        *p++  = (character)('a' + (integer)v);
        k     += n;
    }
    *p = '\0';
}

b32
charta_memoriam_legere (
    ChartaMemoria* m,
           chorda  linea)
{
    character caput[CAPUT];
      integer n[III];
          i32 initium    = ZEPHYRUM;
          i32 spatia     = ZEPHYRUM;
          i32 quadratum  = ZEPHYRUM;
          i32 iteratio   = ZEPHYRUM;
          i32 k;

    memset(m, ZEPHYRUM, magnitudo(*m));
    dum (initium < linea.mensura && initium < CAPUT - I && spatia < III)
    {
        caput[initium] = (character)linea.datum[initium];
        spatia += linea.datum[initium] == (i8)' ' ? I : ZEPHYRUM;
        initium++;
    }
    caput[initium] = '\0';
    si (   spatia != III
        || sscanf(caput, "%d %d %d", &n[ZEPHYRUM], &n[I], &n[II]) != III
        || n[ZEPHYRUM] != (integer)VERSIO)
    {
        redde FALSUM;
    }
    per (k = initium; k < linea.mensura; k++)
    {
        i32 c = (i32)linea.datum[k];
        i32 finis;

        si (   c        >= (i32)'0' && c <= (i32)'9'
            && iteratio <= CHARTA_NOTITIAE_QUADRATA)
        {
            iteratio = iteratio * X + c - (i32)'0';
            perge;
        }
        finis = quadratum + (iteratio > ZEPHYRUM ? iteratio : I);
        si (   c < (i32)'a' || c > (i32)'d'
            || finis > CHARTA_NOTITIAE_QUADRATA)
        {
            memset(m, ZEPHYRUM, magnitudo(*m));
            redde FALSUM;
        }
        per (; quadratum < finis; quadratum++)
        {
            m->bini[quadratum / IV] = (i8)((i32)m->bini[quadratum / IV]
                | ((c - (i32)'a') << (II * (quadratum % IV))));
        }
        iteratio = ZEPHYRUM;
    }
    si (quadratum != CHARTA_NOTITIAE_QUADRATA)
    {
        memset(m, ZEPHYRUM, magnitudo(*m));
        redde FALSUM;
    }
    m->notus     = I;
    m->terrenum  = (s32)n[I];
    m->orbis     = (s32)n[II];
    redde VERUM;
}
