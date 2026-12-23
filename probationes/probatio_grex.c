/* probatio_grex.c - Probationes gregum (grex.h): sedes ex semine,
 * status, motus in tabula gressus manu structa (campus planus cum
 * stagno et muro), fuga, aqua, nox.
 */
#include "latina.h"
#include "credo.h"
#include "grex.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* campus LXXX x LXXX unitatum, origo (-40, -40) */
#define LATUS_UNITATUM  LXXX
#define LATUS_CELLARUM  (LATUS_UNITATUM * MUNDUS_CELLAE_PER_UNITATEM)
#define ORIGO           (-40.0f)

/* stagnum: discus radii VI circa (20, 0); superficies -0.2, fundus
 * -1.5; circa id VADUM ALTUM usque ad radium VIII (cellae
 * gressibiles, solum -0.8: sub aqua plus quam ovis intrat). Murus
 * solidus: x in [-22, -20], z in [-10, 10]. SUGGESTUS gressibilis
 * altus III: x in [-12, -4], z in [0, 40] (paries: regula gradus
 * obstat) */
#define VADI_RADIUS     8.0f
#define STAGNUM_X       20.0f
#define STAGNUM_Z       0.0f
#define STAGNUM_RADIUS  6.0f

interior MundusSolum*
_campum_struere (
    Piscina* piscina,
        b32  cum_stagno)
{
    MundusSolum* s = (MundusSolum*)piscina_allocare(piscina,
        magnitudo(MundusSolum));
    memoriae_index cellae = (memoriae_index)LATUS_CELLARUM
        * LATUS_CELLARUM;
    i32 x;
    i32 z;

    memset(s, ZEPHYRUM, magnitudo(MundusSolum));
    s->origo_x   = ORIGO;
    s->origo_z   = ORIGO;
    s->latitudo  = LATUS_CELLARUM;
    s->altitudo  = LATUS_CELLARUM;
    s->genera    = (i8*)piscina_allocare(piscina, cellae);
    s->altitudines  = (f32*)piscina_allocare(piscina,
        cellae * magnitudo(f32));
    s->fundi        = (f32*)piscina_allocare(piscina,
        cellae * magnitudo(f32));
    s->aquae_altitudo = -0.2f;
    per (z = ZEPHYRUM; z < LATUS_CELLARUM; z++)
    {
        per (x = ZEPHYRUM; x < LATUS_CELLARUM; x++)
        {
            memoriae_index k = (memoriae_index)z * LATUS_CELLARUM
                + (memoriae_index)x;
            f32 m_x = ORIGO + ((f32)x + 0.5f)
                / (f32)MUNDUS_CELLAE_PER_UNITATEM;
            f32 m_z = ORIGO + ((f32)z + 0.5f)
                / (f32)MUNDUS_CELLAE_PER_UNITATEM;
            f32 d_x = m_x - STAGNUM_X;
            f32 d_z = m_z - STAGNUM_Z;

            s->genera[k]       = MUNDUS_SOLUM_GRESSIBILE;
            s->altitudines[k]  = 0.0f;
            s->fundi[k]        = 0.0f;
            si (   cum_stagno && d_x * d_x + d_z * d_z
                < STAGNUM_RADIUS * STAGNUM_RADIUS)
            {
                s->genera[k]       = MUNDUS_SOLUM_AQUA;
                s->altitudines[k]  = -0.2f;
                s->fundi[k]        = -1.5f;
            }
            alioquin si (   cum_stagno && d_x * d_x + d_z * d_z
                         < VADI_RADIUS * VADI_RADIUS)
            {
                s->altitudines[k]  = -0.8f;
                s->fundi[k]        = -0.8f;
            }
            si (m_x > -12.0f && m_x < -4.0f && m_z > 0.0f)
            {
                s->altitudines[k]  = 3.0f;
            }
            si (   m_x > -22.0f && m_x < -20.0f && m_z > -10.0f
                && m_z < 10.0f)
            {
                s->genera[k]       = MUNDUS_SOLUM_SOLIDUM;
                s->altitudines[k]  = 3.0f;
            }
        }
    }
    redde s;
}

/* mores probationis: sedes parvae (XL), omnis cella gregem habet */
interior GrexMores
_mores (vacuum)
{
    GrexMores m = grex_mores_ovium();

    m.spatium_sedis  = 40.0f;
    m.frequentia     = 1.0f;
    redde m;
}

