/* harena_bellum.c - vide harena_bellum.h */

#include "harena_bellum.h"
#include "commilito_sermones.h"
#include <math.h>
#include <string.h>

#define PRIMUM           VII      /* IV et X voraginis sunt */
#define GIGANTIS         III
#define MURI_ALTUM       30.0f
#define ASCENDI_POTEST   1.6f     /* altius: non solum sed murus */
#define TURRIS_LATUS     1.1f
#define TURRIS_ALTUM     1.7f
#define REPAGULI_LATUS   0.5f
#define PROPE            0.1f
#define EXCITAT          2.6f
#define SCALAE_LATUS     1.4f
#define SCALAE_X         33.2f
#define TUTUM_ADVENAE    2.0f
#define TUTUM_REDITUS    2.5f
#define LEVATIO          1.5f
#define LEVATIO_PROPE    1.5f
#define VITA_LEVATI      II
#define SIGNI_VITA       XL
#define SIGNI_ALLICIT    9.0f
#define TURBAE_PRIMAE    XXX
#define TURBAE_PARS      0.72f    /* castra initio vacua */
#define DONI_SORS        0.05f    /* turres multos necant */
#define LIMAX_CELERIOR   1.6f
#define ICTUS_PROPE      2.1f
#define AUTOMATON_PETIT  5.0f
#define ALTI_SERIES      83u
#define ALTI_MORA        0.6f     /* inter globos turbae */
#define ALTI_SUMMA       70u      /* vivae; signum tranquillum XLIV */
#define DUORUM_MORA      1.1f     /* lusores duo sine commilitone */
#define DUORUM_SUMMA     36u
#define LAPIDEI_VITA_DUORUM  XII
#define TRUCIS_VITA_DUORUM   XV
#define DUCIS_MOLES      0.8f
#define LAPIDEI_VITA     XXII     /* pars gigantis aulae */
#define TRUCIS_VITA      XXVIII
#define DUX_LUSOREM      12.0f    /* commilito tanto longior videtur:
                                   * duces lusorem petunt */
#define DUCIS_PRIMI_MORA 2.0f
#define DUCIS_MORA       7.0f     /* post ducem missum */
#define DUCIS_SOLI_MORA  2.0f     /* campus ducibus vacuus */
#define DUCIS_VICTI_MORA 0.4f     /* duce victo; deinde rugit, venit */
#define DUCIS_TECTUM     9.0f     /* nondum visus laedi nequit, tamdiu */
#define DUCIS_VARIETAS   5.0f     /* ne semper via proxima veniat */
#define DUCIS_PROPE      9.0f     /* numquam propius nascitur */
#define VIAE_GRADUS      0.5f
/* quid oculus ludi videat (tools/harena.c, harena_mores.c): altitudo
 * mundi visa, angulus, inclinatio. Paulo latius quam vere */
#define VISUS_ALTUM      11.6f
#define VISUS_TANGENS    0.14054f   /* tan(8 gradus) */
#define VISUS_SINUS      0.57358f   /* inclinatio 35 gradus */
#define VISUS_COSINUS    0.81915f
#define VISUS_LATIOR     1.9f       /* latitudo / altitudo */
#define VISUS_MARGO      1.2f       /* oculus lusorem tarde sequitur */
#define VISUS_INTUS      2.2f       /* totus in schirmo */
#define VISUS_RECEDIT_AB 7.0f       /* duo distantes */
#define VISUS_RECEDIT    0.05f
#define BINI_POST        II       /* tot victis bini veniunt */
#define DUX_VIDET        11.0f
#define DUX_AMITTIT      17.0f
#define DUX_AUDITUR      18.0f
#define DUCIS_PRAEVISIO  4.0f
#define CADAVERIS_TEMPUS 1.6f
#define SCAENAE_LONGE    7.5f     /* unde commilito accurrit */
#define SCAENAE_IUXTA    1.9f
#define SCAENAE_TUTUM    1.0f     /* post scaenam */
#define SCAENAE_MORA     XVIII    /* gradus antequam accurrat */
#define SCAENAE_SUMMA    CC       /* gradus: tum loquitur ubicumque */


/* ==================================================
 * Terra
 * ================================================== */

interior CollisioCapsa*
_capsam_addere (
    HarenaBellum* b,
             f32  x,
             f32  y,
             f32  z,
             f32  longitudo,
             f32  altitudo,
             f32  latitudo)
{
    CollisioCapsa* c = &b->capsae[b->capsarum < HARENA_BELLI_CAPSAE
        ? b->capsarum++ : HARENA_BELLI_CAPSAE - I];

    c->id                    = b->capsarum;
    c->genus                 = COLLISIO_SOLIDA;
    c->minimum[COLLISIO_X]   = x - longitudo * 0.5f;
    c->minimum[COLLISIO_Y]   = y;
    c->minimum[COLLISIO_Z]   = z - latitudo * 0.5f;
    c->maximum[COLLISIO_X]   = x + longitudo * 0.5f;
    c->maximum[COLLISIO_Y]   = y + altitudo;
    c->maximum[COLLISIO_Z]   = z + latitudo * 0.5f;
    redde c;
}

