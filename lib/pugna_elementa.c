/* pugna_elementa.c - vide pugna_elementa.h */

#include "pugna_elementa.h"
#include <math.h>
#include <string.h>

#define IN_SOLO       0.1f     /* supra solum: qui salit non riget */
#define MACULAE_ALTUM 0.6f     /* pedes supra maculam */
#define CONTAGII_ALTUM 2.0f
#define EADEM         0.5f     /* pars radii: macula renovatur */
#define LAMINAE_TERRA 0.35f    /* solum ab altitudine maculae */
#define MARGO         0.6f     /* laminae: pars quae libera sit */
#define PROBATIONIS_RADIUS 0.05f
#define PROBATIONIS_ALTUM  0.05f
#define CONTRARII_ONUS       0.35f    /* onus contrarium quod iam agit */
#define CONCURSUS_RADIUS 2.4f /* vapor, flagrans */
#define CINIS         0.8f     /* ubi ardens occidit */
#define CONTRARIA     0.8f     /* pars radii: macula contraria abit */
#define SALTUS_CATENAE IV
#define CAELUM        5.0f     /* unde fulmen cadit */
#define FRIGET        0.18f    /* onus: iam videtur */
#define SIGNATAE      LXIV     /* ultra has vacuae non signantur */

hic_manens constans PugnaElementumForma FORMAE[PUGNA_ELEMENTA_GENERA] =
    {
    /* FRIGUS */
    { 0.18f, 0.65f, 2.6f, 1.0f, II, 9.0f, 2.2f, 0.55f, 6.0f, 0.9f,
      ZEPHYRUM, 0.0f },
    /* IGNIS */
    { 0.35f, 0.0f, 3.0f, 1.0f, II, 10.0f, 1.4f, 0.9f, 4.5f, 1.4f, I,
      0.9f },
    /* FULMEN */
    { 0.5f, 0.0f, 0.7f, 0.5f, ZEPHYRUM, 0.0f, 4.2f, 1.0f, 0.0f, 0.0f, I,
      0.0f }
};

/* x, z, mensura: spiralis aequa (angulus aureus), scripta ne sinus
 * inter machinas differat */
hic_manens constans f32 LAMINAE[PUGNA_ELEMENTA_LAMINAE][III] = {
    { 0.05f, 0.04f, 1.00f }, { -0.18f, 0.17f, 0.90f },
    { 0.03f, -0.32f, 0.95f }, { 0.23f, 0.30f, 0.85f },
    { -0.43f, -0.07f, 0.95f }, { 0.40f, -0.26f, 0.80f },
    { -0.13f, 0.50f, 0.90f }, { -0.26f, -0.50f, 0.85f },
    { 0.57f, 0.20f, 0.90f }, { -0.58f, 0.24f, 0.75f },
    { 0.27f, -0.60f, 0.85f }, { 0.22f, 0.65f, 0.80f },
    { -0.63f, -0.35f, 0.80f }, { 0.73f, -0.16f, 0.70f },
    { -0.45f, 0.63f, 0.75f }, { -0.09f, -0.80f, 0.70f },
    { 0.61f, 0.56f, 0.70f }, { -0.85f, 0.02f, 0.65f },
    { 0.64f, -0.60f, 0.65f }, { -0.07f, 0.90f, 0.60f },
    { -0.57f, -0.73f, 0.60f }, { 0.93f, 0.18f, 0.55f },
    { -0.81f, 0.51f, 0.55f }, { 0.25f, -0.95f, 0.50f }
};


/* ==================================================
 * Instrumenta
 * ================================================== */

interior b32
_viva (
    constans PugnaCreatura* c)
{
    redde c->adest && c->motus != PUGNA_MORITUR
        && c->motus != PUGNA_PARTITUR;
}

interior vacuum
_nuntiare (
                PugnaElementa* e,
    PugnaElementaEventusGenus  genus,
               PugnaElementum  elementum,
                          f32  x,
                          f32  y,
                          f32  z,
                          f32  vis)
{
    PugnaElementaEventus* v;

    si (e->eventuum >= PUGNA_ELEMENTA_EVENTUS)
    {
        redde;
    }
    v             = &e->eventus[e->eventuum++];
    v->genus      = genus;
    v->elementum  = elementum;
    v->x          = x;
    v->y          = y;
    v->z          = z;
    v->vis        = vis;
    v->ab_x       = x;
    v->ab_y       = y;
    v->ab_z       = z;
}

/* corpus creaturae; alia in eadem sede: vacuum */
interior PugnaElementaCorpus*
_corpus (
          PugnaElementa* e,
         constans Pugna* pugna,
                    i32  index)
{
    PugnaElementaCorpus* b = &e->corpora[index];

    si (b->id != pugna->creaturae[index].id)
    {
        memset(b, ZEPHYRUM, magnitudo(*b));
        b->id = pugna->creaturae[index].id;
    }
    redde b;
}

constans PugnaElementumForma*
pugna_elementa_forma (
    PugnaElementum genus)
{
    redde &FORMAE[genus];
}

