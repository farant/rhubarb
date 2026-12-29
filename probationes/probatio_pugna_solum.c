/* probatio_pugna_solum.c - certamen in terra vera (pugna_solum.h):
 * clivus, rupes, aqua; lusor alienus; limaces quae domi habitant */
#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "pugna.h"
#include "pugna_mores.h"
#include "pugna_solum.h"
#include <math.h>
#include <string.h>

/* campus LXXX x LXXX unitatum, origo (-40, -40). x < 0: planum in 0;
 * x in [0, 10]: clivus ad altitudinem V; ultra: planum in V.
 * z > 20: planum depressum in -4 (rupes ad z = 20).
 * x < -30: aqua, superficies -0.2, fundus -3 */
#define CELLAE_LATERIS  (LXXX * MUNDUS_CELLAE_PER_UNITATEM)
#define ORIGO           (-40.0f)

interior f32
_clivus (
    f32 x)
{
    redde x <= 0.0f ? 0.0f : (x >= 10.0f ? 5.0f : x * 0.5f);
}

interior MundusSolum*
_campus (
    Piscina* piscina)
{
       MundusSolum* s = (MundusSolum*)piscina_allocare(piscina,
           magnitudo(MundusSolum));
    memoriae_index cellae = (memoriae_index)CELLAE_LATERIS
        * CELLAE_LATERIS;
               i32 x;
               i32 z;

    memset(s, ZEPHYRUM, magnitudo(MundusSolum));
    s->origo_x   = ORIGO;
    s->origo_z   = ORIGO;
    s->latitudo  = CELLAE_LATERIS;
    s->altitudo  = CELLAE_LATERIS;
    s->genera    = (i8*)piscina_allocare(piscina, cellae);
    s->altitudines     = (f32*)piscina_allocare(piscina,
        cellae * magnitudo(f32));
    s->fundi           = (f32*)piscina_allocare(piscina,
        cellae * magnitudo(f32));
    s->aquae_altitudo  = -8.0f;
    per (z = ZEPHYRUM; z < CELLAE_LATERIS; z++)
    {
        per (x = ZEPHYRUM; x < CELLAE_LATERIS; x++)
        {
            memoriae_index k = (memoriae_index)z * CELLAE_LATERIS
                + (memoriae_index)x;
            f32 m_x = ORIGO + ((f32)x + 0.5f)
                / (f32)MUNDUS_CELLAE_PER_UNITATEM;
            f32 m_z = ORIGO + ((f32)z + 0.5f)
                / (f32)MUNDUS_CELLAE_PER_UNITATEM;

            s->genera[k]       = MUNDUS_SOLUM_GRESSIBILE;
            s->altitudines[k]  = m_z > 20.0f ? -4.0f : _clivus(m_x);
            s->fundi[k]        = s->altitudines[k];
            si (m_x < -30.0f)
            {
                s->genera[k]       = MUNDUS_SOLUM_AQUA;
                s->altitudines[k]  = -0.2f;
                s->fundi[k]        = -3.0f;
            }
        }
    }
    redde s;
}

nomen structura {
    PugnaSolum terra;
         Pugna p;
    PugnaMores m;
} Certamen;

interior vacuum
_incipere (
       Certamen* c,
        Piscina* piscina,
            f32  x,
            f32  z)
{
    PugnaAthleta* a = &c->p.athletae[ZEPHYRUM];

    c->m = pugna_mores_ordinarii();
    pugna_solum_incipere(&c->terra);
    c->terra.solum = _campus(piscina);
    pugna_in_terra_incipere(&c->p, &c->m, &c->terra.terra, I, IX);
    a->x = x;
    a->z = z;
    (vacuum)pugna_solum_aptum(&c->terra, x, z, 0.5f, &a->y);
    a->solum = a->y;
}

