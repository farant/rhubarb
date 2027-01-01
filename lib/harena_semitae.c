/* harena_semitae.c - vide harena_semitae.h */

#include "harena_semitae.h"
#include <math.h>
#include <string.h>

/* secundae */
#define TEMPUS_VERSIONIS  1.2f
#define TEMPUS_APERTURAE  1.6f     /* ab initio: ferra tria iam patent */
#define TEMPUS_POST       1.0f     /* ab ordine ultimo ad coitum */
#define INTERVALLUM_LENE  1.2f
#define INTERVALLUM_ACRE  0.8f
#define DIFFICULTAS_SUMMA 12.0f

/* corpus cum lusore */
#define CORPORIS_DIMIDIUM 0.7f     /* per viam */
#define CORPORIS_ALTUM    1.9f
#define CORPORIS_DEMISSUM 1.1f
#define TACTUS_LATUS      1.0f     /* inter media */
#define SAXI_DIMIDIUM     0.38f
#define TRABIS_DIMIDIUM   0.2f

/* probatio severa */
#define MARGO_VIAE        0.25f
#define MARGO_LATERIS     0.2f
#define MARGO_ALTITUDINIS 0.12f

#define LATERIS_GRADUS    0.1f     /* semita mutatur gradibus X */
#define DEMISSIO          26u      /* gradus, etiam si breviter petita */
#define ORDINES_RECTI     III      /* ante partes ceteras */
#define GLANDES_PER       III
#define GLANDIUM_ORDINES  III      /* ordo tertius quisque eas habet */

/* partes; secundae ubi aliud non dicitur */
#define QUIES_PARTIS      1.1f
#define FLEXUS_LATUS      6.5f     /* unitates */
#define FLEXUS_ADDITUM    2.5f     /* in imo */
#define FLEXUS_CLIVUS     0.58f    /* dz / dx summus */
#define FLEXUS_RARITAS    1.12f    /* ordines ibi paulo rariores */
#define FRACTAE_TEMPUS    2.1f     /* inter mutationes */
#define FRACTAE_COMMUNE   0.78f    /* semita vetus et nova simul */
#define FRACTAE_ORDO      0.45f    /* pars: ubi impedimentum stat */
#define HIATUS_GRADUS     VI
#define HIATUS_MARGO      0.6f
#define DIVISAE_RAMUS     1.55f
#define DIVISAE_SPATIUM   1.05f    /* inter impedimenta */
#define DIVISAE_IMPETUS   0.3f
#define DIVISAE_LATUS     5.5f     /* unitates */
#define DEVEXITAS_VIS     2.2f     /* ex curvatura */
#define DEVEXITAS_SUMMA   0.17f
#define MENSURA_CURVAE    1.5f
#define PI                3.14159265f

/* automaton, secundae ante impedimentum */
#define ANTE_SALTUM       0.27f
#define ANTE_DEMISSIONEM  0.25f

/* ad quartas unitatis: numeri in omni machina iidem */
interior f32
_quartae (
    f32 v)
{
    redde (f32)floor((f64)(v * 4.0f + 0.5f)) * 0.25f;
}

interior f32
_lenis (
    f32 t)
{
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    redde t * t * (3.0f - 2.0f * t);
}

