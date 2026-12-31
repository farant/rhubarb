/* charta.c - insula ludi in CHARTAM MANU DUCTAM (charta_stilus.h,
 * charta_signa.h). ADUMBRATIO: imago una stans.
 *
 * Usus: charta -imago VIA [-insula 0|1] [-pixela P] [-cx X] [-c_z Z]
 *              [-latus U]
 *
 *   -insula  1 nova (ordinaria), 0 vetus (sine saxis suis)
 *   -pixela  latus imaginis (ordinarie MMM)
 *   -cx -c_z medium prospectus, unitates; -latus latus eius, unitates
 *            (ordinarie insula tota cum mari circa eam)
 *
 * Omnia ex eisdem functionibus leguntur quas ambulator legit: solum
 * latum, aqua, flumina, loca saxorum, arbores ipsae (species quae ibi
 * crescunt), castella, castra, antra. Nihil manu positum est.
 *
 * Codex exitus: 0 bene; 1 fractum; 2 usus.
 * Aedificatio in Windows: ./tools/windows/instrumentum_struere.sh
 * charta */
/* <aedilis obiectum="build/fabrica/provenientia/charta.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "ambulator_mundi.h"
#include "ambulator_sedes.h"
#include "ambulator_silva.h"
#include "antrum.h"
#include "castella_loca.h"
#include "castella_situs.h"
#include "castra.h"
#include "charta_signa.h"
#include "charta_stilus.h"
#include "imago_png.h"
#include "orbis.h"
#include "orbis_flumen.h"
#include "orbis_insula.h"
#include "orbis_insulae_loca.h"
#include "orbis_terrenum.h"
#include "piscina.h"
#include "provenientia.h"
#include "terrenum.h"
#include "terrenum_petra.h"
#include "terrenum_tofi_solum.h"
#include "terrenum_tofus.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

externus constans ProvenientiaRelatio provenientia_charta;

#define RETIS_PASSUS     8.0f      /* unitates inter puncta altitudinis */
#define MARGO_MARIS      0.085f    /* pars imaginis circa insulam */
#define TESSERA          IV        /* pixela: larva locorum tenentium */
#define MONTES_MAXIMI    CD
#define OPERA_MAXIMA     DC
#define PROCUL           1.0e9f

nomen structura {
    constans character* via;
                   s64  insula;
                   s32  pixela;
                   f32  cx;
                   f32  c_z;
                   f32  latus;
} Optiones;

nomen structura {
    f32 x;            /* unitates */
    f32 z;
    i32 signum;
    i32 semen;
} Opus;

/* signum ducendum, ordine pedis */
nomen structura {
           f32 y;
           i32 mons;      /* index + I, aut 0 */
           i32 signum;
           f32 x;
           f32 altitudo;
           i32 semen;
} Ducendum;

nomen structura {
              Piscina* piscina;
              Optiones o;
constans AmbulatorMundusDatum* datum;
           OrbisMundus mundus;
         TerrenumRegio regio;
        OrbisTerrenum* orbis;
        TerrenumPetrae petrae;
         TerrenumTofus tofus;
            OrbisClima clima;
        AmbulatorSedes sedes;
               Charta* charta;
                   f32 x0;          /* unitates anguli */
                   f32 z0;
                   f32 scala;       /* pixela per unitatem */
    /* rete altitudinum totius prospectus */
                   s32 retis;       /* puncta per latus */
                  f32* solum;
                  f32* lene;
    /* pixela: distantia signata a litore (> 0 mare) et a lacu
     * (> 0 intus) */
                  f32* mare;
                  f32* lacus;
    /* larva */
                   s32 larvae;
                   i8* tenentur;
                  Opus opera[OPERA_MAXIMA];
                   s32 operum;
            ChartaMons montes[MONTES_MAXIMI];
                   s32 montium;
             Ducendum* ducenda;
                   s32 ducendorum;
                   s32 ducendorum_maxima;
} Tabula;

interior f32
_px (
    constans Tabula* t,
                f32  x)
{
    redde (x - t->x0) * t->scala;
}

interior f32
_py (
    constans Tabula* t,
                f32  z)
{
    redde (z - t->z0) * t->scala;
}


interior vacuum
_horam (
    constans character* quid,
               clock_t* ante)
{
    clock_t nunc = clock();

    printf("charta: %s %ld ms\n", quid, (longus)((f64)(nunc - *ante)
        * 1000.0 / (f64)CLOCKS_PER_SEC));
    fflush(stdout);
    *ante = nunc;
}


/* ==================================================
 * Insula: ut ambulator eam facit
 * ================================================== */

interior b32
_insulam_parare (
    Tabula* t)
{
      constans character* vitium = NIHIL;
                     s32  latus;
     AmbulatorSedesMores  mores;

    t->datum   = ambulator_mundus_datum(ambulator_mundus_petitus(
        t->o.insula));
    latus      = t->datum->latus;
    t->mundus  = orbis_mundus(t->datum->semen);
    t->mundus.formula.insulae_latus = latus;
    t->regio   = ambulator_regio((i32)t->datum->semen,
        TERRENUM_PLAGA_PINETUM);
    t->orbis   = t->datum->ex_saxis
        ? orbis_terrenum_insulam_parare(t->piscina, &t->mundus,
              latus + latus / XVI * II, &t->regio, &vitium)
        : orbis_terrenum_parare(t->piscina, &t->mundus, latus,
              &t->regio, &vitium);
    si (!t->orbis)
    {
        fprintf(stderr, "charta: %s\n", vitium ? vitium : "orbis deest");
        redde FALSUM;
    }
    t->regio.calor = (f32)t->datum->calor * 0.01f;
    si (t->datum->calor > ZEPHYRUM)
    {
        orbis_terrenum_clima_dare(t->orbis, &t->mundus, t->regio.calor,
            &t->clima, &t->regio);
    }
    si (t->datum->ex_saxis)
    {
        t->petrae           = terrenum_petrae_ordinariae(
            (i32)t->datum->semen);
        t->petrae.schistus  = 1.0f;
        t->tofus            = terrenum_tofus_ordinarius(
            (i32)t->datum->semen);
        (vacuum)orbis_terrenum_saxa_dare(t->orbis, &t->petrae,
            &t->tofus, &t->regio);
        terrenum_petrae_regioni_dare(&t->petrae, &t->regio);
        t->tofus.pars = 1.0f;
        terrenum_tofi_regioni_dare(&t->tofus, &t->regio);
    }
    mores = ambulator_sedes_mores_ordinarii(t->datum->semen, latus);
    (vacuum)ambulator_sedes_parare(&t->sedes, t->piscina, t->orbis,
        &mores, &t->regio);
    redde VERUM;
}

interior f32
_solum (
    constans Tabula* t,
                f32  x,
                f32  z)
{
    redde t->regio.fundamentum.altitudo(t->regio.fundamentum.datum, x,
        z);
}

/* 0 siccum, 1 mare, 2 lacus */
interior s32
_udum (
    constans Tabula* t,
                f32  x,
                f32  z)
{
    constans OrbisAqua* a = t->orbis->aqua;
                   s32  cx = (s32)floor((f64)(x / (f32)ORBIS_CELLA))
                       - a->x0;
                   s32  c_z = (s32)floor((f64)(z / (f32)ORBIS_CELLA))
                       - a->z0;
                   b32  lacus = FALSUM;
                   s32  j;
                   s32  k;

    si (   cx < II || c_z < II || cx >= a->latus - II
        || c_z >= a->latus - II)
    {
        redde I;
    }
    si (orbis_terrenum_aqua_in(t->orbis, x, z) <= _solum(t, x, z))
    {
        redde ZEPHYRUM;
    }
    per (j = -II; j <= II; j++)
    {
        per (k = -II; k <= II; k++)
        {
            s32 n = a->lacus[(c_z + j) * a->latus + cx + k];

            si (n == ORBIS_MARE)
            {
                redde I;
            }
            lacus = lacus || n > ZEPHYRUM;
        }
    }
    redde lacus ? II : ZEPHYRUM;
}

