/* sonus_perpetuus.c - vide sonus_perpetuus.h */

#include "sonus_perpetuus.h"
#include "auditus.h"
#include <math.h>
#include <string.h>

#define GRADUS_VOCIS   IX                 /* prior fundo, post strata */
#define SECUNDAE       VII                /* longitudo tabulae */
#define CLIVUS         (SONUS_FREQUENTIA / XX)
#define DISCRIMEN      0.004f

b32
sonus_perpetuus_parare (
              SonusPerpetuus* p,
                SonusAmbiens* s,
          constans character* fons,
    constans SonitusParametra* strata,
                          i32  numerus,
                          i64  semen)
{
    f32* summa;
    f32* unum;
    f32  factor;
    i32  n = SECUNDAE * SONUS_FREQUENTIA;
    i32  j;
    i32  k;

    memset(p, ZEPHYRUM, magnitudo(*p));
    p->ambiens = s;
    si (!s || !s->piscina)
    {
        redde FALSUM;
    }
    si (fons && s->forma.via)
    {
        p->exempla = sonus_ambiens_circulum_legere(s, fons, semen,
            &p->longitudo);
    }
    si (p->exempla)
    {
        redde VERUM;
    }
    si (!strata || numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    summa  = (f32*)piscina_allocare(s->piscina, (memoriae_index)n
        * magnitudo(f32));
    unum   = (f32*)piscina_allocare(s->piscina, (memoriae_index)n
        * magnitudo(f32));
    si (!summa || !unum)
    {
        redde FALSUM;
    }
    memset(summa, ZEPHYRUM, (memoriae_index)n * magnitudo(f32));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        SonitusParametra q = strata[k];

        q.impetus   = 0.0f;
        q.remissio  = 0.0f;
        q.ictus     = 0.0f;
        q.varietas  = 0.0f;
        q.mora      = (f32)SECUNDAE + 1.0f;
        memset(unum, ZEPHYRUM, (memoriae_index)n * magnitudo(f32));
        (vacuum)sonitus_reddere(&q, semen + (i64)k, unum, n);
        per (j = ZEPHYRUM; j < n; j++)
        {
            summa[j] += unum[j];
        }
    }
    p->longitudo  = sonus_ambiens_circulum_iungere(summa, n, &factor);
    p->exempla    = p->longitudo ? summa : NIHIL;
    redde p->exempla != NIHIL;
}

vacuum
sonus_perpetuus_ponere (
    SonusPerpetuus* p,
               f32  lucrum,
               f32  positio)
{
    p->lucrum     = !(lucrum > 0.0f) ? 0.0f : lucrum > 1.0f ? 1.0f
        : lucrum;
    p->positio    = positio < -1.0f ? -1.0f : positio > 1.0f ? 1.0f
        : positio;
    p->alimentum  = SONUS_PERPETUUS_ALIMENTUM;
}

interior vacuum
_incipere (
    SonusPerpetuus* p)
{
    MixturaIussum iussum;

    mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_TABULAM,
        auditus_momentum() + (s64)auditus_mora());
    iussum.ansa = mixtura_rector_capere(p->ambiens->rector,
        GRADUS_VOCIS);
    si (mixtura_ansa_nulla(iussum.ansa))
    {
        redde;
    }
    iussum.exempla    = p->exempla;
    iussum.longitudo  = p->longitudo;
    iussum.iterans    = VERUM;
    iussum.lucrum     = 0.0f;
    iussum.positio    = p->positio;
    si (!auditus_iubere(&iussum))
    {
        mixtura_rector_dimittere(p->ambiens->rector, iussum.ansa);
        redde;
    }
    p->ansa           = iussum.ansa;
    p->missum         = 0.0f;
    p->missa_positio  = p->positio;
}

vacuum
sonus_perpetuus_curare (
    SonusPerpetuus* p,
               s64  ms)
{
    MixturaIussum iussum;
              f32 lucrum;

    p->alimentum -= ms;
    si (p->alimentum <= ZEPHYRUM)
    {
        p->alimentum  = ZEPHYRUM;
        p->lucrum     = 0.0f;
    }
    si (!p->exempla || !p->ambiens->apertus)
    {
        redde;
    }
    si (   mixtura_ansa_nulla(p->ansa)
        || !mixtura_rector_vivit(p->ambiens->rector, p->ansa))
    {
        si (!(p->lucrum > 0.0f))
        {
            redde;
        }
        _incipere(p);
        si (mixtura_ansa_nulla(p->ansa))
        {
            redde;
        }
    }
    lucrum = p->lucrum * p->ambiens->forma.volumen;
    si (   fabs((f64)(lucrum - p->missum)) < DISCRIMEN
        && fabs((f64)(p->positio - p->missa_positio)) < 0.02
        && (lucrum > 0.0f || !(p->missum > 0.0f)))
    {
        redde;
    }
    mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_VOCEM_PONERE,
        auditus_momentum() + (s64)auditus_mora());
    iussum.ansa     = p->ansa;
    iussum.lucrum   = lucrum;
    iussum.positio  = p->positio;
    iussum.clivus   = CLIVUS;
    si (auditus_iubere(&iussum))
    {
        p->missum         = lucrum;
        p->missa_positio  = p->positio;
    }
}