interior i32
_gradus (
             Certamen* c,
                  f32  x,
                  f32  z,
                  b32  ictus,
                  b32  saltus,
                  b32  fuga,
                  i32  numerus,
    PugnaEventusGenus  genus)
{
    PugnaVoluntas v;
              i32 visi = ZEPHYRUM;
              i32 j;
              i32 k;

    v.x       = x;
    v.z       = z;
    v.ictus   = ictus;
    v.saltus  = saltus;
    v.fuga    = fuga;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        pugna_gradi(&c->p, &c->m, &v, PUGNA_DT);
        per (j = ZEPHYRUM; j < c->p.eventuum; j++)
        {
            visi += c->p.eventus[j].genus == genus ? I : ZEPHYRUM;
        }
    }
    redde visi;
}

interior vacuum
_sectio_terra (
    CredoContextus* contextus)
{
        Certamen  c;
    PugnaAthleta* a = &c.p.athletae[ZEPHYRUM];
             i32  k;
             f32  y;

    CREDO_GRADUS("cursus et fuga clivum sequuntur, sursum et deorsum");
    _incipere(&c, contextus->piscina, -2.0f, 0.0f);
    per (k = ZEPHYRUM; k < 100; k++)
    {
        (vacuum)_gradus(&c, 1.0f, 0.0f, FALSUM, FALSUM, k % XL == X, I,
            PUGNA_EVENTUS_FUGIT);
        CREDO_VERUM (a->in_solo);
        CREDO_VERUM (fabs((f64)(a->y - _clivus(a->x))) < 0.2);
    }
    CREDO_VERUM (a->x > 6.0f);
    per (k = ZEPHYRUM; k < 240; k++)
    {
        (vacuum)_gradus(&c, -1.0f, 0.0f, FALSUM, FALSUM, FALSUM, I,
            PUGNA_EVENTUS_FUGIT);
        CREDO_VERUM (a->in_solo);
    }
    CREDO_VERUM (a->y < 0.5f);

    CREDO_GRADUS("fuga nec de rupe nec in aquam fert");
    _incipere(&c, contextus->piscina, -5.0f, 18.0f);
    (vacuum)_gradus(&c, 0.0f, 1.0f, FALSUM, FALSUM, VERUM, XXX,
        PUGNA_EVENTUS_FUGIT);
    CREDO_VERUM (a->z < 20.0f && a->z > 19.0f && a->y > -0.1f);
    _incipere(&c, contextus->piscina, -28.0f, 0.0f);
    (vacuum)_gradus(&c, -1.0f, 0.0f, FALSUM, FALSUM, VERUM, XXX,
        PUGNA_EVENTUS_FUGIT);
    CREDO_VERUM (a->x > -30.0f && a->x < -29.0f);

    CREDO_GRADUS("impressio in monte: altitudo a solo, non a mari");
    _incipere(&c, contextus->piscina, 15.0f, 0.0f);
    (vacuum)_gradus(&c, 0.0f, 0.0f, FALSUM, VERUM, FALSUM, I,
        PUGNA_EVENTUS_SALIT);
    /* vix a solo: nondum licet */
    CREDO_AEQUALIS_I32 (_gradus(&c, 0.0f, 0.0f, VERUM, FALSUM, FALSUM,
        I, PUGNA_EVENTUS_PENDET), ZEPHYRUM);
    _incipere(&c, contextus->piscina, 15.0f, 0.0f);
    (vacuum)_gradus(&c, 0.0f, 0.0f, FALSUM, VERUM, FALSUM, I,
        PUGNA_EVENTUS_SALIT);
    (vacuum)_gradus(&c, 0.0f, 0.0f, FALSUM, FALSUM, FALSUM, XV,
        PUGNA_EVENTUS_SALIT);
    CREDO_AEQUALIS_I32 (_gradus(&c, 0.0f, 0.0f, VERUM, FALSUM, FALSUM,
        LX, PUGNA_EVENTUS_IMPRIMIT), I);
    y = a->y;
    CREDO_VERUM (y > 4.99f && y < 5.01f);

    CREDO_GRADUS("ictus per rupem non percutit; in plano percutit");
    _incipere(&c, contextus->piscina, -5.0f, 19.2f);
    k = pugna_creaturam_addere(&c.p, &c.m, PUGNA_LIMAX, 1.0f, -5.0f,
        20.9f);
    c.p.creaturae[k].dormit = VERUM;
    CREDO_VERUM (c.p.creaturae[k].y < -3.9f);
    CREDO_AEQUALIS_I32 (_gradus(&c, 0.0f, 1.0f, VERUM, FALSUM, FALSUM,
        XXX, PUGNA_EVENTUS_PERCUTIT), ZEPHYRUM);
    _incipere(&c, contextus->piscina, 15.0f, 0.0f);
    k = pugna_creaturam_addere(&c.p, &c.m, PUGNA_LIMAX, 1.0f, 15.0f,
        1.5f);
    c.p.creaturae[k].dormit = VERUM;
    CREDO_AEQUALIS_I32 (_gradus(&c, 0.0f, 1.0f, VERUM, FALSUM, FALSUM,
        XXX, PUGNA_EVENTUS_PERCUTIT), I);
}