interior vacuum
_opus_addere (
    Tabula* t,
       f32  x,
       f32  z,
       i32  signum,
       i32  semen)
{
    Opus* o = &t->opera[t->operum];

    si (t->operum >= OPERA_MAXIMA)
    {
        redde;
    }
    o->x       = x;
    o->z       = z;
    o->signum  = signum;
    o->semen   = semen;
    t->operum++;
}

interior vacuum
_opera_quaerere (
    Tabula* t)
{
      CastellaLoca* loca = castella_loca_creare(t->piscina, &t->regio);
       CastraMores  mores = castra_mores_ordinarii();
               f32  semis = (f32)(t->datum->latus * ORBIS_CELLA) * 0.5f;
               s32  numeri[III];
               s32  genus;
               s32  j;
               s32  k;

    per (genus = ZEPHYRUM; genus < III; genus++)
    {
        f32 latus = genus == ZEPHYRUM ? CASTELLA_SITUS_CELLA
            : genus == I ? CASTRA_CELLA : ANTRUM_CELLA;
        i32 sedes = genus == ZEPHYRUM ? (i32)TERRENUM_SEDES_CASTELLUM
            : genus == I ? (i32)TERRENUM_SEDES_CASTRA
            : (i32)TERRENUM_SEDES_ANTRUM;
        s32 n     = (s32)ceil((f64)(semis / latus));

        numeri[genus] = -t->operum;
        per (j = -n; j < n; j++)
        {
            per (k = -n; k < n; k++)
            {
                constans TerrenumRegio* r = NIHIL;
                                   s32  c;

                si (!terrenum_sedes_licet(&t->regio, sedes, k, j))
                {
                    perge;
                }
                si (genus == ZEPHYRUM)
                {
                    CastellaSitus situs;

                    si (castella_situs_quaerere(&t->regio, NIHIL, k, j,
                        &situs))
                    {
                        _opus_addere(t, situs.x, situs.z,
                            CHARTA_SIGNUM_CASTELLUM, situs.semen);
                    }
                    perge;
                }
                /* castellum unum per vocatum struitur */
                per (c = ZEPHYRUM; c < XXXII && !r; c++)
                {
                    r = castella_loca_cellae(loca, &t->regio, latus, k,
                        j);
                }
                si (!r)
                {
                    perge;
                }
                si (genus == I)
                {
                    Castra castra;

                    si (castra_cellae((i64)t->datum->semen, mores, r, k,
                        j, &castra))
                    {
                        _opus_addere(t, castra.x, castra.z,
                            CHARTA_SIGNUM_CASTRA, (i32)castra.semen);
                    }
                }
                alioquin
                {
                    Antrum os;

                    si (antrum_cellae((i64)t->datum->semen, 1.0f, r, k,
                        j, &os))
                    {
                        _opus_addere(t, os.x, os.z,
                            CHARTA_SIGNUM_ANTRUM, (i32)os.semen);
                    }
                }
            }
        }
        numeri[genus] += t->operum;
    }
    castella_loca_destruere(loca);
    printf("charta: castella %d, castra %d, antra %d\n",
        numeri[ZEPHYRUM], numeri[I], numeri[II]);
}


/* ==================================================
 * Campi: altitudo, aqua, distantia
 * ================================================== */

interior f32
_rete (
    constans Tabula* t,
       constans f32* campus,
                f32  x,
                f32  z)
{
    f32 u = (x - t->x0) / RETIS_PASSUS;
    f32 v = (z - t->z0) / RETIS_PASSUS;
    s32 a;
    s32 b;
    constans f32* p;

    u  = u < 0.0f ? 0.0f : u > (f32)(t->retis - II)
        ? (f32)(t->retis - II) : u;
    v  = v < 0.0f ? 0.0f : v > (f32)(t->retis - II)
        ? (f32)(t->retis - II) : v;
    a  = (s32)u;
    b  = (s32)v;
    u -= (f32)a;
    v -= (f32)b;
    p  = campus + b * t->retis + a;
    redde (p[ZEPHYRUM] * (1.0f - u) + p[I] * u) * (1.0f - v)
        + (p[t->retis] * (1.0f - u) + p[t->retis + I] * u) * v;
}

/* media quadrata, bis: campus lenis */
interior vacuum
_lenire (
         f32* campus,
         f32* alter,
         s32  n,
         s32  radius)
{
    s32 gyrus;
    s32 j;
    s32 k;

    per (gyrus = ZEPHYRUM; gyrus < IV; gyrus++)
    {
        /* versus in columnas vertuntur: bis duo axes */
        per (j = ZEPHYRUM; j < n; j++)
        {
            f32 summa = 0.0f;
            s32 q;

            per (q = -radius; q <= radius; q++)
            {
                summa += campus[j * n + (q < ZEPHYRUM ? ZEPHYRUM : q)];
            }
            per (k = ZEPHYRUM; k < n; k++)
            {
                s32 a = k - radius;
                s32 b = k + radius + I;

                alter[k * n + j] = summa / (f32)(II * radius + I);
                summa += campus[j * n + (b >= n ? n - I : b)]
                    - campus[j * n + (a < ZEPHYRUM ? ZEPHYRUM : a)];
            }
        }
        memcpy(campus, alter, (memoriae_index)n * (memoriae_index)n
            * magnitudo(f32));
    }
}

/* distantia quadrata ad proximum zerum, versus unus (Felzenszwalb et
 * Huttenlocher) */
interior vacuum
_versum_distantiae (
    constans f32* f,
             s32  n,
             f32* d,
             s32* v,
             f32* z)
{
    s32 k = ZEPHYRUM;
    s32 q;

    v[ZEPHYRUM]  = ZEPHYRUM;
    z[ZEPHYRUM]  = -PROCUL;
    z[I]         = PROCUL;
    per (q = I; q < n; q++)
    {
        f32 s;

        per (;;)
        {
            s = ((f[q] + (f32)q * (f32)q) - (f[v[k]] + (f32)v[k]
                * (f32)v[k])) / (2.0f * (f32)(q - v[k]));
            si (s > z[k] || k == ZEPHYRUM)
            {
                frange;
            }
            k--;
        }
        si (s <= z[k])
        {
            s = z[k];
        }
        k++;
        v[k]      = q;
        z[k]      = s;
        z[k + I]  = PROCUL;
    }
    k = ZEPHYRUM;
    per (q = ZEPHYRUM; q < n; q++)
    {
        dum (z[k + I] < (f32)q)
        {
            k++;
        }
        d[q] = (f32)(q - v[k]) * (f32)(q - v[k]) + f[v[k]];
    }
}

