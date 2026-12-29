/* harena_dolia.c - vide harena_dolia.h */

#include "harena_dolia.h"
#include "corpora_articuli.h"
#include "corpora_forma.h"
#include "corpora_vis.h"
#include "ignis.h"
#include <math.h>
#include <string.h>

#define METAE             (PUGNA_ATHLETAE + PUGNA_CREATURAE)
/* explosio quaeque metas omnes et dolia cetera tangere potest */
#define TACTI             (HARENA_DOLIA_MAXIMA \
                              * (METAE + HARENA_DOLIA_MAXIMA \
                              + HARENA_DOLIA_HOSPITES))
#define LATERA            VIII
#define DENSITAS          150.0f       /* fere CVI chiliogrammata */
#define IMPULSUS          500.0f
#define SURSUM            0.35f
/* catena post pauca explodit: vicinum passum unum, non cubiculum
 * transit */
#define CELERITAS_MAXIMA  6.0f
#define ATHLETAE_RADIUS   0.3f
#define ATHLETAE_ALTUM    1.3f
#define CORPORIS_IMUM     0.3f
/* muri caeli tenus stant: corporibus haec sufficiunt */
#define SUMMUM            8.0f
#define IMUM              (-8.0f)
#define SUBLATA           (-10.0f)     /* capsa infra: iam non est */
#define LAPSUM            (-4.0f)
#define MOTUM_MINIMUM     0.01f

structura HarenaDolia {
        CorporaConvexum  solidum;
          CorporaMundus* mundus;
       CorporaManubrium  capsae[HARENA_DOLIA_CAPSAE];
       CorporaManubrium  corpora[HARENA_DOLIA_MAXIMA];
                    b32  agitata;      /* mundus gradi debet */
                    b32  mota;         /* in hoc solo umquam */
                    i32  structa;
                  Ignis  ignes[HARENA_DOLIA_MAXIMA];
          IgnisExplosio  ignium[HARENA_DOLIA_MAXIMA];
            CorporaMeta  metae[METAE];
                    i32  indices[METAE];
       CorporaVisTactus  ictus[TACTI];
         ExplosioTactus  tacti[METAE * HARENA_DOLIA_MAXIMA];
    HarenaDoliiExplosio  explosiones[HARENA_DOLIA_MAXIMA];
};

interior b32
_dolii_solidum (
    CorporaConvexum* solidum)
{
    /* octagonum: sinus et cosinus computati, non ex math.h */
    hic_manens constans f32 COS[LATERA] = {
        0.92388f, 0.38268f, -0.38268f, -0.92388f,
        -0.92388f, -0.38268f, 0.38268f, 0.92388f
    };
    StereometriaVector puncta[LATERA * II];
                   i32 k;

    per (k = ZEPHYRUM; k < LATERA; k++)
    {
        f32 x = COS[k] * HARENA_DOLII_DIMIDIUM;
        f32 z = COS[(k + VI) % LATERA] * HARENA_DOLII_DIMIDIUM;

        puncta[k]          = stereometria_vector(x,
            HARENA_DOLII_DIMIDIUM, z);
        puncta[k + LATERA] = stereometria_vector(x,
            -HARENA_DOLII_DIMIDIUM, z);
    }
    redde corpora_convexum_struere(puncta, LATERA * II, solidum)
        == CORPORA_CONVEXUM_BONUM;
}

HarenaDolia*
harena_dolia_creare (
    Piscina* piscina)
{
     HarenaDolia* d = (HarenaDolia*)piscina_allocare_ordinatum(piscina,
         magnitudo(HarenaDolia), VIII);
    CorporaCapacitas c      = corpora_capacitas_ordinaria();
        CorporaMores mores  = corpora_mores_ordinarii();

    si (!d)
    {
        redde NIHIL;
    }
    memset(d, ZEPHYRUM, magnitudo(*d));
    c.corpora     = HARENA_DOLIA_CAPSAE + HARENA_DOLIA_MAXIMA
        + HARENA_DOLIA_HOSPITES;
    c.formae      = c.corpora;
    c.convexa     = c.corpora;
    c.tactus      = 1024u;
    c.eventus     = CXXVIII;
    mores.tempus  = PUGNA_DT;
    d->mundus     = corpora_creare(piscina, &c, &mores);
    redde d->mundus
        && corpora_articulos_parare(d->mundus, piscina,
            HARENA_DOLIA_ARTICULI)
        && _dolii_solidum(&d->solidum) ? d : NIHIL;
}

CorporaMundus*
harena_dolia_mundus (
    HarenaDolia* dolia)
{
    redde dolia->mundus;
}

i32
harena_dolia_structa (
    constans HarenaDolia* dolia)
{
    redde dolia->structa;
}

