/* harena_carrus_campus.c - vide harena_carrus_campus.h */

#include "harena_carrus_campus.h"
#include "pugna.h"
#include "sors.h"
#include <math.h>
#include <string.h>

/* motus: saltus brevissimus circa 1.5 altus et 0.5 secundas longus; post
 * 20 gradus 2.7 et 0.85; bulla usque ad finem tenta 4.4 et 1.2.
 * Vis celeriter ad TRACTUM_VIS minuitur, inde bulla carrum fere aequaliter
 * tollit: altitudo tempori respondet */
#define SALTUS_VIS       11.0f
#define TRACTUM_VIS      5.0f
#define GRAVITAS_LEVIS   22.0f
#define GRAVITAS_TRACTUS 3.0f
#define GRAVITAS         44.0f
#define CASUS_MAXIMUS    30.0f
#define PETITIO          VII            /* gradus */
/* post finem ferri: medium carri iam transiit, rotae posteriores
 * post IV gradus, corpus totum post VI vel VII. Ergo saltus licet dum
 * oculus carrum adhuc in ferro putat, et paulo ultra */
#define MORA             IX
#define FERRI_TACTUS     0.6f
#define PROFUNDUM        8.0f           /* infra ferrum: cecidit */
#define SURSUM_TARDAT    0.28f          /* pars celeritatis per clivum */
#define DEORSUM_CITAT    0.32f
#define CELERITAS_MINIMA 0.72f
#define CELERITAS_SUMMA  1.35f
#define ACCELERATIO      14.0f          /* per secundam, deorsum */
#define RETARDATIO       6.0f           /* post clivum aut descensum */

/* corpus cum lusore */
#define CORPORIS_DIMIDIUM 0.7f
#define CORPORIS_ALTITUDO 1.9f

/* probatio severa */
#define MARGO            0.5f
#define MARGO_LATERIS    0.25f
#define MARGO_ALTITUDINIS 0.12f

#define SERIES_VIAE      0x43415252
#define DIFFICULTAS_SUMMA XII
#define OPTIONES         VII
#define VOLATUS_MAXIMUS  180u           /* gradus */
#define CURSUS_MAXIMUS   150u           /* donec impetus evanescat */
#define VELOCITAS_EADEM  0.15f
#define SEMITARUM_CELERITAS 1.25f       /* via triplex citat */
#define CORDA_SALTUUM     III
#define CORDIS_ANTE       60.0f    /* ab initio: nondum */
#define CORDIS_ALTITUDO   1.2f     /* saltus humilior non sufficit */
#define SEMITARUM_TENENDI X             /* et saltus ibi humiles */
#define SEMITAE_PER      III            /* sectio quarta, septima */
#define SEMITARUM_FERRUM 24.0f          /* tractus breves pinguntur */
#define GLANDES_SALTUUM  24u            /* reliquae viae triplicis */
#define NULLUM           0xFFFFFFFFu
#define SALTUS_GLANDIUM  VIII           /* tot saltus glandes habent */
#define GLANDES_PER      III
#define COLLIS_PARTES    VIII
#define MONTES_PER       III            /* sectio secunda, quinta ... */

hic_manens constans i32 TENENDI[OPTIONES] = { III, VII, XII, XX, XXVIII,
    XXXVI, HARENA_CARRUS_TENENDI_SUMMUM };


/* ==================================================
 * Motus
 * ================================================== */

b32
harena_carrus_libra (
    constans HarenaCarrusCampus* c,
                            f32  x,
                            f32  margo,
                            i32* tractus,
                            f32* y)
{
    constans HarenaCarrusTractus* t;

    dum (*tractus + I < c->tractuum && c->tractus[*tractus].x_finis < x)
    {
        (*tractus)++;
    }
    t = &c->tractus[*tractus];
    si (   x < t->x_initii + (t->liber_initio ? margo : 0.0f)
        || x > t->x_finis - (t->liber_fine ? margo : 0.0f))
    {
        redde FALSUM;
    }
    *y = t->y_initii + (t->y_finis - t->y_initii) * (x - t->x_initii)
        / (t->x_finis - t->x_initii);
    redde VERUM;
}

constans HarenaSemitae*
harena_carrus_semitae (
    constans HarenaCarrusCampus* c,
                            f32  x)
{
    i32 k;

    per (k = ZEPHYRUM; k < c->semitarum; k++)
    {
        si (x >= c->semitae[k].x_initii && x < c->semitae[k].x_finis)
        {
            redde &c->semitae[k];
        }
    }
    redde NIHIL;
}

interior f32
_clivus_tractus (
    constans HarenaCarrusTractus* t)
{
    redde (t->y_finis - t->y_initii) / (t->x_finis - t->x_initii);
}

f32
harena_carrus_velocitas (
    constans HarenaCarrusCampus* c,
                            f32  x,
                            i32* tractus)
{
    constans HarenaSemitae* semitae;
                       f32  clivus;
                       f32  pars;

    dum (*tractus + I < c->tractuum && c->tractus[*tractus].x_finis < x)
    {
        (*tractus)++;
    }
    clivus  = _clivus_tractus(&c->tractus[*tractus]);
    pars    = 1.0f - clivus * (clivus > 0.0f ? SURSUM_TARDAT
        : DEORSUM_CITAT);
    pars     = pars < CELERITAS_MINIMA ? CELERITAS_MINIMA : pars;
    pars     = pars > CELERITAS_SUMMA ? CELERITAS_SUMMA : pars;
    semitae  = harena_carrus_semitae(c, x);
    si (semitae && x < semitae->x_clausa)
    {
        pars = SEMITARUM_CELERITAS * harena_semitarum_impetus(semitae,
            x);
    }
    redde c->celeritas * pars;
}