interior vacuum
_capsas_struere (
    HarenaBellum* b)
{
    f32 longum  = 2.0f * HARENA_BELLI_LONGUM;
    f32 latum   = 2.0f * HARENA_BELLI_LATUM;
    i32 k;

    b->capsarum = ZEPHYRUM;
    (vacuum)_capsam_addere(b, 0.0f, -2.0f, 0.0f, longum + 4.0f, 2.0f,
        latum + 4.0f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 signum = k ? 1.0f : -1.0f;

        (vacuum)_capsam_addere(b, signum * (HARENA_BELLI_LONGUM + 1.0f),
            0.0f, 0.0f, 2.0f, MURI_ALTUM, latum + 4.0f);
        (vacuum)_capsam_addere(b, 0.0f, 0.0f, signum
            * (HARENA_BELLI_LATUM + 1.0f), longum + 4.0f, MURI_ALTUM,
            2.0f);
    }
    per (k = ZEPHYRUM; k < HARENA_BELLI_RUPES; k++)
    {
        (vacuum)_capsam_addere(b, b->campus.rupes[k].x, 0.0f,
            b->campus.rupes[k].z, (f32)HARENA_RUPIS_LONGA * 0.25f,
            (f32)HARENA_RUPIS_ALTA * 0.25f, (f32)HARENA_RUPIS_LATA
            * 0.25f);
    }
    per (k = ZEPHYRUM; k < b->campus.turrium; k++)
    {
        constans HarenaBellumTurris* t = &b->campus.turres[k];

        (vacuum)_capsam_addere(b, t->x, t->y, t->z, TURRIS_LATUS,
            TURRIS_ALTUM, TURRIS_LATUS);
    }
    (vacuum)_capsam_addere(b, 0.0f, 0.0f, 0.0f, 2.0f
        * HARENA_SIGNI_RADIUS, 3.0f, 2.0f * HARENA_SIGNI_RADIUS);
    b->repaguli_capsa = b->capsarum;
    (vacuum)_capsam_addere(b, HARENA_BELLI_REPAGULUM, 0.0f, 0.0f,
        REPAGULI_LATUS, MURI_ALTUM, latum + 4.0f);
}

/* PugnaTerra.movere: solae capsae circa viam corporis. Repagulum
 * lusores (et quae iaciuntur) sistit, turbam non sistit */
interior b32
_terra_movere (
    vacuum* contextus,
       b32  athleta,
       f32* x,
       f32* y,
       f32* z,
       f32  radius,
       f32  altitudo,
       f32  motus_x,
       f32  motus_y,
       f32  motus_z)
{
    constans HarenaBellum* b = (constans HarenaBellum*)contextus;
            CollisioCapsa  prope[HARENA_BELLI_CAPSAE];
           CollisioCorpus  corpus;
         CollisioEffectus  effectus;
                      f32  motus[COLLISIO_AXES];
                      i32  numerus = ZEPHYRUM;
                      i32  axis;
                      i32  k;

    corpus.minimum[COLLISIO_X]  = *x - radius;
    corpus.minimum[COLLISIO_Y]  = *y;
    corpus.minimum[COLLISIO_Z]  = *z - radius;
    corpus.mensura[COLLISIO_X]  = radius * 2.0f;
    corpus.mensura[COLLISIO_Y]  = altitudo;
    corpus.mensura[COLLISIO_Z]  = radius * 2.0f;
    corpus.compressum           = FALSUM;
    motus[COLLISIO_X]           = motus_x;
    motus[COLLISIO_Y]           = motus_y;
    motus[COLLISIO_Z]           = motus_z;
    per (k = ZEPHYRUM; k < b->capsarum; k++)
    {
        constans CollisioCapsa* c       = &b->capsae[k];
                           b32  tangit  = k != b->repaguli_capsa
                               || (athleta && !b->patet);

        per (axis = ZEPHYRUM; tangit && axis < COLLISIO_AXES; axis++)
        {
            f32 m = motus[axis];
            f32 a = corpus.minimum[axis] + (m < 0.0f ? m : 0.0f);
            f32 f = corpus.minimum[axis] + corpus.mensura[axis]
                + (m > 0.0f ? m : 0.0f);

            tangit = f + PROPE > c->minimum[axis]
                && a - PROPE < c->maximum[axis];
        }
        si (tangit)
        {
            prope[numerus++] = *c;
        }
    }
    collisio_movere(&corpus, prope, numerus, motus, FALSUM, &effectus);
    *x = corpus.minimum[COLLISIO_X] + radius;
    *y = corpus.minimum[COLLISIO_Y];
    *z = corpus.minimum[COLLISIO_Z] + radius;
    redde effectus.retro[COLLISIO_Y] != COLLISIO_NULLA;
}

interior b32
_terra_solum (
    vacuum* contextus,
       f32  x,
       f32  z,
       f32* y)
{
    constans HarenaBellum* b       = (constans HarenaBellum*)contextus;
                      f32  summum  = 0.0f;
                      i32  k;

    per (k = ZEPHYRUM; k < b->capsarum; k++)
    {
        constans CollisioCapsa* c = &b->capsae[k];

        si (   c->maximum[COLLISIO_Y] > summum
            && c->maximum[COLLISIO_Y] < ASCENDI_POTEST
            && x >= c->minimum[COLLISIO_X]
            && x <= c->maximum[COLLISIO_X]
            && z >= c->minimum[COLLISIO_Z]
            && z <= c->maximum[COLLISIO_Z])
        {
            summum = c->maximum[COLLISIO_Y];
        }
    }
    *y = summum;
    redde VERUM;
}

/* status copiari potest: index ad se ipsum quoque gradu ponitur */
interior vacuum
_terram_iungere (
    HarenaBellum* b,
           Pugna* p)
{
    b->terra.contextus  = b;
    b->terra.movere     = _terra_movere;
    b->terra.solum      = _terra_solum;
    p->terra            = &b->terra;
}


/* ==================================================
 * Initium
 * ================================================== */