interior vacuum
_sectio_alienus (
    CredoContextus* contextus)
{
        Certamen  c;
    PugnaAthleta* a = &c.p.athletae[ZEPHYRUM];
             i32  k;

    CREDO_GRADUS("liber: pugna eum non movet, non tollit, non demittit");
    _incipere(&c, contextus->piscina, -5.0f, 0.0f);
    a->alienus  = VERUM;
    a->y        = 3.0f;
    a->in_solo  = FALSUM;
    CREDO_AEQUALIS_I32 (_gradus(&c, 1.0f, 0.0f, FALSUM, VERUM, FALSUM,
        XX, PUGNA_EVENTUS_SALIT), ZEPHYRUM);
    CREDO_VERUM (a->x == -5.0f && a->y == 3.0f);

    CREDO_GRADUS("in aere ictus impressio est; post eam iterum liber");
    CREDO_AEQUALIS_I32 (_gradus(&c, 0.0f, 0.0f, VERUM, FALSUM, FALSUM,
        XC, PUGNA_EVENTUS_IMPRIMIT), I);
    CREDO_VERUM (a->actus == PUGNA_LIBER && a->in_solo && a->y < 0.01f);

    CREDO_GRADUS("saltus ictum abrumpit: eventus, deinde vocantis est");
    (vacuum)_gradus(&c, 0.0f, 0.0f, FALSUM, FALSUM, FALSUM, X,
        PUGNA_EVENTUS_SALIT);
    (vacuum)_gradus(&c, 0.0f, 0.0f, VERUM, FALSUM, FALSUM, XVI,
        PUGNA_EVENTUS_SALIT);
    CREDO_AEQUALIS_I32 (_gradus(&c, 0.0f, 0.0f, FALSUM, VERUM, FALSUM,
        XV, PUGNA_EVENTUS_SALIT), I);
    CREDO_VERUM (a->actus == PUGNA_LIBER);

    CREDO_GRADUS("iacet donec erigitur; pugna non finitur");
    a->in_solo  = VERUM;
    a->vita     = I;
    k = pugna_creaturam_addere(&c.p, &c.m, PUGNA_LIMAX, 1.0f, a->x,
        a->z + 1.5f);
    CREDO_AEQUALIS_I32 (_gradus(&c, 0.0f, 0.0f, FALSUM, FALSUM, FALSUM,
        600, PUGNA_EVENTUS_CECIDIT), I);
    CREDO_VERUM (a->actus == PUGNA_IACET);
    CREDO_VERUM (c.p.exitus == PUGNA_PUGNATUR && c.p.unda == ZEPHYRUM);
    c.p.pax = 5.0f;
    pugna_athletam_erigere(&c.p, &c.m, ZEPHYRUM, 3.0f);
    CREDO_AEQUALIS_S32 (a->vita, c.m.vita);
    CREDO_AEQUALIS_I32 (_gradus(&c, 0.0f, 0.0f, FALSUM, FALSUM, FALSUM,
        200, PUGNA_EVENTUS_ADMONET), ZEPHYRUM);
    CREDO_FALSUM (c.p.creaturae[k].vidit);
}