b32
harena_carrus_corpus_ponere (
    constans HarenaCarrusCampus* c,
                            f32  x,
             HarenaCarrusCorpus* corpus)
{
    memset(corpus, ZEPHYRUM, magnitudo(*corpus));
    corpus->x         = x;
    corpus->in_ferro  = harena_carrus_libra(c, x, 0.0f,
        &corpus->tractus, &corpus->y);
    corpus->libra = corpus->y;
    corpus->velocitas = harena_carrus_velocitas(c, x, &corpus->tractus);
    corpus->clivi_vy  = corpus->velocitas
        * _clivus_tractus(&c->tractus[corpus->tractus]);
    redde corpus->in_ferro;
}

/* index obicis quem corpus tangit, aut NULLUM */
interior i32
_obicem_tangere (
    constans HarenaCarrusCampus* c,
             HarenaCarrusCorpus* corpus,
                            b32  severum)
{
    f32 latus = severum ? MARGO_LATERIS : 0.0f;
    f32 altum = severum ? MARGO_ALTITUDINIS : 0.0f;
    i32 k;

    dum (   corpus->obex_primus < c->obicum
         && c->obices[corpus->obex_primus].x + 3.0f < corpus->x)
    {
        corpus->obex_primus++;
    }
    per (k = corpus->obex_primus; k < c->obicum; k++)
    {
        constans HarenaCarrusObex* o = &c->obices[k];
                              f32  d = o->x - corpus->x;

        si (d > 3.0f)
        {
            frange;
        }
        d = d < 0.0f ? -d : d;
        si (d > CORPORIS_DIMIDIUM + o->latitudo * 0.5f + latus)
        {
            perge;
        }
        si (o->genus == HARENA_OBEX_SAXUM
            ? corpus->y < o->y + o->altitudo + altum
            && corpus->y + CORPORIS_ALTITUDO > o->y
            : corpus->y + CORPORIS_ALTITUDO > o->y - altum)
        {
            redde k;
        }
    }
    redde NULLUM;
}

/* in ferro: paulatim ad celeritatem loci */
interior f32
_velocitas_proxima (
    constans HarenaCarrusCampus* c,
                            f32  x,
                            f32  velocitas,
                            i32* tractus)
{
    f32 petita = harena_carrus_velocitas(c, x, tractus);

    si (velocitas < petita)
    {
        velocitas += ACCELERATIO * PUGNA_DT;
        redde velocitas > petita ? petita : velocitas;
    }
    velocitas -= RETARDATIO * PUGNA_DT;
    redde velocitas < petita ? petita : velocitas;
}

/* volatus per gradum unum; @velocitas: progressus ad hunc locum */
interior vacuum
_volatum_gradi (
    constans HarenaCarrusCampus* c,
             HarenaCarrusCorpus* k,
                            b32  saltus,
                            f32  margo,
                            f32  velocitas,
                            i32* vexilla)
{
    constans HarenaCarrusTractus* t;
                             f32  relativa = k->vy - k->clivi_vy;
                             f32  casus_vy = (k->clivi_vy < 0.0f
                                 ? k->clivi_vy : 0.0f) - CASUS_MAXIMUS;
                            f32 imum;
                            f32 y;
                            b32 ferrum;

    k->levat = k->levat && saltus && relativa > 0.0f
        && k->tenti < (harena_carrus_semitae(c, k->x)
        ? SEMITARUM_TENENDI : HARENA_CARRUS_TENENDI_SUMMUM);
    k->vy  -= (k->levat ? (relativa > TRACTUM_VIS ? GRAVITAS_LEVIS
        : GRAVITAS_TRACTUS) : GRAVITAS) * PUGNA_DT;
    k->vy   = k->vy < casus_vy ? casus_vy : k->vy;
    k->y    += k->vy * PUGNA_DT;
    ferrum  = harena_carrus_libra(c, k->x, margo, &k->tractus, &y);
    t       = &c->tractus[k->tractus];
    /* descendit qui ad ferrum ipsum appropinquat, quod et ipsum clivo
     * suo surgit aut cadit */
    si (   ferrum && k->vy <= velocitas * _clivus_tractus(t)
        && k->y <= y && k->y > y - FERRI_TACTUS)
    {
        k->y         = y;
        k->libra     = y;
        k->clivi_vy  = velocitas * _clivus_tractus(t);
        k->vy        = 0.0f;
        k->in_ferro  = VERUM;
        *vexilla     |= HARENA_CARRUS_DESCENDIT;
        redde;
    }
    /* imum: ferrum relictum aut quod sub carro (aut ante eum) est */
    imum = ferrum ? y : t->y_initii;
    imum = imum < k->libra ? imum : k->libra;
    si (k->y < imum - PROFUNDUM)
    {
        *vexilla |= HARENA_CARRUS_CECIDIT;
    }
}