/* ut _lenis, sed et curvatura ab nihilo incipit: ferra integra */
interior f32
_lenissimus (
    f32 t)
{
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    redde t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

interior f32
_absolutum (
    f32 v)
{
    redde v < 0.0f ? -v : v;
}

f32
harena_semitarum_apertura (
    constans HarenaSemitae* s,
                       f32  x)
{
    si (x < s->x_clausa)
    {
        redde _lenis((x - s->x_aperta) / HARENA_SEMITAE_APERTURA
            + 1.0f);
    }
    redde 1.0f - _lenis((x - s->x_clausa) / HARENA_SEMITAE_APERTURA);
}

f32
harena_semitarum_conversio (
    constans HarenaSemitae* s,
                       f32  x)
{
    si (x < s->x_clausa)
    {
        redde _lenis((x - s->x_initii) / s->versio);
    }
    redde _lenis((s->x_finis - x) / s->versio);
}


/* ==================================================
 * Linea viae in mundo
 * ================================================== */

b32
harena_semitae_divisae (
    constans HarenaSemitae* s,
                       f32  x)
{
    redde x >= s->divisio.x_initii && x < s->divisio.x_finis;
}

f32
harena_semitarum_discessus (
    constans HarenaSemitae* s,
                       f32  x)
{
    constans HarenaDivisio* d = &s->divisio;

    si (!harena_semitae_divisae(s, x))
    {
        redde 0.0f;
    }
    redde _lenissimus((x - d->x_initii) / d->ramus)
        * _lenissimus((d->x_finis - x) / d->ramus);
}

f32
harena_semitarum_impetus (
    constans HarenaSemitae* s,
                       f32  x)
{
    redde 1.0f + DIVISAE_IMPETUS * harena_semitarum_discessus(s, x);
}

constans HarenaSemitarumPars*
harena_semitarum_pars (
    constans HarenaSemitae* s,
                       f32  x)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->partium; k++)
    {
        si (x >= s->partes[k].x_initii && x < s->partes[k].x_finis)
        {
            redde &s->partes[k];
        }
    }
    redde NIHIL;
}