vacuum
pugna_elementa_incipere (
    PugnaElementa* e)
{
    memset(e, ZEPHYRUM, magnitudo(*e));
}

vacuum
pugna_elementa_eventus_vacare (
    PugnaElementa* e)
{
    e->eventuum = ZEPHYRUM;
}


/* ==================================================
 * Tangere
 * ================================================== */

interior vacuum
_exstinguere (
          PugnaElementa* e,
    PugnaElementaCorpus* b,
 constans PugnaCreatura* c)
{
    b->ardor                         = 0.0f;
    b->onus[PUGNA_ELEMENTUM_IGNIS]   = 0.0f;
    b->onus[PUGNA_ELEMENTUM_FRIGUS]  = 0.0f;
    _nuntiare(e, PUGNA_ELEMENTA_EVENTUS_EXSTINGUITUR,
        PUGNA_ELEMENTUM_FRIGUS, c->x, c->y, c->z, c->scala);
}

/* calor frigus tollit; rigens satis calefacta in vaporem abit. Redde:
 * calor consumptus est */
interior b32
_calefacere (
    PugnaElementaCorpus* b,
                    f32  vis)
{
    f32* frigus  = &b->onus[PUGNA_ELEMENTUM_FRIGUS];
    f32* calor   = &b->onus[PUGNA_ELEMENTUM_IGNIS];

    si (b->rigor > 0.0f)
    {
        *calor += vis;
        si (*calor >= CONTRARII_ONUS)
        {
            *calor     = 0.0f;
            *frigus    = 0.0f;
            b->rigor   = 0.0f;
            b->riguit  = 0.0f;
            b->vapor   = VERUM;
        }
        redde VERUM;
    }
    /* ictus calidus in valde frigidam: item vapor */
    si (*frigus >= CONTRARII_ONUS && vis >= CONTRARII_ONUS)
    {
        *frigus   = 0.0f;
        *calor    = 0.0f;
        b->vapor  = VERUM;
        redde VERUM;
    }
    si (*frigus > vis)
    {
        *frigus -= vis;
        redde VERUM;
    }
    *frigus = 0.0f;
    redde FALSUM;
}

b32
pugna_elementa_tangere (
          PugnaElementa* e,
         constans Pugna* pugna,
         PugnaElementum  genus,
                    i32  index,
                    f32  vis)
{
    PugnaElementaCorpus* b;
                    f32* onus;

    si (   index >= PUGNA_CREATURAE || !_viva(&pugna->creaturae[index])
        || !(vis > 0.0f))
    {
        redde FALSUM;
    }
    b = _corpus(e, pugna, index);
    commutatio (genus)
    {
        casus PUGNA_ELEMENTUM_IGNIS:
            si (b->ustus > 0.0f || b->vapor)
            {
                redde FALSUM;
            }
            si (_calefacere(b, vis))
            {
                redde VERUM;
            }
            frange;
        casus PUGNA_ELEMENTUM_FULMEN:
            si (b->tactus > 0.0f)
            {
                redde FALSUM;
            }
            frange;
        casus PUGNA_ELEMENTUM_FRIGUS:
        ordinarius:
            si (b->immunis > 0.0f || b->rigor > 0.0f || b->vapor)
            {
                redde FALSUM;
            }
            frange;
    }
    onus   = &b->onus[genus];
    *onus  += vis;
    *onus  = *onus > 1.0f ? 1.0f : *onus;
    si (   genus == PUGNA_ELEMENTUM_FRIGUS && b->ardor > 0.0f
        && *onus >= CONTRARII_ONUS)
    {
        _exstinguere(e, b, &pugna->creaturae[index]);
    }
    redde VERUM;
}

vacuum
pugna_elementa_laminae_locus (
     i32  index,
     f32* x,
     f32* z,
     f32* mensura)
{
    *x        = LAMINAE[index][ZEPHYRUM];
    *z        = LAMINAE[index][I];
    *mensura  = LAMINAE[index][II];
}

/* nec murus nec (nisi @volans) hiatus viam impedit? */
interior b32
_pervenitur (
    constans PugnaTerra* terra,
                    b32  volans,
                    f32  x,
                    f32  y,
                    f32  z,
                    f32  motus_x,
                    f32  motus_z)
{
    f32 a = x;
    f32 b = y + PROBATIONIS_ALTUM;
    f32 c = z;

    (vacuum)terra->movere(terra->contextus, volans, &a, &b, &c,
        PROBATIONIS_RADIUS, PROBATIONIS_RADIUS, motus_x, 0.0f, motus_z);
    a -= x + motus_x;
    c -= z + motus_z;
    redde a * a + c * c < PROBATIONIS_RADIUS * PROBATIONIS_RADIUS;
}

