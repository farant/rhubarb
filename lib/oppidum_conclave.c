/* oppidum_conclave.c - vide oppidum_conclave.h */

#include "oppidum_conclave.h"
#include "oppidum_facies.h"
#include <math.h>
#include <string.h>

#define MURUS             LXIV     /* crassitudo parietis domus */
#define OSTII_TACTUS      0.85f    /* corpus ad limen */
#define ANSAE_TACTUS      1.9f     /* hinc manus tenditur */
#define OSTII_LONGE       3.0f     /* hinc iterum intratur */
#define FENESTRAE_SEMI    XXVII
#define APERTURAE_SEMI    42       /* tabernae: 0.66 */
#define APERTURAE_IMUM    65       /* 1.02 */
#define APERTURAE_SUMMUM  146      /* 2.28 */

/* locus secundum faciem, ab angulo sinistro eius, x crescente */
interior s32
_t (
    constans OppidumConclave* e,
                         s32  x0,
                         s32  z0,
                         s32  x,
                         s32  z)
{
    redde ((x - x0) * e->d_z - (z - z0) * e->d_x)
        / OPPIDUM_RETIS_DIRECTIO;
}

interior constans OppidumRetisIanua*
_ianua (
              constans Oppidum* o,
          constans OppidumRete* rete,
                           s32  aedificium,
                           b32  superior,
             OppidumIanuaSitus* situs)
{
    s32 k;

    si (!oppidum_ianuam_locare(o, &o->aedificia[aedificium], superior,
        situs))
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < rete->ianuarum; k++)
    {
        constans OppidumRetisIanua* q = &rete->ianuae[k];

        si (   q->aedificium == aedificium && q->x == situs->x
            && q->z          == situs->z)
        {
            redde q;
        }
    }
    redde NIHIL;
}

/* media distantia inter facies: superior ab inferiore */
interior s32
_profunditas (
      constans OppidumConclave* e,
    constans OppidumAedificium* a)
{
    s32 x = (a->x[ZEPHYRUM] + a->x[I] - a->x[II] - a->x[III]) / II;
    s32 z = (a->z[ZEPHYRUM] + a->z[I] - a->z[II] - a->z[III]) / II;
    s32 q = (x * e->d_x + z * e->d_z) / OPPIDUM_RETIS_DIRECTIO;

    redde q < ZEPHYRUM ? -q : q;
}

/* aedificium loci, aut -I */
interior s32
_sedes (
    constans OppidumMunia* m,
                      s32  locus)
{
    s32 sedes = m->munia->loci[locus].sedes;

    redde sedes < ZEPHYRUM ? -I : m->aedificia[sedes];
}

