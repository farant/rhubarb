/* ambulator_fumaria.c - vide ambulator_fumaria.h */

#include "ambulator_fumaria.h"
#include "oppidum_caminus.h"
#include <string.h>

/* locus qui in domo ignem habet; -I: nullus */
interior s32
_locus_domus (
    constans OppidumMunia* munia,
                      s32  domus)
{
    s32 k;

    si (!munia)
    {
        redde -I;
    }
    per (k = ZEPHYRUM; k < munia->munia->locorum; k++)
    {
        constans MuniaLocus* l = &munia->munia->loci[k];

        si (   munia->aedificia[l->sedes] == domus
            && munia_ignem_habet(l->genus))
        {
            redde k;
        }
    }
    redde -I;
}

b32
ambulator_fumaria_parare (
         AmbulatorFumaria* f,
                  Piscina* piscina,
    constans OppidumLocus* locus,
    constans OppidumMunia* munia)
{
    constans Oppidum* o;
                 s32  k;

    memset(f, ZEPHYRUM, magnitudo(*f));
    si (!piscina || !locus || !locus->oppidum)
    {
        redde FALSUM;
    }
    o            = locus->oppidum;
    f->fontes    = (FumariumFons*)piscina_allocare(piscina,
        (memoriae_index)(o->aedificiorum
            + I) * magnitudo(FumariumFons));
    f->loci      = (s32*)piscina_allocare(piscina,
        (memoriae_index)(o->aedificiorum + I) * magnitudo(s32));
    f->semina    = (i32*)piscina_allocare(piscina,
        (memoriae_index)(o->aedificiorum + I) * magnitudo(i32));
    si (   !f->fontes || !f->loci || !f->semina
        || !fumarium_initiare(&f->fumarium, piscina))
    {
        redde FALSUM;
    }
    f->munia = munia;
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
            OppidumCaminus  c;
              FumariumFons* q = &f->fontes[f->numerus];
        StereometriaVector  os;

        si (!oppidum_caminum_locare(&o->aedificia[k], &c))
        {
            perge;
        }
        os = oppidum_loci_in_mundum(locus, stereometria_vector(c.x,
            c.os, c.z));
        q->x                   = os.x;
        q->y                   = os.y;
        q->z                   = os.z;
        q->vis                 = 0.0f;
        f->loci[f->numerus]    = _locus_domus(munia, k);
        f->semina[f->numerus]  = o->aedificia[k].semen;
        f->numerus++;
    }
    fumarium_fontes_ponere(&f->fumarium, f->fontes, f->numerus);
    redde f->numerus > ZEPHYRUM;
}

b32
ambulator_fumaria_curare (
    AmbulatorFumaria* f,
                 f32  hora,
                 f32  x,
                 f32  z,
                 f32  ventus,
                 s64  ms)
{
    s32 minuta = (s32)(hora * 60.0f);
    i32 k;

    per (k = ZEPHYRUM; k < f->numerus; k++)
    {
        s32 vis = f->loci[k] < ZEPHYRUM ? munia_focus(f->semina[k],
            minuta) : munia_ignis(&f->munia->munia->loci[f->loci[k]],
            minuta);

        f->fontes[k].vis = (f32)vis / (f32)MUNIA_VIS;
    }
    redde fumarium_curare(&f->fumarium, x, z, ventus, ms);
}