b32
harena_semitam_deesse (
    constans HarenaSemitae* s,
                       s32  semita,
                       f32  x,
                       f32  margo)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->hiatuum; k++)
    {
        constans HarenaHiatus* h = &s->hiatus[k];

        si (   h->semita == semita && x > h->x_initii - margo
            && x < h->x_finis + margo)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* quantum via media a recta distat */
interior f32
_medium (
    constans HarenaSemitae* s,
                       f32  x)
{
    i32 k;

    per (k = I; k < s->flexuum; k++)
    {
        constans HarenaFlexus* a = &s->flexus[k - I];
        constans HarenaFlexus* b = &s->flexus[k];

        si (x < b->x)
        {
            redde a->z + (b->z - a->z) * _lenissimus((x - a->x)
                / (b->x - a->x));
        }
    }
    redde 0.0f;
}

/* quantum semita @k in divisis a loco solito distet */
interior f32
_discessus_semitae (
    constans HarenaSemitae* s,
                       i32  k,
                       f32  x)
{
    constans HarenaDivisio* d = &s->divisio;
                       f32  t = (x - d->x_initii) / (d->x_finis
                           - d->x_initii);

    redde (d->latus[k] + d->unda[k] * (f32)sin((f64)(t * 2.0f * PI)))
        * harena_semitarum_discessus(s, x);
}

/* ubi @z inter semitas est: inter vicinas mensura */
interior vacuum
_divisa_legere (
    constans HarenaSemitae* s,
                       f32  x,
                       f32  z,
                       f32* latus,
                       f32* ascensus)
{
    f32 locus  = z / HARENA_SEMITAE_LATITUDO + 1.0f;
    i32 k;
    f32 t;

    *latus     = 0.0f;
    *ascensus  = 0.0f;
    si (!harena_semitae_divisae(s, x))
    {
        redde;
    }
    locus  = locus < 0.0f ? 0.0f : locus > 2.0f ? 2.0f : locus;
    k      = locus >= 1.0f ? I : ZEPHYRUM;
    t      = locus - (f32)k;
    *latus     = _discessus_semitae(s, k, x) * (1.0f - t)
        + _discessus_semitae(s, k + I, x) * t;
    *ascensus  = (s->divisio.ascensus[k] * (1.0f - t)
        + s->divisio.ascensus[k + I] * t)
        * harena_semitarum_discessus(s, x);
}

HarenaSemitaeLocus
harena_semitarum_locus (
    constans HarenaSemitae* s,
                       f32  x,
                       f32  z)
{
    HarenaSemitaeLocus l;
                   f32 ante;
                   f32 post;
                   f32 medium;
                   f32 directio;
                   f32 curva;
                   f32 latus[III];
                   f32 altum;
                   f32 h = MENSURA_CURVAE;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.x = x;
    l.z = z;
    si (!s)
    {
        redde l;
    }
    ante      = _medium(s, x - h);
    medium    = _medium(s, x);
    post      = _medium(s, x + h);
    directio  = (f32)atan2((f64)(post - ante), (f64)(2.0f * h));
    curva     = (post - 2.0f * medium + ante) / (h * h);
    _divisa_legere(s, x - h, z, &latus[ZEPHYRUM], &altum);
    _divisa_legere(s, x + h, z, &latus[II], &altum);
    _divisa_legere(s, x, z, &latus[I], &altum);
    curva        += (latus[II] - 2.0f * latus[I] + latus[ZEPHYRUM])
        / (h * h);
    z    += latus[I];
    l.x  = x - z * (f32)sin((f64)directio);
    l.z  = medium + z * (f32)cos((f64)directio);
    l.directio   = directio + (f32)atan2((f64)(latus[II]
        - latus[ZEPHYRUM]), (f64)(2.0f * h));
    l.devexitas  = curva * DEVEXITAS_VIS;
    l.devexitas  = l.devexitas > DEVEXITAS_SUMMA ? DEVEXITAS_SUMMA
        : l.devexitas < -DEVEXITAS_SUMMA ? -DEVEXITAS_SUMMA
        : l.devexitas;
    l.y          = altum - (z - latus[I]) * (f32)tan((f64)l.devexitas);
    redde l;
}


/* ==================================================
 * Generatio
 * ================================================== */

/* status dum via scribitur */
nomen structura {
    HarenaSemitae* s;
             Sors* sors;
              f32  celeritas;
              f32  d;            /* 0 .. 1 */
              f32  x;            /* ubi proxima poni possunt */
              s32  semita;       /* ubi via probata nunc est */
              b32  docet;
} Structor;

interior vacuum
_ponere (
              HarenaSemitae* s,
    HarenaImpedimentumGenus  genus,
                        f32  x,
                        s32  semita)
{
    HarenaImpedimentum* i;

    si (s->impedimentorum >= HARENA_SEMITAE_IMPEDIMENTA)
    {
        redde;
    }
    i          = &s->impedimenta[s->impedimentorum++];
    i->genus   = genus;
    i->x       = x;
    i->semita  = semita;
}

/* ferrum quod per se transiri potest: saxum aut trabs */
interior HarenaOrdoActio
_transeundum_ponere (
    HarenaSemitae* s,
             Sors* sors,
              f32  x,
              s32  semita)
{
    b32 trabs = sors_casu(sors, I, II);

    _ponere(s, trabs ? HARENA_IMPEDIMENTUM_TRABS
        : HARENA_IMPEDIMENTUM_SAXUM, x, semita);
    redde trabs ? HARENA_ORDO_SUBEUNDUM : HARENA_ORDO_SALIENDUM;
}

/* ordo fortuitus; redde semitam viae */
interior s32
_ordinem_struere (
    HarenaSemitae* s,
             Sors* sors,
              f32  x,
              s32  prior,
  HarenaOrdoActio* actio)
{
    b32 mutat   = sors_casu(sors, V, X);
    b32 omnes   = !mutat && sors_casu(sors, II, V);
    s32 semita  = prior;
    s32 k;

    si (mutat)
    {
        semita = prior ? ZEPHYRUM : sors_casu(sors, I, II) ? I : -I;
    }
    *actio = HARENA_ORDO_LIBER;
    per (k = -I; k <= I; k++)
    {
        si (k == semita)
        {
            si (!mutat)
            {
                *actio = _transeundum_ponere(s, sors, x, k);
            }
        }
        alioquin si (omnes)
        {
            (vacuum)_transeundum_ponere(s, sors, x, k);
        }
        alioquin si (k == prior || sors_casu(sors, III, V))
        {
            _ponere(s, HARENA_IMPEDIMENTUM_PLAUSTRUM, x, k);
        }
        alioquin si (sors_casu(sors, I, II))
        {
            (vacuum)_transeundum_ponere(s, sors, x, k);
        }
    }
    redde semita;
}

/* unum quodque per se: saxum in medio, plaustrum in medio, trabes
 * ubique */
interior s32
_ordinem_docere (
      HarenaSemitae* s,
                i32  n,
                f32  x,
    HarenaOrdoActio* actio)
{
    s32 k;

    si (n == ZEPHYRUM)
    {
        _ponere(s, HARENA_IMPEDIMENTUM_SAXUM, x, ZEPHYRUM);
        *actio = HARENA_ORDO_SALIENDUM;
        redde ZEPHYRUM;
    }
    si (n == I)
    {
        _ponere(s, HARENA_IMPEDIMENTUM_PLAUSTRUM, x, ZEPHYRUM);
        *actio = HARENA_ORDO_LIBER;
        redde I;
    }
    per (k = -I; k <= I; k++)
    {
        _ponere(s, HARENA_IMPEDIMENTUM_TRABS, x, k);
    }
    *actio = HARENA_ORDO_SUBEUNDUM;
    redde I;
}

/* tres in ordine, ubi via transit: viam monstrant */
interior vacuum
_glandes_ponere (
          HarenaSemitae* s,
    constans HarenaOrdo* o)
{
    i32 k;

    per (k = ZEPHYRUM; k < GLANDES_PER
        && s->glandium < HARENA_SEMITAE_GLANDES; k++)
    {
        HarenaSemitaeGlans* g = &s->glandes[s->glandium++];

        g->x = o->x + ((f32)k - 1.0f) * 1.25f;
        g->y = o->actio == HARENA_ORDO_SALIENDUM ? (k
            == I ? 2.1f : 1.8f)
            : o->actio == HARENA_ORDO_SUBEUNDUM ? 0.6f : 0.95f;
        g->z = (f32)o->semita * HARENA_SEMITAE_LATITUDO;
    }
}

interior HarenaOrdo*
_ordinem_addere (
           Structor* f,
                f32  x,
                s32  semita,
    HarenaOrdoActio  actio)
{
    HarenaSemitae* s = f->s;
       HarenaOrdo* o = &s->ordines[s->ordinum < HARENA_SEMITAE_ORDINES
           ? s->ordinum++ : HARENA_SEMITAE_ORDINES - I];

    o->x          = x;
    o->semita     = semita;
    o->actio      = actio;
    o->eligendum  = FALSUM;
    redde o;
}

/* intervallum ordinum: imo brevius */
interior f32
_intervallum (
    Structor* f,
         f32  raritas)
{
    redde _quartae(f->celeritas * raritas * (INTERVALLUM_LENE
        + (INTERVALLUM_ACRE - INTERVALLUM_LENE) * f->d
        + (f32)sors_intra(f->sors, IV) * 0.06f));
}

interior vacuum
_partem_incipere (
                Structor* f,
    HarenaSemitarumGenus  genus)
{
    HarenaSemitarumPars* p = &f->s->partes[f->s->partium++];

    p->genus     = genus;
    p->x_initii  = f->x;
    f->x         += _quartae(QUIES_PARTIS * f->celeritas);
    p->x_agendi  = f->x;
}

interior vacuum
_partem_finire (
    Structor* f)
{
    f->s->partes[f->s->partium - I].x_finis = f->x;
}

/* ordines fortuiti usque ad @finem */
interior vacuum
_ordines_struere (
    Structor* f,
         i32  numerus,
         f32  finis,
         f32  raritas)
{
    i32 n;

    per (n = ZEPHYRUM; n < numerus && f->x < finis; n++)
    {
        HarenaOrdoActio actio;

        f->semita = _ordinem_struere(f->s, f->sors, f->x, f->semita,
            &actio);
        (vacuum)_ordinem_addere(f, f->x, f->semita, actio);
        si (n % GLANDIUM_ORDINES == I)
        {
            _glandes_ponere(f->s, &f->s->ordines[f->s->ordinum - I]);
        }
        f->x += _intervallum(f, raritas);
    }
}

interior vacuum
_rectas_struere (
    Structor* f)
{
    i32 n;

    si (!f->docet)
    {
        _ordines_struere(f, ORDINES_RECTI, 1.0e9f, 1.0f);
        redde;
    }
    per (n = ZEPHYRUM; n < III; n++)
    {
        HarenaOrdoActio actio;

        f->semita = _ordinem_docere(f->s, n, f->x, &actio);
        (vacuum)_ordinem_addere(f, f->x, f->semita, actio);
        si (n == I)
        {
            _glandes_ponere(f->s, &f->s->ordines[f->s->ordinum - I]);
        }
        f->x += _intervallum(f, 1.0f) + _quartae(0.5f * f->celeritas);
    }
}

interior vacuum
_flexum_addere (
    Structor* f,
         f32  x,
         f32  z)
{
    HarenaSemitae* s = f->s;

    si (s->flexuum < HARENA_SEMITAE_FLEXUS)
    {
        s->flexus[s->flexuum].x = x;
        s->flexus[s->flexuum].z = z;
        s->flexuum++;
    }
}

/* via serpit: ad latus, ad alterum, ad medium */
interior vacuum
_flexas_struere (
    Structor* f)
{
    f32 signum   = sors_casu(f->sors, I, II) ? 1.0f : -1.0f;
    f32 latus    = FLEXUS_LATUS + FLEXUS_ADDITUM * f->d;
    i32 numerus  = f->d > 0.6f ? III : II;
    f32 prior    = 0.0f;
    f32 x;
    i32 n;

    _partem_incipere(f, HARENA_SEMITAE_FLEXAE);
    x = f->x - _quartae(0.6f * f->celeritas);
    _flexum_addere(f, x, 0.0f);
    per (n = ZEPHYRUM; n <= numerus; n++)
    {
        f32 z = n == numerus ? 0.0f : latus * signum;

        x += _quartae(1.875f * _absolutum(z - prior) / FLEXUS_CLIVUS);
        _flexum_addere(f, x, z);
        prior   = z;
        signum  = -signum;
    }
    _ordines_struere(f, HARENA_SEMITAE_ORDINES, x - 0.4f
        * f->celeritas, FLEXUS_RARITAS);
    f->x = f->x > x ? f->x : x;
    _partem_finire(f);
}

/* semitae praesentes: bita ZEPHYRUM .. II pro -I .. I */
interior i32
_bitum (
    s32 semita)
{
    redde (i32)I << (i32)(semita + I);
}

interior vacuum
_fractas_struere (
    Structor* f)
{
    HarenaSemitae* s       = f->s;
              i32  numerus = II + (f->d > 0.3f ? I : ZEPHYRUM)
                  + (f->d > 0.7f ? I : ZEPHYRUM);
              i32 prius    = VII;          /* omnes */
              f32 commune  = _quartae(FRACTAE_COMMUNE * f->celeritas);
              f32 passus   = _quartae(FRACTAE_TEMPUS * f->celeritas);
              f32 hiat[HARENA_SEMITARUM];
              i32 n;
              i32 j;

    _partem_incipere(f, HARENA_SEMITAE_FRACTAE);
    memset(hiat, ZEPHYRUM, magnitudo(hiat));
    per (n = ZEPHYRUM; n <= numerus; n++)
    {
        s32 semita  = f->semita;
        i32 nunc    = VII;
        b32 una     = !(f->docet && n == ZEPHYRUM)
            && sors_casu(f->sors, III + (i32)(f->d * 4.0f), X);

        si (n < numerus)
        {
            /* plerumque semita mutanda est */
            si (sors_casu(f->sors, VIII, X))
            {
                semita = semita ? ZEPHYRUM : sors_casu(f->sors, I, II)
                    ? I : -I;
            }
            nunc = _bitum(semita);
            si (!una)
            {
                /* altera, sed non illa ubi iam est, nisi manet */
                s32 altera = semita
                    == ZEPHYRUM ? (f->semita ? -f->semita
                    : sors_casu(f->sors, I, II) ? I : -I)
                    : -semita;

                nunc |= _bitum(altera);
            }
        }
        si (n > ZEPHYRUM)
        {
            (vacuum)_ordinem_addere(f, f->x - commune + 1.0f, f->semita,
                HARENA_ORDO_LIBER);
        }
        per (j = ZEPHYRUM; j < HARENA_SEMITARUM; j++)
        {
            i32 bitum = (i32)I << j;

            si ((prius & bitum) && !(nunc & bitum))
            {
                hiat[j] = f->x;
            }
            si (   !(prius & bitum) && (nunc & bitum)
                && s->hiatuum < HARENA_SEMITAE_HIATUS)
            {
                HarenaHiatus* h = &s->hiatus[s->hiatuum++];

                h->semita    = (s32)j - I;
                h->x_initii  = hiat[j];
                h->x_finis   = f->x - commune;
            }
        }
        si (n < numerus)
        {
                       f32  x = f->x + _quartae(passus * FRACTAE_ORDO);
           HarenaOrdoActio  actio = HARENA_ORDO_LIBER;
                HarenaOrdo* o;

            (vacuum)_ordinem_addere(f, f->x + 0.5f, semita,
                HARENA_ORDO_LIBER);
            per (j = ZEPHYRUM; j < HARENA_SEMITARUM; j++)
            {
                s32 k = (s32)j - I;

                si (   (nunc & ((i32)I << j)) && sors_casu(f->sors, IV
                    + (i32)(f->d * 4.0f), X))
                {
                    HarenaOrdoActio a = _transeundum_ponere(s, f->sors,
                        x, k);

                    actio = k == semita ? a : actio;
                }
            }
            o = _ordinem_addere(f, x, semita, actio);
            _glandes_ponere(s, o);
            f->x += passus;
        }
        f->semita  = semita;
        prius      = nunc;
    }
    _partem_finire(f);
}

/* in divisis impedimenta sola quae in semita ipsa superantur */
interior vacuum
_divisas_struere (
    Structor* f)
{
    HarenaDivisio* v = &f->s->divisio;
              f32  celer = f->celeritas * (1.0f + DIVISAE_IMPETUS);
              f32  via = _quartae((f32)III * DIVISAE_SPATIUM * celer);
              i32  versa = sors_intra(f->sors, VI);
              i32  k;

    _partem_incipere(f, HARENA_SEMITAE_DIVISAE);
    v->ramus     = _quartae(DIVISAE_RAMUS * f->celeritas);
    v->x_initii  = f->x;
    v->x_finis   = f->x + _quartae(v->ramus * 1.4f) + via;
    _ordinem_addere(f, f->x - 1.0f, ZEPHYRUM, HARENA_ORDO_LIBER)
        ->eligendum = VERUM;
    f->s->optio = (s32)sors_intra(f->sors, III) - I;
    per (k = ZEPHYRUM; k < HARENA_SEMITARUM; k++)
    {
        /* ordines sex gravitatum trium */
        i32 gravitas  = I + (versa / II + (versa % II ? III - k : k))
            % III;
        i32 j;

        v->gravitas[k]  = gravitas;
        v->latus[k]     = ((f32)k - 1.0f) * (DIVISAE_LATUS
            + (f32)sors_intra(f->sors, III) * 0.5f);
        v->unda[k]      = (sors_casu(f->sors, I, II) ? 1.0f : -1.0f)
            * (k == I ? 3.4f : 1.5f);
        v->ascensus[k]  = ((f32)sors_intra(f->sors, V) - 2.0f) * 0.9f;
        per (j = ZEPHYRUM; j < gravitas; j++)
        {
            HarenaOrdo o;

            o.x       = _quartae(v->x_initii + v->ramus * 0.8f + via
                * ((f32)j + 0.5f) / (f32)gravitas);
            o.semita  = (s32)k - I;
            o.actio   = _transeundum_ponere(f->s, f->sors, o.x,
                o.semita);
            _glandes_ponere(f->s, &o);
        }
    }
    f->semita  = f->s->optio;
    f->x       = v->x_finis;
    _partem_finire(f);
}

vacuum
harena_semitas_generare (
             Sors* sors,
              f32  x,
              f32  y,
              f32  celeritas,
              i32  difficultas,
              b32  docet,
    HarenaSemitae* s)
{
                Structor f;
    HarenaSemitarumGenus genera[III];
                     i32 numerus = difficultas >= IV ? III : II;
                     i32 k;

    memset(s, ZEPHYRUM, magnitudo(*s));
    f.s          = s;
    f.sors       = sors;
    f.celeritas  = celeritas;
    f.d          = (f32)difficultas / DIFFICULTAS_SUMMA;
    f.d          = f.d > 1.0f ? 1.0f : f.d;
    f.semita     = ZEPHYRUM;
    f.docet      = docet;
    s->x_initii  = x;
    s->y         = y;
    s->versio    = _quartae(TEMPUS_VERSIONIS * celeritas);
    s->x_aperta  = x + _quartae(TEMPUS_APERTURAE * celeritas);
    f.x          = s->x_aperta + _quartae(HARENA_SEMITAE_QUIES
        * celeritas);
    /* genera tria mixta; supra duo sola */
    per (k = ZEPHYRUM; k < III; k++)
    {
        genera[k] = (HarenaSemitarumGenus)(k + I);
    }
    per (k = II; k > ZEPHYRUM; k--)
    {
                         i32 j     = sors_intra(sors, k + I);
        HarenaSemitarumGenus vice  = genera[k];

        genera[k] = genera[j];
        genera[j] = vice;
    }
    _rectas_struere(&f);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        commutatio (genera[k])
        {
            casus HARENA_SEMITAE_FLEXAE:
                _flexas_struere(&f);
                frange;
            casus HARENA_SEMITAE_FRACTAE:
                _fractas_struere(&f);
                frange;
            casus HARENA_SEMITAE_DIVISAE:
                _divisas_struere(&f);
                frange;
            casus HARENA_SEMITAE_RECTAE:
            casus HARENA_SEMITARUM_GENERA:
            ordinarius:
                frange;
        }
    }
    x            = f.x + TEMPUS_POST * celeritas;
    s->x_clausa  = s->x_aperta + (f32)ceil((f64)((x - s->x_aperta)
        / HARENA_SEMITAE_MODULUS)) * HARENA_SEMITAE_MODULUS;
    s->x_finis   = s->x_clausa + HARENA_SEMITAE_APERTURA + s->versio;
}


