/* harena_iactus.c - vide harena_iactus.h */

#include "harena_iactus.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

#define VULTUS        0.35f
#define PETITUM       0.05f      /* directio brevior: nulla */
#define RECTA         0.6f       /* pars portatae, si nullus hostis */
#define PRAEVISIO     CXX        /* gradus viae */
#define INCENSIO      0.4f       /* glans repercussa dolium tangit */
#define HIATUS        (-4.0f)

#define CAMPUS(c)  offsetof(HarenaIactusMores, forma.campi[c])
#define MODUS(m)   offsetof(HarenaIactusMores, modi[m])

hic_manens constans ConstitutioMos MORES[] = {
    { "iactus.finde", CONSTITUTIO_VERITAS, MODUS(IACTUS_FINDE), NIHIL,
      NIHIL, NIHIL, "Acorn: SPLIT, three at once" },
    { "iactus.resili", CONSTITUTIO_VERITAS, MODUS(IACTUS_RESILI), NIHIL,
      NIHIL, NIHIL, "Acorn: BOUNCE between enemies and off walls" },
    { "iactus.auge", CONSTITUTIO_VERITAS, MODUS(IACTUS_AUGE), NIHIL,
      NIHIL, NIHIL, "Acorn: BIG, hits a wide circle" },
    { "iactus.germina", CONSTITUTIO_VERITAS, MODUS(IACTUS_GERMINA),
      NIHIL, NIHIL, NIHIL, "Acorn: SPROUT a turret where it lands" },
    { "iactus.frigida", CONSTITUTIO_VERITAS, MODUS(IACTUS_FRIGIDA),
      NIHIL, NIHIL, NIHIL, "Acorn: FROST, freezes and leaves ice" },
    { "iactus.ignea", CONSTITUTIO_VERITAS, MODUS(IACTUS_IGNEA), NIHIL,
      NIHIL, NIHIL, "Acorn: FIRE, sets alight and spreads" },
    { "iactus.fulgens", CONSTITUTIO_VERITAS, MODUS(IACTUS_FULGENS),
      NIHIL, NIHIL, NIHIL, "Acorn: ELECTRIC, jumps between enemies" },
    { "iactus.copia", CONSTITUTIO_NUMERUS,
      offsetof(HarenaIactusMores, copia), "1", "6", "1",
      "Acorn: how many throws in hand" },
    { "iactus.refectio", CONSTITUTIO_FRACTUS,
      offsetof(HarenaIactusMores, refectio), "0.1", "5", "0.1",
      "Acorn: seconds until one throw comes back" },
    { "iactus.mora", CONSTITUTIO_FRACTUS,
      offsetof(HarenaIactusMores, mora), "0.05", "2", "0.05",
      "Acorn: seconds between throws, button held" },
    { "iactus.damnum", CONSTITUTIO_FRACTUS, CAMPUS(IACTUS_DAMNUM), "1",
      "10", "1", "Acorn: damage" },
    { "iactus.portata", CONSTITUTIO_FRACTUS, CAMPUS(IACTUS_PORTATA),
      "2", "15", "0.5", "Acorn: how far it can be thrown" },
    { "iactus.celeritas", CONSTITUTIO_FRACTUS, CAMPUS(IACTUS_CELERITAS),
      "4", "30", "1", "Acorn: speed" },
    { "iactus.area", CONSTITUTIO_FRACTUS, CAMPUS(IACTUS_AREA), "0.2",
      "4", "0.1", "Acorn: size of the circle it hits" },
    { "iactus.impulsus", CONSTITUTIO_FRACTUS, CAMPUS(IACTUS_IMPULSUS),
      "0", "20", "1", "Acorn: how hard it knocks enemies back" }
};

HarenaIactusMores
harena_iactus_mores_ordinarii (vacuum)
{
    HarenaIactusMores m;

    memset(&m, ZEPHYRUM, magnitudo(m));
    m.forma     = iactus_glandis();
    m.copia     = III;
    m.refectio  = 1.2f;
    m.mora      = 0.3f;
    redde m;
}