i32
harena_carrus_corpus_gradi (
    constans HarenaCarrusCampus* c,
             HarenaCarrusCorpus* k,
                            b32  saltus,
                            b32  severum,
                            f32  impetus)
{
    f32 margo    = severum ? MARGO : 0.0f;
    i32 vexilla  = ZEPHYRUM;
    f32 velocitas;
    f32 y;

    si (k->in_ferro)
    {
        k->velocitas = _velocitas_proxima(c, k->x, k->velocitas,
            &k->tractus);
    }
    velocitas  = k->velocitas * impetus;
    k->x       += velocitas * PUGNA_DT;
    si (saltus && !k->saltus_prior)
    {
        k->petitio = PETITIO;
    }
    alioquin si (k->petitio > ZEPHYRUM)
    {
        k->petitio--;
    }
    k->saltus_prior = saltus;
    si (k->in_ferro)
    {
        k->mora = MORA;
    }
    alioquin si (k->mora > ZEPHYRUM)
    {
        k->mora--;
    }
    k->tenti++;
    si (k->petitio > ZEPHYRUM && k->mora > ZEPHYRUM)
    {
        k->petitio  = ZEPHYRUM;
        k->mora     = ZEPHYRUM;
        k->tenti    = ZEPHYRUM;
        /* deorsum: motus clivi saltum non minuit, altitudo super locum
         * saltus ubique plena est. Sursum: manet, aliter ferrum surgens
         * carrum statim caperet */
        k->clivi_vy  = k->clivi_vy < 0.0f ? 0.0f : k->clivi_vy;
        k->vy        = SALTUS_VIS + k->clivi_vy;
        k->in_ferro  = FALSUM;
        k->levat     = VERUM;
        vexilla      |= HARENA_CARRUS_SALUIT;
    }
    si (k->in_ferro)
    {
        si (   harena_carrus_libra(c, k->x, margo, &k->tractus, &y)
            && y - k->y < FERRI_TACTUS && k->y - y < FERRI_TACTUS)
        {
            k->y      = y;
            k->libra  = y;
            k->clivi_vy  = velocitas
                * _clivus_tractus(&c->tractus[k->tractus]);
        }
        alioquin
        {
            k->in_ferro  = FALSUM;
            k->levat     = FALSUM;
            k->vy        = k->clivi_vy;
        }
    }
    si (!k->in_ferro)
    {
        _volatum_gradi(c, k, saltus, margo, velocitas, &vexilla);
    }
    k->obex = _obicem_tangere(c, k, severum);
    si (k->obex != NULLUM)
    {
        vexilla |= HARENA_CARRUS_OFFENDIT;
    }
    redde vexilla;
}

b32
harena_carrus_corporis_automaton (
    constans HarenaCarrusCampus* c,
    constans HarenaCarrusCorpus* corpus)
{
    f32 passus = corpus->velocitas * PUGNA_DT;
    i32 k;

    si (!corpus->in_ferro && !corpus->levat)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < c->saltuum; k++)
    {
        constans HarenaCarrusSaltus* s = &c->saltus[k];

        si (corpus->in_ferro)
        {
            /* gradus proximus hunc locum attingit */
            si (   s->x >= corpus->x - passus * 0.5f
                && s->x < corpus->x + passus * 0.5f)
            {
                redde VERUM;
            }
            perge;
        }
        /* saltus ex quo volat: ultimus ante eum locum */
        si (   s->x <= corpus->x && (k + I == c->saltuum
            || c->saltus[k + I].x > corpus->x))
        {
            redde corpus->tenti + I < s->tenendi;
        }
    }
    redde FALSUM;
}


/* ==================================================
 * Generatio
 * ================================================== */

nomen structura {
    HarenaCarrusCampus* c;
                  Sors  sors;
                   f32  x;
                   f32  y;
                   b32  lacuna;          /* ante tractum proximum */
                   i32  difficultas;
} Structor;

nomen enumeratio {
    PARS_LACUNA = ZEPHYRUM,
    PARS_SAXUM,
    PARS_LACUNA_SURSUM,
    PARS_LACUNA_DEORSUM,
    PARS_CLIVUS,
    PARS_INSULAE,
    PARS_SPECUS,              /* saxum sub stalactite */
    PARS_GRADUS_ALTUS,        /* bulla diu tenenda: alte ... */
    PARS_LACUNA_LONGA,        /* ... aut longe */
    PARTES_VIAE
} ParsViae;

/* partes sectionis montanae */
nomen enumeratio {
    MONS_SOLUS = ZEPHYRUM,    /* ascensus, vertex, lapsus */
    MONS_FRACTUS,             /* e vertice in viam inferiorem volat */
    MONS_VALLIS,              /* lapsus in saxum, ascensus */
    MONS_LAPSUS_LACUNA,       /* lapsus, tum lacuna lata */
    MONTIUM_GENERA
} MonsGenus;

/* ad quartas unitatis: numeri in omni machina iidem */
interior f32
_quartae (
    f32 v)
{
    redde (f32)floor((f64)(v * 4.0f + 0.5f)) * 0.25f;
}

/* via quam carrus his secundis conficit */
interior f32
_via_temporis (
    constans Structor* s,
                  f32  secundae)
{
    redde _quartae(secundae * s->c->celeritas);
}

/* @imum .. @summum, difficultate crescens, parte fortuita */
interior f32
_gradatim (
    Structor* s,
         f32  imum,
         f32  summum)
{
    f32 d = (f32)s->difficultas / (f32)DIFFICULTAS_SUMMA;

    d = d * 0.6f + (f32)sors_intra(&s->sors, V) * 0.1f;
    redde imum + (summum - imum) * d;
}

interior vacuum
_ferrum (
    Structor* s,
         f32  longitudo,
         f32  ascensus)
{
    HarenaCarrusTractus* t;

    si (s->c->tractuum >= HARENA_CARRUS_TRACTUS)
    {
        s->c->plenus = VERUM;
        redde;
    }
    t                = &s->c->tractus[s->c->tractuum++];
    t->x_initii      = s->x;
    t->y_initii      = s->y;
    s->x             += longitudo;
    s->y             += ascensus;
    t->x_finis       = s->x;
    t->y_finis       = s->y;
    t->liber_initio  = s->lacuna;
    t->liber_fine    = FALSUM;
    s->lacuna        = FALSUM;
}

interior vacuum
_lacuna (
    Structor* s,
         f32  latitudo,
         f32  ascensus)
{
    s->c->tractus[s->c->tractuum - I].liber_fine  = VERUM;
    s->x                                          += latitudo;
    s->y                                          += ascensus;
    s->lacuna                                     = VERUM;
}