/* ==================================================
 * Motus
 * ================================================== */

vacuum
harena_semitae_corpus_gradi (
         constans HarenaSemitae* s,
            HarenaSemitaeCorpus* k,
                            f32  x,
    constans HarenaSemitaeMotus* motus)
{
    f32 apertura = s ? harena_semitarum_apertura(s, x) : 0.0f;
    f32 distans;

    si (apertura <= 0.0f)
    {
        k->semita  = ZEPHYRUM;
        k->latus   = 0.0f;
    }
    alioquin si (   motus->latus && motus->latus != k->latus_prior
                 && apertura > 0.5f && !harena_semitae_divisae(s, x))
    {
        k->semita += motus->latus;
        k->semita = k->semita > I ? I : k->semita
            < -I ? -I : k->semita;
    }
    k->latus_prior  = motus->latus;
    distans         = (f32)k->semita - k->latus;
    k->latus        = _absolutum(distans) <= LATERIS_GRADUS
        ? (f32)k->semita : k->latus + (distans > 0.0f ? LATERIS_GRADUS
        : -LATERIS_GRADUS);
    k->z            = k->latus * HARENA_SEMITAE_LATITUDO * apertura;

    k->demissus -= k->demissus > ZEPHYRUM ? I : ZEPHYRUM;
    si (s && motus->demittit)
    {
        si (!k->demittit_prior)
        {
            k->demissus = DEMISSIO;
        }
        /* dum tenetur */
        k->demissus = k->demissus < II ? II : k->demissus;
    }
    k->demittit_prior = motus->demittit;
}