b32
harena_iactus_mores_instituere (
          Constitutio* tabula,
    HarenaIactusMores* mores,
     ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "iactus", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}

vacuum
harena_iactus_incipere (
    HarenaIactus* iactus)
{
    i32 k;

    missilia_incipere(&iactus->missilia);
    memset(iactus->lusores, ZEPHYRUM, magnitudo(iactus->lusores));
    iactus->agitur = FALSUM;
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        iactus->lusores[k].glandes  = (s32)HARENA_IACTUS_COPIA;
        iactus->lusores[k].otium    = 10.0f;
    }
}

interior f32
_solum (
    constans Pugna* p,
               f32  x,
               f32  z,
               f32  y)
{
    f32 altitudo = y;

    si (p->terra)
    {
        (vacuum)p->terra->solum(p->terra->contextus, x, z, &altitudo);
    }
    redde altitudo < HIATUS ? y : altitudo;
}

interior vacuum
_reficere (
             HarenaIactusLusor* l,
    constans HarenaIactusMores* mores,
                           f32  dt)
{
    si (l->glandes >= mores->copia)
    {
        l->glandes   = mores->copia;
        l->refectio  = 0.0f;
        redde;
    }
    l->refectio += dt / (mores->refectio > 0.05f ? mores->refectio
        : 0.05f);
    si (l->refectio >= 1.0f)
    {
        l->glandes++;
        l->refectio = l->glandes < mores->copia ? l->refectio - 1.0f
            : 0.0f;
    }
}

/* viae rerum omnium: pictori ante iactum */
interior vacuum
_praevidere (
       HarenaIactusLusor* l,
          constans Pugna* p,
    constans IactusForma* forma,
   constans PugnaAthleta* a,
                     f32  y_solum,
                     f32  ad_x,
                     f32  ad_z)
{
    i32 quot = iactus_numerus(forma, IACTUS_QUOT);
    i32 k;

    l->viarum = quot < HARENA_IACTUS_REI ? quot : HARENA_IACTUS_REI;
    per (k = ZEPHYRUM; k < l->viarum; k++)
    {
        HarenaIactusVia* via = &l->viae[k];
        MissiliaPunctum  omnia[PRAEVISIO];
                    i32  n = missilia_praevidere(p, forma, k, a->x,
                             a->y + MISSILIA_MANUS, a->z, y_solum, ad_x,
                             ad_z, omnia, PRAEVISIO, &via->cadit);
                    i32 j;

        via->meta       = omnia[n - I];
        via->punctorum  = ZEPHYRUM;
        per (j = III; j + I < n
            && via->punctorum < HARENA_IACTUS_PUNCTA; j += III)
        {
            via->puncta[via->punctorum++] = omnia[j];
        }
    }
}