vacuum
harena_dolia_agitare (
    HarenaDolia* dolia)
{
    dolia->agitata  = VERUM;
    dolia->mota     = VERUM;
}

interior CorporaManubrium
_corpus_addere (
                 CorporaMundus* mundus,
          CorporaCorporisGenus  genus,
      constans CorporaConvexum* solidum,
            StereometriaVector  locus,
                           b32* bene)
{
      CorporaMateria materia  = corpora_materia_ordinaria();
        CorporaSitus situs    = corpora_situs_identitas();
        CorporaForma forma    = corpora_forma_convexum(solidum);
    CorporaManubrium m;

    materia.densitas  = DENSITAS;
    situs.positio     = locus;
    m                 = corpora_addere(mundus, genus, &situs);
    *bene = corpora_formam_addere(mundus, m, &forma, NIHIL, &materia)
        && *bene;
    redde m;
}

interior b32
_capsam_struere (
               HarenaDolia* d,
                       i32  index,
    constans CollisioCapsa* capsa)
{
       CorporaConvexum solidum;
                   f32 imum    = capsa->minimum[COLLISIO_Y];
                   f32 summum  = capsa->maximum[COLLISIO_Y];
                   b32 bene    = VERUM;

    si (summum < SUBLATA)
    {
        redde VERUM;
    }
    imum    = imum < IMUM ? IMUM : imum;
    summum  = summum > SUMMUM ? SUMMUM : summum;
    si (corpora_convexum_capsa(stereometria_vector(
        (capsa->maximum[COLLISIO_X] - capsa->minimum[COLLISIO_X])
            * 0.5f, (summum - imum) * 0.5f,
        (capsa->maximum[COLLISIO_Z] - capsa->minimum[COLLISIO_Z])
            * 0.5f), &solidum)
        != CORPORA_CONVEXUM_BONUM)
    {
        redde FALSUM;
    }
    d->capsae[index] = _corpus_addere(d->mundus, CORPORA_FIXUM,
        &solidum, stereometria_vector((capsa->maximum[COLLISIO_X]
        + capsa->minimum[COLLISIO_X]) * 0.5f, (summum + imum) * 0.5f,
        (capsa->maximum[COLLISIO_Z] + capsa->minimum[COLLISIO_Z])
        * 0.5f), &bene);
    redde bene;
}

b32
harena_dolia_struere (
               HarenaDolia* dolia,
    constans CollisioCapsa* capsae,
                       i32  capsarum,
              HarenaDolium* series,
                       i32  numerus)
{
                b32 est_dolium[HARENA_DOLIA_CAPSAE];
                b32 bene;
                i32 k;

    si (   capsarum > HARENA_DOLIA_CAPSAE
        || numerus > HARENA_DOLIA_MAXIMA)
    {
        redde FALSUM;
    }
    corpora_vacare(dolia->mundus);
    dolia->structa++;
    dolia->agitata  = FALSUM;
    dolia->mota     = FALSUM;
    memset(dolia->capsae, ZEPHYRUM, magnitudo(dolia->capsae));
    memset(dolia->corpora, ZEPHYRUM, magnitudo(dolia->corpora));
    memset(est_dolium, ZEPHYRUM, magnitudo(est_dolium));
    bene = VERUM;
    per (k = ZEPHYRUM; bene && k < numerus; k++)
    {
        est_dolium[series[k].capsa]  = VERUM;
        series[k].motum              = FALSUM;
        series[k].situs              = corpora_situs_identitas();
        series[k].situs.positio      = stereometria_vector(series[k].x,
            HARENA_DOLII_DIMIDIUM, series[k].z);
        si (   series[k].status == HARENA_DOLIUM_STAT
            || series[k].status == HARENA_DOLIUM_ARDET)
        {
            dolia->corpora[k] = _corpus_addere(dolia->mundus,
                CORPORA_MOBILE, &dolia->solidum,
                series[k].situs.positio,
                &bene);
        }
    }
    per (k = ZEPHYRUM; bene && k < capsarum; k++)
    {
        bene = est_dolium[k] || _capsam_struere(dolia, k, &capsae[k]);
    }
    redde bene;
}

vacuum
harena_dolia_capsam_tollere (
    HarenaDolia* dolia,
            i32  capsa)
{
    si (capsa < HARENA_DOLIA_CAPSAE)
    {
        (vacuum)corpora_tollere(dolia->mundus, dolia->capsae[capsa]);
        /* dolium motum in ea niti potuit */
        dolia->agitata = dolia->agitata || dolia->mota;
    }
}

/* athletae primum: index < athletarum athletam dicit. Sphaera infima
 * iuxta pedes est, ut distantia in plano ad latus mensuretur */