/* @campus: > limen intus. Redde distantiam signatam: > 0 intus */
interior b32
_distantiam (
     Tabula* t,
        f32* campus,
        f32  limen)
{
                s32  n     = t->o.pixela;
    memoriae_index   omnes = (memoriae_index)n * (memoriae_index)n;
            Piscina* p     = piscina_generare_dynamicum("charta_distantia",
        omnes * III * magnitudo(f32) + (memoriae_index)n * XVI
            * magnitudo(f32));
               f32* partes[II];
               f32* versus;
               f32* exitus;
               f32* z;
               s32* v;
               s32  latus;
               s32  j;
               s32  k;
    memoriae_index  q;

    si (!p)
    {
        redde FALSUM;
    }
    partes[ZEPHYRUM]  = (f32*)piscina_allocare(p, omnes
        * magnitudo(f32));
    partes[I]         = (f32*)piscina_allocare(p, omnes
        * magnitudo(f32));
    versus            = (f32*)piscina_allocare(p, (memoriae_index)n
        * magnitudo(f32));
    exitus            = (f32*)piscina_allocare(p, (memoriae_index)n
        * magnitudo(f32));
    z                 = (f32*)piscina_allocare(p, (memoriae_index)(n
        + II) * magnitudo(f32));
    v                 = (s32*)piscina_allocare(p, (memoriae_index)(n
        + II) * magnitudo(s32));
    per (latus = ZEPHYRUM; latus < II; latus++)
    {
        f32* c = partes[latus];

        per (q = ZEPHYRUM; q < omnes; q++)
        {
            c[q] = (campus[q] > limen) == (latus == ZEPHYRUM) ? 1.0e7f
                : 0.0f;
        }
        per (k = ZEPHYRUM; k < n; k++)
        {
            per (j = ZEPHYRUM; j < n; j++)
            {
                versus[j] = c[(memoriae_index)j * (memoriae_index)n
                    + (memoriae_index)k];
            }
            _versum_distantiae(versus, n, exitus, v, z);
            per (j = ZEPHYRUM; j < n; j++)
            {
                c[(memoriae_index)j * (memoriae_index)n
                    + (memoriae_index)k] = exitus[j];
            }
        }
        per (j = ZEPHYRUM; j < n; j++)
        {
            f32* w = c + (memoriae_index)j * (memoriae_index)n;

            memcpy(versus, w, (memoriae_index)n * magnitudo(f32));
            _versum_distantiae(versus, n, w, v, z);
        }
    }
    per (q = ZEPHYRUM; q < omnes; q++)
    {
        campus[q] = (f32)sqrt((f64)partes[ZEPHYRUM][q])
            - (f32)sqrt((f64)partes[I][q]);
    }
    piscina_destruere(p);
    redde VERUM;
}