interior i32
_laminas_locare (
    constans Pugna* pugna,
               f32  x,
               f32  y,
               f32  z,
               f32  radius)
{
    i32 laminae = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_ELEMENTA_LAMINAE; k++)
    {
        f32 solum = 0.0f;
        b32 iacet = VERUM;

        si (pugna->terra)
        {
            f32 d_x  = LAMINAE[k][ZEPHYRUM];
            f32 d_z  = LAMINAE[k][I];
            f32 l    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
            f32 q = radius * (1.0f + MARGO * LAMINAE[k][II]
                * PUGNA_ELEMENTA_LAMINAE_LATUS / l);

            iacet = pugna->terra->solum(pugna->terra->contextus,
                x + d_x * radius, z + d_z * radius, &solum)
                && _pervenitur(pugna->terra, FALSUM, x, y, z, d_x * q,
                d_z * q);
        }
        si (   iacet && solum - y < LAMINAE_TERRA
            && y - solum < LAMINAE_TERRA)
        {
            laminae |= (i32)I << k;
        }
    }
    redde laminae;
}

interior b32
_in_macula (
    constans PugnaElementaMacula* m,
                             f32  x,
                             f32  y,
                             f32  z);

/* fulmen in glaciem cadens: omnes in ea */
interior vacuum
_glaciem_ferire (
          PugnaElementa* e,
         constans Pugna* pugna,
                    f32  x,
                    f32  y,
                    f32  z)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < PUGNA_ELEMENTA_MACULAE; k++)
    {
        constans PugnaElementaMacula* m = &e->maculae[k];

        si (   m->genus != PUGNA_ELEMENTUM_FRIGUS
            || !_in_macula(m, x, y, z))
        {
            perge;
        }
        per (j = ZEPHYRUM; j < PUGNA_CREATURAE; j++)
        {
            constans PugnaCreatura* c = &pugna->creaturae[j];

            si (c->adest && _in_macula(m, c->x, c->y, c->z))
            {
                (vacuum)pugna_elementa_tangere(e, pugna,
                    PUGNA_ELEMENTUM_FULMEN, j, 1.0f);
            }
        }
    }
}

/* glacies sub igne, ignis sub glacie: prior statim abire incipit */
interior vacuum
_contrariam_delere (
          PugnaElementa* e,
         PugnaElementum  genus,
                    f32  x,
                    f32  y,
                    f32  z,
                    f32  radius)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_ELEMENTA_MACULAE; k++)
    {
        PugnaElementaMacula* m      = &e->maculae[k];
                        f32  finis  = FORMAE[m->genus].maculae_tempus
                            - PUGNA_ELEMENTA_ABIT;
                        f32 d_x = m->x - x;
                        f32 d_z = m->z - z;
                        f32 l      = (m->radius > radius ? m->radius
                            : radius) * CONTRARIA;

        si (   m->adest && m->genus != genus && m->tempus < finis
            && m->y - y < MACULAE_ALTUM && y - m->y < MACULAE_ALTUM
            && d_x * d_x + d_z * d_z < l * l)
        {
            m->tempus = finis;
            _nuntiare(e, PUGNA_ELEMENTA_EVENTUS_EXSTINGUITUR, genus,
                m->x, m->y, m->z, m->radius);
        }
    }
}

vacuum
pugna_elementa_maculam_ponere (
          PugnaElementa* e,
         constans Pugna* pugna,
         PugnaElementum  genus,
                    f32  x,
                    f32  y,
                    f32  z,
                    f32  radius)
{
    PugnaElementaMacula* sedes = &e->maculae[ZEPHYRUM];
                    i32  laminae;
                    i32  k;

    si (!(radius > 0.0f))
    {
        redde;
    }
    si (genus == PUGNA_ELEMENTUM_FULMEN)
    {
        _glaciem_ferire(e, pugna, x, y, z);
        redde;
    }
    laminae = _laminas_locare(pugna, x, y, z, radius);
    si (laminae == ZEPHYRUM)
    {
        redde;
    }
    _contrariam_delere(e, genus, x, y, z, radius);
    per (k = ZEPHYRUM; k < PUGNA_ELEMENTA_MACULAE; k++)
    {
        PugnaElementaMacula* m    = &e->maculae[k];
                        f32  d_x  = m->x - x;
                        f32  d_z  = m->z - z;

        si (   m->adest && m->genus == genus && m->radius >= radius
            && d_x * d_x + d_z * d_z
                < radius * radius * EADEM * EADEM)
        {
            m->tempus = m->tempus < PUGNA_ELEMENTA_CRESCIT ? m->tempus
                : PUGNA_ELEMENTA_CRESCIT;
            redde;
        }
        si (   sedes->adest && (!m->adest || m->tempus
            > sedes->tempus))
        {
            sedes = m;
        }
    }
    sedes->adest    = VERUM;
    sedes->genus    = genus;
    sedes->x        = x;
    sedes->y        = y;
    sedes->z        = z;
    sedes->radius   = radius;
    sedes->tempus   = 0.0f;
    sedes->laminae  = laminae;
    _nuntiare(e, PUGNA_ELEMENTA_EVENTUS_MACULA, genus, x, y, z, radius);
}


/* ==================================================
 * Gradus
 * ================================================== */