b32
harena_bellum_solum_est (
    s32 per_sola,
    s32 profunditas)
{
    redde per_sola > ZEPHYRUM && profunditas >= PRIMUM
        && (profunditas - PRIMUM) % per_sola == ZEPHYRUM
        && profunditas % GIGANTIS != ZEPHYRUM;
}

/* altius: plures, celerius */
interior CatervaMores
_mores_catervae (
    s32 profunditas)
{
    CatervaMores m      = caterva_mores_ordinarii();
             s32 altum  = profunditas > PRIMUM ? profunditas - PRIMUM
                 : ZEPHYRUM;

    altum     = altum > XV ? XV : altum;
    m.mora    -= 0.03f * (f32)altum;
    m.summa   += (i32)altum / III;
    redde m;
}

interior PugnaMores
_mores_belli (
    constans PugnaMores* mores)
{
    PugnaMores m = *mores;

    m.doni_sors        = m.doni_sors < DONI_SORS ? m.doni_sors
        : DONI_SORS;
    m.spora_timida     = FALSUM;
    m.limax_celeritas  *= LIMAX_CELERIOR;
    redde m;
}

interior vacuum
_athletam_ponere (
                  Pugna* p,
    constans PugnaMores* mores,
                    i32  index,
                    f32  x,
                    f32  tutum)
{
    PugnaAthleta* a = &p->athletae[index];

    pugna_athletam_erigere(p, mores, index, tutum);
    a->x       = x;
    a->y       = 0.0f;
    a->z       = index ? 1.4f : p->athletarum > I ? -1.4f : 0.0f;
    a->vx      = 0.0f;
    a->vy      = 0.0f;
    a->vz      = 0.0f;
    a->ante_x  = 1.0f;
    a->ante_z  = 0.0f;
    a->solum   = 0.0f;
}

vacuum
harena_bellum_incipere (
           HarenaBellum* b,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i64  semen,
                    s32  profunditas)
{
    PugnaMores belli  = _mores_belli(mores);
           i32 athletarum  = pugna->athletarum;
           s32 vita[PUGNA_ATHLETAE];
           i64 suum = semen * XXXI + (i64)(i32)profunditas;
           i32 k;

    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        vita[k] = pugna->athletae[k].vita;
    }
    memset(b, ZEPHYRUM, magnitudo(*b));
    b->profunditas  = profunditas;
    b->catervae     = _mores_catervae(profunditas);
    b->turrium      = turres_mores_ordinarii();
    harena_bellum_campum_generare(semen, profunditas, &b->campus);
    _capsas_struere(b);
    b->facies.solum.profunditas  = profunditas;
    b->facies.semen              = semen;
    b->facies.cubiculum          = HARENA_HYPOGEUM_NULLUM;
    b->facies.cubiculum_socii    = HARENA_HYPOGEUM_NULLUM;
    _terram_iungere(b, pugna);
    pugna_in_terra_incipere(pugna, &belli, &b->terra, athletarum, suum);
    per (k = ZEPHYRUM; k < athletarum; k++)
    {
        _athletam_ponere(pugna, &belli, k, HARENA_BELLI_INITIUM,
            TUTUM_ADVENAE);
        pugna->athletae[k].vita = vita[k] < I ? I
            : vita[k] > mores->vita ? mores->vita : vita[k];
    }
    turres_incipere(&b->turres);
    per (k = ZEPHYRUM; k < b->campus.turrium; k++)
    {
        constans HarenaBellumTurris* t = &b->campus.turres[k];

        (vacuum)turrim_addere(&b->turres, t->genus, t->vigil, t->x,
            t->y, t->z);
    }
    propositum_incipere(&b->signum, 0.0f, 0.0f, HARENA_BELLI_AREA,
        HARENA_BELLI_SECUNDAE, SIGNI_VITA);
    caterva_incipere(&b->caterva, suum);
    b->caterva.escae_radius  = HARENA_SIGNI_RADIUS + 0.4f;
    b->caterva.escae_visus   = SIGNI_ALLICIT;
    caterva_implere(&b->caterva, &b->catervae, b->campus.tramites,
        HARENA_BELLI_TRAMITES, pugna, &belli, TURBAE_PRIMAE,
        TURBAE_PARS);
}


/* ==================================================
 * Bellum altum
 * ================================================== */


interior GigasMores
_mores_ducis (
    constans GigasMores* mores,
                    s32  vita)
{
    GigasMores m;

    gigas_mores_augere(mores, DUCIS_MOLES, &m);
    m.vita = vita;
    redde m;
}

vacuum
harena_bellum_altum_facere (
           HarenaBellum* b,
    constans GigasMores* lapidei,
    constans GigasMores* truces)
{
    b->altum          = VERUM;
    b->truces_licent  = truces != NIHIL;
    b->ducum_mores[GIGAS_LAPIDEUS] = _mores_ducis(lapidei,
        LAPIDEI_VITA);
    si (truces)
    {
        b->ducum_mores[GIGAS_TRUX] = _mores_ducis(truces, TRUCIS_VITA);
    }
    b->ducis_mora     = DUCIS_PRIMI_MORA;
    b->catervae.mora  = ALTI_MORA;
    b->catervae.summa = ALTI_SUMMA;
    sors_seminare(&b->sors, b->facies.semen * XXXI
        + (i64)(i32)b->profunditas, ALTI_SERIES);
}

constans GigasMores*
harena_bellum_ducis_mores (
    constans HarenaBellum* b,
                      i32  index)
{
    redde &b->ducum_mores[b->duces[index].genus];
}