interior b32
_campos_parare (
    Tabula* t)
{
                s32  n     = t->o.pixela;
    memoriae_index   omnes = (memoriae_index)n * (memoriae_index)n;
                s32  semis = n / II + II;
                f32* udum[II];
                f32* alter;
                s32  j;
                s32  k;
                s32  g;

    t->retis  = (s32)(t->o.latus / RETIS_PASSUS) + III;
    t->solum  = (f32*)piscina_allocare(t->piscina,
        (memoriae_index)(t->retis * t->retis) * magnitudo(f32));
    t->lene   = (f32*)piscina_allocare(t->piscina,
        (memoriae_index)(t->retis * t->retis) * magnitudo(f32));
    t->mare   = (f32*)piscina_allocare(t->piscina, omnes
        * magnitudo(f32));
    t->lacus  = (f32*)piscina_allocare(t->piscina, omnes
        * magnitudo(f32));
    alter     = (f32*)piscina_allocare(t->piscina,
        (memoriae_index)(t->retis > semis ? t->retis * t->retis
        : semis * semis) * magnitudo(f32));
    si (!t->solum || !t->lene || !t->mare || !t->lacus || !alter)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < t->retis; j++)
    {
        per (k = ZEPHYRUM; k < t->retis; k++)
        {
            t->solum[j * t->retis + k] = _solum(t,
                t->x0 + (f32)k * RETIS_PASSUS,
                t->z0 + (f32)j * RETIS_PASSUS);
        }
    }
    memcpy(t->lene, t->solum, (memoriae_index)(t->retis * t->retis)
        * magnitudo(f32));
    _lenire(t->lene, alter, t->retis, IV);

    per (g = ZEPHYRUM; g < II; g++)
    {
        udum[g] = (f32*)piscina_allocare(t->piscina,
            (memoriae_index)(semis * semis) * magnitudo(f32));
        si (!udum[g])
        {
            redde FALSUM;
        }
    }
    per (j = ZEPHYRUM; j < semis; j++)
    {
        per (k = ZEPHYRUM; k < semis; k++)
        {
            s32 u = _udum(t, t->x0 + (f32)(k * II) / t->scala,
                t->z0 + (f32)(j * II) / t->scala);

            udum[ZEPHYRUM][j * semis + k]  = u == I ? 1.0f : 0.0f;
            udum[I][j * semis + k]         = u == II ? 1.0f : 0.0f;
        }
    }
    per (g = ZEPHYRUM; g < II; g++)
    {
        f32* exitus = g == ZEPHYRUM ? t->mare : t->lacus;

        _lenire(udum[g], alter, semis, I);
        per (j = ZEPHYRUM; j < n; j++)
        {
            per (k = ZEPHYRUM; k < n; k++)
            {
                constans f32* p = udum[g] + (j / II) * semis + k / II;
                         f32  u = (f32)(k & I) * 0.5f;
                         f32  v = (f32)(j & I) * 0.5f;

                exitus[(memoriae_index)j * (memoriae_index)n
                    + (memoriae_index)k]
                    = (p[ZEPHYRUM] * (1.0f - u) + p[I] * u) * (1.0f - v)
                    + (p[semis] * (1.0f - u) + p[semis + I] * u) * v;
            }
        }
        si (!_distantiam(t, exitus, 0.45f))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Aqua
 * ================================================== */

interior f32
_in_pixelis (
    constans Tabula* t,
       constans f32* campus,
                f32  px,
                f32  py)
{
    s32 n = t->o.pixela;
    s32 x = px < 0.0f ? ZEPHYRUM : px >= (f32)n ? n - I : (s32)px;
    s32 y = py < 0.0f ? ZEPHYRUM : py >= (f32)n ? n - I : (s32)py;

    redde campus[(memoriae_index)y * (memoriae_index)n
        + (memoriae_index)x];
}

interior vacuum
_mare_ducere (
    Tabula* t)
{
    hic_manens constans f32 undae[VI][III] = {
        /* distantia, latitudo, copia */
        { 9.0f, 1.9f, 0.92f }, { 20.0f, 1.7f, 0.86f },
        { 34.0f, 1.5f, 0.76f }, { 51.0f, 1.35f, 0.62f },
        { 71.0f, 1.2f, 0.48f }, { 94.0f, 1.1f, 0.34f }
    };
    Charta* c     = t->charta;
       i32  semen = c->semen;
       s32  n     = t->o.pixela;
       s32  x;
       s32  y;
       s32  k;

    per (y = I; y < n - I; y++)
    {
        per (x = I; x < n - I; x++)
        {
            memoriae_index q = (memoriae_index)y * (memoriae_index)n
                + (memoriae_index)x;
            f32 d  = t->mare[q];
            f32 l  = t->lacus[q];
            f32 px = (f32)x;
            f32 py = (f32)y;

            si (d > -14.0f && d < 130.0f)
            {
                f32 e  = (charta_strepitus(semen + V, px / 11.0f,
                    py / 11.0f) - 0.5f) * 3.4f;
                f32 gx = t->mare[q + I] - t->mare[q - I];
                f32 gy = t->mare[q + (memoriae_index)n]
                    - t->mare[q - (memoriae_index)n];
                /* litus in umbra (ad orientem et meridiem) gravius */
                f32 w  = 1.55f + 1.15f * (gx + gy) * 0.35f
                    + 0.9f * charta_strepitus(semen + VI, px / 30.0f,
                    py / 30.0f);

                charta_punctum(c, CHARTA_FUSCUM, x, y,
                    w + 0.5f - (f32)fabs((f64)(d + e)));
                si (d + e > 0.0f)
                {
                    charta_punctum(c, CHARTA_LAVATIO_CAERULEA, x, y,
                        0.95f * (f32)exp((f64)(-d / 38.0f)));
                }
                per (k = ZEPHYRUM; k < VI; k++)
                {
                    f32 u  = d - undae[k][ZEPHYRUM]
                        + (charta_strepitus(semen + VII, px / 34.0f,
                        py / 34.0f) - 0.5f) * (4.0f + 2.2f * (f32)k);
                    f32 pars = charta_strepitus(semen + X + (i32)k,
                        px / 46.0f, py / 46.0f);
                    f32 vis  = (undae[k][II] * 1.1f - pars) * 7.0f;

                    vis = vis > 1.0f ? 1.0f : vis < 0.0f ? 0.0f : vis;
                    charta_punctum(c, CHARTA_CAERULEUM, x, y,
                        (undae[k][I] * 0.5f + 0.5f - (f32)fabs((f64)u))
                        * vis);
                }
            }
            si (l > -6.0f)
            {
                f32 e    = (charta_strepitus(semen + IX, px / 9.0f,
                    py / 9.0f) - 0.5f) * 2.0f;
                f32 v    = py + charta_strepitus(semen + XX, px / 38.0f,
                    py / 60.0f) * 6.0f;
                f32 r    = v - (f32)floor((f64)(v / 9.0f)) * 9.0f;
                f32 pars = charta_strepitus(semen + XXI, px / 24.0f,
                    (f32)floor((f64)(v / 9.0f)) * 3.7f);

                charta_punctum(c, CHARTA_FUSCUM, x, y,
                    1.6f - (f32)fabs((f64)(l + e)));
                si (l + e > 0.0f)
                {
                    charta_punctum(c, CHARTA_LAVATIO_CAERULEA, x, y,
                        0.85f);
                    si (l > 5.0f && pars > 0.42f)
                    {
                        charta_punctum(c, CHARTA_CAERULEUM, x, y,
                            1.15f - (f32)fabs((f64)(r - 4.0f)));
                    }
                }
            }
        }
    }
}

interior vacuum
_tenere (
    Tabula* t,
       f32  px,
       f32  py,
       f32  rx,
       f32  ry)
{
    s32 x0 = (s32)floor((f64)((px - rx) / (f32)TESSERA));
    s32 x1 = (s32)ceil((f64)((px + rx) / (f32)TESSERA));
    s32 y0 = (s32)floor((f64)((py - ry) / (f32)TESSERA));
    s32 y1 = (s32)ceil((f64)((py + ry) / (f32)TESSERA));
    s32 x;
    s32 y;

    per (y = y0 < ZEPHYRUM ? ZEPHYRUM : y0; y <= y1 && y < t->larvae; y++)
    {
        per (x = x0 < ZEPHYRUM ? ZEPHYRUM : x0; x <= x1 && x < t->larvae;
            x++)
        {
            t->tenentur[y * t->larvae + x] = I;
        }
    }
}

interior b32
_tenetur (
    constans Tabula* t,
                f32  px,
                f32  py)
{
    s32 x = (s32)(px / (f32)TESSERA);
    s32 y = (s32)(py / (f32)TESSERA);

    redde x < ZEPHYRUM || y < ZEPHYRUM || x >= t->larvae
        || y >= t->larvae || t->tenentur[y * t->larvae + x] != ZEPHYRUM;
}

interior vacuum
_flumina_ducere (
    Tabula* t)
{
    constans OrbisFlumina* f = t->orbis->flumina;
                      f32* q;
                      s32  k;

    per (k = ZEPHYRUM; f && k < f->cursuum; k++)
    {
        constans OrbisCursus* u = &f->cursus[k];
                        f32  longa = 0.0f;
                        f32  latissima = 0.0f;
                        s32  n = ZEPHYRUM;
                        s32  j;
                ChartaStilus stilus;

        q = (f32*)piscina_allocare(t->piscina, (memoriae_index)
            (u->numerus * II) * magnitudo(f32));
        si (!q)
        {
            redde;
        }
        per (j = ZEPHYRUM; j < u->numerus; j++)
        {
            constans OrbisFluminisPunctum* p
                = &f->puncta[u->primum + j];
            f32 x = _px(t, (f32)p->x / (f32)ORBIS_FLUMINIS_UNITAS);
            f32 y = _py(t, (f32)p->z / (f32)ORBIS_FLUMINIS_UNITAS);
            f32 l = (f32)p->latitudo / (f32)FIXUS_UNUM * t->scala;

            /* in lacu et in mari aqua iam ducta est */
            si (   _in_pixelis(t, t->mare, x, y) > 1.0f
                || _in_pixelis(t, t->lacus, x, y) > 1.0f)
            {
                perge;
            }
            si (n > ZEPHYRUM)
            {
                f32 d_x = x - q[n * II - II];
                f32 d_y = y - q[n * II - I];
                f32 d   = (f32)sqrt((f64)(d_x * d_x + d_y * d_y));

                si (d < 6.0f && j + I < u->numerus)
                {
                    perge;
                }
                longa += d;
            }
            latissima     = l > latissima ? l : latissima;
            q[n * II]     = x;
            q[n * II + I] = y;
            n++;
            _tenere(t, x, y + 3.0f, 9.0f, 9.0f);
        }
        si (n < II || (longa < 60.0f && u->finis != ORBIS_FINIS_FLUMEN))
        {
            perge;
        }
        stilus = charta_stilus(CHARTA_CAERULEUM, 1.6f + latissima
            * 0.65f > 6.5f ? 6.5f : 1.6f + latissima * 0.65f);
        stilus.acumen_primum   = u->origo == ORBIS_FINIS_LACUS ? 0.8f
            : 0.30f;
        stilus.acumen_ultimum  = 1.0f;
        stilus.tremor          = 1.6f;
        stilus.tremoris_unda   = 15.0f;
        charta_ducere(t->charta, &stilus, q, n);
    }
}


/* ==================================================
 * Montes
 * ================================================== */

nomen structura {
    f32 pretium;
    f32 x;
    f32 z;
    f32 h;
    f32 eminentia;
} Cacumen;

interior integer
_cacumina_conferre (
    constans vacuum* a,
    constans vacuum* b)
{
    f32 p = ((constans Cacumen*)a)->pretium;
    f32 q = ((constans Cacumen*)b)->pretium;

    redde p > q ? -I : p < q ? I : ZEPHYRUM;
}

interior b32
_montem_addere (
              Tabula* t,
    constans Cacumen* v,
                 f32  pars)
{
    ChartaMons* m = &t->montes[t->montium];
           f32  lata;
           f32  summa = -PROCUL;
           f32  ima   = PROCUL;
           f32  px    = _px(t, v->x);
           f32  py    = _py(t, v->z);
           s32  k;
           s32  j;

    si (t->montium >= MONTES_MAXIMI)
    {
        redde FALSUM;
    }
    memset(m, ZEPHYRUM, magnitudo(*m));
    m->altitudo   = 24.0f + v->h * 0.27f + v->eminentia * 0.66f;
    m->altitudo   = m->altitudo > 200.0f ? 200.0f : m->altitudo;
    m->altitudo  *= pars;
    m->semilatus  = 26.0f + m->altitudo * 0.58f;
    m->asperitas  = (m->altitudo - 45.0f) / 70.0f;
    m->asperitas  = m->asperitas < 0.05f ? 0.05f : m->asperitas > 1.0f
        ? 1.0f : m->asperitas;
    m->x          = px;
    m->y          = py + m->altitudo * 0.34f;
    m->semen      = (i32)((s32)v->x * 7349 + (s32)v->z * 9151);
    /* montes inter se: propior alterius cacumen ne tegat */
    per (k = ZEPHYRUM; k < t->montium; k++)
    {
        constans ChartaMons* n = &t->montes[k];
        f32 d_x  = (m->x - n->x) / ((m->semilatus + n->semilatus)
            * 0.43f);
        f32 d_y  = (m->y - n->y) / ((m->altitudo + n->altitudo)
            * 0.19f);

        si (d_x * d_x + d_y * d_y < 1.0f)
        {
            redde FALSUM;
        }
    }
    /* mare, lacus, opera non teguntur */
    si (   _in_pixelis(t, t->mare, m->x, m->y) > -6.0f
        || _in_pixelis(t, t->mare, m->x - m->semilatus * 0.8f, m->y)
            > -4.0f
        || _in_pixelis(t, t->mare, m->x + m->semilatus * 0.8f, m->y)
            > -4.0f)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j <= IV; j++)
    {
        f32 y = m->y - m->altitudo * 0.22f * (f32)j;
        f32 l = m->semilatus * 0.80f * (1.0f - 0.22f * (f32)j);

        per (k = -III; k <= III; k++)
        {
            f32 x = m->x + l * (f32)k / 3.0f;

            si (   _tenetur(t, x, y)
                || _in_pixelis(t, t->lacus, x, y) > -3.0f)
            {
                redde FALSUM;
            }
        }
    }
    /* PROFILUM VERUM: terra ab oriente ad occidentem, summa intra
     * fasciam circa cacumen */
    lata = m->semilatus / t->scala;
    per (k = ZEPHYRUM; k < CHARTA_PROFILI_PUNCTA; k++)
    {
        f32 u = (f32)k / (f32)(CHARTA_PROFILI_PUNCTA - I) * 2.0f - 1.0f;
        f32 h = -PROCUL;

        per (j = -VI; j <= VI; j++)
        {
            f32 s = _rete(t, t->solum, v->x + u * lata,
                v->z + lata * 0.40f * (f32)j / 6.0f);

            h = s > h ? s : h;
        }
        m->profilum[k]  = h;
        summa           = h > summa ? h : summa;
        ima             = h < ima ? h : ima;
    }
    per (k = ZEPHYRUM; k < CHARTA_PROFILI_PUNCTA; k++)
    {
        f32 u = (f32)fabs((f64)((f32)k / (f32)(CHARTA_PROFILI_PUNCTA
            - I) * 2.0f - 1.0f));
        f32 h = summa > ima ? (m->profilum[k] - ima) / (summa - ima)
            : 0.0f;
        f32 tentorium = 1.0f - u;
        f32 cupula    = (f32)sqrt((f64)(1.0f - u * u));

        /* montes acuti, colles rotundi */
        tentorium       = tentorium * m->asperitas
            + cupula * (1.0f - m->asperitas);
        m->profilum[k]  = (h * 0.55f + 0.45f) * tentorium
            * (0.80f + 0.20f * h);
        si (m->asperitas > 0.4f)
        {
            m->profilum[k] = m->profilum[k] * 0.75f + 0.25f * h
                * (1.0f - u * u);
        }
    }
    m->profilum[ZEPHYRUM] = m->profilum[CHARTA_PROFILI_PUNCTA - I]
        = 0.0f;
    t->montium++;
    redde VERUM;
}