/* in lamina quae vere iacet? */
interior b32
_in_macula (
    constans PugnaElementaMacula* m,
                             f32  x,
                             f32  y,
                             f32  z)
{
    i32 k;

    si (   !m->adest || y - m->y >= MACULAE_ALTUM
        || m->y - y >= MACULAE_ALTUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < PUGNA_ELEMENTA_LAMINAE; k++)
    {
        f32 d_x = m->x + LAMINAE[k][ZEPHYRUM] * m->radius - x;
        f32 d_z = m->z + LAMINAE[k][I] * m->radius - z;
        f32 r    = LAMINAE[k][II] * m->radius
            * PUGNA_ELEMENTA_LAMINAE_LATUS;

        si (   (m->laminae & ((i32)I << k))
            && d_x * d_x + d_z * d_z < r * r)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_maculas_curare (
          PugnaElementa* e,
         constans Pugna* pugna,
                    f32  dt)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < PUGNA_ELEMENTA_MACULAE; k++)
    {
             PugnaElementaMacula* m = &e->maculae[k];
    constans PugnaElementumForma* f = &FORMAE[m->genus];

        si (!m->adest)
        {
            perge;
        }
        m->tempus += dt;
        si (m->tempus >= f->maculae_tempus)
        {
            m->adest = FALSUM;
            perge;
        }
        si (m->tempus > f->maculae_tempus - PUGNA_ELEMENTA_ABIT)
        {
            /* iam abit: nihil facit */
            perge;
        }
        per (j = ZEPHYRUM; j < PUGNA_CREATURAE; j++)
        {
            constans PugnaCreatura* c = &pugna->creaturae[j];

            si (c->adest && _in_macula(m, c->x, c->y, c->z))
            {
                (vacuum)pugna_elementa_tangere(e, pugna, m->genus, j,
                    f->maculae_vis * dt);
            }
        }
    }
}

/* creatura @index intra @radium ab (@x, @y, @z)? */
interior b32
_prope (
    constans Pugna* pugna,
               i32  index,
               f32  x,
               f32  y,
               f32  z,
               f32  radius)
{
    constans PugnaCreatura* c    = &pugna->creaturae[index];
                       f32  d_x  = c->x - x;
                       f32  d_y  = c->y - y;
                       f32  d_z  = c->z - z;

    redde _viva(c) && d_y < CONTAGII_ALTUM && d_y > -CONTAGII_ALTUM
        && d_x * d_x + d_z * d_z < radius * radius;
}

/* ictus ab (@x, @z) foras */
interior vacuum
_pellere (
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i32  index,
                    s32  damnum,
                    f32  x,
                    f32  z,
                    f32  impulsus)
{
    constans PugnaCreatura* c     = &pugna->creaturae[index];
                       f32  ad_x  = c->x - x;
                       f32  ad_z  = c->z - z;
                       f32  l     = (f32)sqrt((f64)(ad_x * ad_x
                               + ad_z * ad_z));

    ad_x = l > 0.05f ? ad_x / l : -c->ante_x;
    ad_z = l > 0.05f ? ad_z / l : -c->ante_z;
    (vacuum)pugna_creaturam_percutere(pugna, mores, index, damnum, ad_x,
        ad_z, impulsus);
}

interior vacuum
_frangere (
               PugnaElementa* e,
                       Pugna* pugna,
         constans PugnaMores* mores,
                         i32  index)
{
    constans PugnaElementumForma* f  =
        &FORMAE[PUGNA_ELEMENTUM_FRIGUS];
             PugnaElementaCorpus* b     = &e->corpora[index];
                   PugnaCreatura* c     = &pugna->creaturae[index];
                             f32  x     = c->x;
                             f32  y     = c->y;
                             f32  z     = c->z;
                             f32  ad_x  = c->vx;
                             f32  ad_z  = c->vz;
                             f32  l      = (f32)sqrt((f64)(ad_x * ad_x
                                     + ad_z * ad_z));
                        i32 k;

    b->rigor                         = 0.0f;
    b->riguit                        = 0.0f;
    b->onus[PUGNA_ELEMENTUM_FRIGUS]  = 0.0f;
    b->immunis                       = f->immunitas;
    _nuntiare(e, PUGNA_ELEMENTA_EVENTUS_FRANGITUR,
        PUGNA_ELEMENTUM_FRIGUS, x, y, z, f->contagii_radius);
    /* quo ictus impulit */
    ad_x = l > 0.01f ? ad_x / l : -c->ante_x;
    ad_z = l > 0.01f ? ad_z / l : -c->ante_z;
    (vacuum)pugna_creaturam_percutere(pugna, mores, index,
        f->fracturae_damnum, ad_x, ad_z, f->fracturae_impulsus);
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (k != index && _prope(pugna, k, x, y, z, f->contagii_radius))
        {
            (vacuum)pugna_elementa_tangere(e, pugna,
                PUGNA_ELEMENTUM_FRIGUS, k, f->contagii_vis);
        }
    }
}