interior vacuum
_obex (
           Structor* s,
    HarenaObexGenus  genus,
                f32  x,
                f32  y,
                f32  latitudo,
                f32  altitudo)
{
    HarenaCarrusObex* o;

    si (s->c->obicum >= HARENA_CARRUS_OBICES)
    {
        s->c->plenus = VERUM;
        redde;
    }
    o            = &s->c->obices[s->c->obicum++];
    o->genus     = genus;
    o->x         = x;
    o->y         = y;
    o->latitudo  = latitudo;
    o->altitudo  = altitudo;
}

/* clivus lenis in initio et in fine, in medio @ascensus * 1.5 /
 * @longitudo */
interior vacuum
_collis (
    Structor* s,
         f32  longitudo,
         f32  ascensus)
{
    f32 prior = 0.0f;
    i32 k;

    per (k = I; k <= COLLIS_PARTES; k++)
    {
        f32 t = (f32)k / (f32)COLLIS_PARTES;
        f32 y = _quartae(ascensus * t * t * (3.0f - 2.0f * t) * 4.0f)
            * 0.25f;

        _ferrum(s, longitudo / (f32)COLLIS_PARTES, y - prior);
        prior = y;
    }
}

/* spatium in quo lusor proximum videt et parat */
interior vacuum
_quies (
    Structor* s)
{
    _ferrum(s, _via_temporis(s, _gradatim(s, 0.8f, 0.55f)), 0.0f);
}

interior vacuum
_partem_struere (
    Structor* s,
    ParsViae  pars)
{
    i32 k;
    i32 n;
    f32 x;

    commutatio (pars)
    {
        casus PARS_SAXUM:
        casus PARS_SPECUS:
            x = s->x + _via_temporis(s, 0.4f);
            _obex(s, HARENA_OBEX_SAXUM, x, s->y, 0.75f, 0.75f);
            si (pars == PARS_SPECUS)
            {
                _obex(s, HARENA_OBEX_STALACTITES, x, s->y + 4.25f, 1.5f,
                    0.0f);
            }
            _ferrum(s, _via_temporis(s, 0.8f), 0.0f);
            frange;
        casus PARS_LACUNA_SURSUM:
            _lacuna(s, _via_temporis(s, _gradatim(s, 0.3f, 0.42f)),
                1.0f + (f32)sors_intra(&s->sors, III) * 0.25f);
            frange;
        casus PARS_LACUNA_DEORSUM:
            _lacuna(s, _via_temporis(s, _gradatim(s, 0.4f, 0.62f)),
                -1.5f - (f32)sors_intra(&s->sors, IV) * 0.25f);
            frange;
        casus PARS_CLIVUS:
            x = 1.5f + (f32)sors_intra(&s->sors, IV) * 0.5f;
            si (s->y > 4.0f || (s->y > -4.0f && sors_casu(&s->sors, I,
                II)))
            {
                x = -x;
            }
            _ferrum(s, _via_temporis(s, 0.7f), x);
            frange;
        casus PARS_INSULAE:
            n = II + sors_intra(&s->sors, II);
            per (k = ZEPHYRUM; k < n; k++)
            {
                _lacuna(s, _via_temporis(s, _gradatim(s, 0.32f, 0.45f)),
                    (f32)sors_inter(&s->sors, -II, II) * 0.25f);
                _ferrum(s, _via_temporis(s, _gradatim(s, 0.75f, 0.6f)),
                    0.0f);
            }
            _lacuna(s, _via_temporis(s, 0.35f), 0.0f);
            frange;
        casus PARS_GRADUS_ALTUS:
            _lacuna(s, _via_temporis(s, 0.45f), 2.75f
                + (f32)sors_intra(&s->sors, III) * 0.25f);
            _ferrum(s, _via_temporis(s, 0.5f), 0.0f);
            frange;
        casus PARS_LACUNA_LONGA:
            _lacuna(s, _via_temporis(s, _gradatim(s, 0.66f, 0.8f)),
                0.0f);
            _ferrum(s, _via_temporis(s, 0.3f), 0.0f);
            frange;
        casus PARS_LACUNA:
        casus PARTES_VIAE:
        ordinarius:
            _lacuna(s, _via_temporis(s, _gradatim(s, 0.34f, 0.56f)),
                0.0f);
            frange;
    }
}

interior ParsViae
_partem_eligere (
    Structor* s,
    ParsViae  prior)
{
    ParsViae pars;

    fac
    {
        pars = (ParsViae)sors_intra(&s->sors, PARTES_VIAE);
    } dum (pars == prior
        || (pars == PARS_LACUNA_SURSUM && s->y > 5.0f)
        || (pars == PARS_GRADUS_ALTUS && s->y > 4.0f)
        || (pars == PARS_LACUNA_DEORSUM && s->y < -5.0f)
        || (pars == PARS_SPECUS && s->difficultas < III));
    redde pars;
}

/* longitudo collis: summus clivus circa @clivus */
interior f32
_longitudo_collis (
    f32 altitudo,
    f32 clivus)
{
    redde _quartae(altitudo * 1.5f / clivus);
}