i32
harena_semitas_tangere (
          constans HarenaSemitae* s,
    constans HarenaSemitaeCorpus* corpus,
                             f32  x,
                             f32  y,
                             b32  severum)
{
    f32 imum   = y - s->y;
    f32 summum = imum + (corpus->demissus ? CORPORIS_DEMISSUM
        : CORPORIS_ALTUM);
    f32 altum = severum ? MARGO_ALTITUDINIS : 0.0f;
    f32 margo = severum ? MARGO_VIAE : 0.0f;
    f32 latus = TACTUS_LATUS + (severum ? MARGO_LATERIS : 0.0f);
    i32 k;

    per (k = ZEPHYRUM; k < s->impedimentorum; k++)
    {
        constans HarenaImpedimentum* i = &s->impedimenta[k];
                                f32  dimidium;
                                b32  altitudine;

        commutatio (i->genus)
        {
            casus HARENA_IMPEDIMENTUM_TRABS:
                dimidium    = TRABIS_DIMIDIUM;
                altitudine  = summum > HARENA_SEMITAE_TRABIS_IMUM
                    - altum
                    && imum < HARENA_SEMITAE_TRABIS_SUMMUM;
                frange;
            casus HARENA_IMPEDIMENTUM_PLAUSTRUM:
                dimidium    = HARENA_SEMITAE_PLAUSTRI_DIMIDIUM;
                altitudine  = imum < HARENA_SEMITAE_PLAUSTRI_ALTITUDO;
                frange;
            casus HARENA_IMPEDIMENTUM_SAXUM:
            casus HARENA_IMPEDIMENTORUM:
            ordinarius:
                dimidium    = SAXI_DIMIDIUM;
                altitudine  = imum < HARENA_SEMITAE_SAXI_ALTITUDO
                    + altum;
                frange;
        }
        si (   altitudine
            && _absolutum(i->x - x) < CORPORIS_DIMIDIUM + dimidium
                + margo
            && _absolutum((f32)i->semita * HARENA_SEMITAE_LATITUDO
                - corpus->z) < latus)
        {
            redde k;
        }
    }
    redde HARENA_SEMITAE_NULLUM;
}

