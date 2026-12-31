/* pictrix_notae.c - vide pictrix_notae.h */
#include "pictrix_notae.h"
#include <string.h>

vacuum
pictrix_notae_ponere (
    PictrixNotae* n,
    Commentarius* c)
{
    i32 k;

    n->commentarius  = c;
    n->linea         = commentarius_linea_domini(c);
    n->parvorum      = ZEPHYRUM;
    n->parvi_octeti  = ZEPHYRUM;
    n->transituum    = ZEPHYRUM;
    per (k = ZEPHYRUM; k < PICTRIX_NOTAE_LOCI; k++)
    {
        n->tituli[k] = n->nomina[k][ZEPHYRUM]
            ? commentarius_titulus(c, n->nomina[k]) : NIHIL;
    }
}

vacuum
pictrix_notae_nominare (
          PictrixNotae* n,
                   i32  locus,
    constans character* titulus)
{
    si (locus >= PICTRIX_NOTAE_LOCI || !titulus)
    {
        redde;
    }
    strncpy(n->nomina[locus], titulus, LXIV - I);
    n->nomina[locus][LXIV - I]  = '\0';
    n->tituli[locus]            = commentarius_titulus(n->commentarius,
        n->nomina[locus]);
}

constans character*
pictrix_notae_titulus (
    constans PictrixNotae* n,
                      i32  locus)
{
    redde locus < PICTRIX_NOTAE_LOCI && n->tituli[locus]
        ? n->tituli[locus] : "transitus sine titulo";
}

vacuum
pictrix_notae_mittere (
          PictrixNotae* n,
    constans character* titulus,
                   i32  octeti)
{
    si (octeti >= PICTRIX_NOTAE_MAGNUM)
    {
        commentarius_incipere(n->linea, titulus);
    }
}

vacuum
pictrix_notae_missum (
    PictrixNotae* n,
             i32  octeti)
{
    si (octeti >= PICTRIX_NOTAE_MAGNUM)
    {
        commentarius_finire(n->linea);
        commentarius_missum(n->linea, octeti);
        redde;
    }
    n->parvorum++;
    n->parvi_octeti += octeti;
}

vacuum
pictrix_notae_quadrum_finire (
    PictrixNotae* n)
{
    si (n->linea && n->parvorum > ZEPHYRUM)
    {
        commentarius_missum(n->linea, n->parvi_octeti);
        commentarius_numerus(n->linea, "missa parva",
            (s32)n->parvorum);
    }
    n->parvorum      = ZEPHYRUM;
    n->parvi_octeti  = ZEPHYRUM;
}

vacuum
pictrix_notae_transitum_addere (
    PictrixNotae* n,
             i32  locus,
             i64  submissio,
             i64  initium,
             i64  finis)
{
    CommentariiTransitus* t;

    si (!n->commentarius || n->transituum >= PICTRIX_NOTAE_LOCI)
    {
        redde;
    }
    t             = &n->transitus[n->transituum];
    t->titulus    = pictrix_notae_titulus(n, locus);
    t->submissio  = submissio;
    t->initium    = initium;
    t->finis      = finis;
    n->transituum++;
}

vacuum
pictrix_notae_transitus_claudere (
    PictrixNotae* n,
             i32  quadrum)
{
    commentarius_chartam_addere(n->commentarius, quadrum, n->transitus,
        n->transituum);
    n->transituum = ZEPHYRUM;
}
