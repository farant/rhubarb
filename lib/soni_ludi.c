/* soni_ludi.c - vide soni_ludi.h */

#include "soni_ludi.h"
#include <string.h>

#define HORA         9.0f
#define TEMPUS_ANNI  I

#define SEMPER  { 0.0f, 0.0f }

/* sonus_ambiens stratum poscit; hoc numquam sonat */
hic_manens constans SonusLociStratum STRATA[] = {
    { "silentium", "ludi_silentium", SONUS_LOCI_VOX, 0.0f,
        { 0.0f, 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f,
        { SEMPER, SEMPER, SEMPER, SEMPER, SEMPER, SEMPER }, 60.0f,
        60.0f }
};

interior b32
_viam_nullam (
              vacuum* contextus,
  constans character* fons,
           character* via,
                 i32  mensura)
{
    (vacuum)contextus;
    (vacuum)fons;
    si (mensura > ZEPHYRUM)
    {
        via[ZEPHYRUM] = '\0';
    }
    redde FALSUM;
}

interior vacuum
_locum_legere (
           vacuum* contextus,
   SonusLociLocus* locus)
{
    (vacuum)contextus;
    memset(locus->factores, ZEPHYRUM, magnitudo(locus->factores));
}

b32
soni_ludi_aperire (
               SoniLudi* s,
     constans character* ludus,
     constans SonusLudi* tabula,
                    i32  numerus,
        SonusAmbiensVia  via,
                 vacuum* contextus,
                Piscina* piscina)
{
    SonusAmbiensForma forma;
                  i32 k;

    memset(s, ZEPHYRUM, magnitudo(*s));
    s->lucrum = 1.0f;
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.titulus      = ludus;
    forma.strata       = STRATA;
    forma.numerus      = I;
    forma.semen        = I;
    forma.volumen      = 1.0f;
    forma.tempus_anni  = TEMPUS_ANNI;
    forma.via          = via ? via : _viam_nullam;
    forma.contextus    = contextus;
    si (   numerus > SONI_LUDI_MAXIMI
        || !sonus_ambiens_initiare(&s->ambiens, &forma, piscina))
    {
        redde FALSUM;
    }
    s->tabula   = tabula;
    s->numerus  = numerus;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        /* sonus qui fieri non potuit solus tacet */
        (vacuum)sonus_brevis_parare(&s->ambiens, via ? tabula[k].titulus
            : NIHIL, &tabula[k].parametra, (i64)(k + I), &s->breves[k]);
    }
    s->apertus  = sonus_ambiens_aperire(&s->ambiens);
    s->musica   = s->apertus && sonus_musicus_parare(&s->musicus,
        &s->ambiens, piscina, NIHIL);
    redde s->apertus;
}

vacuum
soni_ludi_lucra_ponere (
    SoniLudi* s,
         f32  effectus,
         f32  musica)
{
    s->lucrum = effectus;
    si (s->musica)
    {
        sonus_musicus_lucrum_ponere(&s->musicus, musica);
    }
}

vacuum
soni_ludi_sonare (
    SoniLudi* s,
         i32  index,
         f32  lucrum,
         f32  positio)
{
    si (!s->apertus || index >= s->numerus || s->lucrum <= 0.0f)
    {
        redde;
    }
    si (sonus_brevis_sonare(&s->ambiens, &s->breves[index], lucrum
        * s->tabula[index].lucrum * s->lucrum, positio))
    {
        s->sonati++;
    }
}

vacuum
soni_ludi_carmen (
              SoniLudi* s,
    constans character* titulus)
{
    si (s->musica)
    {
        sonus_musicus_petere(&s->musicus, titulus);
    }
}

vacuum
soni_ludi_curare (
    SoniLudi* s,
         s64  ms)
{
    si (!s->apertus)
    {
        redde;
    }
    (vacuum)sonus_ambiens_curare(&s->ambiens, TEMPUS_ANNI, HORA, ms,
        _locum_legere, NIHIL);
    si (s->musica)
    {
        sonus_musicus_curare(&s->musicus, ms);
    }
}

vacuum
soni_ludi_claudere (
    SoniLudi* s)
{
    si (s->musica)
    {
        sonus_musicus_sistere(&s->musicus);
    }
    si (s->apertus)
    {
        sonus_ambiens_claudere(&s->ambiens);
    }
    s->musica   = FALSUM;
    s->apertus  = FALSUM;
}