interior vacuum
_commilitonem_ponere (
           HarenaBellum* b,
                  Pugna* p,
    constans PugnaMores* mores)
{
    b->commilito.adest = VERUM;
    b->commilito.iacet = 0.0f;
    harena_bellum_socium_ponere(b, p, mores, VERUM);
    b->commilito.tempus = 0.0f;
}

vacuum
harena_bellum_commilitonem_vocare (
           HarenaBellum* b,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i32  personarum,
                    i32  vetita)
{
    commilito_incipere(&b->commilito, b->facies.semen * XXXI
        + (i64)(i32)b->profunditas, personarum, vetita,
        COMMILITO_PUNCTA);
    b->commilitonem_habet  = VERUM;
    b->commilito.adest     = FALSUM;
    si (pugna->athletarum < II)
    {
        _commilitonem_ponere(b, pugna, mores);
        pugna->athletae[I].z += SCAENAE_LONGE;
        scaena_sermonis_incipere(&b->scaena);
        commilito_sermones_addere(&b->scaena, &b->commilito,
            b->facies.semen + (i64)(i32)b->profunditas);
    }
}

b32
harena_bellum_scaena_agitur (
    constans HarenaBellum* b)
{
    redde b->commilito.adest && scaena_sermonis_agitur(&b->scaena);
}

vacuum
harena_bellum_scaenam_gradi (
           HarenaBellum* b,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    b32  pergit,
                    b32  omittit)
{
       PugnaMores belli    = _mores_belli(mores);
     PugnaAthleta* primus  = &pugna->athletae[ZEPHYRUM];
     PugnaAthleta* socius  = &pugna->athletae[I];
    PugnaVoluntas voluntates[PUGNA_ATHLETAE];
              b32 adsunt[PUGNA_CREATURAE];
              f32 d_x;
              f32 d_z;
              f32 d;
              i32 k;

    d_x  = primus->x - socius->x;
    d_z  = primus->z - socius->z;
    d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    memset(voluntates, ZEPHYRUM, magnitudo(voluntates));
    si (   d > SCAENAE_IUXTA && b->scaena.gradus > SCAENAE_MORA
        && b->scaena.phasis == SCAENA_SERMONIS_INTRAT)
    {
        voluntates[I].x = d_x / d;
        voluntates[I].z = d_z / d;
    }
    alioquin si (d > SCAENAE_IUXTA + 0.2f
        && b->scaena.phasis != SCAENA_SERMONIS_INTRAT)
    {
        voluntates[I].x = d_x / d;     /* lusor praeproperus pressit */
        voluntates[I].z = d_z / d;
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        adsunt[k]                    = pugna->creaturae[k].adest;
        pugna->creaturae[k].adest    = FALSUM;
    }
    _terram_iungere(b, pugna);
    pugna_gradi(pugna, &belli, voluntates, PUGNA_DT);
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        pugna->creaturae[k].adest = adsunt[k];
    }
    pugna->exitus = PUGNA_PUGNATUR;
    primus->tutum  = 0.0f;             /* ne in scaena micent */
    socius->tutum  = 0.0f;
    si (d > 0.1f)
    {
        /* alter alterum spectat */
        primus->ante_x = -d_x / d;
        primus->ante_z = -d_z / d;
        socius->ante_x = d_x / d;
        socius->ante_z = d_z / d;
    }
    si (d <= SCAENAE_IUXTA || b->scaena.gradus > SCAENAE_SUMMA)
    {
        scaena_sermonis_incitare(&b->scaena);
    }
    scaena_sermonis_gradi(&b->scaena, pergit, omittit);
    b->lusor_x  = primus->x;
    b->lusor_z  = primus->z;
    si (!scaena_sermonis_agitur(&b->scaena))
    {
        /* bulla quae scaenam finivit nihil ferit */
        primus->tutum         = SCAENAE_TUTUM;
        socius->tutum         = SCAENAE_TUTUM;
        primus->prior_ictus   = VERUM;
        primus->prior_saltus  = VERUM;
        primus->prior_fuga    = VERUM;
        primus->ante_x        = 1.0f;
        primus->ante_z        = 0.0f;
    }
}

vacuum
harena_bellum_commilito_velle (
      HarenaBellum* b,
    constans Pugna* pugna,
     PugnaVoluntas* voluntas,
    IactusVoluntas* iactus)
{
    i32 k;

    commilito_velle(&b->commilito, pugna, I, ZEPHYRUM, voluntas,
        iactus);
    per (k = ZEPHYRUM; k < HARENA_BELLI_DUCES; k++)
    {
        PugnaVoluntas v;

        si (b->duces[k].adest && gigas_automaton_vitat(&b->duces[k],
            pugna, harena_bellum_ducis_mores(b, k), I, &v))
        {
            *voluntas = v;
            redde;
        }
    }
}

b32
harena_bellum_dux_auditur (
    constans HarenaBellum* b,
                      i32  index)
{
    redde b->duces[index].adest && b->ducum_spatia[index] < DUX_AUDITUR;
}