interior vacuum
_montes_eligere (
    Tabula* t)
{
          Cacumen* v;
          Piscina* p = piscina_generare_dynamicum("charta_cacumina",
              (memoriae_index)(t->retis * t->retis / IV)
              * magnitudo(Cacumen) + M);
              f32* latum;
              f32* alter;
              f32  summa = 0.0f;
              s32  n = ZEPHYRUM;
              s32  j;
              s32  k;

    v      = p ? (Cacumen*)piscina_allocare(p,
        (memoriae_index)(t->retis * t->retis / IX + t->retis)
        * magnitudo(Cacumen)) : NIHIL;
    latum  = p ? (f32*)piscina_allocare(p, (memoriae_index)(t->retis
        * t->retis) * magnitudo(f32)) : NIHIL;
    alter  = p ? (f32*)piscina_allocare(p, (memoriae_index)(t->retis
        * t->retis) * magnitudo(f32)) : NIHIL;
    si (!v || !latum || !alter)
    {
        redde;
    }
    /* sub mari 0: litus eminentiam falsam ne det */
    per (k = ZEPHYRUM; k < t->retis * t->retis; k++)
    {
        latum[k] = t->solum[k] > 0.0f ? t->solum[k] : 0.0f;
    }
    _lenire(latum, alter, t->retis, XXII);
    per (j = III; j < t->retis - III; j += III)
    {
        per (k = III; k < t->retis - III; k += III)
        {
            s32 q  = j * t->retis + k;
            f32 h  = t->lene[q];
            f32 e  = h - latum[q];

            summa = h > summa ? h : summa;
            si (h < 14.0f || e < 9.0f)
            {
                perge;
            }
            v[n].x          = t->x0 + (f32)k * RETIS_PASSUS;
            v[n].z          = t->z0 + (f32)j * RETIS_PASSUS;
            v[n].h          = h;
            v[n].eminentia  = e;
            v[n].pretium    = e + h * 0.35f;
            n++;
        }
    }
    qsort(v, (memoriae_index)n, magnitudo(Cacumen), _cacumina_conferre);
    per (k = ZEPHYRUM; k < n; k++)
    {
        (vacuum)_montem_addere(t, &v[k], 1.0f);
    }
    /* inter magnos minores, ubi terra adhuc alta est */
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (v[k].h > 95.0f)
        {
            (vacuum)_montem_addere(t, &v[k], 0.58f);
        }
    }
    printf("charta: cacumen summum %.0f unitates, montes et colles %d"
        " (ex %d)\n", (f64)summa, t->montium, n);
    piscina_destruere(p);
}


/* ==================================================
 * Signa in ordine
 * ================================================== */

interior vacuum
_ducendum_addere (
    Tabula* t,
       i32  mons,
       i32  signum,
       f32  px,
       f32  py,
       f32  altitudo,
       i32  semen)
{
    Ducendum* d = &t->ducenda[t->ducendorum];

    si (t->ducendorum >= t->ducendorum_maxima)
    {
        redde;
    }
    d->mons      = mons;
    d->signum    = signum;
    d->x         = px;
    d->y         = py;
    d->altitudo  = altitudo;
    d->semen     = semen;
    t->ducendorum++;
}

interior integer
_ducenda_conferre (
    constans vacuum* a,
    constans vacuum* b)
{
    constans Ducendum* p = (constans Ducendum*)a;
    constans Ducendum* q = (constans Ducendum*)b;

    si (p->y != q->y)
    {
        redde p->y < q->y ? -I : I;
    }
    redde p->x < q->x ? -I : p->x > q->x ? I : ZEPHYRUM;
}

/* lacus crateris in signo montis pingitur: hic tollitur */
interior vacuum
_lacum_delere (
    Tabula* t,
       f32  px,
       f32  py,
       f32  radius)
{
    f32 p[XXXII * II];
    s32 n = t->o.pixela;
    s32 x;
    s32 y;
    s32 k;

    per (k = ZEPHYRUM; k < XXXII; k++)
    {
        f64 a = (f64)k * 0.19634954;

        p[k * II]      = px + radius * (f32)cos(a);
        p[k * II + I]  = py + radius * (f32)sin(a);
    }
    charta_tegere(t->charta, p, XXXII);
    per (y = (s32)(py - radius); y < (s32)(py + radius); y++)
    {
        per (x = (s32)(px - radius); x < (s32)(px + radius); x++)
        {
            si (x >= ZEPHYRUM && y >= ZEPHYRUM && x < n && y < n)
            {
                t->lacus[(memoriae_index)y * (memoriae_index)n
                    + (memoriae_index)x] = -100.0f;
            }
        }
    }
}