/* rigens calefacta: vapor omnes prope laedit et pellit, ipsam quoque */
interior vacuum
_vaporem_erumpere (
               PugnaElementa* e,
                       Pugna* pugna,
         constans PugnaMores* mores,
                         i32  index)
{
    constans PugnaElementumForma* f = &FORMAE[PUGNA_ELEMENTUM_IGNIS];
             PugnaElementaCorpus* b = &e->corpora[index];
                             f32  x = pugna->creaturae[index].x;
                             f32  y = pugna->creaturae[index].y;
                             f32  z = pugna->creaturae[index].z;
                             i32  k;

    b->vapor    = FALSUM;
    b->immunis  = FORMAE[PUGNA_ELEMENTUM_FRIGUS].immunitas;
    b->ustus    = f->immunitas;
    _nuntiare(e, PUGNA_ELEMENTA_EVENTUS_VAPOR, PUGNA_ELEMENTUM_IGNIS, x,
        y, z, CONCURSUS_RADIUS);
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (_prope(pugna, k, x, y, z, CONCURSUS_RADIUS))
        {
            _pellere(pugna, mores, k, f->fracturae_damnum, x, z,
                f->fracturae_impulsus);
        }
    }
}

/* ardens fulmine tacta: exploditur et vicinos accendit */
interior vacuum
_flagrare (
               PugnaElementa* e,
                       Pugna* pugna,
         constans PugnaMores* mores,
                         i32  index)
{
    constans PugnaElementumForma* f = &FORMAE[PUGNA_ELEMENTUM_IGNIS];
             PugnaElementaCorpus* b = &e->corpora[index];
                             f32  x = pugna->creaturae[index].x;
                             f32  y = pugna->creaturae[index].y;
                             f32  z = pugna->creaturae[index].z;
                             i32  k;

    b->ardor                        = 0.0f;
    b->onus[PUGNA_ELEMENTUM_IGNIS]  = 0.0f;
    b->ustus                        = f->immunitas;
    _nuntiare(e, PUGNA_ELEMENTA_EVENTUS_FLAGRAT, PUGNA_ELEMENTUM_IGNIS,
        x, y, z, CONCURSUS_RADIUS);
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (!_prope(pugna, k, x, y, z, CONCURSUS_RADIUS))
        {
            perge;
        }
        si (k != index)
        {
            (vacuum)pugna_elementa_tangere(e, pugna,
                PUGNA_ELEMENTUM_IGNIS, k, 1.0f);
        }
        _pellere(pugna, mores, k, f->fracturae_damnum, x, z,
            f->fracturae_impulsus);
    }
    pugna_elementa_maculam_ponere(e, pugna, PUGNA_ELEMENTUM_IGNIS, x, y,
        z, CINIS);
}


/* ==================================================
 * Fulmen
 * ================================================== */

/* tacti huius fulminis, ordine */
nomen structura {
    i32 indices[PUGNA_CREATURAE];
    i32 numerus;
    b32 tactae[PUGNA_CREATURAE];
} Catena;

interior vacuum
_catenae_addere (
           Catena* catena,
              i32  index)
{
    catena->tactae[index]               = VERUM;
    catena->indices[catena->numerus++]  = index;
}

interior vacuum
_fulgere (
           PugnaElementa* e,
  constans PugnaCreatura* c,
                     f32  ab_x,
                     f32  ab_y,
                     f32  ab_z)
{
    i32 prior = e->eventuum;

    _nuntiare(e, PUGNA_ELEMENTA_EVENTUS_FULMEN, PUGNA_ELEMENTUM_FULMEN,
        c->x, c->y + 0.5f * c->scala, c->z, c->scala);
    si (e->eventuum > prior)
    {
        e->eventus[prior].ab_x = ab_x;
        e->eventus[prior].ab_y = ab_y;
        e->eventus[prior].ab_z = ab_z;
    }
}

/* omnes in eadem glacie ac @ab */
interior b32
_conducere (
          PugnaElementa* e,
         constans Pugna* pugna,
                 Catena* catena,
                    i32  ab)
{
    constans PugnaCreatura* a         = &pugna->creaturae[ab];
                       b32  conducit  = FALSUM;
                       i32  k;
                       i32  j;

    per (k = ZEPHYRUM; k < PUGNA_ELEMENTA_MACULAE; k++)
    {
        constans PugnaElementaMacula* m = &e->maculae[k];

        si (   m->genus != PUGNA_ELEMENTUM_FRIGUS
            || !_in_macula(m, a->x, a->y, a->z))
        {
            perge;
        }
        per (j = ZEPHYRUM; j < PUGNA_CREATURAE; j++)
        {
            constans PugnaCreatura* c = &pugna->creaturae[j];

            si (   !catena->tactae[j] && _viva(c)
                && _in_macula(m, c->x, c->y, c->z))
            {
                _catenae_addere(catena, j);
                _fulgere(e, c, a->x, m->y + 0.1f, a->z);
                conducit = VERUM;
            }
        }
    }
    redde conducit;
}