b32
harena_semitae_corpus_cadere (
    constans HarenaSemitae* s,
       HarenaSemitaeCorpus* k,
                       f32  x,
                       b32  in_ferro,
                       b32  severum)
{
    s32 sub = k->latus > 0.5f ? I : k->latus < -0.5f ? -I : ZEPHYRUM;
    b32 labens = k->latus != (f32)k->semita;

    si (severum)
    {
        redde in_ferro && harena_semitam_deesse(s, sub, x,
            HIATUS_MARGO);
    }
    si (!in_ferro || !harena_semitam_deesse(s, k->semita, x, 0.0f))
    {
        k->suspensus = ZEPHYRUM;
        redde FALSUM;
    }
    k->suspensus += labens ? ZEPHYRUM : I;
    redde k->suspensus > HIATUS_GRADUS;
}

/* quid contra impedimentum @genus agendum sit */
interior vacuum
_agere (
          HarenaSemitaeMotus* m,
             HarenaOrdoActio  actio,
                         f32  d,
                         f32  velocitas,
                         b32  in_ferro)
{
    m->saltus = actio == HARENA_ORDO_SALIENDUM && in_ferro && d > 0.0f
        && d < velocitas * ANTE_SALTUM;
    m->demittit = actio == HARENA_ORDO_SUBEUNDUM
        && d < velocitas * ANTE_DEMISSIONEM;
}

