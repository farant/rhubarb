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

hic_manens constans PugnaElementumForma FORMAE[PUGNA_ELEMENTA_GENERA] =
    {
    /* FRIGUS */
    { 0.18f, 0.65f, 2.6f, 1.0f, II, 9.0f, 2.2f, 0.55f, 6.0f, 0.9f }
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

b32
pugna_elementa_tangere (
          PugnaElementa* e,
         constans Pugna* pugna,
         PugnaElementum  genus,
                    i32  index,
                    f32  vis)
{
    PugnaElementaCorpus* b;

    si (   index >= PUGNA_CREATURAE || !_viva(&pugna->creaturae[index])
        || !(vis > 0.0f))
    {
        redde FALSUM;
    }
    b = _corpus(e, pugna, index);
    si (b->immunis > 0.0f || b->rigor > 0.0f)
    {
        redde FALSUM;
    }
    b->onus[genus] += vis;
    b->onus[genus] = b->onus[genus] > 1.0f ? 1.0f : b->onus[genus];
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

/* e medio maculae ad marginem laminae: nec murus nec hiatus obstat? */
interior b32
_pervenitur (
    constans PugnaTerra* terra,
                    f32  x,
                    f32  y,
                    f32  z,
                    f32  motus_x,
                    f32  motus_z)
{
    f32 a = x;
    f32 b = y + PROBATIONIS_ALTUM;
    f32 c = z;

    (vacuum)terra->movere(terra->contextus, FALSUM, &a, &b, &c,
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
                && _pervenitur(pugna->terra, x, y, z, d_x * q, d_z * q);
        }
        si (   iacet && solum - y < LAMINAE_TERRA
            && y - solum < LAMINAE_TERRA)
        {
            laminae |= (i32)I << k;
        }
    }
    redde laminae;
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
    laminae = _laminas_locare(pugna, x, y, z, radius);
    si (laminae == ZEPHYRUM)
    {
        redde;
    }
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
_in_glacie (
    constans PugnaElementaMacula* m,
                             f32  x,
                             f32  z)
{
    i32 k;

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
        per (j = ZEPHYRUM; j < PUGNA_CREATURAE; j++)
        {
            constans PugnaCreatura* c    = &pugna->creaturae[j];
                               f32  d_y  = c->y - m->y;

            si (   c->adest && d_y < MACULAE_ALTUM
                && d_y > -MACULAE_ALTUM
                && _in_glacie(m, c->x, c->z))
            {
                (vacuum)pugna_elementa_tangere(e, pugna, m->genus, j,
                    f->maculae_vis * dt);
            }
        }
    }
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
    c->tarditas                      = 0.0f;
    _nuntiare(e, PUGNA_ELEMENTA_EVENTUS_FRANGITUR,
        PUGNA_ELEMENTUM_FRIGUS, x, c->y,
        z, f->contagii_radius);
    /* quo ictus impulit */
    ad_x = l > 0.01f ? ad_x / l : -c->ante_x;
    ad_z = l > 0.01f ? ad_z / l : -c->ante_z;
    (vacuum)pugna_creaturam_percutere(pugna, mores, index,
        f->fracturae_damnum, ad_x, ad_z, f->fracturae_impulsus);
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* v    = &pugna->creaturae[k];
                           f32  d_x  = v->x - x;
                           f32  d_z  = v->z - z;
                           f32  d_y  = v->y - c->y;

        si (   k != index && v->adest && d_y < CONTAGII_ALTUM
            && d_y > -CONTAGII_ALTUM && d_x * d_x + d_z * d_z
                < f->contagii_radius * f->contagii_radius)
        {
            (vacuum)pugna_elementa_tangere(e, pugna,
                PUGNA_ELEMENTUM_FRIGUS, k,
                f->contagii_vis);
        }
    }
}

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
        c->tarditas                      = 0.0f;
        _nuntiare(e, PUGNA_ELEMENTA_EVENTUS_SOLVITUR,
            PUGNA_ELEMENTUM_FRIGUS, c->x,
            c->y, c->z, c->scala);
    }
}

vacuum
pugna_elementa_gradi (
               PugnaElementa* e,
                       Pugna* pugna,
         constans PugnaMores* mores,
                         f32  dt)
{
    constans PugnaElementumForma* f = &FORMAE[PUGNA_ELEMENTUM_FRIGUS];
                             i32  k;

    _maculas_curare(e, pugna, dt);
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
              PugnaCreatura* c = &pugna->creaturae[k];
        PugnaElementaCorpus* b;
                        f32* onus;

        si (!c->adest)
        {
            perge;
        }
        b     = _corpus(e, pugna, k);
        onus  = &b->onus[PUGNA_ELEMENTUM_FRIGUS];
        si (b->rigor > 0.0f)
        {
            _rigorem_curare(e, pugna, mores, k, dt);
            perge;
        }
        si (!_viva(c))
        {
            c->tarditas = 0.0f;
            perge;
        }
        b->immunis = b->immunis > dt ? b->immunis - dt : 0.0f;
        si (   *onus >= 1.0f && !c->aliena
            && c->y - c->solum < IN_SOLO)
        {
            b->rigor     = f->rigor;
            b->riguit    = 0.0f;
            b->vita      = c->vita;
            c->tarditas  = 1.0f;
            _nuntiare(e, PUGNA_ELEMENTA_EVENTUS_RIGET,
                PUGNA_ELEMENTUM_FRIGUS, c->x,
                c->y, c->z, c->scala);
            perge;
        }
        si (!c->aliena)
        {
            c->tarditas = *onus * f->tarditas;
        }
        /* plenum in aere manet donec descendat */
        si (*onus < 1.0f || c->aliena)
        {
            *onus = *onus > f->amissio * dt ? *onus - f->amissio * dt
                : 0.0f;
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
        per (j = ZEPHYRUM; j < PUGNA_ELEMENTA_GENERA; j++)
        {
            _miscere(&summa, e->corpora[k].onus[j]);
        }
        _miscere(&summa, e->corpora[k].rigor);
        _miscere(&summa, e->corpora[k].immunis);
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