interior i32
_metas_ponere (
       HarenaDolia* d,
    constans Pugna* p)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    memset(d->metae, ZEPHYRUM, magnitudo(d->metae));
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        constans PugnaAthleta* a = &p->athletae[k];

        si (a->actus != PUGNA_IACET)
        {
            CorporaMeta* m = &d->metae[numerus];

            m->a       = stereometria_vector(a->x, a->y + CORPORIS_IMUM,
                a->z);
            m->b       = stereometria_vector(a->x, a->y
                + ATHLETAE_ALTUM, a->z);
            m->radius              = ATHLETAE_RADIUS;
            d->indices[numerus++]  = k;
        }
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &p->creaturae[k];

        si (c->adest && c->motus != PUGNA_MORITUR)
        {
            CorporaMeta* m      = &d->metae[numerus];
                    f32  altum  = c->scala * 0.5f;

            altum      = altum < HARENA_DOLII_DIMIDIUM
                ? HARENA_DOLII_DIMIDIUM : altum;
            m->a       = stereometria_vector(c->x, c->y + CORPORIS_IMUM,
                c->z);
            m->b = stereometria_vector(c->x, c->y + altum, c->z);
            m->radius = c->scala * 0.5f;
            d->indices[numerus++] = PUGNA_ATHLETAE + k;
        }
    }
    redde numerus;
}

/* directio in plano, a medio ad medium, ut in explosio.c */
interior vacuum
_tactum_scribere (
               ExplosioTactus* t,
    constans CorporaVisTactus* v,
                          i32  index,
               constans Pugna* p,
           StereometriaVector  locus)
{
    f32 x;
    f32 z;
    f32 l;

    t->athleta  = index < PUGNA_ATHLETAE;
    t->index    = t->athleta ? index : index - PUGNA_ATHLETAE;
    t->vis      = v->pars;
    x = (t->athleta ? p->athletae[t->index].x
        : p->creaturae[t->index].x) - locus.x;
    z = (t->athleta ? p->athletae[t->index].z
        : p->creaturae[t->index].z) - locus.z;
    l        = (f32)sqrt((f64)(x * x + z * z));
    t->ad_x  = l > 0.001f ? x / l : 0.0f;
    t->ad_z  = l > 0.001f ? z / l : 1.0f;
}

/* corpus ad statum: locus, capsa, casus in hiatum */
interior vacuum
_sequi (
     HarenaDolia* d,
    HarenaDolium* s,
             i32  k,
   CollisioCapsa* capsa)
{
    CorporaSitus situs  = corpora_situs(d->mundus, d->corpora[k]);
             f32 x      = situs.positio.x - s->x;
             f32 y      = situs.positio.y - s->situs.positio.y;
             f32 z      = situs.positio.z - s->z;

    si (situs.positio.y < LAPSUM)
    {
        (vacuum)corpora_tollere(d->mundus, d->corpora[k]);
        s->status = HARENA_DOLIUM_ABEST;
        redde;
    }
    si (   !s->motum && x * x + y * y + z * z
        < MOTUM_MINIMUM * MOTUM_MINIMUM)
    {
        redde;
    }
    s->motum                    = VERUM;
    s->situs                    = situs;
    s->x                        = situs.positio.x;
    s->z                        = situs.positio.z;
    capsa->minimum[COLLISIO_X]  = s->x - HARENA_DOLII_DIMIDIUM;
    capsa->maximum[COLLISIO_X]  = s->x + HARENA_DOLII_DIMIDIUM;
    capsa->minimum[COLLISIO_Y] = situs.positio.y
        - HARENA_DOLII_DIMIDIUM;
    capsa->maximum[COLLISIO_Y] = situs.positio.y
        + HARENA_DOLII_DIMIDIUM;
    capsa->minimum[COLLISIO_Z] = s->z - HARENA_DOLII_DIMIDIUM;
    capsa->maximum[COLLISIO_Z] = s->z + HARENA_DOLII_DIMIDIUM;
}

constans CorporaConvexum*
harena_dolia_solidum (
    constans HarenaDolia* dolia)
{
    redde &dolia->solidum;
}

vacuum
harena_dolia_demittere (
     HarenaDolia* dolia,
    HarenaDolium* series,
             i32  index)
{
    HarenaDolium* s = &series[index];

    (vacuum)corpora_tollere(dolia->mundus, dolia->corpora[index]);
    memset(&dolia->corpora[index], ZEPHYRUM,
        magnitudo(dolia->corpora[index]));
    /* quod in eo nitebatur */
    dolia->agitata  = dolia->agitata || dolia->mota;
    s->status       = HARENA_DOLIUM_CADIT;
    s->motum        = VERUM;
}