/* montes duo aut tres, in fine ad libram initii */
interior vacuum
_montes_struere (
    Structor* s)
{
          f32 libra    = s->y;
    MonsGenus prior    = MONTIUM_GENERA;
          i32 numerus  = II + sors_intra(&s->sors, II);
          i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        MonsGenus genus;
              f32 altum = _gradatim(s, 7.0f, 11.0f)
                  + (f32)sors_intra(&s->sors, V) * 0.5f;
              f32 imum  = altum + (f32)sors_intra(&s->sors, V) * 0.5f;

        fac
        {
            genus = (MonsGenus)sors_intra(&s->sors, MONTIUM_GENERA);
        } dum (genus == prior || (k == ZEPHYRUM && genus
            == MONS_VALLIS));
        prior = genus;
        si (genus == MONS_VALLIS)
        {
            _collis(s, _longitudo_collis(altum, 1.1f), -altum);
            _ferrum(s, _via_temporis(s, 0.55f), 0.0f);
            _obex(s, HARENA_OBEX_SAXUM, s->x, s->y, 0.75f, 0.75f);
            _ferrum(s, _via_temporis(s, 0.6f), 0.0f);
            _collis(s, _longitudo_collis(altum, 0.85f), altum);
            _quies(s);
            perge;
        }
        _collis(s, _longitudo_collis(altum, 0.85f), altum);
        _ferrum(s, _via_temporis(s, 0.6f), 0.0f);
        si (genus == MONS_FRACTUS)
        {
            _lacuna(s, _via_temporis(s, _gradatim(s, 0.6f, 0.85f)),
                -3.0f);
            _ferrum(s, _via_temporis(s, 0.8f), 0.0f);
            imum -= 3.0f;
        }
        _collis(s, _longitudo_collis(imum, 1.2f), -imum);
        _quies(s);
        si (genus == MONS_LAPSUS_LACUNA)
        {
            _lacuna(s, _via_temporis(s, _gradatim(s, 0.45f, 0.65f)),
                0.0f);
            _quies(s);
        }
    }
    si (s->y < libra - 3.0f)
    {
        _collis(s, _longitudo_collis(libra - s->y, 0.7f), libra - s->y);
        _quies(s);
    }
}

/* post lucernam: plana et a principio et in fine */
interior vacuum
_semitas_struere (
    Structor* s)
{
    HarenaSemitae* semitae = &s->c->semitae[s->c->semitarum];

    harena_semitas_generare(&s->sors, s->x, s->y, s->c->celeritas
        * SEMITARUM_CELERITAS, s->difficultas, s->c->semitarum
        == ZEPHYRUM, semitae);
    s->c->semitarum++;
    /* tractus ibi secatur ubi semitae discedunt et ubi coierunt: inter
     * haec pictura ferra sua flexa habet */
    _ferrum(s, semitae->x_aperta - HARENA_SEMITAE_APERTURA - s->x,
        0.0f);
    dum (s->x < semitae->x_clausa + HARENA_SEMITAE_APERTURA)
    {
        f32 restat = semitae->x_clausa + HARENA_SEMITAE_APERTURA - s->x;

        _ferrum(s, restat < SEMITARUM_FERRUM * 1.5f ? restat
            : SEMITARUM_FERRUM, 0.0f);
    }
    _ferrum(s, semitae->x_finis - s->x, 0.0f);
    _quies(s);
}

vacuum
harena_carrus_campum_generare (
                   i64  semen,
                   s32  profunditas,
                   i32  varietas,
    HarenaCarrusCampus* c)
{
    Structor s;
    ParsViae pars = PARTES_VIAE;
         i32 imum = profunditas
             > ZEPHYRUM ? (i32)profunditas : ZEPHYRUM;
         i32 sectiones;
         i32 j;
         i32 k;

    memset(c, ZEPHYRUM, magnitudo(*c));
    memset(&s, ZEPHYRUM, magnitudo(s));
    s.c = c;
    s.difficultas = imum
        > DIFFICULTAS_SUMMA ? DIFFICULTAS_SUMMA : imum;
    sors_seminare(&s.sors, semen, ((i64)SERIES_VIAE << XXXII)
        ^ ((i64)imum << VIII) ^ (i64)varietas);
    c->celeritas  = 8.5f + (f32)(s.difficultas / II) * 0.375f;
    sectiones     = V + s.difficultas / IV;
    /* ante initium via longa, ne finis eius videatur */
    s.x = -30.0f;
    _ferrum(&s, 30.0f, 0.0f);
    per (j = ZEPHYRUM; j < sectiones; j++)
    {
        i32 partes = V + sors_intra(&s.sors, II);

        c->stationes[c->stationum].x = s.x + 4.0f;
        c->stationes[c->stationum].y = s.y;
        c->stationum++;
        _ferrum(&s, 6.0f, 0.0f);
        _quies(&s);
        si (j % MONTES_PER == I)
        {
            _montes_struere(&s);
            perge;
        }
        si (   j > ZEPHYRUM && j % SEMITAE_PER == ZEPHYRUM
            && j + I < sectiones
            && c->semitarum < HARENA_CARRUS_SEMITAE)
        {
            _semitas_struere(&s);
            perge;
        }
        per (k = ZEPHYRUM; k < partes; k++)
        {
            /* primae duae docent: lacuna, tum saxum */
            pars = j == ZEPHYRUM && k < II ? (ParsViae)k
                : _partem_eligere(&s, pars);
            _partem_struere(&s, pars);
            _quies(&s);
        }
    }
    c->finis_x = s.x + 4.0f;
    _ferrum(&s, 44.0f, 0.0f);
}


/* ==================================================
 * Probatio
 *
 * CURSUS COMMUNIS: carrus qui numquam salit; gradus n locum et
 * celeritatem dat (nodus). Qui salit alia celeritate descendit: tum
 * volvitur donec celeritas eadem fiat ac in cursu communi, et ibi in
 * nodum proximum redit. Periculum interim attactum reicit saltum (severe:
 * interim salire liceret). Ergo satis est a fine retro notare unde
 * perveniatur; ludus ipse postea viam scriptam agit (_viam_agere).
 * ================================================== */

nomen structura {
    f32 x;
    f32 velocitas;
    b32 in_ferro;             /* et sine obice */
    b32 bonus;                /* hinc finis attingitur */
    i32 exitus[OPTIONES];     /* nodus ubi cursus communis repetitur
                               * aut NULLUM */
} Nodus;