/* proxima nondum tacta ad quam a @ab via patet */
interior i32
_proxima (
    constans Pugna* pugna,
   constans Catena* catena,
               i32  ab,
               f32  radius)
{
    constans PugnaCreatura* a       = &pugna->creaturae[ab];
                       i32  optima  = PUGNA_NEMO;
                       f32  minima  = radius * radius;
                       i32  k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c    = &pugna->creaturae[k];
                           f32  d_x  = c->x - a->x;
                           f32  d_z  = c->z - a->z;

        si (   !catena->tactae[k]
            && _prope(pugna, k, a->x, a->y, a->z, radius)
            && d_x * d_x + d_z * d_z < minima
            && (!pugna->terra || _pervenitur(pugna->terra, VERUM, a->x,
                a->y + 0.5f, a->z, d_x, d_z)))
        {
            minima = d_x * d_x + d_z * d_z;
            optima = k;
        }
    }
    redde optima;
}

/* totum fulmen gradu uno. Primum itinera, deinde damna: qui ictu
 * moritur catenam non rumpit */
interior vacuum
_ferire (
               PugnaElementa* e,
                       Pugna* pugna,
         constans PugnaMores* mores,
                         i32  index)
{
    constans PugnaElementumForma* f = &FORMAE[PUGNA_ELEMENTUM_FULMEN];
                   PugnaCreatura* c = &pugna->creaturae[index];
                          Catena  catena;
                             b32  conducit  = FALSUM;
                             i32  caput     = index;
                             i32  k;

    memset(&catena, ZEPHYRUM, magnitudo(catena));
    _catenae_addere(&catena, index);
    _fulgere(e, c, c->x + 0.6f, c->y + CAELUM, c->z - 0.4f);
    per (k = ZEPHYRUM; k < SALTUS_CATENAE; k++)
    {
        i32 proxima = _proxima(pugna, &catena, caput,
            f->contagii_radius);

        si (proxima == PUGNA_NEMO)
        {
            frange;
        }
        _catenae_addere(&catena, proxima);
        _fulgere(e, &pugna->creaturae[proxima],
            pugna->creaturae[caput].x, pugna->creaturae[caput].y
                + 0.5f * pugna->creaturae[caput].scala,
            pugna->creaturae[caput].z);
        caput = proxima;
    }
    /* series dum legitur crescit: glacies ad glaciem ducit */
    per (k = ZEPHYRUM; k < catena.numerus; k++)
    {
        conducit = _conducere(e, pugna, &catena, catena.indices[k])
            || conducit;
    }
    si (conducit)
    {
        _nuntiare(e, PUGNA_ELEMENTA_EVENTUS_CONDUCIT,
            PUGNA_ELEMENTUM_FULMEN, c->x, c->y, c->z,
            (f32)catena.numerus);
    }
    per (k = ZEPHYRUM; k < catena.numerus; k++)
    {
                        i32  j = catena.indices[k];
        PugnaElementaCorpus* b = _corpus(e, pugna, j);

        b->onus[PUGNA_ELEMENTUM_FULMEN]  = 0.0f;
        b->tactus                        = f->immunitas;
        b->stupor                        = f->rigor;
        si (b->ardor > 0.0f)
        {
            _flagrare(e, pugna, mores, j);
        }
        (vacuum)pugna_creaturam_percutere(pugna, mores, j,
            f->ictus_damnum, 0.0f, 0.0f, 0.0f);
    }
}


/* ==================================================
 * Creatura quaeque
 * ================================================== */

interior vacuum
_rigorem_curare (
               PugnaElementa* e,
                       Pugna* pugna,
         constans PugnaMores* mores,
                         i32  index,
                         f32  dt)
{
    constans PugnaElementumForma* f = &FORMAE[PUGNA_ELEMENTUM_FRIGUS];
             PugnaElementaCorpus* b = &e->corpora[index];
                   PugnaCreatura* c = &pugna->creaturae[index];

    si (!_viva(c) || c->vita < b->vita)
    {
        /* ictus undecumque, etiam qui iam occidit */
        _frangere(e, pugna, mores, index);
        redde;
    }
    b->rigor   -= dt;
    b->riguit  += dt;
    si (b->rigor <= 0.0f)
    {
        b->rigor                         = 0.0f;
        b->riguit                        = 0.0f;
        b->onus[PUGNA_ELEMENTUM_FRIGUS]  = 0.0f;
        b->immunis                       = f->immunitas;
        _nuntiare(e, PUGNA_ELEMENTA_EVENTUS_SOLVITUR,
            PUGNA_ELEMENTUM_FRIGUS, c->x, c->y, c->z, c->scala);
    }
}