HarenaSemitaeMotus
harena_semitarum_automaton (
          constans HarenaSemitae* s,
    constans HarenaSemitaeCorpus* corpus,
                             f32  x,
                             f32  velocitas,
                             b32  in_ferro)
{
    HarenaSemitaeMotus m;
                   i32 k;

    memset(&m, ZEPHYRUM, magnitudo(m));
    si (harena_semitae_divisae(s, x))
    {
        per (k = ZEPHYRUM; k < s->impedimentorum; k++)
        {
            constans HarenaImpedimentum* i = &s->impedimenta[k];

            si (   i->semita == corpus->semita && i->x - x
                > -(TRABIS_DIMIDIUM + CORPORIS_DIMIDIUM + MARGO_VIAE)
                && i->x < s->divisio.x_finis)
            {
                _agere(&m, i->genus == HARENA_IMPEDIMENTUM_TRABS
                    ? HARENA_ORDO_SUBEUNDUM : HARENA_ORDO_SALIENDUM,
                    i->x - x, velocitas, in_ferro);
                frange;
            }
        }
        redde m;
    }
    per (k = ZEPHYRUM; k < s->ordinum; k++)
    {
        constans HarenaOrdo* o = &s->ordines[k];
                        f32  d = o->x - x;
                        s32  semita = o->eligendum ? s->optio
                            : o->semita;

        /* ordo etiamnunc iuxta carrum: semita non mutanda */
        si (d < -(HARENA_SEMITAE_PLAUSTRI_DIMIDIUM + CORPORIS_DIMIDIUM
            + MARGO_VIAE))
        {
            perge;
        }
        si (semita != corpus->semita && !corpus->latus_prior)
        {
            m.latus = semita > corpus->semita ? I : -I;
        }
        _agere(&m, o->actio, d, velocitas, in_ferro);
        frange;
    }
    redde m;
}