/* lapideus unus tantum simul: figura eius una est */
/* @margo: supra schirmum; negativa: corpus iam penitus intus */
interior b32
_extra_visum (
    constans HarenaBellum* b,
           constans Pugna* pugna,
                      f32  x,
                      f32  z,
                      f32  altitudo,
                      f32  margo)
{
    constans PugnaAthleta* a        = pugna->athletae;
                      b32  duo      = pugna->athletarum > I
                          && !b->commilito.adest;
                      f32  medium_x = a[ZEPHYRUM].x;
                      f32  medium_z = a[ZEPHYRUM].z;
                      f32  amplius  = 1.0f;
                      f32  dextra;
                      f32  sursum;
                      f32  altum;
                      f32  imum;
                      f32  summum;
                      f32  dimidium;

    si (duo)
    {
        f32 d_x = a[I].x - a[ZEPHYRUM].x;
        f32 d_z = a[I].z - a[ZEPHYRUM].z;
        f32 d   = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));

        medium_x  += d_x * 0.5f;
        medium_z  += d_z * 0.5f;
        amplius   += d > VISUS_RECEDIT_AB ? (d - VISUS_RECEDIT_AB)
            * VISUS_RECEDIT : 0.0f;
    }
    x       -= medium_x;
    z       -= medium_z;
    /* in schirmo: dextrorsum +x +z, sursum +x -z */
    dextra  = (x + z) * 0.70711f;
    sursum  = (x - z) * 0.70711f;
    dextra  = dextra < 0.0f ? -dextra : dextra;
    /* remotiora plus mundi ostendunt */
    altum      = VISUS_ALTUM * amplius * 0.5f;
    dimidium  = altum + sursum * VISUS_COSINUS * VISUS_TANGENS;
    imum       = sursum * VISUS_SINUS;
    summum     = imum + altitudo * VISUS_COSINUS;
    redde dextra > dimidium * VISUS_LATIOR + altitudo * 0.5f
            + margo
        || imum > dimidium + margo
        || summum < -dimidium - margo;
}

b32
harena_bellum_extra_visum (
    constans HarenaBellum* b,
           constans Pugna* pugna,
                      f32  x,
                      f32  z,
                      f32  altitudo)
{
    redde _extra_visum(b, pugna, x, z, altitudo, VISUS_MARGO);
}

/* unde dux novus intret: via quaeque a lusore adversus flumen legitur
 * donec schirmus finiatur; proxima fere eligitur, sed non @occupatus.
 * Si nusquam, caput viae */
interior i32
_introitum_ducis (
      HarenaBellum* b,
    constans Pugna* p,
               i32  occupatus,
               f32  altitudo,
               f32* x,
               f32* z)
{
    i32 electus = HARENA_BELLI_TRAMITES;
    f32 optimum = 1.0e6f;
    i32 k;

    per (k = ZEPHYRUM; k < HARENA_BELLI_TRAMITES; k++)
    {
        constans Trames* t     = &b->campus.tramites[k];
                    f32  iter  = trames_proximum(t, p->athletae[
                        ZEPHYRUM].x, p->athletae[ZEPHYRUM].z, NIHIL);
                    f32  favor = sors_f32(&b->sors) * DUCIS_VARIETAS;
                    f32  loci_x;
                    f32  loci_z;
                    f32  d;

        per (;;)
        {
            f32 d_x;
            f32 d_z;

            iter = iter < 1.0f ? 1.0f : iter;
            trames_locus(t, iter, 0.0f, &loci_x, &loci_z);
            d_x  = loci_x - p->athletae[ZEPHYRUM].x;
            d_z  = loci_z - p->athletae[ZEPHYRUM].z;
            d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
            si (iter <= 1.0f || (d > DUCIS_PROPE
                && harena_bellum_extra_visum(b, p, loci_x, loci_z,
                    altitudo)))
            {
                frange;
            }
            iter -= VIAE_GRADUS;
        }
        si (k != occupatus && d + favor < optimum)
        {
            optimum  = d + favor;
            electus  = k;
            *x       = loci_x;
            *z       = loci_z;
        }
    }
    redde electus;
}

interior GigasGenus
_genus_ducis (
    HarenaBellum* b)
{
    b32 trux = sors_f32(&b->sors) < 0.5f;
    i32 k;

    per (k = ZEPHYRUM; k < HARENA_BELLI_DUCES; k++)
    {
        trux = trux || (b->duces[k].adest
            && b->duces[k].genus == GIGAS_LAPIDEUS);
    }
    redde trux && b->truces_licent ? GIGAS_TRUX : GIGAS_LAPIDEUS;
}

interior vacuum
_ducem_mittere (
           HarenaBellum* b,
                  Pugna* p,
    constans PugnaMores* mores)
{
           i32 praesentes = ZEPHYRUM;
           i32 cadavera   = ZEPHYRUM;
           i32 locus      = HARENA_BELLI_DUCES;
           i32 occupatus  = HARENA_BELLI_TRAMITES;
           i32 trames;
    GigasGenus genus;
           f32 x;
           f32 z;
           i32 k;

    per (k = ZEPHYRUM; k < HARENA_BELLI_DUCES; k++)
    {
        si (b->duces[k].adest && b->duces[k].actus == GIGAS_MORITUR)
        {
            cadavera++;
        }
        alioquin si (b->duces[k].adest)
        {
            praesentes++;
            occupatus = b->ducum_tramites[k];
        }
        alioquin si (locus == HARENA_BELLI_DUCES)
        {
            locus = k;
        }
    }
    b->ducis_mora -= PUGNA_DT;
    si (praesentes == ZEPHYRUM && b->ducis_mora > DUCIS_SOLI_MORA)
    {
        b->ducis_mora = DUCIS_SOLI_MORA;
    }
    si (   b->missi >= HARENA_BELLI_VINCENDI || b->ducis_mora > 0.0f
        || locus == HARENA_BELLI_DUCES
        || praesentes >= (b->victi < BINI_POST ? I
        : HARENA_BELLI_DUCES))
    {
        redde;
    }
    genus   = _genus_ducis(b);
    si (praesentes + cadavera > ZEPHYRUM && !b->truces_licent)
    {
        redde;
    }
    trames  = _introitum_ducis(b, p, occupatus,
        b->ducum_mores[genus].altitudo, &x, &z);
    si (!gigas_ponere(&b->duces[locus], p, mores,
        &b->ducum_mores[genus], x, z, -1.0f, 0.0f))
    {
        redde;                         /* campus plenus: mox iterum */
    }
    gigas_fines_ponere(&b->duces[locus], -HARENA_BELLI_LONGUM,
        HARENA_BELLI_LONGUM, -HARENA_BELLI_LATUM, HARENA_BELLI_LATUM);
    /* statim surgit et rugit: lusor eum audit antequam videat */
    b->duces[locus].tempus    = GIGAS_DORMIT_TEMPUS;
    b->ducum_tramites[locus]  = trames;
    b->ducum_tecti[locus]     = DUCIS_TECTUM;
    b->cadavera[locus]        = 0.0f;
    b->ducis_mora             = DUCIS_MORA;
    b->missi++;
}