interior vacuum
_lusorem_gradi (
                  HarenaIactus* iactus,
    constans HarenaIactusMores* mores,
                         Pugna* p,
                           i32  index,
                           b32  licet,
                           f32  dt)
{
    HarenaIactusLusor* l        = &iactus->lusores[index];
 constans IactusForma* forma    = &iactus->formae[index];
       IactusVoluntas* v        = &iactus->voluntates[index];
         PugnaAthleta* a        = &p->athletae[index];
                  f32  portata  = forma->campi[IACTUS_PORTATA];
                  f32  vis      = (f32)sqrt((f64)(v->x * v->x
                                 + v->z * v->z));
                  f32 ad_x = v->x * portata;
                  f32 ad_z = v->z * portata;
                  f32 y_solum;

    memcpy(l->locus[ZEPHYRUM], l->locus[I], magnitudo(l->locus[I]));
    l->locus[I][ZEPHYRUM]  = a->x;
    l->locus[I][I]         = a->y;
    l->locus[I][II]        = a->z;
    si (!iactus->agitur)
    {
        memcpy(l->locus[ZEPHYRUM], l->locus[I], magnitudo(l->locus[I]));
    }
    _reficere(l, mores, dt);
    l->viarum  = ZEPHYRUM;
    l->mora    = l->mora > dt ? l->mora - dt : 0.0f;
    l->vultus  = l->vultus > dt ? l->vultus - dt : 0.0f;
    l->otium   += dt;
    l->stat    = licet && a->actus != PUGNA_IACET;
    si (!l->stat)
    {
        l->vultus = 0.0f;
        redde;
    }
    y_solum = _solum(p, a->x + ad_x, a->z + ad_z, a->y);
    si (vis > PETITUM)
    {
        _praevidere(l, p, forma, a, y_solum, ad_x, ad_z);
    }
    si (v->iacit && l->glandes > ZEPHYRUM && l->mora <= 0.0f)
    {
        f32 longitudo;

        si (vis <= PETITUM)
        {
            i32 meta = missilia_hostem_quaerere(p, a->x, a->y, a->z,
                portata, ZEPHYRUM);

            ad_x = meta == PUGNA_NEMO ? a->ante_x * portata * RECTA
                : p->creaturae[meta].x - a->x;
            ad_z = meta == PUGNA_NEMO ? a->ante_z * portata * RECTA
                : p->creaturae[meta].z - a->z;
            y_solum = _solum(p, a->x + ad_x, a->z + ad_z, a->y);
        }
        longitudo = (f32)sqrt((f64)(ad_x * ad_x + ad_z * ad_z));
        si (missilia_iacere(&iactus->missilia, forma, index, a->x,
            a->y + MISSILIA_MANUS, a->z, y_solum, ad_x, ad_z))
        {
            l->glandes--;
            l->mora   = mores->mora;
            l->otium  = 0.0f;
            si (longitudo > 0.01f)
            {
                l->ad_x    = ad_x / longitudo;
                l->ad_z    = ad_z / longitudo;
                l->vultus  = VULTUS;
            }
        }
    }
    si (   l->vultus > 0.0f && (a->actus == PUGNA_LIBER
        || a->actus == PUGNA_LAESUS))
    {
        a->ante_x = l->ad_x;
        a->ante_z = l->ad_z;
    }
}

vacuum
harena_iactus_gradi (
                  HarenaIactus* iactus,
    constans HarenaIactusMores* mores,
                HarenaHypogeum* h,
                         Pugna* pugna,
           constans PugnaMores* pugnae,
        constans HypogeumMores* incolarum,
                           f32  dt)
{
    b32 licet  = h->transitus == ZEPHYRUM
        && pugna->exitus == PUGNA_PUGNATUR;
    i32 modi   = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < IACTUS_MODI; k++)
    {
        modi |= mores->modi[k] ? IACTUS_VEXILLUM(k) : ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        iactus_componere(&mores->forma, modi | iactus->modi[k],
            &iactus->formae[k]);
    }
    iactus->copia = mores->copia;
    missilia_eventus_vacare(&iactus->missilia);
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        _lusorem_gradi(iactus, mores, pugna, k, licet, dt);
    }
    per (; k < PUGNA_ATHLETAE; k++)
    {
        iactus->lusores[k].stat    = FALSUM;
        iactus->lusores[k].viarum  = ZEPHYRUM;
    }
    missilia_gradi(&iactus->missilia, pugna, pugnae, dt);
    per (k = ZEPHYRUM; k < iactus->missilia.eventuum; k++)
    {
        constans MissiliaEventus* e = &iactus->missilia.eventus[k];

        si (   e->genus == MISSILIA_EVENTUS_RUMPITUR
            || e->genus == MISSILIA_EVENTUS_RESILIT)
        {
            harena_hypogeum_dolia_accendere(h, pugna, incolarum, e->x,
                e->z, e->genus == MISSILIA_EVENTUS_RUMPITUR ? e->vis
                : INCENSIO);
        }
        si (   e->genus == MISSILIA_EVENTUS_RECIPITUR
            && iactus->lusores[e->lusor].glandes < mores->copia)
        {
            iactus->lusores[e->lusor].glandes++;
        }
    }
    iactus->passus = pugna->passus;
    iactus->agitur = VERUM;
}