/* officina ibi est: non domus tantum */
interior b32
_munus_habet (
    constans OppidumMunia* m,
                      s32  aedificium)
{
    s32 k;

    per (k = ZEPHYRUM; k < m->munia->locorum; k++)
    {
        si (_sedes(m, k) == aedificium)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_domum_legere (
         constans Oppidum* o,
     constans OppidumRete* rete,
    constans OppidumMunia* m,
                      s32  locus,
                      s32  aedificium,
          OppidumConclave* e)
{
               OppidumIanuaSitus  situs;
                 OppidumFenestra  fenestrae[OPPIDUM_FENESTRAE_MAXIMAE];
      constans OppidumAedificium* a;
      constans OppidumRetisIanua* q;
                 ConclavePetitio* p = &e->petitio;
                             b32  superior;
                             s32  sinister;
                             s32  dexter;
                             s32  longitudo;
                             s32  intus;
                             s32  n;
                             s32  k;

    memset(e, ZEPHYRUM, magnitudo(*e));
    e->locus       = locus;
    e->aedificium  = aedificium;
    si (e->aedificium < ZEPHYRUM)
    {
        redde FALSUM;
    }
    a = &o->aedificia[e->aedificium];
    /* ianua viae inferioris potior; aliter tergum est facies */
    superior  = FALSUM;
    q         = _ianua(o, rete, e->aedificium, superior, &situs);
    si (!q && locus < ZEPHYRUM)
    {
        superior  = VERUM;
        q         = _ianua(o, rete, e->aedificium, superior, &situs);
    }
    sinister  = superior ? I : III;
    dexter    = superior ? ZEPHYRUM : II;
    si (!q)
    {
        redde FALSUM;
    }
    e->x    = q->x;
    e->y    = q->y;
    e->z    = q->z;
    e->d_x  = q->d_x;
    e->d_z  = q->d_z;
    conclave_petitio_ordinaria(p);
    longitudo = _t(e, a->x[sinister], a->z[sinister], a->x[dexter],
        a->z[dexter]);
    intus     = longitudo - II * MURUS;
    p->semen  = a->semen;
    si (   locus                       >= ZEPHYRUM
        && m->munia->loci[locus].genus == MUNIA_FERRARIA)
    {
        p->munus = CONCLAVE_FERRARIA;
    }
    si (   locus                       >= ZEPHYRUM
        && m->munia->loci[locus].genus == MUNIA_TABERNA)
    {
        p->munus = CONCLAVE_CAUPONA;
    }
    si (locus < ZEPHYRUM)
    {
        p->munus      = CONCLAVE_DOMUS;
        p->habitator  = (s32)((a->semen >> VI) % CONCLAVE_HABITATORUM);
        p->focus      = a->caminus;
    }
    p->latitudo     = intus < CONCLAVE_LATITUDO_MINIMA
        ? CONCLAVE_LATITUDO_MINIMA : intus > CONCLAVE_LATITUDO_MAXIMA
        ? CONCLAVE_LATITUDO_MAXIMA : intus;
    p->profunditas  = _profunditas(e, a) - II * MURUS;
/* domus angustior aut latior conclavi: loca proportione servantur */
#define INTUS(t) (((t) - MURUS) * p->latitudo / intus)
    p->ianua.x = INTUS(_t(e, a->x[sinister], a->z[sinister], q->x,
        q->z));
    p->ianua.semi    = q->latitudo / II;
    p->ianua.imum    = ZEPHYRUM;
    p->ianua.summum  = q->altitudo;
    p->furnus_x      = -I;
    p->taberna.semi  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < m->rerum; k++)
    {
        constans OppidumMuniaRes* r = &m->res[k];

        si (r->locus != locus)
        {
            perge;
        }
        si (r->positura.genus == MUNIA_PARS_FURNUS)
        {
            p->furnus_x = INTUS(_t(e, a->x[sinister], a->z[sinister],
                r->x,
                r->z));
        }
        /* mensae cauponae foris stant: fenestra venalis solius
         * pistrini */
        si (   r->positura.genus           == MUNIA_PARS_MENSA
            && m->munia->loci[locus].genus == MUNIA_PISTRINUM)
        {
            p->taberna.x       = INTUS(_t(e, a->x[sinister],
                a->z[sinister], r->x,
                r->z));
            p->taberna.semi    = APERTURAE_SEMI;
            p->taberna.imum    = APERTURAE_IMUM;
            p->taberna.summum  = APERTURAE_SUMMUM;
        }
    }
    n = oppidum_fenestras_legere(o, a, superior,
        fenestrae);
    p->fenestrarum = ZEPHYRUM;
    per (k = ZEPHYRUM; k < n
        && p->fenestrarum < CONCLAVE_APERTURAE_MAXIMAE; k++)
    {
        ConclaveApertura* f = &p->fenestrae[p->fenestrarum];

        f->x       = INTUS(_t(e, a->x[sinister], a->z[sinister],
            fenestrae[k].x,
            fenestrae[k].z));
        f->semi    = FENESTRAE_SEMI;
        f->imum    = fenestrae[k].imum - e->y;
        f->summum  = f->imum + fenestrae[k].altitudo;
        /* tabulatum superius ad hoc conclave non pertinet */
        si (   f->imum < XXXII || f->summum > p->altitudo - VIII
            || f->x < f->semi || f->x > p->latitudo - f->semi)
        {
            perge;
        }
        p->fenestrarum++;
    }
#undef INTUS
    redde VERUM;
}

s32
oppidum_conclavia_legere (
         constans Oppidum* o,
     constans OppidumRete* rete,
    constans OppidumMunia* m,
          OppidumConclave* domus,
                      s32  maximae)
{
    s32 numerus = ZEPHYRUM;
    s32 k;

    si (!o || !rete || !m || !m->munia || !domus)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < m->munia->locorum && numerus < maximae; k++)
    {
        si (   (m->munia->loci[k].genus == MUNIA_PISTRINUM
                || m->munia->loci[k].genus == MUNIA_FERRARIA
                || m->munia->loci[k].genus == MUNIA_TABERNA)
            && _domum_legere(o, rete, m, k, _sedes(m, k),
                   &domus[numerus]))
        {
            numerus++;
        }
    }
    per (k = ZEPHYRUM; k < o->aedificiorum && numerus < maximae; k++)
    {
        si (   o->aedificia[k].genus == OPPIDUM_DOMUS
            && !_munus_habet(m, k)
            && _domum_legere(o, rete, m, -I, k, &domus[numerus]))
        {
            numerus++;
        }
    }
    redde numerus;
}