interior i32
_cum_statu (
    constans Grex* g,
       GrexStatus  status)
{
    constans GrexAnimal* a;
                    i32  n = ZEPHYRUM;
                    i32  numerus;
                    i32  k;

    a = grex_animalia(g, &numerus);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (a[k].status == status)
        {
            n++;
        }
    }
    redde n;
}

/* locus aptus: solum dimidium orientale */
interior b32
_oriens (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    (vacuum)contextus;
    (vacuum)z;
    redde x > 0.0f;
}

interior vacuum
_sectio_sedes (
    CredoContextus* c)
{
               GrexMores  m = _mores();
                    Grex* g;
                    Grex* alter;
     constans GrexAnimal* a;
     constans GrexAnimal* b;
                     i32  numerus   = ZEPHYRUM;
                     i32  alterius  = ZEPHYRUM;
                     i32  k;
                     f32  c_x;
                     f32  c_z;
                     f32  d_x;
                     f32  d_z;

    CREDO_GRADUS("argumenta prava");
    CREDO_VERUM (grex_creare(NIHIL, VII, NIHIL) == NIHIL);
    CREDO_AEQUALIS_I32 (grex_curare(NIHIL, 0.0f, 0.0f, 50.0f, NIHIL,
        NIHIL), ZEPHYRUM);
    CREDO_VERUM (grex_animalia(NIHIL, &numerus) == NIHIL);
    CREDO_AEQUALIS_I32 (numerus, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (grex_greges(NIHIL), ZEPHYRUM);
    CREDO_FALSUM (grex_centrum(NIHIL, ZEPHYRUM, &c_x, &c_z, &d_x,
        &d_z));
    grex_gradus(NIHIL, NIHIL, 0.1f, FALSUM, 0.0f, 0.0f, 12.0f);

    CREDO_GRADUS("copia nova vacua; curare greges condit");
    g = grex_creare(c->piscina, VII, &m);
    CREDO_NECESSE (g != NIHIL);
    CREDO_AEQUALIS_I32 (grex_greges(g), ZEPHYRUM);
    CREDO_VERUM (grex_animalia(g, &numerus) == NIHIL);
    /* radius LX circa originem: cellae XL latae, omnes cum grege */
    CREDO_VERUM (grex_curare(g, 0.0f, 0.0f, 60.0f, NIHIL, NIHIL)
        >= IV);
    a = grex_animalia(g, &numerus);
    CREDO_NECESSE (a != NIHIL);
    CREDO_VERUM (numerus >= grex_greges(g) * m.minima);
    CREDO_VERUM (numerus <= grex_greges(g) * m.maxima);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        /* nova latent; prope domum gregis sui */
        CREDO_AEQUALIS_I32 (a[k].status, GREX_LATET);
        CREDO_VERUM (a[k].grex < grex_greges(g));
        CREDO_VERUM (grex_centrum(g, a[k].grex, &c_x, &c_z, &d_x,
            &d_z));
        CREDO_VERUM (c_x == d_x && c_z == d_z);
        CREDO_VERUM ((a[k].x - d_x) * (a[k].x - d_x)
            + (a[k].z - d_z) * (a[k].z - d_z)
            <= m.radius_gregis * m.radius_gregis);
    }
    per (k = ZEPHYRUM; k < grex_greges(g); k++)
    {
        CREDO_VERUM (grex_centrum(g, k, NIHIL, NIHIL, &d_x, &d_z));
        CREDO_VERUM (d_x * d_x + d_z * d_z <= 60.0f * 60.0f);
    }
    CREDO_FALSUM (grex_centrum(g, grex_greges(g), &c_x, &c_z, &d_x,
        &d_z));

    CREDO_GRADUS("semen idem: greges eidem; curare bis nihil addit");
    alter = grex_creare(c->piscina, VII, &m);
    (vacuum)grex_curare(alter, 0.0f, 0.0f, 60.0f, NIHIL, NIHIL);
    b = grex_animalia(alter, &alterius);
    CREDO_AEQUALIS_I32 (alterius, numerus);
    CREDO_VERUM (memcmp(a, b, (memoriae_index)numerus
        * magnitudo(GrexAnimal)) == ZEPHYRUM);
    k = grex_greges(g);
    CREDO_AEQUALIS_I32 (grex_curare(g, 0.0f, 0.0f, 60.0f, NIHIL,
        NIHIL), k);
    (vacuum)grex_animalia(g, &alterius);
    CREDO_AEQUALIS_I32 (alterius, numerus);

    CREDO_GRADUS("semen aliud: loci alii");
    alter = grex_creare(c->piscina, VIII, &m);
    (vacuum)grex_curare(alter, 0.0f, 0.0f, 60.0f, NIHIL, NIHIL);
    b = grex_animalia(alter, &alterius);
    CREDO_NECESSE (b != NIHIL);
    CREDO_VERUM (alterius != numerus || memcmp(a, b,
        (memoriae_index)numerus * magnitudo(GrexAnimal)) != ZEPHYRUM);

    CREDO_GRADUS("longinqui dimittuntur; redeuntes domi renascuntur");
    CREDO_AEQUALIS_I32 (grex_curare(g, 5000.0f, 0.0f, 0.0f, NIHIL,
        NIHIL), ZEPHYRUM);
    CREDO_VERUM (grex_animalia(g, &alterius) == NIHIL);
    /* cum radio vero: greges loci prioris abeunt, novi adsunt */
    (vacuum)grex_curare(g, 0.0f, 0.0f, 60.0f, NIHIL, NIHIL);
    CREDO_VERUM (grex_curare(g, 5000.0f, 0.0f, 60.0f, NIHIL, NIHIL)
        >= IV);
    {
        i32 q;

        per (q = ZEPHYRUM; q < grex_greges(g); q++)
        {
            CREDO_VERUM (grex_centrum(g, q, NIHIL, NIHIL, &d_x, &d_z));
            CREDO_VERUM (d_x > 4900.0f);
        }
    }
    (vacuum)grex_curare(g, 5000.0f, 0.0f, 0.0f, NIHIL, NIHIL);
    /* radius 0 omnes dimittit nisi domus in puncto ipso */
    CREDO_AEQUALIS_I32 (grex_greges(g), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (grex_curare(g, 0.0f, 0.0f, 60.0f, NIHIL,
        NIHIL), k);
    b = grex_animalia(g, &alterius);
    CREDO_AEQUALIS_I32 (alterius, numerus);

    CREDO_GRADUS("locus non aptus: nullus grex ibi");
    alter = grex_creare(c->piscina, VII, &m);
    CREDO_VERUM (grex_curare(alter, 0.0f, 0.0f, 60.0f, _oriens, NIHIL)
        >= I);
    CREDO_VERUM (grex_greges(alter) < k);
    per (k = ZEPHYRUM; k < grex_greges(alter); k++)
    {
        CREDO_VERUM (grex_centrum(alter, k, NIHIL, NIHIL, &d_x, &d_z));
        CREDO_VERUM (d_x > 0.0f);
    }

    CREDO_GRADUS("frequentia 0: nulli; mores ordinarii: pars");
    m.frequentia  = 0.0f;
    alter         = grex_creare(c->piscina, VII, &m);
    CREDO_AEQUALIS_I32 (grex_curare(alter, 0.0f, 0.0f, 200.0f, NIHIL,
        NIHIL), ZEPHYRUM);
    alter  = grex_creare(c->piscina, VII, NIHIL);
    k      = grex_curare(alter, 0.0f, 0.0f, 400.0f, NIHIL, NIHIL);
    /* circulus radii CD: circa LXXVIII cellae LXXX latae; pars 0.45 */
    CREDO_VERUM (k >= XV);
    CREDO_VERUM (k <= GREX_GREGES_MAXIMI);
}

/* grex unus in campo: copia cum sede (0, 0) sola viva */
interior Grex*
_gregem_unum (
    CredoContextus* c,
               i32  semen)
{
    GrexMores  m    = _mores();
         Grex* g    = grex_creare(c->piscina, semen, &m);
          f32  d_x  = 0.0f;
          f32  d_z  = 0.0f;

    /* radius parvus circa medium cellae (0, 0): una sedes */
    (vacuum)grex_curare(g, 20.0f, 20.0f, 20.0f, NIHIL, NIHIL);
    si (   grex_greges(g) != I || !grex_centrum(g, ZEPHYRUM, NIHIL,
            NIHIL, &d_x, &d_z))
    {
        redde NIHIL;
    }
    redde g;
}

interior vacuum
_sectio_vita (
    CredoContextus* c)
{
            MundusSolum* campus  = _campum_struere(c->piscina, FALSUM);
                    Grex* g      = _gregem_unum(c, VII);
                    Grex* alter;
    constans GrexAnimal* a;
    constans GrexAnimal* b;
               GrexAnimal initia[GREX_GREGIS_MAXIMA];
                    i32  numerus   = ZEPHYRUM;
                    i32  alterius  = ZEPHYRUM;
                    i32  k;
                    i32  gradus;
                    i32  moti        = ZEPHYRUM;
                    i32  pascentes   = ZEPHYRUM;
                    i32  ambulantes  = ZEPHYRUM;
                    f32  c_x;
                    f32  c_z;
                    GrexMores m = _mores();

    CREDO_NECESSE (g != NIHIL);
    CREDO_GRADUS("sine tabula omnia latent");
    grex_gradus(g, NIHIL, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
    a = grex_animalia(g, &numerus);
    CREDO_NECESSE (a != NIHIL && numerus >= m.minima);
    CREDO_AEQUALIS_I32 (_cum_statu(g, GREX_LATET), numerus);

    CREDO_GRADUS("in tabula apparent, humi stant");
    grex_gradus(g, campus, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
    a = grex_animalia(g, &numerus);
    CREDO_AEQUALIS_I32 (_cum_statu(g, GREX_LATET), ZEPHYRUM);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        CREDO_VERUM (a[k].y == 0.0f);
        CREDO_AEQUALIS_I32 (a[k].index, k);
        initia[k] = a[k];
    }
    /* secundae nihil aut negativae: nihil fit */
    grex_gradus(g, campus, 0.0f, FALSUM, 0.0f, 0.0f, 12.0f);
    grex_gradus(g, campus, -1.0f, FALSUM, 0.0f, 0.0f, 12.0f);
    a = grex_animalia(g, &numerus);
    CREDO_VERUM (memcmp(a, initia, (memoriae_index)numerus
        * magnitudo(GrexAnimal)) == ZEPHYRUM);

    CREDO_GRADUS("tabula sublata: latent; reddita: iterum stant");
    grex_gradus(g, NIHIL, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
    (vacuum)grex_animalia(g, &numerus);
    CREDO_AEQUALIS_I32 (_cum_statu(g, GREX_LATET), numerus);
    grex_gradus(g, campus, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
    CREDO_AEQUALIS_I32 (_cum_statu(g, GREX_LATET), ZEPHYRUM);
    a = grex_animalia(g, &numerus);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        initia[k] = a[k];
    }

    CREDO_GRADUS("duo minuta: pascuntur, ambulant, prope centrum");
    per (gradus = ZEPHYRUM; gradus < MMCD; gradus++)
    {
        grex_gradus(g, campus, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
        pascentes   += _cum_statu(g, GREX_PASCITUR);
        ambulantes  += _cum_statu(g, GREX_AMBULAT);
        CREDO_AEQUALIS_I32 (_cum_statu(g, GREX_FUGIT), ZEPHYRUM);
        CREDO_AEQUALIS_I32 (_cum_statu(g, GREX_BIBIT), ZEPHYRUM);
    }
    a = grex_animalia(g, &numerus);
    CREDO_VERUM (grex_centrum(g, ZEPHYRUM, &c_x, &c_z, NIHIL, NIHIL));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 d_x = a[k].x - initia[k].x;
        f32 d_z = a[k].z - initia[k].z;

        si (d_x * d_x + d_z * d_z > 1.0f)
        {
            moti++;
        }
        CREDO_VERUM (a[k].status != GREX_LATET);
        CREDO_VERUM ((a[k].x - c_x) * (a[k].x - c_x)
            + (a[k].z - c_z) * (a[k].z - c_z)
            < m.radius_gregis * m.radius_gregis * 9.0f);
        CREDO_VERUM (a[k].gyrus > -181.0f && a[k].gyrus < 181.0f);
    }
    imprimere("    moti %u ex %u; pascentes %u, ambulantes %u\n",
        moti, numerus, pascentes, ambulantes);
    CREDO_VERUM (moti >= numerus / II);
    CREDO_VERUM (pascentes > ambulantes);
    CREDO_VERUM (ambulantes > ZEPHYRUM);

    CREDO_GRADUS("animalia se non tegunt");
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        per (gradus = k + I; gradus < numerus; gradus++)
        {
            f32 d_x = a[k].x - a[gradus].x;
            f32 d_z = a[k].z - a[gradus].z;

            CREDO_VERUM (d_x * d_x + d_z * d_z
                > m.radius_corporis * m.radius_corporis);
        }
    }

    CREDO_GRADUS("grex confertus: separantur");
    {
        GrexMores  arti = _mores();
             Grex* confertus;
              i32  propinqua = ZEPHYRUM;
              i32  q;

        arti.radius_gregis  = 2.5f;
        arti.minima         = XII;
        arti.maxima         = XII;
        confertus           = grex_creare(c->piscina, VII, &arti);
        (vacuum)grex_curare(confertus, 20.0f, 20.0f, 20.0f, NIHIL,
            NIHIL);
        CREDO_NECESSE (grex_greges(confertus) == I);
        per (gradus = ZEPHYRUM; gradus < DC; gradus++)
        {
            grex_gradus(confertus, campus, 0.05f, FALSUM, 0.0f, 0.0f,
                12.0f);
            b = grex_animalia(confertus, &alterius);
            per (k = ZEPHYRUM; gradus > C && k < alterius; k++)
            {
                per (q = k + I; q < alterius; q++)
                {
                    f32 d_x = b[k].x - b[q].x;
                    f32 d_z = b[k].z - b[q].z;

                    si (d_x * d_x + d_z * d_z < 0.45f * 0.45f)
                    {
                        propinqua++;
                    }
                }
            }
        }
        imprimere("    confertus: paria propinqua %u\n", propinqua);
        CREDO_VERUM (propinqua < L);
    }

    CREDO_GRADUS("determinata: cursus idem bis");
    alter = _gregem_unum(c, VII);
    CREDO_NECESSE (alter != NIHIL);
    grex_gradus(alter, NIHIL, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
    grex_gradus(alter, campus, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
    grex_gradus(alter, NIHIL, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
    grex_gradus(alter, campus, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
    per (gradus = ZEPHYRUM; gradus < MMCD; gradus++)
    {
        grex_gradus(alter, campus, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
    }
    b = grex_animalia(alter, &alterius);
    CREDO_AEQUALIS_I32 (alterius, numerus);
    CREDO_VERUM (memcmp(a, b, (memoriae_index)numerus
        * magnitudo(GrexAnimal)) == ZEPHYRUM);

    CREDO_GRADUS("gradus magnus ad 0.1 cogitur");
    alter  = _gregem_unum(c, VII);
    g      = _gregem_unum(c, VII);
    grex_gradus(alter, campus, 0.1f, FALSUM, 0.0f, 0.0f, 12.0f);
    grex_gradus(g, campus, 5.0f, FALSUM, 0.0f, 0.0f, 12.0f);
    per (gradus = ZEPHYRUM; gradus < CC; gradus++)
    {
        grex_gradus(alter, campus, 0.1f, FALSUM, 0.0f, 0.0f, 12.0f);
        grex_gradus(g, campus, 5.0f, FALSUM, 0.0f, 0.0f, 12.0f);
    }
    a = grex_animalia(g, &numerus);
    b = grex_animalia(alter, &alterius);
    CREDO_VERUM (memcmp(a, b, (memoriae_index)numerus
        * magnitudo(GrexAnimal)) == ZEPHYRUM);

    CREDO_GRADUS("nocte fere stant");
    g           = _gregem_unum(c, VII);
    pascentes   = ZEPHYRUM;
    ambulantes  = ZEPHYRUM;
    moti        = ZEPHYRUM;
    per (gradus = ZEPHYRUM; gradus < MMCD; gradus++)
    {
        grex_gradus(g, campus, 0.05f, FALSUM, 0.0f, 0.0f, 1.0f);
        si (gradus > CC)
        {
            moti        += _cum_statu(g, GREX_STAT);
            pascentes   += _cum_statu(g, GREX_PASCITUR);
            ambulantes  += _cum_statu(g, GREX_AMBULAT);
        }
    }
    imprimere("    nox: stantes %u, pascentes %u, ambulantes %u\n",
        moti, pascentes, ambulantes);
    CREDO_VERUM (moti > (pascentes + ambulantes) * II);
}

interior vacuum
_sectio_fuga (
    CredoContextus* c)
{
             MundusSolum* campus  = _campum_struere(c->piscina, FALSUM);
                    Grex* g       = _gregem_unum(c, XI);
     constans GrexAnimal* a;
               GrexMores  m        = _mores();
                     i32  numerus  = ZEPHYRUM;
                     i32  k;
                     i32  gradus;
                     f32  c_x;
                     f32  c_z;
                     f32  ante_x;
                     f32  ante_z;
                     f32  proxima;

    CREDO_NECESSE (g != NIHIL);
    per (gradus = ZEPHYRUM; gradus < CC; gradus++)
    {
        grex_gradus(g, campus, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
    }
    CREDO_VERUM (grex_centrum(g, ZEPHYRUM, &ante_x, &ante_z, NIHIL,
        NIHIL));

    CREDO_GRADUS("periculum longinquum: nemo fugit");
    per (gradus = ZEPHYRUM; gradus < C; gradus++)
    {
        grex_gradus(g, campus, 0.05f, VERUM, ante_x + 35.0f, ante_z,
            12.0f);
    }
    CREDO_AEQUALIS_I32 (_cum_statu(g, GREX_FUGIT), ZEPHYRUM);

    CREDO_GRADUS("periculum in medio grege: fugiunt, celeriter");
    a    = grex_animalia(g, &numerus);
    c_x  = a[ZEPHYRUM].x;
    c_z  = a[ZEPHYRUM].z;
    grex_gradus(g, campus, 0.05f, VERUM, c_x + 0.5f, c_z, 12.0f);
    CREDO_VERUM (_cum_statu(g, GREX_FUGIT) >= I);
    per (gradus = ZEPHYRUM; gradus < XXX; gradus++)
    {
        grex_gradus(g, campus, 0.05f, VERUM, c_x + 0.5f, c_z, 12.0f);
    }
    a        = grex_animalia(g, &numerus);
    proxima  = 1000.0f;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 d = (f32)sqrt((f64)((a[k].x - c_x - 0.5f)
            * (a[k].x - c_x - 0.5f) + (a[k].z - c_z) * (a[k].z - c_z)));

        si (d < proxima)
        {
            proxima = d;
        }
    }
    imprimere("    post fugam: proxima %.2f a periculo\n",
        (f64)proxima);
    /* nullum animal intra metum manet */
    CREDO_VERUM (proxima > m.metus);

    CREDO_GRADUS("periculo sublato constant; centrum cum grege iit");
    per (gradus = ZEPHYRUM; gradus < CC; gradus++)
    {
        grex_gradus(g, campus, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
    }
    CREDO_AEQUALIS_I32 (_cum_statu(g, GREX_FUGIT), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_cum_statu(g, GREX_LATET), ZEPHYRUM);

    CREDO_GRADUS("fugiens murum non intrat nec tabulam relinquit");
    /* periculum grege ad murum (x -21) pellit: sedes (-1, 0) */
    {
        Grex* alter = grex_creare(c->piscina, XI, &m);
         i32  intra = ZEPHYRUM;

        (vacuum)grex_curare(alter, -20.0f, 20.0f, 20.0f, NIHIL,
            NIHIL);
        CREDO_NECESSE (grex_greges(alter) == I);
        per (gradus = ZEPHYRUM; gradus < DC; gradus++)
        {
            f32 p_x = 0.0f;
            f32 p_z = 0.0f;

            (vacuum)grex_centrum(alter, ZEPHYRUM, &p_x, &p_z, NIHIL,
                NIHIL);
            /* periculum semper ab oriente et meridie: ad angulum */
            grex_gradus(alter, campus, 0.05f, VERUM, p_x + 2.0f,
                p_z + 2.0f, 12.0f);
            a = grex_animalia(alter, &numerus);
            per (k = ZEPHYRUM; k < numerus; k++)
            {
                si (a[k].status == GREX_LATET)
                {
                    perge;
                }
                si (   mundus_solum_genus(campus, a[k].x, a[k].z)
                    != MUNDUS_SOLUM_GRESSIBILE)
                {
                    intra++;
                }
            }
        }
        CREDO_AEQUALIS_I32 (intra, ZEPHYRUM);
    }

    CREDO_GRADUS("fugiens parietem suggestus non ascendit");
    {
        Grex* alter     = _gregem_unum(c, XI);
         i32  alti      = ZEPHYRUM;
         f32  occidens  = 1000.0f;

        CREDO_NECESSE (alter != NIHIL);
        per (gradus = ZEPHYRUM; gradus < M; gradus++)
        {
            f32 p_x = 0.0f;
            f32 p_z = 0.0f;

            /* periculum semper ab oriente: grex ad occidentem, ad
             * suggestum (x -4) pellitur */
            (vacuum)grex_centrum(alter, ZEPHYRUM, &p_x, &p_z, NIHIL,
                NIHIL);
            grex_gradus(alter, campus, 0.05f, VERUM, p_x + 2.5f, p_z,
                12.0f);
            a = grex_animalia(alter, &numerus);
            per (k = ZEPHYRUM; k < numerus; k++)
            {
                si (a[k].status == GREX_LATET)
                {
                    perge;
                }
                si (a[k].y > 1.0f)
                {
                    alti++;
                }
                si (a[k].x < occidens)
                {
                    occidens = a[k].x;
                }
            }
        }
        imprimere("    suggestus: x minimum %.2f, alti %u\n",
            (f64)occidens, alti);
        /* ad parietem pervenerunt, nemo ascendit */
        CREDO_VERUM (occidens < 2.0f);
        CREDO_AEQUALIS_I32 (alti, ZEPHYRUM);
    }
}

interior vacuum
_sectio_aqua (
    CredoContextus* c)
{
             MundusSolum* campus  = _campum_struere(c->piscina, VERUM);
             MundusSolum* siccus  = _campum_struere(c->piscina, FALSUM);
                    Grex* g       = _gregem_unum(c, V);
     constans GrexAnimal* a;
                     i32  numerus    = ZEPHYRUM;
                     i32  k;
                     i32  gradus;
                     i32  bibentes  = ZEPHYRUM;
                     i32  in_aqua   = ZEPHYRUM;
                     f32  proxima   = 1000.0f;

    CREDO_NECESSE (g != NIHIL);
    CREDO_GRADUS("decem minuta cum stagno: bibunt ad litus");
    per (gradus = ZEPHYRUM; gradus < 12000; gradus++)
    {
        grex_gradus(g, campus, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
        a = grex_animalia(g, &numerus);
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            f32 d;

            si (a[k].status == GREX_LATET)
            {
                perge;
            }
            si (   mundus_solum_genus(campus, a[k].x, a[k].z)
                    == MUNDUS_SOLUM_AQUA
                || a[k].y < -0.5f)
            {
                in_aqua++;
            }
            si (a[k].status != GREX_BIBIT)
            {
                perge;
            }
            bibentes++;
            d = (f32)sqrt((f64)((a[k].x - STAGNUM_X)
                * (a[k].x - STAGNUM_X) + (a[k].z - STAGNUM_Z)
                * (a[k].z - STAGNUM_Z))) - STAGNUM_RADIUS;
            si (d < proxima)
            {
                proxima = d;
            }
            /* bibens prope litus (vadi marginem) stat */
            CREDO_VERUM (d < 8.5f);
        }
    }
    imprimere("    bibentes (gradus animalium) %u, proxima litori "
        "%.2f, in aqua %u\n", bibentes, (f64)proxima, in_aqua);
    CREDO_VERUM (bibentes > C);
    CREDO_VERUM (proxima < 5.0f);
    CREDO_AEQUALIS_I32 (in_aqua, ZEPHYRUM);

    CREDO_GRADUS("sine aqua nemo bibit");
    g         = _gregem_unum(c, V);
    bibentes  = ZEPHYRUM;
    per (gradus = ZEPHYRUM; gradus < 12000; gradus++)
    {
        grex_gradus(g, siccus, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
        bibentes += _cum_statu(g, GREX_BIBIT);
    }
    CREDO_AEQUALIS_I32 (bibentes, ZEPHYRUM);
}

/* voces per 'gradus' gradus (0.05 s) numerare; quaeque vox animali
 * vivo non latenti respondere debet (*pravae: quot non) */
interior i32
_voces_numerare (
                    Grex* g,
    constans MundusSolum* campus,
                     i32  gradus,
                     b32  periculum,
                     f32  hora,
                     i32* pravae,
                     i32* pavidae)
{
    i32 summa = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < gradus; k++)
    {
        constans GrexAnimal* a;
                    GrexVox  v[GREX_VOCES_MAXIMAE];
                        f32  c_x      = 0.0f;
                        f32  c_z      = 0.0f;
                        i32  numerus  = ZEPHYRUM;
                        i32  n;
                        i32  j;
                        i32  q;

        (vacuum)grex_centrum(g, ZEPHYRUM, &c_x, &c_z, NIHIL, NIHIL);
        grex_gradus(g, campus, 0.05f, periculum, c_x, c_z, hora);
        n = grex_voces_haurire(g, v, GREX_VOCES_MAXIMAE);
        a = grex_animalia(g, &numerus);
        per (j = ZEPHYRUM; j < n; j++)
        {
            b32 inventa = FALSUM;

            per (q = ZEPHYRUM; q < numerus; q++)
            {
                si (   a[q].grex   == v[j].grex
                    && a[q].index  == v[j].index
                    && a[q].status != GREX_LATET && a[q].x == v[j].x
                    && a[q].y      == v[j].y && a[q].z == v[j].z)
                {
                    inventa = VERUM;
                }
            }
            si (!inventa && pravae)
            {
                (*pravae)++;
            }
            si (v[j].pavida && pavidae)
            {
                (*pavidae)++;
            }
        }
        summa += n;
    }
    redde summa;
}

interior vacuum
_sectio_voces (
    CredoContextus* c)
{
    MundusSolum* campus  = _campum_struere(c->piscina, FALSUM);
           Grex* g       = _gregem_unum(c, VII);
           Grex* alter   = _gregem_unum(c, VII);
        GrexVox  v[GREX_VOCES_MAXIMAE + II];
        GrexVox  w[GREX_VOCES_MAXIMAE + II];
            i32  pravae   = ZEPHYRUM;
            i32  pavidae  = ZEPHYRUM;
            i32  die;
            i32  nocte;
            i32  fuga;
            i32  k;
            i32  n;
            i32  m;

    CREDO_NECESSE (g != NIHIL && alter != NIHIL);
    CREDO_GRADUS("argumenta prava et sine tabula: nulla vox");
    CREDO_AEQUALIS_I32 (grex_voces_haurire(NIHIL, v, VIII), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (grex_voces_haurire(g, NIHIL, VIII), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_voces_numerare(g, NIHIL, 4000, FALSUM, 12.0f,
        NIHIL, NIHIL), ZEPHYRUM);

    CREDO_GRADUS("die: grex quietus vocat, semel per XII - XL s;"
        " vox animalis vivi est, non pavida");
    die = _voces_numerare(g, campus, 12000, FALSUM, 12.0f, &pravae,
        &pavidae);
    CREDO_VERUM (die >= XV && die <= L);
    CREDO_AEQUALIS_I32 (pravae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (pavidae, ZEPHYRUM);

    CREDO_GRADUS("nocte multo rarius");
    nocte = _voces_numerare(g, campus, 12000, FALSUM, 1.0f, &pravae,
        NIHIL);
    CREDO_VERUM (nocte >= I && nocte * II < die);

    CREDO_GRADUS("fugiens saepius, et voces pavidae sunt");
    pavidae  = ZEPHYRUM;
    fuga     = _voces_numerare(g, campus, 12000, VERUM, 12.0f, &pravae,
        &pavidae);
    CREDO_VERUM (fuga > die + die / II);
    CREDO_VERUM (pavidae > fuga / II);
    CREDO_AEQUALIS_I32 (pravae, ZEPHYRUM);

    CREDO_GRADUS("agmen: non haustae ultra VIII omittuntur; maxima"
        " servatur, reliquae manent");
    per (k = ZEPHYRUM; k < 12000; k++)
    {
        grex_gradus(g, campus, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
    }
    CREDO_AEQUALIS_I32 (grex_voces_haurire(g, v, ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (grex_voces_haurire(g, v, III), III);
    CREDO_AEQUALIS_I32 (grex_voces_haurire(g, v, GREX_VOCES_MAXIMAE
        + II), GREX_VOCES_MAXIMAE - III);
    CREDO_AEQUALIS_I32 (grex_voces_haurire(g, v, VIII), ZEPHYRUM);

    CREDO_GRADUS("semen idem: voces eaedem");
    g      = _gregem_unum(c, XIII);
    alter  = _gregem_unum(c, XIII);
    CREDO_NECESSE (g != NIHIL && alter != NIHIL);
    per (k = ZEPHYRUM; k < 3000; k++)
    {
        grex_gradus(g, campus, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
        grex_gradus(alter, campus, 0.05f, FALSUM, 0.0f, 0.0f, 12.0f);
    }
    n = grex_voces_haurire(g, v, GREX_VOCES_MAXIMAE);
    m = grex_voces_haurire(alter, w, GREX_VOCES_MAXIMAE);
    CREDO_VERUM (n >= II);
    CREDO_AEQUALIS_I32 (n, m);
    per (k = ZEPHYRUM; k < n && k < m; k++)
    {
        CREDO_VERUM (v[k].x == w[k].x && v[k].z == w[k].z
            && v[k].index == w[k].index);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "sedes", _sectio_sedes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vitam", _sectio_vita, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fugam", _sectio_fuga, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aquam", _sectio_aqua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "voces", _sectio_voces, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("grex", SECTIONES);
}