interior vacuum
_frigus_curare (
               PugnaElementa* e,
                       Pugna* pugna,
         constans PugnaMores* mores,
                         i32  index,
                         f32  dt)
{
    constans PugnaElementumForma* f = &FORMAE[PUGNA_ELEMENTUM_FRIGUS];
             PugnaElementaCorpus* b = &e->corpora[index];
                   PugnaCreatura* c = &pugna->creaturae[index];
                             f32* onus =
                                 &b->onus[PUGNA_ELEMENTUM_FRIGUS];

    si (b->rigor > 0.0f)
    {
        _rigorem_curare(e, pugna, mores, index, dt);
        redde;
    }
    b->immunis = b->immunis > dt ? b->immunis - dt : 0.0f;
    si (   *onus >= 1.0f && !c->aliena && _viva(c)
        && c->y - c->solum < IN_SOLO)
    {
        b->rigor   = f->rigor;
        b->riguit  = 0.0f;
        b->vita    = c->vita;
        _nuntiare(e, PUGNA_ELEMENTA_EVENTUS_RIGET,
            PUGNA_ELEMENTUM_FRIGUS, c->x, c->y, c->z, c->scala);
        redde;
    }
    /* plenum in aere manet donec descendat */
    si (*onus < 1.0f || c->aliena)
    {
        *onus = *onus > f->amissio * dt ? *onus - f->amissio * dt
            : 0.0f;
    }
}

interior vacuum
_ignem_curare (
               PugnaElementa* e,
                       Pugna* pugna,
         constans PugnaMores* mores,
                         i32  index,
                         f32  dt)
{
    constans PugnaElementumForma* f = &FORMAE[PUGNA_ELEMENTUM_IGNIS];
             PugnaElementaCorpus* b = &e->corpora[index];
                   PugnaCreatura* c = &pugna->creaturae[index];
                             f32* onus =
                                 &b->onus[PUGNA_ELEMENTUM_IGNIS];
                             i32 k;

    b->ustus = b->ustus > dt ? b->ustus - dt : 0.0f;
    si (!_viva(c))
    {
        si (b->ardor > 0.0f)
        {
            pugna_elementa_maculam_ponere(e, pugna,
                PUGNA_ELEMENTUM_IGNIS, c->x, c->solum, c->z, CINIS);
        }
        b->ardor  = 0.0f;
        *onus     = 0.0f;
        redde;
    }
    si (*onus >= 1.0f && b->rigor <= 0.0f)
    {
        si (b->ardor <= 0.0f)
        {
            b->ardoris_mora = f->ictus_mora;
            _nuntiare(e, PUGNA_ELEMENTA_EVENTUS_ACCENDITUR,
                PUGNA_ELEMENTUM_IGNIS, c->x, c->y, c->z, c->scala);
        }
        b->ardor  = f->rigor;
        *onus     = 0.0f;
    }
    si (b->ardor <= 0.0f)
    {
        *onus = *onus > f->amissio * dt ? *onus - f->amissio * dt
            : 0.0f;
        redde;
    }
    b->ardens_x  = c->x;
    b->ardens_y  = c->solum;
    b->ardens_z  = c->z;
    b->ardor     -= dt;
    si (b->ardor <= 0.0f)
    {
        b->ardor  = 0.0f;
        b->ustus  = f->immunitas;
        *onus     = 0.0f;
        redde;
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (   k != index && !(_corpus(e, pugna, k)->ardor > 0.0f)
            && _prope(pugna, k, c->x, c->y, c->z, f->contagii_radius))
        {
            (vacuum)pugna_elementa_tangere(e, pugna,
                PUGNA_ELEMENTUM_IGNIS, k, f->contagii_vis * dt);
        }
    }
    b->ardoris_mora -= dt;
    si (b->ardoris_mora <= 0.0f)
    {
        b->ardoris_mora += f->ictus_mora;
        (vacuum)pugna_creaturam_percutere(pugna, mores, index,
            f->ictus_damnum, 0.0f, 0.0f, 0.0f);
    }
}

interior vacuum
_fulmen_curare (
               PugnaElementa* e,
                       Pugna* pugna,
         constans PugnaMores* mores,
                         i32  index,
                         f32  dt)
{
    constans PugnaElementumForma* f = &FORMAE[PUGNA_ELEMENTUM_FULMEN];
             PugnaElementaCorpus* b = &e->corpora[index];
                             f32* onus =
                                 &b->onus[PUGNA_ELEMENTUM_FULMEN];

    b->tactus = b->tactus > dt ? b->tactus - dt : 0.0f;
    b->stupor = b->stupor > dt ? b->stupor - dt : 0.0f;
    si (*onus >= 1.0f && _viva(&pugna->creaturae[index]))
    {
        _ferire(e, pugna, mores, index);
        redde;
    }
    *onus = *onus > f->amissio * dt ? *onus - f->amissio * dt : 0.0f;
}