/* a descensu volvitur; redde nodum in quo cursus communis repetitur */
interior i32
_cursum_repetere (
    constans HarenaCarrusCampus* c,
             HarenaCarrusCorpus* k,
                 constans Nodus* nodi,
                            i32  numerus,
                            i32  m)
{
    i32 n;

    per (n = ZEPHYRUM; n < CURSUS_MAXIMUS; n++)
    {
        f32 differentia;
        i32 vexilla;

        dum (m + I < numerus && nodi[m + I].x <= k->x)
        {
            m++;
        }
        si (m + I >= numerus)
        {
            redde NULLUM;
        }
        differentia = k->velocitas - nodi[m].velocitas;
        si (   differentia < VELOCITAS_EADEM
            && differentia > -VELOCITAS_EADEM)
        {
            redde k->x - nodi[m].x > nodi[m + I].x - k->x ? m + I : m;
        }
        vexilla = harena_carrus_corpus_gradi(c, k, FALSUM, VERUM, 1.0f);
        si (!k->in_ferro || (vexilla & HARENA_CARRUS_OFFENDIT))
        {
            redde NULLUM;
        }
    }
    redde NULLUM;
}

/* a nodo @m salit; redde nodum ubi cursus communis repetitur */
interior i32
_volare (
    constans HarenaCarrusCampus* c,
    constans HarenaCarrusCorpus* ab,
                 constans Nodus* nodi,
                            i32  numerus,
                            i32  m,
                            i32  tenendi)
{
    HarenaCarrusCorpus k = *ab;
                   i32 n;

    per (n = ZEPHYRUM; n < VOLATUS_MAXIMUS; n++)
    {
        i32 vexilla = harena_carrus_corpus_gradi(c, &k, n < tenendi,
            VERUM, 1.0f);

        si (vexilla & (HARENA_CARRUS_CECIDIT | HARENA_CARRUS_OFFENDIT))
        {
            redde NULLUM;
        }
        si (vexilla & HARENA_CARRUS_DESCENDIT)
        {
            redde _cursum_repetere(c, &k, nodi, numerus, m);
        }
    }
    redde NULLUM;
}

/* nodi ab @x ad @finis; redde numerum, ZEPHYRUM: memoria deest */
interior i32
_nodos_struere (
    constans HarenaCarrusCampus* c,
                            f32  x,
                            f32  finis,
                        Piscina* piscina,
                          Nodus** exitus)
{
                   f32 passus  = c->celeritas * PUGNA_DT;
                   i32 numerus = (i32)((finis - x) / (passus
                       * CELERITAS_MINIMA)) + VOLATUS_MAXIMUS + II;
                 Nodus* nodi   = (Nodus*)piscina_allocare_ordinatum(
                     piscina, numerus * magnitudo(Nodus), VIII);
    HarenaCarrusCorpus* corpora = (HarenaCarrusCorpus*)
        piscina_allocare_ordinatum(piscina, numerus
        * magnitudo(HarenaCarrusCorpus), VIII);
                   i32 tractus  = ZEPHYRUM;
                   i32 obex     = ZEPHYRUM;
                   f32 velocitas = harena_carrus_velocitas(c, x,
                       &tractus);
                   i32 k;
                   i32 n;

    si (!nodi || !corpora)
    {
        redde ZEPHYRUM;
    }
    per (n = ZEPHYRUM; n < numerus; n++)
    {
        HarenaCarrusCorpus* p = &corpora[n];

        memset(p, ZEPHYRUM, magnitudo(*p));
        p->x            = x;
        p->tractus      = tractus;
        p->obex_primus  = obex;
        p->in_ferro     = harena_carrus_libra(c, x, MARGO, &p->tractus,
            &p->y);
        p->velocitas      = velocitas;
        p->clivi_vy       = velocitas
            * _clivus_tractus(&c->tractus[p->tractus]);
        p->libra           = p->y;
        nodi[n].x          = x;
        nodi[n].velocitas  = velocitas;
        nodi[n].in_ferro  = p->in_ferro
            && _obicem_tangere(c, p, VERUM) == NULLUM;
        nodi[n].bonus  = nodi[n].in_ferro && x >= finis;
        tractus        = p->tractus;
        obex           = p->obex_primus;
        velocitas      = _velocitas_proxima(c, x, velocitas, &tractus);
        x              += velocitas * PUGNA_DT;
        /* ultra finem satis viae ad volatum ultimum */
        si (x > finis + (f32)VOLATUS_MAXIMUS * passus)
        {
            numerus = n + I;
        }
    }
    per (n = numerus; n-- > ZEPHYRUM;)
    {
        per (k = ZEPHYRUM; k < OPTIONES; k++)
        {
            nodi[n].exitus[k] = NULLUM;
        }
        si (!nodi[n].in_ferro || nodi[n].bonus)
        {
            perge;
        }
        nodi[n].bonus = n + I < numerus && nodi[n + I].bonus;
        per (k = ZEPHYRUM; k < OPTIONES; k++)
        {
            i32 exitus_saltus = _volare(c, &corpora[n], nodi, numerus,
                n, TENENDI[k]);

            si (   exitus_saltus != NULLUM && exitus_saltus > n
                && nodi[exitus_saltus].bonus)
            {
                nodi[n].exitus[k]  = exitus_saltus;
                nodi[n].bonus      = VERUM;
            }
        }
    }
    *exitus = nodi;
    redde numerus;
}

/* periculum proximum post @x: finis ferri aut saxum. FALSUM: nullum */
interior b32
_periculum (
    constans HarenaCarrusCampus* c,
                            f32  x,
                            f32* locus)
{
    b32 inventum = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < c->tractuum; k++)
    {
        si (c->tractus[k].liber_fine && c->tractus[k].x_finis > x)
        {
            *locus    = c->tractus[k].x_finis;
            inventum  = VERUM;
            frange;
        }
    }
    per (k = ZEPHYRUM; k < c->obicum; k++)
    {
        constans HarenaCarrusObex* o = &c->obices[k];

        si (o->genus == HARENA_OBEX_SAXUM && o->x > x)
        {
            si (!inventum || o->x < *locus)
            {
                *locus = o->x;
            }
            redde VERUM;
        }
    }
    redde inventum;
}