interior vacuum
_saxa_addere (
    Tabula* t)
{
    hic_manens constans i32 signa[ORBIS_LOCORUM_GENERA] = {
        0, CHARTA_SIGNUM_PINNAE, CHARTA_SIGNUM_IUGUM, CHARTA_SIGNUM_ACUS,
        CHARTA_SIGNUM_DIMIDIUS, CHARTA_SIGNUM_THOLUS,
        CHARTA_SIGNUM_STRUES, CHARTA_SIGNUM_CIRCUS
    };
    s32 k;

    per (k = ZEPHYRUM; k < t->orbis->locorum; k++)
    {
        constans OrbisInsulaLocus* l = &t->orbis->loca[k];
        f32 px = _px(t, l->x);
        f32 py = _py(t, l->z);
        f32 h  = l->altitudo * t->scala * 1.5f;
        f32 imum = l->genus == ORBIS_LOCUS_STRUES ? 27.0f
            : l->genus == ORBIS_LOCUS_PINNAE ? 50.0f
            : l->genus == ORBIS_LOCUS_IUGUM ? 44.0f : 66.0f;

        printf("charta: %-9s %6.0f %6.0f  longa %4.0f lata %4.0f alta"
            " %4.0f\n", orbis_loci_titulus(l->genus), (f64)l->x,
            (f64)l->z, (f64)l->longitudo, (f64)l->latitudo,
            (f64)l->altitudo);
        si (l->genus == ORBIS_LOCUS_CATARACTA)
        {
            ChartaStilus s = charta_stilus(CHARTA_CAERULEUM, 2.4f);
                     s32 j;

            per (j = -I; j <= I; j++)
            {
                charta_lineam(t->charta, &s, px + (f32)j * 5.0f,
                    py - 9.0f, px + (f32)j * 5.0f, py + 9.0f);
            }
            perge;
        }
        si (l->genus == ORBIS_LOCUS_CIRCUS)
        {
            _lacum_delere(t, px, py, 38.0f);
        }
        h  = h < imum ? imum : h > 96.0f ? 96.0f : h;
        py += h * 0.3f;
        si (_tenetur(t, px, py - h * 0.3f))
        {
            perge;           /* vicinum idem iam refert */
        }
        _tenere(t, px, py - h * 0.30f, h * 0.80f, h * 0.40f);
        _ducendum_addere(t, ZEPHYRUM, signa[l->genus], px, py, h,
            l->semen);
    }
    si (t->orbis->insula)
    {
        constans OrbisInsulaForma* f = &t->orbis->insula->forma;
        f32 u  = (f32)ORBIS_CELLA / (f32)ORBIS_INSULAE_MINUTA;
        f32 px = _px(t, (f32)f->ignifer.x * u);
        f32 py = _py(t, (f32)f->ignifer.z * u);
        f32 h  = (f32)f->crater * u * t->scala / 0.62f;

        printf("charta: mons ignifer %.0f %.0f crater %.0f\n",
            (f64)((f32)f->ignifer.x * u), (f64)((f32)f->ignifer.z * u),
            (f64)((f32)f->crater * u));
        h   = h < 62.0f ? 62.0f : h > 170.0f ? 170.0f : h;
        _lacum_delere(t, px, py, (f32)f->crater * u * t->scala * 1.35f);
        py += h * 0.70f;
        _tenere(t, px, py - h * 0.45f, h * 1.15f, h * 0.55f);
        _ducendum_addere(t, ZEPHYRUM, CHARTA_SIGNUM_IGNIFER, px, py, h,
            XVII);
    }
}

interior s32
_arboris_signum (
    constans character* titulus)
{
    si (   strcmp(titulus, "picea") == ZEPHYRUM
        || strcmp(titulus, "abies") == ZEPHYRUM
        || strcmp(titulus, "abies_curva") == ZEPHYRUM)
    {
        redde CHARTA_SIGNUM_PICEA;
    }
    si (strcmp(titulus, "pinus") == ZEPHYRUM)
    {
        redde CHARTA_SIGNUM_PINUS;
    }
    si (strcmp(titulus, "cupressus") == ZEPHYRUM)
    {
        redde CHARTA_SIGNUM_CUPRESSUS;
    }
    si (strcmp(titulus, "pinea") == ZEPHYRUM)
    {
        redde CHARTA_SIGNUM_PINEA;
    }
    redde CHARTA_SIGNUM_FRONDOSA;
}

/* SILVA: arbores mundi ipsae numerantur circa quodque punctum; signum
 * unum multas arbores refert, species quae plurimae sunt */
interior vacuum
_silvam_addere (
    Tabula* t)
{
    s32 numeri[CHARTA_SIGNA];
    s32 omnes = ZEPHYRUM;
    s32 ordo;
    s32 k;
    f32 passus_y = 17.0f;
    f32 passus_x = 23.0f;
    s32 versus   = (s32)((f32)t->o.pixela / passus_y);
    s32 columnae = (s32)((f32)t->o.pixela / passus_x);

    memset(numeri, ZEPHYRUM, magnitudo(numeri));
    per (ordo = I; ordo < versus; ordo++)
    {
        per (k = I; k < columnae; k++)
        {
            s32 genera[CHARTA_SIGNA];
            f32 px = ((f32)k + ((ordo & I) ? 0.5f : 0.0f)
                + (charta_sors(t->charta->semen, k, ordo) - 0.5f)
                * 0.62f) * passus_x;
            f32 py = ((f32)ordo + (charta_sors(t->charta->semen, k,
                ordo + 5000) - 0.5f) * 0.5f) * passus_y;
            f32 x  = t->x0 + px / t->scala;
            f32 z  = t->z0 + py / t->scala;
            s32 arbores = ZEPHYRUM;
            s32 optimum = ZEPHYRUM;
            s32 cx;
            s32 c_z;
            s32 j;
            s32 q;
            f32 sors;
            f32 alta;

            si (   _in_pixelis(t, t->mare, px, py) > -9.0f
                || _in_pixelis(t, t->lacus, px, py) > -7.0f
                || _tenetur(t, px, py))
            {
                perge;
            }
            cx   = (s32)floor((f64)(x / TERRENUM_CELLA));
            c_z  = (s32)floor((f64)(z / TERRENUM_CELLA));
            memset(genera, ZEPHYRUM, magnitudo(genera));
            per (j = ZEPHYRUM; j < LXIV; j++)
            {
                TerrenumRes res;

                si (   terrenum_res_cellae(&t->regio, cx + (j % VIII) * II,
                           c_z + (j / VIII) * II, &res)
                    && res.genus == TERRENUM_RES_ARBOR)
                {
                    constans TerrenumSpecies* s = terrenum_species(
                        &t->regio, res.arbor);

                    si (s && s->procul)
                    {
                        genera[_arboris_signum(s->titulus)]++;
                        arbores++;
                    }
                }
            }
            sors = charta_sors(t->charta->semen, k, ordo + 9000);
            si (   t->orbis->solum && arbores < IV
                && t->orbis->solum->plaga[((s32)floor((f64)(z
                    / (f32)ORBIS_CELLA)) - t->orbis->solum->z0)
                    * t->orbis->solum->latus + (s32)floor((f64)(x
                    / (f32)ORBIS_CELLA)) - t->orbis->solum->x0]
                    == ORBIS_PLAGA_PALUS)
            {
                si (sors < 0.30f)
                {
                    _ducendum_addere(t, ZEPHYRUM, CHARTA_SIGNUM_PALUS,
                        px, py, 17.0f, (i32)(k * 31 + ordo * 1009));
                    numeri[CHARTA_SIGNUM_PALUS]++;
                }
                perge;
            }
            omnes += arbores;
            si (arbores < II && sors < 0.05f && _rete(t, t->solum, x, z)
                < 60.0f)
            {
                _ducendum_addere(t, ZEPHYRUM, CHARTA_SIGNUM_HERBA, px,
                    py, 9.0f, (i32)(k * 37 + ordo * 1013));
                perge;
            }
            si ((f32)arbores < 2.0f + sors * 7.0f)
            {
                perge;
            }
            /* sors inter arbores ipsas: silva mixta mixta manet */
            q = (s32)(charta_sors(t->charta->semen, k, ordo + 13000)
                * (f32)arbores);
            per (j = ZEPHYRUM; j < CHARTA_SIGNA; j++)
            {
                si (q < genera[j])
                {
                    optimum = j;
                    frange;
                }
                q -= genera[j];
            }
            alta = 25.0f + 6.0f * charta_sors(t->charta->semen, k,
                ordo + 17000);
            si (optimum == CHARTA_SIGNUM_CUPRESSUS)
            {
                alta *= 1.15f;
            }
            _ducendum_addere(t, ZEPHYRUM, (i32)optimum, px, py + 5.0f,
                alta, (i32)(k * 131 + ordo * 7907));
            numeri[optimum]++;
        }
    }
    printf("charta: picea %d, pinus %d, frondosa %d, cupressus %d, pinea"
        " %d, palus %d (arbores numeratae %d)\n", numeri[ZEPHYRUM],
        numeri[I], numeri[II], numeri[III], numeri[IV], numeri[V],
        omnes);
}