/* quid pugna sentiat et pictor videat */
interior vacuum
_affectum_ponere (
    constans PugnaElementaCorpus* b,
                   PugnaCreatura* c)
{
    f32 onus = b->onus[PUGNA_ELEMENTUM_FRIGUS];

    c->tarditas = 0.0f;
    c->affectus = PUGNA_AFFECTUS_NULLUS;
    si (!_viva(c))
    {
        redde;
    }
    si (!c->aliena)
    {
        c->tarditas = b->rigor > 0.0f || b->stupor > 0.0f ? 1.0f
            : onus * FORMAE[PUGNA_ELEMENTUM_FRIGUS].tarditas;
    }
    c->affectus = b->rigor > 0.0f ? PUGNA_AFFECTUS_RIGET
        : (b->stupor > 0.0f ? PUGNA_AFFECTUS_STUPET
        : (b->ardor > 0.0f ? PUGNA_AFFECTUS_ARDET
        : (onus > FRIGET ? PUGNA_AFFECTUS_FRIGET
        : PUGNA_AFFECTUS_NULLUS)));
}

vacuum
pugna_elementa_gradi (
               PugnaElementa* e,
                       Pugna* pugna,
         constans PugnaMores* mores,
                         f32  dt)
{
    i32 k;

    _maculas_curare(e, pugna, dt);
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        PugnaElementaCorpus* b = &e->corpora[k];

        /* ardens partita est: proles in ignem nascitur */
        si (   b->ardor > 0.0f && (!pugna->creaturae[k].adest
            || pugna->creaturae[k].id != b->id))
        {
            b->ardor = 0.0f;
            pugna_elementa_maculam_ponere(e, pugna,
                PUGNA_ELEMENTUM_IGNIS, b->ardens_x, b->ardens_y,
                b->ardens_z, CINIS);
        }
        si (!pugna->creaturae[k].adest)
        {
            perge;
        }
        si (_corpus(e, pugna, k)->vapor)
        {
            _vaporem_erumpere(e, pugna, mores, k);
        }
        /* ignis ante fulmen: ictus qui utrumque fert statim flagrat */
        _ignem_curare(e, pugna, mores, k, dt);
        _fulmen_curare(e, pugna, mores, k, dt);
        _frigus_curare(e, pugna, mores, k, dt);
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (pugna->creaturae[k].adest)
        {
            _affectum_ponere(_corpus(e, pugna, k),
                &pugna->creaturae[k]);
        }
    }
}


/* ==================================================
 * Legere
 * ================================================== */

f32
pugna_elementa_onus (
    constans PugnaElementa* e,
            constans Pugna* pugna,
            PugnaElementum  genus,
                       i32  index)
{
    si (   index >= PUGNA_CREATURAE || !pugna->creaturae[index].adest
        || e->corpora[index].id != pugna->creaturae[index].id)
    {
        redde 0.0f;
    }
    redde e->corpora[index].onus[genus];
}

b32
pugna_elementa_riget (
    constans PugnaElementa* e,
            constans Pugna* pugna,
                       i32  index)
{
    redde index < PUGNA_CREATURAE && pugna->creaturae[index].adest
        && e->corpora[index].id == pugna->creaturae[index].id
        && e->corpora[index].rigor > 0.0f;
}

b32
pugna_elementa_ardet (
    constans PugnaElementa* e,
            constans Pugna* pugna,
                       i32  index)
{
    redde index < PUGNA_CREATURAE && pugna->creaturae[index].adest
        && e->corpora[index].id == pugna->creaturae[index].id
        && e->corpora[index].ardor > 0.0f;
}

f32
pugna_elementa_maculae_pars (
    constans PugnaElementaMacula* macula)
{
    f32 residuum = FORMAE[macula->genus].maculae_tempus
        - macula->tempus;
    f32 pars = macula->tempus / PUGNA_ELEMENTA_CRESCIT;

    pars = residuum < PUGNA_ELEMENTA_ABIT ? residuum
        / PUGNA_ELEMENTA_ABIT : pars;
    redde pars < 0.0f ? 0.0f : (pars > 1.0f ? 1.0f : pars);
}

interior vacuum
_miscere (
    i32* summa,
    f32  numerus)
{
    i32 bita;
    f32 purus = numerus + 0.0f;      /* -0 fit +0 */
    i32 k;

    memcpy(&bita, &purus, magnitudo(bita));
    per (k = ZEPHYRUM; k < IV; k++)
    {
        *summa = (*summa ^ ((bita >> (k * VIII)) & 0xFFu)) * 16777619u;
    }
}

i32
pugna_elementa_signatura (
    constans PugnaElementa* e)
{
    i32 summa = 2166136261u;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (k >= SIGNATAE && !e->corpora[k].id)
        {
            perge;
        }
        per (j = ZEPHYRUM; j < PUGNA_ELEMENTA_GENERA; j++)
        {
            _miscere(&summa, e->corpora[k].onus[j]);
        }
        _miscere(&summa, e->corpora[k].rigor);
        _miscere(&summa, e->corpora[k].immunis);
        _miscere(&summa, e->corpora[k].ardor);
        _miscere(&summa, e->corpora[k].stupor);
    }
    per (k = ZEPHYRUM; k < PUGNA_ELEMENTA_MACULAE; k++)
    {
        si (e->maculae[k].adest)
        {
            _miscere(&summa, e->maculae[k].x);
            _miscere(&summa, e->maculae[k].z);
            _miscere(&summa, e->maculae[k].tempus);
        }
    }
    redde summa;
}
