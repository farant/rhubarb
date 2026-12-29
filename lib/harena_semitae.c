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
#define ORDINES_MINIMI    XIII
#define GLANDES_PER       III
#define GLANDIUM_ORDINES  III      /* ordo tertius quisque eas habet */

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
 * Generatio
 * ================================================== */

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
    f32 d        = (f32)difficultas / DIFFICULTAS_SUMMA;
    i32 numerus  = ORDINES_MINIMI + difficultas / II;
    s32 semita   = ZEPHYRUM;
    i32 n;

    memset(s, ZEPHYRUM, magnitudo(*s));
    d            = d > 1.0f ? 1.0f : d;
    numerus      = numerus > HARENA_SEMITAE_ORDINES
        ? HARENA_SEMITAE_ORDINES : numerus;
    s->x_initii  = x;
    s->y         = y;
    s->versio    = _quartae(TEMPUS_VERSIONIS * celeritas);
    s->x_aperta  = x + _quartae(TEMPUS_APERTURAE * celeritas);
    x            = s->x_aperta + _quartae(HARENA_SEMITAE_QUIES
        * celeritas);
    per (n = ZEPHYRUM; n < numerus; n++)
    {
        HarenaOrdo* o = &s->ordines[s->ordinum++];

        semita     = docet && n < III
            ? _ordinem_docere(s, n, x, &o->actio)
            : _ordinem_struere(s, sors, x, semita, &o->actio);
        o->x       = x;
        o->semita  = semita;
        si (n % GLANDIUM_ORDINES == I)
        {
            _glandes_ponere(s, o);
        }
        x += _quartae(celeritas * (INTERVALLUM_LENE + (INTERVALLUM_ACRE
            - INTERVALLUM_LENE) * d + (f32)sors_intra(sors, IV) * 0.06f
            + (docet && n < III ? 0.5f : 0.0f)));
    }
    x            = s->ordines[s->ordinum - I].x + TEMPUS_POST
        * celeritas;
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
                 && apertura > 0.5f)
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
    per (k = ZEPHYRUM; k < s->ordinum; k++)
    {
        constans HarenaOrdo* o = &s->ordines[k];
                        f32  d = o->x - x;

        /* ordo etiamnunc iuxta carrum: semita non mutanda */
        si (d < -(HARENA_SEMITAE_PLAUSTRI_DIMIDIUM + CORPORIS_DIMIDIUM
            + MARGO_VIAE))
        {
            perge;
        }
        si (o->semita != corpus->semita && !corpus->latus_prior)
        {
            m.latus = o->semita > corpus->semita ? I : -I;
        }
        m.saltus = o->actio == HARENA_ORDO_SALIENDUM && in_ferro
            && d > 0.0f && d < velocitas * ANTE_SALTUM;
        m.demittit = o->actio == HARENA_ORDO_SUBEUNDUM
            && d < velocitas * ANTE_DEMISSIONEM;
        frange;
    }
    redde m;
}