/* declivitas in pixelo: unitates per unitatem, sursum versus */
interior f32
_declivitas (
    constans Tabula* t,
                f32  px,
                f32  py,
                f32* gx,
                f32* gy)
{
    f32 x = t->x0 + px / t->scala;
    f32 z = t->z0 + py / t->scala;
    f32 g;

    *gx  = (_rete(t, t->solum, x + 12.0f, z)
        - _rete(t, t->solum, x - 12.0f, z)) / 24.0f;
    *gy  = (_rete(t, t->solum, x, z + 12.0f)
        - _rete(t, t->solum, x, z - 12.0f)) / 24.0f;
    g    = (f32)sqrt((f64)(*gx * *gx + *gy * *gy));
    si (g > 0.0f)
    {
        *gx /= g;
        *gy /= g;
    }
    redde g;
}

/* RUPES TOFI: ora rupis linea ducitur quae clivum praeruptum per
 * altitudinem aequalem sequitur, hachurae ab ea deorsum */
interior vacuum
_clivos_ducere (
    Tabula* t)
{
    s32 n        = (s32)((f32)t->o.pixela / 9.0f);
    s32 numerus  = ZEPHYRUM;
    f32 limen    = 0.42f;
    s32 j;
    s32 k;

    per (j = I; j < n; j++)
    {
        per (k = I; k < n; k++)
        {
            f32 via[LXXXII * II];
            f32 px = ((f32)k + 0.5f) * 9.0f;
            f32 py = ((f32)j + 0.5f) * 9.0f;
            f32 gx;
            f32 gy;
            f32 x;
            f32 y;
            s32 m = ZEPHYRUM;
            s32 q;
            ChartaStilus s;

            si (   _tenetur(t, px, py)
                || !t->orbis->insula || orbis_insulae_tofus_in(
                       t->orbis->insula, t->x0 + px / t->scala,
                       t->z0 + py / t->scala) <= 0.0f
                || _declivitas(t, px, py, &gx, &gy) < limen * 1.25f)
            {
                perge;
            }
            /* primum retro ad caput rupis, deinde prorsum */
            x = px;
            y = py;
            per (q = ZEPHYRUM; q < XL && !_tenetur(t, x, y)
                && _declivitas(t, x, y, &gx, &gy) > limen; q++)
            {
                x += gy * 5.0f;
                y -= gx * 5.0f;
            }
            per (q = ZEPHYRUM; q < LXXXII; q++)
            {
                f32 g;

                x -= gy * 5.0f;
                y += gx * 5.0f;
                g  = _declivitas(t, x, y, &gx, &gy);
                si (   g < limen || _tenetur(t, x, y)
                    || _in_pixelis(t, t->mare, x, y) > -4.0f
                    || _in_pixelis(t, t->lacus, x, y) > -4.0f)
                {
                    frange;
                }
                via[m * II]      = x;
                via[m * II + I]  = y;
                m++;
            }
            si (m < V)
            {
                perge;
            }
            s = charta_stilus(CHARTA_FUSCUM, 2.3f);
            s.tremor = 1.5f;
            charta_ducere(t->charta, &s, via, m);
            per (q = ZEPHYRUM; q < m; q++)
            {
                f32 g = _declivitas(t, via[q * II], via[q * II + I],
                    &gx, &gy);
                f32 l = (5.0f + (g > 1.3f ? 1.3f : g) * 6.0f)
                    * (0.7f + 0.6f * charta_sors(79, q, m + j * 97));

                s = charta_stilus(CHARTA_FUSCUM, 1.5f);
                s.acumen_primum   = 1.0f;
                s.acumen_ultimum  = 0.1f;
                s.tremor          = 0.5f;
                charta_lineam(t->charta, &s, via[q * II],
                    via[q * II + I], via[q * II] - gx * l,
                    via[q * II + I] - gy * l);
                numerus++;
            }
            per (q = ZEPHYRUM; q < m; q++)
            {
                _tenere(t, via[q * II], via[q * II + I], 9.0f, 9.0f);
            }
        }
    }
    printf("charta: hachurae rupium %d\n", numerus);
}

interior vacuum
_opera_ducere (
    Tabula* t)
{
    s32 gyrus;
    s32 k;

    /* antra, deinde castra, deinde castella: maius supra */
    per (gyrus = II; gyrus >= ZEPHYRUM; gyrus--)
    {
        i32 signum = gyrus == II ? CHARTA_SIGNUM_ANTRUM : gyrus == I
            ? CHARTA_SIGNUM_CASTRA : CHARTA_SIGNUM_CASTELLUM;
        f32 h      = gyrus == II ? 15.0f : gyrus == I ? 27.0f : 50.0f;

        per (k = ZEPHYRUM; k < t->operum; k++)
        {
            constans Opus* o = &t->opera[k];

            f32 px;
            f32 py;
            s32 j;

            si (o->signum != signum)
            {
                perge;
            }
            px  = _px(t, o->x);
            py  = _py(t, o->z);
            /* castra sub castello: iuxta id, ne signa se tegant */
            per (j = ZEPHYRUM; gyrus == I && j < t->operum; j++)
            {
                f32 d_x = px - _px(t, t->opera[j].x);
                f32 d_y = py - _py(t, t->opera[j].z);

                si (   t->opera[j].signum == CHARTA_SIGNUM_CASTELLUM
                    && fabs((f64)d_x) < 56.0 && fabs((f64)d_y) < 42.0)
                {
                    px += (d_x < 0.0f ? -56.0f : 56.0f) - d_x;
                }
            }
            charta_signum(t->charta, signum, px, py + h * 0.3f, h,
                o->semen);
        }
    }
}

interior vacuum
_marginem_ducere (
    Tabula* t)
{
    f32 n = (f32)t->o.pixela;
    s32 g;

    per (g = ZEPHYRUM; g < III; g++)
    {
        f32 a = n * (g == ZEPHYRUM ? 0.022f : g == I ? 0.0275f : 0.0315f);
        f32 b = n - a;
        ChartaStilus s = charta_stilus(CHARTA_FUSCUM, g == I ? 5.0f
            : 2.0f);

        s.acumen_primum  = s.acumen_ultimum = 0.9f;
        s.tremor         = 1.4f;
        s.tremoris_unda  = 90.0f;
        charta_lineam(t->charta, &s, a - 3.0f, a, b + 3.0f, a);
        charta_lineam(t->charta, &s, b, a - 3.0f, b, b + 3.0f);
        charta_lineam(t->charta, &s, b + 3.0f, b, a - 3.0f, b);
        charta_lineam(t->charta, &s, a, b + 3.0f, a, a - 3.0f);
    }
}