/* optiones bonae gradus huius quae ultra @locus ferunt; redde numerum,
 * @media: earum media */
interior i32
_optiones (
    constans Nodus* nodi,
               i32  n,
               f32  locus,
               i32* media)
{
    i32 bonae[OPTIONES];
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < OPTIONES; k++)
    {
        si (   nodi[n].exitus[k] != NULLUM
            && nodi[nodi[n].exitus[k]].x > locus)
        {
            bonae[numerus++] = k;
        }
    }
    si (numerus > ZEPHYRUM)
    {
        *media = bonae[numerus / II];
    }
    redde numerus;
}

/* ante periculum quodque in media fenestra salit */
interior b32
_viam_scribere (
    HarenaCarrusCampus* c,
        constans Nodus* nodi)
{
    i32 n      = ZEPHYRUM;
    f32 locus  = 0.0f;

    c->saltuum   = ZEPHYRUM;
    c->fenestra  = NULLUM;
    dum (_periculum(c, nodi[n].x, &locus) && locus < c->finis_x)
    {
        i32 apti   = ZEPHYRUM;
        i32 media  = ZEPHYRUM;
        i32 quot   = ZEPHYRUM;
        i32 k;

        per (k = n; nodi[k].in_ferro && nodi[k].x < locus; k++)
        {
            apti += _optiones(nodi, k, locus, &media) > ZEPHYRUM
                ? I : ZEPHYRUM;
        }
        si (   apti < HARENA_CARRUS_FENESTRA
            || c->saltuum >= HARENA_CARRUS_SALTUS)
        {
            redde FALSUM;
        }
        c->fenestra = apti < c->fenestra ? apti : c->fenestra;
        per (k = n; ; k++)
        {
            si (_optiones(nodi, k, locus, &media) > ZEPHYRUM)
            {
                quot++;
                si (quot > apti / II)
                {
                    frange;
                }
            }
        }
        c->saltus[c->saltuum].x        = nodi[k].x;
        c->saltus[c->saltuum].tenendi  = TENENDI[media];
        c->saltuum++;
        n = nodi[k].exitus[media];
    }
    redde VERUM;
}