/* per tramitem donec athleta prope est; ultra repagulum, ubi lusor eum
 * attingere non potest, semper pergit */
interior vacuum
_ducem_ducere (
      HarenaBellum* b,
    constans Pugna* p,
             Gigas* g,
               i32  trames,
               f32* spatium)
{
    constans PugnaCreatura* c      = &p->creaturae[g->index];
           constans Trames* t      = &b->campus.tramites[trames];
                       f32  minima = 1.0e6f;
                       f32  iter;
                       i32  k;

    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        constans PugnaAthleta* a    = &p->athletae[k];
                          f32  d_x  = a->x - c->x;
                          f32  d_z  = a->z - c->z;
                          f32  d    = (f32)sqrt((f64)(d_x * d_x
                              + d_z * d_z));

        *spatium  = k ? *spatium : d;
        d         += k && b->commilito.adest ? DUX_LUSOREM : 0.0f;
        si (a->actus != PUGNA_IACET && d < minima)
        {
            minima = d;
            /* dum ducitur, proximum elegit; deinde gigas ipse mutat */
            g->petitus = g->ducitur ? k : g->petitus;
        }
    }
    iter        = trames_proximum(t, c->x, c->z, NIHIL);
    g->ducitur  = (!b->patet && c->x > HARENA_BELLI_REPAGULUM - 1.5f)
        || (minima > (g->ducitur ? DUX_VIDET : DUX_AMITTIT)
        && iter < trames_longitudo(t) - 1.0f);
    trames_locus(t, iter + DUCIS_PRAEVISIO, 0.0f, &g->dux_x,
        &g->dux_z);
}

/* lusores duo commilitonem non habent, cuius artes multum valent: turba
 * minor, duces sine augmento */
interior vacuum
_onus_aptare (
      HarenaBellum* b,
    constans Pugna* p)
{
    b32 soli = p->athletarum > I && !b->commilito.adest;
    i32 k;

    b->catervae.mora   = soli ? DUORUM_MORA : ALTI_MORA;
    b->catervae.summa  = soli ? DUORUM_SUMMA : ALTI_SUMMA;
    per (k = ZEPHYRUM; k < HARENA_BELLI_DUCES; k++)
    {
        si (b->duces[k].adest)
        {
            redde;             /* vita summa viventis non mutatur */
        }
    }
    b->ducum_mores[GIGAS_LAPIDEUS].vita = soli ? LAPIDEI_VITA_DUORUM
        : LAPIDEI_VITA;
    b->ducum_mores[GIGAS_TRUX].vita = soli ? TRUCIS_VITA_DUORUM
        : TRUCIS_VITA;
}

interior vacuum
_duces_curare (
           HarenaBellum* b,
                  Pugna* p,
    constans PugnaMores* mores)
{
    i32 k;

    b->victus = ZEPHYRUM;
    _onus_aptare(b, p);
    _ducem_mittere(b, p, mores);
    per (k = ZEPHYRUM; k < HARENA_BELLI_DUCES; k++)
    {
        Gigas* g        = &b->duces[k];
          b32  ceciderat = g->actus == GIGAS_MORITUR;

        si (!g->adest)
        {
            perge;
        }
        si (g->cecidit)
        {
            b->cadavera[k] += PUGNA_DT;
            si (b->cadavera[k] > CADAVERIS_TEMPUS)
            {
                gigas_tollere(g, p);
                perge;
            }
        }
        _ducem_ducere(b, p, g, b->ducum_tramites[k],
            &b->ducum_spatia[k]);
        gigas_curare(g, p, mores, &b->ducum_mores[g->genus], PUGNA_DT);
        si (b->ducum_tecti[k] > 0.0f)
        {
            /* ne turres et ignes eum necent antequam videatur */
            b->ducum_tecti[k] = !_extra_visum(b, p,
                p->creaturae[g->index].x, p->creaturae[g->index].z,
                b->ducum_mores[g->genus].altitudo, -VISUS_INTUS) ? 0.0f
                : b->ducum_tecti[k] - PUGNA_DT;
            g->vita = g->actus == GIGAS_MORITUR ? g->vita
                : g->vita_summa;
        }
        si (!ceciderat && g->actus == GIGAS_MORITUR)
        {
            b->victi++;
            b->victus      = k + I;
            b->ducis_mora  = b->ducis_mora > DUCIS_VICTI_MORA
                ? DUCIS_VICTI_MORA : b->ducis_mora;
        }
    }
    b->signum.eventus = PROPOSITUM_EVENTUS_NULLUS;
    si (   b->victi >= HARENA_BELLI_VINCENDI
        && b->signum.phasis != PROPOSITUM_PERACTUM)
    {
        b->signum.phasis   = PROPOSITUM_PERACTUM;
        b->signum.eventus  = PROPOSITUM_EVENTUS_PERACTUM;
    }
    b->patet         = b->signum.phasis == PROPOSITUM_PERACTUM;
    b->patet_tempus  += b->patet ? PUGNA_DT : 0.0f;
}