interior vacuum
_pingere (
    Tabula* t)
{
    s32 k;
    clock_t hora = clock();

    _mare_ducere(t);
    _flumina_ducere(t);
    _saxa_addere(t);
    per (k = ZEPHYRUM; k < t->operum; k++)
    {
        constans Opus* o = &t->opera[k];
                  f32  r = o->signum == CHARTA_SIGNUM_CASTELLUM ? 34.0f
                      : o->signum == CHARTA_SIGNUM_CASTRA ? 18.0f : 0.0f;

        si (r > 0.0f)
        {
            _tenere(t, _px(t, o->x), _py(t, o->z) - r * 0.1f, r,
                r * 0.8f);
        }
    }
    _montes_eligere(t);
    per (k = ZEPHYRUM; k < t->montium; k++)
    {
        constans ChartaMons* m = &t->montes[k];
                        s32  j;

        _ducendum_addere(t, (i32)k + I, ZEPHYRUM, m->x, m->y,
            m->altitudo, ZEPHYRUM);
        per (j = ZEPHYRUM; j < VIII; j++)
        {
            f32 u = (f32)j / 8.0f;

            _tenere(t, m->x, m->y - m->altitudo * u - 4.0f,
                m->semilatus * (1.0f - u) * 0.94f, m->altitudo / 16.0f);
        }
    }
    per (k = ZEPHYRUM; k < t->operum; k++)
    {
        si (t->opera[k].signum == CHARTA_SIGNUM_ANTRUM)
        {
            _tenere(t, _px(t, t->opera[k].x), _py(t, t->opera[k].z)
                + 8.0f, 13.0f, 12.0f);
        }
    }
    _clivos_ducere(t);
    _horam("aqua, montes, rupes", &hora);
    _silvam_addere(t);
    _horam("arbores numerare", &hora);
    qsort(t->ducenda, (memoriae_index)t->ducendorum, magnitudo(Ducendum),
        _ducenda_conferre);
    per (k = ZEPHYRUM; k < t->ducendorum; k++)
    {
        constans Ducendum* d = &t->ducenda[k];

        si (d->mons > ZEPHYRUM)
        {
            charta_montem(t->charta, &t->montes[d->mons - I]);
        }
        alioquin
        {
            charta_signum(t->charta, d->signum, d->x, d->y, d->altitudo,
                d->semen);
        }
    }
    _opera_ducere(t);
    _marginem_ducere(t);
    charta_rosam(t->charta, (f32)t->o.pixela * 0.115f,
        (f32)t->o.pixela * 0.150f, (f32)t->o.pixela * 0.052f);
}


/* ==================================================
 * Principale
 * ================================================== */

/* prospectus: insula tota cum mari circa eam */
interior vacuum
_prospectum_ponere (
    Tabula* t)
{
    constans OrbisAqua* a = t->orbis->aqua;
                   s32  x0 = a->latus;
                   s32  x1 = ZEPHYRUM;
                   s32  z0 = a->latus;
                   s32  z1 = ZEPHYRUM;
                   s32  j;
                   s32  k;
                   f32  latus;

    per (j = ZEPHYRUM; j < a->latus; j++)
    {
        per (k = ZEPHYRUM; k < a->latus; k++)
        {
            si (a->lacus[j * a->latus + k] != ORBIS_MARE)
            {
                x0  = k < x0 ? k : x0;
                x1  = k > x1 ? k : x1;
                z0  = j < z0 ? j : z0;
                z1  = j > z1 ? j : z1;
            }
        }
    }
    printf("charta: insula %d x %d cellae\n", x1 - x0 + I, z1 - z0 + I);
    si (t->o.latus <= 0.0f)
    {
        latus       = (f32)((x1 - x0 > z1 - z0 ? x1 - x0 : z1 - z0) + I)
            * (f32)ORBIS_CELLA;
        t->o.latus  = latus / (1.0f - 2.0f * MARGO_MARIS);
        t->o.cx     = ((f32)(x0 + x1 + I) * 0.5f + (f32)a->x0)
            * (f32)ORBIS_CELLA;
        t->o.c_z    = ((f32)(z0 + z1 + I) * 0.5f + (f32)a->z0)
            * (f32)ORBIS_CELLA;
    }
    t->x0     = t->o.cx - t->o.latus * 0.5f;
    t->z0     = t->o.c_z - t->o.latus * 0.5f;
    t->scala  = (f32)t->o.pixela / t->o.latus;
}

interior b32
_optiones_legere (
      integer   argc,
    character** argv,
     Optiones*  o)
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->insula  = I;
    o->pixela  = MMM;
    per (k = I; k + I < argc; k += II)
    {
        constans character* valor = argv[k + I];

        si (strcmp(argv[k], "-imago") == ZEPHYRUM)
        {
            o->via = valor;
        }
        alioquin si (strcmp(argv[k], "-insula") == ZEPHYRUM)
        {
            o->insula = (s64)atoi(valor);
        }
        alioquin si (strcmp(argv[k], "-pixela") == ZEPHYRUM)
        {
            o->pixela = (s32)atoi(valor);
        }
        alioquin si (strcmp(argv[k], "-cx") == ZEPHYRUM)
        {
            o->cx = (f32)atof(valor);
        }
        alioquin si (strcmp(argv[k], "-c_z") == ZEPHYRUM)
        {
            o->c_z = (f32)atof(valor);
        }
        alioquin si (strcmp(argv[k], "-latus") == ZEPHYRUM)
        {
            o->latus = (f32)atof(valor);
        }
        alioquin
        {
            redde FALSUM;
        }
    }
    redde k == argc && o->via && o->pixela >= D && o->pixela <= 6000
        && (o->pixela & I) == ZEPHYRUM && o->latus >= 0.0f
        && o->latus <= 20000.0f && (o->insula == ZEPHYRUM
        || o->insula == I);
}

integer
principale (
      integer   argc,
    character** argv)
{
    hic_manens Tabula t;
              Piscina* p;
              clock_t  hora = clock();
           PngFructus  png;
                Imago  imago;

    si (!_optiones_legere(argc, argv, &t.o))
    {
        fprintf(stderr, "usus: charta -imago VIA [-insula 0|1]"
            " [-pixela P] [-cx X] [-c_z Z] [-latus U]\n");
        redde II;
    }
    printf("charta: %s\n", provenientia_charta.commissum);
    p = piscina_generare_dynamicum("charta", (memoriae_index)256 * MXXIV
        * MXXIV);
    si (!p)
    {
        redde I;
    }
    t.piscina = p;
    si (!_insulam_parare(&t))
    {
        redde I;
    }
    _horam("insula", &hora);
    _opera_quaerere(&t);
    _horam("opera", &hora);
    _prospectum_ponere(&t);
    t.larvae             = t.o.pixela / TESSERA + II;
    t.tenentur           = (i8*)piscina_allocare(p,
        (memoriae_index)(t.larvae * t.larvae));
    t.ducendorum_maxima  = 40000;
    t.ducenda            = (Ducendum*)piscina_allocare(p,
        (memoriae_index)t.ducendorum_maxima * magnitudo(Ducendum));
    t.charta             = charta_creare(p, (i32)t.o.pixela,
        (i32)t.o.pixela, (i32)t.datum->semen);
    si (!t.tenentur || !t.ducenda || !t.charta || !_campos_parare(&t))
    {
        fprintf(stderr, "charta: memoria deest\n");
        redde I;
    }
    memset(t.tenentur, ZEPHYRUM, (memoriae_index)(t.larvae * t.larvae));
    _horam("campi", &hora);
    _pingere(&t);
    _horam("lineae", &hora);
    imago = charta_imaginem_facere(t.charta, p);
    si (!imago.pixela)
    {
        redde I;
    }
    _horam("papyrus", &hora);
    png = imago_png_scribere_rgb(&imago, t.o.via, p);
    _horam("png", &hora);
    si (!png.successus)
    {
        fprintf(stderr, "charta: %s scribi non potest\n", t.o.via);
        redde I;
    }
    piscina_destruere(p);
    redde ZEPHYRUM;
}