b32
harena_dolia_reponere (
              HarenaDolia* dolia,
             HarenaDolium* series,
                      i32  index,
            CollisioCapsa* capsae,
    constans CorporaSitus* situs)
{
       HarenaDolium* s     = &series[index];
                b32  bene  = VERUM;

    dolia->corpora[index] = _corpus_addere(dolia->mundus,
        CORPORA_MOBILE, &dolia->solidum, situs->positio, &bene);
    bene = corpora_situm_ponere(dolia->mundus, dolia->corpora[index],
        situs) && bene;
    s->status       = HARENA_DOLIUM_STAT;
    s->mora         = ZEPHYRUM;
    s->motum        = VERUM;
    dolia->agitata  = VERUM;
    dolia->mota     = VERUM;
    _sequi(dolia, s, index, &capsae[s->capsa]);
    redde bene;
}

i32
harena_dolia_gradi (
         HarenaDolia* dolia,
        HarenaDolium* series,
                 i32  numerus,
       CollisioCapsa* capsae,
                 f32  radius,
                 i32  catena,
      constans Pugna* pugna)
{
    IgnisMores mores;
           b32 ardet    = FALSUM;
           i32 scripti  = ZEPHYRUM;
           i32 quot;
           i32 j;
           i32 k;

    si (numerus > HARENA_DOLIA_MAXIMA)
    {
        redde ZEPHYRUM;
    }
    si (dolia->agitata)
    {
        CorporaNumeri n;

        corpora_gradi(dolia->mundus, NIHIL);
        corpora_numeri(dolia->mundus, &n);
        dolia->agitata = n.vigilantia > ZEPHYRUM;
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            si (   series[k].status == HARENA_DOLIUM_STAT
                || series[k].status == HARENA_DOLIUM_ARDET)
            {
                _sequi(dolia, &series[k], k, &capsae[series[k].capsa]);
            }
        }
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        Ignis* i = &dolia->ignes[k];

        ignis_ponere(i, dolia->corpora[k]);
        i->status  = series[k].status == HARENA_DOLIUM_STAT
            ? IGNIS_STAT : (series[k].status == HARENA_DOLIUM_ARDET
            ? IGNIS_ARDET : IGNIS_ABEST);
        i->mora    = series[k].mora > ZEPHYRUM ? (i32)series[k].mora
            : ZEPHYRUM;
        ardet      = ardet || i->status == IGNIS_ARDET;
    }
    si (!ardet)
    {
        redde ZEPHYRUM;
    }
    mores                   = ignis_mores_ordinarii();
    mores.mora_catenae      = catena;
    mores.limen             = 0.0f;
    mores.radius            = radius;
    mores.impulsus          = IMPULSUS;
    mores.margo             = EXPLOSIO_MARGO;
    mores.sursum            = SURSUM;
    mores.celeritas_maxima  = CELERITAS_MAXIMA;
    quot = ignes_gradi(dolia->ignes, numerus, dolia->mundus, &mores,
        dolia->metae, _metas_ponere(dolia, pugna), dolia->ictus, TACTI,
        dolia->ignium);
    per (j = ZEPHYRUM; j < quot; j++)
    {
        constans IgnisExplosio* i = &dolia->ignium[j];
           HarenaDoliiExplosio* e = &dolia->explosiones[j];

        e->dolium  = i->ignis;
        e->x       = i->locus.x;
        e->z       = i->locus.z;
        e->primus  = scripti;
        per (k = ZEPHYRUM; k < i->tactorum; k++)
        {
            constans CorporaVisTactus* v = &dolia->ictus[i->primus + k];

            si (v->est_meta)
            {
                _tactum_scribere(&dolia->tacti[scripti++], v,
                    dolia->indices[v->index], pugna, i->locus);
            }
            alioquin
            {
                dolia->agitata  = VERUM;
                dolia->mota     = VERUM;
            }
        }
        e->tactorum = scripti - e->primus;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans Ignis* i = &dolia->ignes[k];

        si (series[k].status == HARENA_DOLIUM_CADIT)
        {
            perge;
        }
        series[k].mora    = (s32)i->mora;
        series[k].status  = i->status == IGNIS_STAT
            ? HARENA_DOLIUM_STAT : (i->status == IGNIS_ARDET
            ? HARENA_DOLIUM_ARDET : HARENA_DOLIUM_ABEST);
    }
    redde quot;
}

constans HarenaDoliiExplosio*
harena_dolia_explosio (
    constans HarenaDolia* dolia,
                     i32  index)
{
    redde &dolia->explosiones[index];
}

constans ExplosioTactus*
harena_dolia_tactus (
    constans HarenaDolia* dolia,
                     i32  index)
{
    redde &dolia->tacti[index];
}