b32
oppidum_conclave_intratur (
    constans OppidumConclave* q,
                constans f32* p,
                constans f32* corpus,
                         f32  i_x,
                         f32  i_z,
                         b32* tacet)
{
    f32 d_x    = (f32)q->d_x / (f32)OPPIDUM_RETIS_DIRECTIO;
    f32 d_z    = (f32)q->d_z / (f32)OPPIDUM_RETIS_DIRECTIO;
    f32 x      = corpus[ZEPHYRUM] - p[ZEPHYRUM];
    f32 y      = corpus[I] - p[I];
    f32 z      = corpus[II] - p[II];
    f32 foras  = x * d_x + z * d_z;
    f32 latus  = x * d_z - z * d_x;
    f32 semi   = (f32)q->petitio.ianua.semi / (f32)CONCLAVE_UNITAS;

    si (*tacet)
    {
        *tacet = (i_x != 0.0f || i_z != 0.0f) && x * x + z * z
            < OSTII_LONGE * OSTII_LONGE;
        redde FALSUM;
    }
    redde foras <= OSTII_TACTUS && foras >= -0.5f && latus <= semi
        && latus >= -semi && y <= 1.0f && y >= -1.0f
        && i_x * d_x + i_z * d_z <= -0.35f;
}

b32
oppidum_conclave_ansam_petit (
    constans OppidumConclave* q,
                constans f32* p,
                constans f32* corpus,
                         f32  i_x,
                         f32  i_z,
                         f32* ansa)
{
    f32 d_x    = (f32)q->d_x / (f32)OPPIDUM_RETIS_DIRECTIO;
    f32 d_z    = (f32)q->d_z / (f32)OPPIDUM_RETIS_DIRECTIO;
    f32 x      = corpus[ZEPHYRUM] - p[ZEPHYRUM];
    f32 y      = corpus[I] - p[I];
    f32 z      = corpus[II] - p[II];
    f32 foras  = x * d_x + z * d_z;
    f32 latus  = x * d_z - z * d_x;

    ansa[ZEPHYRUM]  = p[ZEPHYRUM] + d_x * OPPIDUM_ANSAE_ANTE
        - d_z * OPPIDUM_ANSAE_LATUS;
    ansa[I]         = p[I] + OPPIDUM_ANSAE_ALTITUDO;
    ansa[II]        = p[II] + d_z * OPPIDUM_ANSAE_ANTE
        + d_x * OPPIDUM_ANSAE_LATUS;
    redde foras <= ANSAE_TACTUS && foras >= -0.5f && latus <= 1.0f
        && latus >= -1.0f && y <= 1.0f && y >= -1.0f
        && i_x * d_x + i_z * d_z <= -0.35f;
}

f32
oppidum_conclave_gyrus_foris (
    constans OppidumConclave* q)
{
    f32 g = (f32)(atan2(-(f64)q->d_x, (f64)q->d_z) * 180.0
        / 3.14159265358979);

    redde g < 0.0f ? g + 360.0f : g;
}