/* ludus ipse, regulis solitis, cum via scripta */
interior b32
_viam_agere (
    constans HarenaCarrusCampus* c,
                            f32  x)
{
     HarenaCarrusCorpus corpus;
    HarenaSemitaeCorpus latus;

    memset(&latus, ZEPHYRUM, magnitudo(latus));
    si (!harena_carrus_corpus_ponere(c, x, &corpus))
    {
        redde FALSUM;
    }
    dum (corpus.x < c->finis_x)
    {
        constans HarenaSemitae* s = harena_carrus_semitae(c, corpus.x);
            HarenaSemitaeMotus  m;
                           i32  vexilla;

        memset(&m, ZEPHYRUM, magnitudo(m));
        m.saltus = harena_carrus_corporis_automaton(c, &corpus);
        si (s)
        {
            m = harena_semitarum_automaton(s, &latus, corpus.x,
                corpus.velocitas, corpus.in_ferro);
        }
        vexilla = harena_carrus_corpus_gradi(c, &corpus, m.saltus,
            FALSUM, 1.0f);
        harena_semitae_corpus_gradi(s, &latus, corpus.x, &m);
        si (   (vexilla & (HARENA_CARRUS_CECIDIT
            | HARENA_CARRUS_OFFENDIT))
            || (s && (harena_semitas_tangere(s, &latus, corpus.x,
            corpus.y, VERUM) != HARENA_SEMITAE_NULLUM
            || harena_semitae_corpus_cadere(s, &latus, corpus.x,
            corpus.in_ferro, VERUM))))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* ubi semitae dividuntur, per unamquamque transiri potest */
interior b32
_vias_agere (
    HarenaCarrusCampus* c,
                   f32  x)
{
    s32 optiones[HARENA_CARRUS_SEMITAE];
    b32 bene = VERUM;
    s32 optio;
    i32 k;

    per (k = ZEPHYRUM; k < c->semitarum; k++)
    {
        optiones[k] = c->semitae[k].optio;
    }
    per (optio = -I; optio <= I && bene; optio++)
    {
        per (k = ZEPHYRUM; k < c->semitarum; k++)
        {
            c->semitae[k].optio = optio;
        }
        bene = _viam_agere(c, x);
        si (c->semitarum == ZEPHYRUM)
        {
            frange;
        }
    }
    per (k = ZEPHYRUM; k < c->semitarum; k++)
    {
        c->semitae[k].optio = optiones[k];
    }
    redde bene;
}

/* locus in summo cuiusque saltus viae probatae: tertia quaque via
 * parte altissimus */
interior vacuum
_corda_ponere (
    HarenaCarrusCampus* c)
{
    HarenaCarrusCorpus corpus;
     HarenaCarrusLocus summi[CORDA_SALTUUM];
                   f32 altitudines[CORDA_SALTUUM];
                   f32 ferrum = 0.0f;
                   f32 initium;
                   i32 k;

    c->cordium = ZEPHYRUM;
    memset(altitudines, ZEPHYRUM, magnitudo(altitudines));
    memset(summi, ZEPHYRUM, magnitudo(summi));
    (vacuum)harena_carrus_corpus_ponere(c, c->stationes[ZEPHYRUM].x,
        &corpus);
    initium = corpus.x;
    dum (corpus.x < c->finis_x)
    {
        f32 pars = (corpus.x - initium) / (c->finis_x - initium)
            * (f32)CORDA_SALTUUM;

        (vacuum)harena_carrus_corpus_gradi(c, &corpus,
            harena_carrus_corporis_automaton(c, &corpus), FALSUM, 1.0f);
        ferrum  = corpus.in_ferro ? corpus.y : ferrum;
        k       = pars > 0.0f ? (i32)pars : ZEPHYRUM;
        si (   !corpus.in_ferro && k < CORDA_SALTUUM
            && corpus.x > initium + CORDIS_ANTE
            && !harena_carrus_semitae(c, corpus.x)
            && corpus.y - ferrum > altitudines[k])
        {
            altitudines[k]  = corpus.y - ferrum;
            summi[k].x      = corpus.x;
            summi[k].y      = corpus.y + 1.2f;
        }
    }
    per (k = ZEPHYRUM; k < CORDA_SALTUUM; k++)
    {
        si (altitudines[k] > CORDIS_ALTITUDO)
        {
            c->corda[c->cordium++] = summi[k];
        }
    }
    per (k = ZEPHYRUM; k < c->semitarum; k++)
    {
        constans HarenaSemitae* s        = &c->semitae[k];
        constans HarenaDivisio* d        = &s->divisio;
                           f32  ultimum  = 0.0f;
                           s32  semita   = ZEPHYRUM;
                           i32  j;

        per (j = ZEPHYRUM; j < s->impedimentorum; j++)
        {
            constans HarenaImpedimentum* i = &s->impedimenta[j];

            si (   harena_semitae_divisae(s, i->x) && i->x > ultimum
                && d->gravitas[i->semita + I] == III)
            {
                ultimum  = i->x;
                semita   = i->semita;
            }
        }
        si (ultimum > 0.0f)
        {
            c->corda[c->cordium].x = (ultimum + d->x_finis) * 0.5f;
            c->corda[c->cordium].y = s->y + 1.2f;
            c->corda[c->cordium].z  = (f32)semita
                * HARENA_SEMITAE_LATITUDO;
            c->cordium++;
        }
    }
}

interior b32
_iuxta_cor (
    constans HarenaCarrusCampus* c,
                            f32  x)
{
    i32 k;

    per (k = ZEPHYRUM; k < c->cordium; k++)
    {
        f32 d = c->corda[k].x - x;

        si (d < 1.2f && d > -1.2f)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* glandes arcum saltus sequuntur: quo saliendum sit monstrant */
interior vacuum
_glandes_spargere (
    HarenaCarrusCampus* c)
{
    HarenaCarrusCorpus corpus;
                   i32 saltus  = ZEPHYRUM;
                   b32 prior   = VERUM;

    c->glandium = ZEPHYRUM;
    (vacuum)harena_carrus_corpus_ponere(c, c->stationes[ZEPHYRUM].x,
        &corpus);
    dum (corpus.x < c->finis_x && c->saltuum > ZEPHYRUM)
    {
        i32 vexilla = harena_carrus_corpus_gradi(c, &corpus,
            harena_carrus_corporis_automaton(c, &corpus), FALSUM, 1.0f);

        si (vexilla & HARENA_CARRUS_SALUIT)
        {
            /* tot saltus, aequaliter per viam */
            prior = saltus * SALTUS_GLANDIUM % c->saltuum
                >= SALTUS_GLANDIUM;
            saltus++;
        }
        si (   !prior && !corpus.in_ferro
            && corpus.tenti % IX == IV
            && corpus.tenti < IX * GLANDES_PER && !_iuxta_cor(c,
                corpus.x)
            && c->glandium < GLANDES_SALTUUM)
        {
            c->glandes[c->glandium].x = corpus.x;
            c->glandes[c->glandium].y = corpus.y + 1.0f;
            c->glandes[c->glandium].z = 0.0f;
            c->glandium++;
        }
    }
    per (saltus = ZEPHYRUM; saltus < c->semitarum; saltus++)
    {
        constans HarenaSemitae* s = &c->semitae[saltus];
                           i32  k;

        per (k = ZEPHYRUM; k < s->glandium
            && c->glandium < HARENA_CARRUS_GLANDES; k++)
        {
            c->glandes[c->glandium].x = s->glandes[k].x;
            c->glandes[c->glandium].y = s->y + s->glandes[k].y;
            c->glandes[c->glandium].z = s->glandes[k].z;
            c->glandium++;
        }
    }
}

b32
harena_carrus_campum_probare (
    HarenaCarrusCampus* c,
               Piscina* piscina)
{
    i32 j;
    i32 k;

    si (c->plenus)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < c->stationum; j++)
    {
        per (k = ZEPHYRUM; k < II; k++)
        {
            PiscinaNotatio nota   = piscina_notare(piscina);
                       f32 finis  = j ? c->stationes[j].x + I
                           : c->finis_x;
                     Nodus* nodi  = NIHIL;
                       b32  bonus;

            /* ab lucerna: usque ad proximam, inde alia probatio */
            si (j)
            {
                finis = j + I < c->stationum ? c->stationes[j + I].x
                    : c->finis_x;
            }
            bonus = _nodos_struere(c, c->stationes[j].x
                - (f32)k * HARENA_CARRUS_INTERVALLUM, finis, piscina,
                &nodi) > ZEPHYRUM && nodi[ZEPHYRUM].bonus;
            si (bonus && !j && !k)
            {
                bonus = _viam_scribere(c, nodi);
            }
            piscina_reficere(piscina, nota);
            si (   !bonus || !_vias_agere(c, c->stationes[j].x
                - (f32)k * HARENA_CARRUS_INTERVALLUM))
            {
                redde FALSUM;
            }
        }
    }
    _corda_ponere(c);
    _glandes_spargere(c);
    redde VERUM;
}