interior vacuum
_sectio_domus (
    CredoContextus* contextus)
{
         Certamen  c;
     PugnaAthleta* a = &c.p.athletae[ZEPHYRUM];
    PugnaCreatura* l;
              i32  k;
              f32  iter = 0.0f;
              f32  prius;

    CREDO_GRADUS("sine hoste circa sedem vagatur, aquam non intrat");
    _incipere(&c, contextus->piscina, 15.0f, 0.0f);
    k = pugna_creaturam_addere(&c.p, &c.m, PUGNA_LIMAX, 1.0f, -27.0f,
        0.0f);
    l               = &c.p.creaturae[k];
    l->visus        = 9.0f;
    l->visus_finis  = 16.0f;
    l->vagatio      = 5.0f;
    l->sedes_x      = -27.0f;
    l->sedes_z      = 0.0f;
    per (k = ZEPHYRUM; k < 7200; k++)
    {
        prius = l->x;
        (vacuum)_gradus(&c, 0.0f, 0.0f, FALSUM, FALSUM, FALSUM, I,
            PUGNA_EVENTUS_SALIT);
        iter += (f32)fabs((f64)(l->x - prius));
        CREDO_VERUM (l->x > -30.0f && l->x < -19.0f);
        CREDO_VERUM (l->z > -8.0f && l->z < 8.0f);
        CREDO_FALSUM (l->vidit);
    }
    CREDO_VERUM (iter > 5.0f);

    CREDO_GRADUS("prope videt et petit; ultra finem obliviscitur");
    a->x        = l->x + 8.0f;
    a->z        = l->z;
    a->y        = 0.0f;
    a->alienus  = VERUM;
    CREDO_VERUM (_gradus(&c, 0.0f, 0.0f, FALSUM, FALSUM, FALSUM, 900,
        PUGNA_EVENTUS_LAEDITUR) > ZEPHYRUM);
    CREDO_VERUM (l->vidit);
    a->x = l->x + 12.0f;
    (vacuum)_gradus(&c, 0.0f, 0.0f, FALSUM, FALSUM, FALSUM, I,
        PUGNA_EVENTUS_SALIT);
    CREDO_VERUM (l->vidit);
    a->x = l->x + 17.0f;
    (vacuum)_gradus(&c, 0.0f, 0.0f, FALSUM, FALSUM, FALSUM, II,
        PUGNA_EVENTUS_SALIT);
    CREDO_FALSUM (l->vidit);

    CREDO_GRADUS("dormiens stat; ductus ducem petit nec oppugnat");
    _incipere(&c, contextus->piscina, -10.0f, 0.0f);
    k  = pugna_creaturam_addere(&c.p, &c.m, PUGNA_LIMAX, 1.0f, -8.0f,
        0.0f);
    l          = &c.p.creaturae[k];
    l->dormit  = VERUM;
    CREDO_AEQUALIS_I32 (_gradus(&c, 0.0f, 0.0f, FALSUM, FALSUM, FALSUM,
        600, PUGNA_EVENTUS_ADMONET), ZEPHYRUM);
    CREDO_VERUM (l->x == -8.0f);
    l->dormit   = FALSUM;
    l->ducitur  = VERUM;
    l->dux_x    = -8.0f;
    l->dux_z    = 10.0f;
    CREDO_AEQUALIS_I32 (_gradus(&c, 0.0f, 0.0f, FALSUM, FALSUM, FALSUM,
        600, PUGNA_EVENTUS_ADMONET), ZEPHYRUM);
    CREDO_VERUM (l->z > 6.0f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "terram", _sectio_terra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "alienum", _sectio_alienus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "domum", _sectio_domus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("pugna_solum", SECTIONES);
}