/* ==================================================
 * Gradus
 * ================================================== */

interior vacuum
_signum_curare (
      HarenaBellum* b,
    constans Pugna* p)
{
    b32 adest = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        constans PugnaAthleta* a = &p->athletae[k];

        adest = adest || (a->actus != PUGNA_IACET
            && propositum_intra(&b->signum, a->x, a->z));
    }
    per (k = ZEPHYRUM; k < b->caterva.eventuum; k++)
    {
        si (b->caterva.eventus[k].genus == CATERVA_EVENTUS_IMPINGIT)
        {
            propositum_ferire(&b->signum, I);
        }
    }
    propositum_gradi(&b->signum, adest, PUGNA_DT);
    b->caterva.esca  = b->signum.phasis == PROPOSITUM_DEFENDITUR;
    b->patet         = b->signum.phasis == PROPOSITUM_PERACTUM;
    b->patet_tempus  += b->patet ? PUGNA_DT : 0.0f;
}

interior vacuum
_levare (
           HarenaBellum* b,
                  Pugna* p,
    constans PugnaMores* mores)
{
    i32 iacens = p->athletae[ZEPHYRUM].actus == PUGNA_IACET ? ZEPHYRUM
        : I;
    constans PugnaAthleta* a    = &p->athletae[iacens];
    constans PugnaAthleta* c    = &p->athletae[I - iacens];
                      f32  d_x  = a->x - c->x;
                      f32  d_z  = a->z - c->z;

    si (   p->athletarum < II || a->actus != PUGNA_IACET
        || c->actus == PUGNA_IACET
        || d_x * d_x + d_z * d_z > LEVATIO_PROPE * LEVATIO_PROPE)
    {
        b->levatio = 0.0f;
        redde;
    }
    b->levatio += PUGNA_DT;
    si (b->levatio >= LEVATIO)
    {
        b->levatio = 0.0f;
        pugna_athletam_erigere(p, mores, iacens, TUTUM_REDITUS);
        p->athletae[iacens].vita = VITA_LEVATI;
    }
}

vacuum
harena_bellum_gradi (
              HarenaBellum* b,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans PugnaVoluntas* voluntates)
{
    PugnaMores belli  = _mores_belli(mores);
           b32 stat   = FALSUM;
           b32 in_scala  = FALSUM;
           i32 k;

    _terram_iungere(b, pugna);
    caterva_gradi(&b->caterva, &b->catervae, b->campus.tramites,
        HARENA_BELLI_TRAMITES, pugna, &belli, PUGNA_DT);
    pugna_gradi(pugna, &belli, voluntates, PUGNA_DT);
    turres_gradi(&b->turres, &b->turrium, pugna, &belli, PUGNA_DT);
    si (b->altum)
    {
        _duces_curare(b, pugna, &belli);
    }
    alioquin
    {
        _signum_curare(b, pugna);
    }
    _levare(b, pugna, &belli);
    si (b->commilito.adest)
    {
        commilito_gradi(&b->commilito, pugna, &belli, I, PUGNA_DT);
    }
    b->excitata  = FALSUM;
    b->lusor_x   = pugna->athletae[ZEPHYRUM].x;
    b->lusor_z   = pugna->athletae[ZEPHYRUM].z;
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        constans PugnaAthleta* a  = &pugna->athletae[k];
                          f32  z  = a->z - b->campus.scala_z;

        si (a->actus == PUGNA_IACET)
        {
            perge;
        }
        stat         = VERUM;
        b->excitata  = turrim_excitare(&b->turres, a->x, a->z, EXCITAT)
            != PUGNA_NEMO || b->excitata;
        in_scala = in_scala || (b->patet && a->x > SCALAE_X
            && z < SCALAE_LATUS && z > -SCALAE_LATUS
            && !(k && b->commilito.adest));
    }
    si (!stat)
    {
        pugna->exitus = PUGNA_PERDITA;
    }
    si (b->finis > ZEPHYRUM || in_scala)
    {
        b->finis++;
    }
}

b32
harena_bellum_peractum (
    constans HarenaBellum* b)
{
    redde b->finis > HARENA_BELLI_FINIS;
}

vacuum
harena_bellum_resurgere (
           HarenaBellum* b,
                  Pugna* pugna,
    constans PugnaMores* mores)
{
    i32 k;

    pugna->exitus  = PUGNA_PUGNATUR;
    b->finis       = ZEPHYRUM;
    b->levatio     = 0.0f;
    per (k = ZEPHYRUM; k < HARENA_BELLI_DUCES; k++)
    {
        si (b->duces[k].adest && b->duces[k].actus != GIGAS_MORITUR)
        {
            gigas_tollere(&b->duces[k], pugna);
            b->missi--;
            b->ducis_mora = DUCIS_SOLI_MORA;
        }
    }
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        _athletam_ponere(pugna, mores, k, b->patet ? -3.0f
            : HARENA_BELLI_INITIUM, TUTUM_REDITUS);
        /* idem ictus statim non ferit */
        pugna->athletae[k].prior_ictus = VERUM;
    }
}

vacuum
harena_bellum_socium_ponere (
           HarenaBellum* b,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    b32  adest)
{
    constans PugnaAthleta* primus  = &pugna->athletae[ZEPHYRUM];
             PugnaAthleta* a       = &pugna->athletae[I];

    si (b->commilito.adest && pugna->athletarum > I)
    {
        /* socius verus locum commilitonis capit */
        si (!adest)
        {
            redde;
        }
        b->commilito.adest  = FALSUM;
        b->scaena.phasis    = SCAENA_SERMONIS_NULLA;
        pugna->athletarum   = I;
    }
    si (adest == (pugna->athletarum > I))
    {
        redde;
    }
    b->levatio         = 0.0f;
    pugna->athletarum  = adest ? II : I;
    si (!adest)
    {
        si (b->commilitonem_habet)
        {
            _commilitonem_ponere(b, pugna, mores);
        }
        redde;
    }
    *a = *primus;
    si (primus->actus != PUGNA_IACET)
    {
        memset(a, ZEPHYRUM, magnitudo(*a));
        a->x        = primus->x;
        a->y        = primus->y;
        a->z        = primus->z;
        a->ante_x   = primus->ante_x;
        a->ante_z   = primus->ante_z;
        a->in_solo  = primus->in_solo;
        a->solum    = primus->solum;
        a->portata  = primus->portata;
        a->meta     = PUGNA_NEMO;
        pugna_athletam_erigere(pugna, mores, I, TUTUM_REDITUS);
    }
}


/* ==================================================
 * Automaton
 * ================================================== */

/* index creaturae vivae proximae, distantia; PUGNA_NEMO */
interior i32
_proxima (
           constans Pugna* p,
    constans PugnaAthleta* a,
                      f32* distantia)
{
    i32 electa  = PUGNA_NEMO;
    i32 k;

    *distantia = AUTOMATON_PETIT;
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c    = &p->creaturae[k];
                           f32  d_x  = c->x - a->x;
                           f32  d_z  = c->z - a->z;
                           f32  d;

        si (!c->adest || c->motus == PUGNA_MORITUR)
        {
            perge;
        }
        d = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
        si (d < *distantia)
        {
            *distantia  = d;
            electa      = k;
        }
    }
    redde electa;
}

PugnaVoluntas
harena_bellum_automaton (
    constans HarenaBellum* b,
           constans Pugna* pugna,
                      i32  athleta)
{
    constans PugnaAthleta* a     = &pugna->athletae[athleta];
          constans Trames* via   = &b->campus.tramites[I];
            PugnaVoluntas  v;
                      f32  x;
                      f32  z;
                      f32  d;
                      f32  l;
                      i32  k;
                      i32  hostis = _proxima(pugna, a, &d);

    memset(&v, ZEPHYRUM, magnitudo(v));
    si (pugna->exitus == PUGNA_PERDITA)
    {
        v.ictus = pugna->passus % XX < X;
        redde v;
    }
    si (harena_bellum_scaena_agitur(b))
    {
        v.ictus = scaena_sermonis_automaton(&b->scaena);
        redde v;
    }
    per (k = ZEPHYRUM; k < HARENA_BELLI_DUCES; k++)
    {
        si (b->duces[k].adest && gigas_automaton_vitat(&b->duces[k],
            pugna, harena_bellum_ducis_mores(b, k), athleta, &v))
        {
            redde v;
        }
    }
    memset(&v, ZEPHYRUM, magnitudo(v));
    trames_locus(via, trames_proximum(via, a->x, a->z, NIHIL) - 2.0f,
        0.0f, &x, &z);
    si (b->patet && a->x > 27.0f)
    {
        x = HARENA_BELLI_LONGUM;
        z = b->campus.scala_z;
    }
    alioquin si (!b->patet && a->x > -5.0f)
    {
        /* signum custodit */
        x = -3.0f;
        z = 1.5f;
        si (hostis != PUGNA_NEMO)
        {
            x = pugna->creaturae[hostis].x;
            z = pugna->creaturae[hostis].z;
            x = x > 6.0f ? 6.0f : x;
        }
    }
    x  -= a->x;
    z  -= a->z;
    l  = (f32)sqrt((f64)(x * x + z * z));
    si (l > 0.3f)
    {
        v.x = x / l;
        v.z = z / l;
    }
    v.ictus = hostis != PUGNA_NEMO && d < ICTUS_PROPE
        && pugna->passus % XII < VI;
    redde v;
}

i32
harena_bellum_signatura (
    constans HarenaBellum* b)
{
    i32 summa  = turres_signatura(&b->turres);
    f32 tempus = b->signum.tempus + 0.0f;
    i32 bita;
    i32 k;

    memcpy(&bita, &tempus, magnitudo(bita));
    summa  = (summa ^ bita) * 16777619u;
    summa  = (summa ^ (i32)b->signum.vita) * 16777619u;
    summa  = (summa ^ b->caterva.emissae) * 16777619u;
    summa  = (summa ^ b->caterva.transierunt) * 16777619u;
    per (k = ZEPHYRUM; k < HARENA_BELLI_DUCES; k++)
    {
        si (b->duces[k].adest)
        {
            summa = (summa ^ gigas_signatura(&b->duces[k])) * 16777619u;
        }
    }
    si (b->altum)
    {
        summa  = (summa ^ b->victi) * 16777619u;
        summa  = (summa ^ commilito_signatura(&b->commilito))
            * 16777619u;
        summa  = (summa ^ scaena_sermonis_signatura(&b->scaena))
            * 16777619u;
    }
    redde (summa ^ b->finis) * 16777619u;
}
