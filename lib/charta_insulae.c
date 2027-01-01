/* charta_insulae.c - vide charta_insulae.h */

#include "charta_insulae.h"
#include "pampinus_charta.h"
#include "pampinus_ora.h"
#include "antrum.h"
#include "castella_loca.h"
#include "castella_situs.h"
#include "castra.h"
#include "charta_signa.h"
#include "charta_stilus.h"
#include "orbis.h"
#include "orbis_flumen.h"
#include "orbis_insula.h"
#include "orbis_insulae_loca.h"
#include "orbis_viae.h"
#include "terrenum_viae.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define RETIS_PASSUS     8.0f      /* unitates inter puncta camporum */
/* pars chartae circa insulam: in margine ducto 0.085, extra CHARTA_ORA */
#define CHARTAE_LATUS    (CHARTA_TESSERAE_LATUS * CHARTA_TESSERA)
#define MARGO_MARIS      ((0.085f * (f32)(CHARTAE_LATUS - II * CHARTA_ORA) \
                          + (f32)CHARTA_ORA) / (f32)CHARTAE_LATUS)
#define TESSERA          IV        /* pixela: larva locorum tenentium */
#define MONTES_MAXIMI    4000
#define RUPES_MAXIMAE    6000
#define CATARACTAE_MAXIMAE LXIV
#define PROCUL           1.0e9f
#define SCALA_COMMUNIS   0.298f    /* pixela per unitatem, gradu I */
#define NOTITIAE_LATUS   CHARTA_NOTITIAE_LATUS
#define NOTITIAE_CELLA   64.0f     /* unitates */
#define NOTUM_PROPE      520.0f
#define NOTUM_PROCUL     3600.0f
#define OPUS_NOTUM       300.0f
#define ANTRUM_NOTUM     130.0f
/* undae maris ad CXXX pixela a litore: tantum extra tesseram legitur */
#define MARGO_CAMPI      160
#define VIAE_GRADUS      3.0f      /* pixela inter puncta viae ductae */
#define VIAE_MAXIMAE     D
#define LATUS_CAMPI      (CHARTA_TESSERA + II * MARGO_CAMPI)
#define SEMIS_CAMPI      (LATUS_CAMPI / II + VI)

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
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
} Arca;

nomen structura {
     f32* puncta;
     f32* latitudines;
     s32  numerus;
     f32  latissima;
     f32  acumen;
    Arca  arca;
} Flumen;

/* via rupis, deinde fines hachurarum: numerus et numerus */
nomen structura {
     f32* via;
     s32  numerus;
     f32  x;
     f32  y;
    Arca  arca;
} Rupes;

/* viae in chartam: puncta per VIAE_GRADUS */
nomen structura {
     f32* puncta;
     s32  numerus;
     s32  genus;       /* ORBIS_VIA_* */
    Arca  arca;
} Semita;

nomen structura ChartaTabula Tabula;

structura ChartaTabula {
                  Piscina* piscina;
   constans TerrenumRegio* regio;
   constans OrbisTerrenum* orbis;
                      s32  semen;
                      i32  semen_chartae;
         PampinusOraMores  limbus;       /* vites extra quadrum */
                 Pampinus* pampinus;     /* NIHIL: limbus nullus */
                      s32  latus_insulae;
    /* prospectus */
                      f32 x0;          /* unitates anguli */
                      f32 z0;
                      f32 latus;       /* unitates */
                      f32 n_x0;        /* angulus notitiae */
                      f32 n_z0;
    /* rete totius prospectus; distantiae in unitatibus */
                      s32  retis;
                      f32* solum;
                      f32* lene;
                      f32* mare;        /* > 0 in mari */
                      f32* lacus;       /* > 0 in lacu */
                      f32* summa;       /* quadrata notitiae */
                      f32  circi[ORBIS_LOCORUM_GENERA * XVI * III];
                      s32  circorum;    /* lacus quos signum ipsum fert */
                     Opus* opera;
                      s32  operum;
    /* consilium */
                      f32 scala;       /* pixela per unitatem */
                      f32 gradus;
                      f32 magnum;      /* quanto signa maiora: minus
                                         * gradu, ne charta propinqua
                                         * inanis sit */
                      s32  pixela;
                      s32  larvae;
                       i8* tenentur;
               ChartaMons* montes;
                      s32  montium;
                 Ducendum* ducenda;
                      s32  ducendorum;
                      s32  ducendorum_maxima;
                   Flumen* flumina;
                      s32  fluminum;
                   Semita* viae;
                      s32  viarum;
                    Rupes* rupes;
                      s32  rupium;
                      f32  cataractae[CATARACTAE_MAXIMAE * II];
                      s32  cataractarum;
    /* tessera */
                   Charta* charta;
             constans  i8* notitia;
};

structura ChartaSilva {
         s32  numerus;
    Ducendum* signa;
};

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

interior Arca
_arcam (
    constans f32* p,
             s32  n)
{
    Arca a;
     s32 k;

    a.x0 = a.y0 = PROCUL;
    a.x1 = a.y1 = -PROCUL;
    per (k = ZEPHYRUM; k < n; k++)
    {
        a.x0 = p[k * II] < a.x0 ? p[k * II] : a.x0;
        a.x1 = p[k * II] > a.x1 ? p[k * II] : a.x1;
        a.y0 = p[k * II + I] < a.y0 ? p[k * II + I] : a.y0;
        a.y1 = p[k * II + I] > a.y1 ? p[k * II + I] : a.y1;
    }
    redde a;
}

/* tangitne arca (margine aucta) fenestram chartae? */
interior b32
_tangit (
    constans Charta* c,
      constans Arca* a,
                f32  margo)
{
    redde a->x1 + margo >= (f32)c->x0
        && a->x0 - margo <= (f32)(c->x0 + (s32)c->latitudo)
        && a->y1 + margo >= (f32)c->y0
        && a->y0 - margo <= (f32)(c->y0 + (s32)c->altitudo);
}


/* ==================================================
 * Fundus: solum, aqua, opera
 * ================================================== */

interior f32
_solum (
    constans Tabula* t,
                f32  x,
                f32  z)
{
    redde t->regio->fundamentum.altitudo(t->regio->fundamentum.datum, x,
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
                   s32 c_z = (s32)floor((f64)(z / (f32)ORBIS_CELLA))
                       - a->z0;
                   b32 lacus = FALSUM;
                   s32 j;
                   s32 k;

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

    si (t->operum >= CHARTA_OPERA_MAXIMA)
    {
        redde;
    }
    o->x       = x;
    o->z       = z;
    o->signum  = signum;
    o->semen   = semen;
    t->operum++;
}

interior b32
_opera_quaerere (
                 Tabula* t,
    constans ChartaFons* fons)
{
      CastellaLoca* loca   = castella_loca_creare(t->piscina, t->regio);
       CastraMores  mores  = castra_mores_ordinarii();
               f32  semis =
                   (f32)(t->latus_insulae * ORBIS_CELLA) * 0.5f;
               s32 genus;
               s32 j;
               s32 k;

    per (genus = ZEPHYRUM; genus < III; genus++)
    {
        f32 latus = genus == ZEPHYRUM ? CASTELLA_SITUS_CELLA
            : genus == I ? CASTRA_CELLA : ANTRUM_CELLA;
        i32 sedes = genus == ZEPHYRUM ? (i32)TERRENUM_SEDES_CASTELLUM
            : genus == I ? (i32)TERRENUM_SEDES_CASTRA
            : (i32)TERRENUM_SEDES_ANTRUM;
        s32 n     = (s32)ceil((f64)(semis / latus));

        per (j = -n; j < n; j++)
        {
            per (k = -n; k < n; k++)
            {
                constans TerrenumRegio* r = NIHIL;
                                   s32  c;

                si (fons->abruptum && fons->abruptum(fons->datum))
                {
                    castella_loca_destruere(loca);
                    redde FALSUM;
                }
                si (!terrenum_sedes_licet(t->regio, sedes, k, j))
                {
                    perge;
                }
                si (genus == ZEPHYRUM)
                {
                    CastellaSitus situs;

                    si (castella_situs_quaerere(t->regio, NIHIL, k, j,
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
                    r = castella_loca_cellae(loca, t->regio, latus, k,
                        j);
                }
                si (!r)
                {
                    perge;
                }
                si (genus == I)
                {
                    Castra castra;

                    si (castra_cellae((i64)t->semen, mores, r, k,
                        j, &castra))
                    {
                        _opus_addere(t, castra.x, castra.z,
                            CHARTA_SIGNUM_CASTRA, (i32)castra.semen);
                    }
                }
                alioquin
                {
                    Antrum os;

                    si (antrum_cellae((i64)t->semen, 1.0f, r, k,
                        j, &os))
                    {
                        _opus_addere(t, os.x, os.z,
                            CHARTA_SIGNUM_ANTRUM, (i32)os.semen);
                    }
                }
            }
        }
    }
    castella_loca_destruere(loca);
    redde VERUM;
}

interior f32
_rete (
    constans Tabula* t,
       constans f32* campus,
                f32  x,
                f32  z)
{
             f32  u = (x - t->x0) / RETIS_PASSUS;
             f32  v = (z - t->z0) / RETIS_PASSUS;
             s32  a;
             s32  b;
    constans f32* p;

    u  = u < 0.0f ? 0.0f : u > (f32)(t->retis - II)
        ? (f32)(t->retis - II) : u;
    v  = v < 0.0f ? 0.0f : v > (f32)(t->retis - II)
        ? (f32)(t->retis - II) : v;
    a = (s32)u;
    b = (s32)v;
    u -= (f32)a;
    v -= (f32)b;
    p = campus + b * t->retis + a;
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
        s32  n,
        f32* campus,
        f32  limen)
{
     memoriae_index  omnes = (memoriae_index)n * (memoriae_index)n;
            Piscina* p     =
                piscina_generare_dynamicum("charta_distantia",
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

/* campus unitatum in pixelis lectus */
interior f32
_in_pixelis (
    constans Tabula* t,
       constans f32* campus,
                f32  px,
                f32  py)
{
    redde _rete(t, campus, t->x0 + px / t->scala, t->z0 + py / t->scala)
        * t->scala;
}

/* insula tota cum mari circa eam */
interior vacuum
_prospectum_ponere (
    Tabula* t)
{
    constans OrbisAqua* a   = t->orbis->aqua;
                   s32  x0  = a->latus;
                   s32  x1  = ZEPHYRUM;
                   s32  z0  = a->latus;
                   s32  z1  = ZEPHYRUM;
                   s32  j;
                   s32  k;
                   f32  cx;
                   f32  c_z;

    per (j = ZEPHYRUM; j < a->latus; j++)
    {
        per (k = ZEPHYRUM; k < a->latus; k++)
        {
            si (a->lacus[j * a->latus + k] != ORBIS_MARE)
            {
                x0 = k < x0 ? k : x0;
                x1 = k > x1 ? k : x1;
                z0 = j < z0 ? j : z0;
                z1 = j > z1 ? j : z1;
            }
        }
    }
    cx        = ((f32)(x0 + x1 + I) * 0.5f + (f32)a->x0)
        * (f32)ORBIS_CELLA;
    c_z       = ((f32)(z0 + z1 + I) * 0.5f + (f32)a->z0)
        * (f32)ORBIS_CELLA;
    t->latus  = (f32)((x1 - x0 > z1 - z0 ? x1 - x0 : z1 - z0) + I)
        * (f32)ORBIS_CELLA / (1.0f - 2.0f * MARGO_MARIS);
    t->x0    = cx - t->latus * 0.5f;
    t->z0    = c_z - t->latus * 0.5f;
    t->n_x0  = cx - NOTITIAE_CELLA * NOTITIAE_LATUS * 0.5f;
    t->n_z0  = c_z - NOTITIAE_CELLA * NOTITIAE_LATUS * 0.5f;
}

interior vacuum
_circum_addere (
    Tabula* t,
       f32  x,
       f32  z,
       f32  radius)
{
    f32* c = t->circi + t->circorum * III;
    s32  j;
    s32  k;

    si ((t->circorum + I) * III > (s32)(magnitudo(t->circi)
        / magnitudo(f32)))
    {
        redde;
    }
    c[ZEPHYRUM]  = x;
    c[I]         = z;
    c[II]        = radius;
    t->circorum++;
    per (j = ZEPHYRUM; j < t->retis; j++)
    {
        per (k = ZEPHYRUM; k < t->retis; k++)
        {
            f32 d_x = t->x0 + (f32)k * RETIS_PASSUS - x;
            f32 d_z = t->z0 + (f32)j * RETIS_PASSUS - z;

            si (d_x * d_x + d_z * d_z < radius * radius)
            {
                t->lacus[j * t->retis + k] = -PROCUL;
            }
        }
    }
}

interior b32
_campos_parare (
    Tabula* t)
{
              s32  omnes;
              f32* alter;
              s32  j;
              s32  k;
              s32  q;

    t->retis  = (s32)(t->latus / RETIS_PASSUS) + III;
    omnes     = t->retis * t->retis;
    t->solum  = (f32*)piscina_allocare(t->piscina, (memoriae_index)omnes
        * magnitudo(f32));
    t->lene   = (f32*)piscina_allocare(t->piscina, (memoriae_index)omnes
        * magnitudo(f32));
    t->mare   = (f32*)piscina_allocare(t->piscina, (memoriae_index)omnes
        * magnitudo(f32));
    t->lacus  = (f32*)piscina_allocare(t->piscina, (memoriae_index)omnes
        * magnitudo(f32));
    t->summa  = (f32*)piscina_allocare(t->piscina, NOTITIAE_LATUS
        * NOTITIAE_LATUS * magnitudo(f32));
    alter     = (f32*)piscina_allocare(t->piscina, (memoriae_index)omnes
        * magnitudo(f32));
    si (   !t->solum || !t->lene || !t->mare || !t->lacus || !t->summa
        || !alter)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < omnes; k++)
    {
        f32 x = t->x0 + (f32)(k % t->retis) * RETIS_PASSUS;
        f32 z = t->z0 + (f32)(k / t->retis) * RETIS_PASSUS;
        s32 u = _udum(t, x, z);

        t->solum[k]  = _solum(t, x, z);
        t->mare[k]   = u == I ? 1.0f : 0.0f;
        t->lacus[k]  = u == II ? 1.0f : 0.0f;
    }
    memcpy(t->lene, t->solum, (memoriae_index)omnes * magnitudo(f32));
    _lenire(t->lene, alter, t->retis, IV);
    si (   !_distantiam(t->retis, t->mare, 0.5f)
        || !_distantiam(t->retis, t->lacus, 0.5f))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < omnes; k++)
    {
        t->mare[k]   *= RETIS_PASSUS;
        t->lacus[k]  *= RETIS_PASSUS;
    }
    per (j = ZEPHYRUM; j < NOTITIAE_LATUS; j++)
    {
        per (k = ZEPHYRUM; k < NOTITIAE_LATUS; k++)
        {
            f32 h = 0.0f;

            per (q = ZEPHYRUM; q < XVI; q++)
            {
                f32 s = _rete(t, t->solum, t->n_x0 + ((f32)k
                    + ((f32)(q % IV) + 0.5f) * 0.25f) * NOTITIAE_CELLA,
                    t->n_z0 + ((f32)j + ((f32)(q / IV) + 0.5f) * 0.25f)
                    * NOTITIAE_CELLA);

                h = s > h ? s : h;
            }
            t->summa[j * NOTITIAE_LATUS + k] = h;
        }
    }
    /* lacus circorum et crateris in signis suis pinguntur */
    per (k = ZEPHYRUM; k < t->orbis->locorum; k++)
    {
        si (t->orbis->loca[k].genus == ORBIS_LOCUS_CIRCUS)
        {
            _circum_addere(t, t->orbis->loca[k].x, t->orbis->loca[k].z,
                38.0f / SCALA_COMMUNIS);
        }
    }
    si (t->orbis->insula)
    {
        constans OrbisInsulaForma* f = &t->orbis->insula->forma;
        f32 u = (f32)ORBIS_CELLA / (f32)ORBIS_INSULAE_MINUTA;

        _circum_addere(t, (f32)f->ignifer.x * u, (f32)f->ignifer.z * u,
            (f32)f->crater * u * 1.35f);
    }
    redde VERUM;
}

/* NIHIL: insula sine viis */
interior constans TerrenumVias*
_viae_regionis (
    constans Tabula* t)
{
    redde t->regio->via.quaerere == terrenum_vias_quaerere
        ? (constans TerrenumVias*)t->regio->via.datum : NIHIL;
}

interior vacuum
_loca_viarum_addere (
    Tabula* t)
{
                            s32  n;
    constans TerrenumViarumLocus* l =
        terrenum_vias_loca(_viae_regionis(t), &n);
                            s32  k;

    per (k = ZEPHYRUM; l && k < n; k++)
    {
        _opus_addere(t, l[k].x, l[k].z,
            l[k].genus == (i32)TERRENUM_VIARUM_PORTUS
                ? (i32)CHARTA_SIGNUM_PORTUS
                : (i32)CHARTA_SIGNUM_OPPIDUM, (i32)k + LXXXIX);
    }
}

ChartaFundus*
charta_fundum_facere (
                Piscina* piscina,
    constans ChartaFons* fons)
{
           Tabula* t;
    TerrenumRegio* r;
              i32  k;

    si (!piscina || !fons || !fons->regio || !fons->orbis)
    {
        redde NIHIL;
    }
    t  = (Tabula*)piscina_allocare(piscina, magnitudo(Tabula));
    r  = (TerrenumRegio*)piscina_allocare(piscina,
        magnitudo(TerrenumRegio));
    si (!t || !r)
    {
        redde NIHIL;
    }
    memset(t, ZEPHYRUM, magnitudo(*t));
    *r = *fons->regio;
    per (k = ZEPHYRUM; k < TERRENUM_FORMAE_MAXIMAE; k++)
    {
        r->formae[k].altitudo = NIHIL;
    }
    t->piscina        = piscina;
    t->regio          = r;
    t->orbis          = fons->orbis;
    t->semen          = fons->semen;
    t->semen_chartae  = (i32)fons->semen;
    t->latus_insulae  = fons->latus;
    t->opera          = (Opus*)piscina_allocare(piscina,
        CHARTA_OPERA_MAXIMA * magnitudo(Opus));
    si (!t->opera)
    {
        redde NIHIL;
    }
    _loca_viarum_addere(t);
    _prospectum_ponere(t);
    si (!_campos_parare(t))
    {
        redde NIHIL;
    }
    redde _opera_quaerere(t, fons) ? t : NIHIL;
}


/* ==================================================
 * Notitia
 * ================================================== */

/* CONSPECTUS VERUS: radius ab oculo ad summum quadrati, terra eum non
 * secat */
interior b32
_conspicitur (
    constans f32* summa,
             f32  ax,
             f32  a_z,
             f32  oculus,
             s32  bx,
             s32  bz)
{
    f32 d_x    = (f32)bx + 0.5f - ax;
    f32 d_z    = (f32)bz + 0.5f - a_z;
    f32 longa  = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    f32 meta   = summa[bz * NOTITIAE_LATUS + bx];
    s32 n      = (s32)longa;
    s32 k;

    si (longa * NOTITIAE_CELLA > NOTUM_PROCUL)
    {
        redde FALSUM;
    }
    per (k = II; k < n; k++)
    {
        f32 u = (f32)k / longa;
        s32 x = (s32)(ax + d_x * u);
        s32 z = (s32)(a_z + d_z * u);

        si (summa[z * NOTITIAE_LATUS + x] > oculus + (meta
            - oculus) * u)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* quantum locus notus sit, 0 .. 1, ora lacera ut atramentum in papyro.
 * @gradus: 2 visum, 1 saltem conspectum */
interior f32
_notum (
    constans Tabula* t,
                f32  px,
                f32  py,
                s32  gradus)
{
    f32 u;
    f32 v;
    f32 s = 0.0f;
    s32 a;
    s32 b;
    s32 k;

    si (!t->notitia)
    {
        redde 1.0f;
    }
    u = (t->x0 + px / t->scala - t->n_x0) / NOTITIAE_CELLA - 0.5f;
    v = (t->z0 + py / t->scala - t->n_z0) / NOTITIAE_CELLA - 0.5f;
    a = (s32)floor((f64)u);
    b = (s32)floor((f64)v);
    si (   a < ZEPHYRUM || b < ZEPHYRUM || a >= NOTITIAE_LATUS - I
        || b >= NOTITIAE_LATUS - I)
    {
        redde 0.0f;
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 f = ((k & I) ? u - (f32)a : 1.0f - (u - (f32)a))
            * ((k & II) ? v - (f32)b : 1.0f - (v - (f32)b));

        si ((s32)t->notitia[(b + k / II) * NOTITIAE_LATUS + a + k % II]
            >= gradus)
        {
            s += f;
        }
    }
    si (s <= 0.0f)
    {
        redde 0.0f;
    }
    s  = s * 1.25f - 0.62f * charta_strepitus(91, px / 24.0f, py
        / 24.0f)
        - 0.22f * charta_strepitus(92, px / 6.0f, py / 6.0f);
    s *= 2.4f;
    redde s < 0.0f ? 0.0f : s > 1.0f ? 1.0f : s;
}

interior s32
_quadratum_operis (
    constans Tabula* t,
      constans Opus* o)
{
    s32 k = (s32)((o->x - t->n_x0) / NOTITIAE_CELLA);
    s32 j = (s32)((o->z - t->n_z0) / NOTITIAE_CELLA);

    k  = k < ZEPHYRUM ? ZEPHYRUM : k >= NOTITIAE_LATUS ? NOTITIAE_LATUS
        - I
        : k;
    j  = j < ZEPHYRUM ? ZEPHYRUM : j >= NOTITIAE_LATUS ? NOTITIAE_LATUS
        - I
        : j;
    redde j * NOTITIAE_LATUS + k;
}

b32
charta_notitia_videre (
    constans ChartaFundus* t,
            ChartaNotitia* notitia,
                      f32  x,
                      f32  z)
{
    f32 ax      = (x - t->n_x0) / NOTITIAE_CELLA;
    f32 a_z     = (z - t->n_z0) / NOTITIAE_CELLA;
    f32 oculus  = _rete(t, t->solum, x, z) + 4.0f;
    b32 novum   = FALSUM;
    s32 r       = (s32)(NOTUM_PROCUL / NOTITIAE_CELLA) + I;
    s32 j;
    s32 k;

    si (   ax < 1.0f || a_z < 1.0f || ax > (f32)(NOTITIAE_LATUS - II)
        || a_z > (f32)(NOTITIAE_LATUS - II))
    {
        redde FALSUM;
    }
    per (j = (s32)a_z - r; j <= (s32)a_z + r; j++)
    {
        per (k = (s32)ax - r; k <= (s32)ax + r; k++)
        {
            f32  d_x = (f32)k + 0.5f - ax;
            f32  d_z = (f32)j + 0.5f - a_z;
             i8* q;

            si (   j < ZEPHYRUM || k < ZEPHYRUM || j >= NOTITIAE_LATUS
                || k >= NOTITIAE_LATUS)
            {
                perge;
            }
            q = &notitia->quadrata[j * NOTITIAE_LATUS + k];
            si (   *q < II && (d_x * d_x + d_z * d_z) * NOTITIAE_CELLA
                * NOTITIAE_CELLA < NOTUM_PROPE * NOTUM_PROPE)
            {
                *q     = II;
                novum  = VERUM;
            }
            alioquin si (   *q == ZEPHYRUM
                         && _conspicitur(t->summa, ax, a_z,
                         oculus, k, j))
            {
                *q     = I;
                novum  = VERUM;
            }
        }
    }
    per (k = ZEPHYRUM; k < t->operum; k++)
    {
        f32 d_x = t->opera[k].x - x;
        f32 d_z = t->opera[k].z - z;
        f32 d   = t->opera[k].signum == CHARTA_SIGNUM_ANTRUM
            ? ANTRUM_NOTUM : OPUS_NOTUM;

        si (d_x * d_x + d_z * d_z < d * d)
        {
            i8* q = &notitia->quadrata[_quadratum_operis(t,
                &t->opera[k])];

            novum  = novum || *q != CHARTA_INVENTUM;
            *q     = CHARTA_INVENTUM;
        }
    }
    redde novum;
}

/* quadrata notitiae quae tessera legit, margine signorum aucta */
interior vacuum
_quadrata_tesserae (
    constans Tabula* t,
                s32  tx,
                s32  ty,
                s32* fines)
{
    f32 m = 420.0f;     /* mons maximus et mare */
    s32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 p = (f32)(((k & I) ? ty : tx) + (k >= II ? I : ZEPHYRUM))
            * (f32)CHARTA_TESSERA + (k >= II ? m : -m);
        s32 q = (s32)floor((f64)((p / t->scala + ((k & I) ? t->z0
            - t->n_z0 : t->x0 - t->n_x0)) / NOTITIAE_CELLA));

        q         = q < ZEPHYRUM ? ZEPHYRUM : q >= NOTITIAE_LATUS
            ? NOTITIAE_LATUS - I : q;
        fines[k]  = q;
    }
}

b32
charta_tessera_mutata (
    constans ChartaConsilium* t,
      constans ChartaNotitia* vetus,
      constans ChartaNotitia* nova,
                         s32  tx,
                         s32  ty)
{
    s32 f[IV];
    s32 j;

    _quadrata_tesserae(t, tx, ty, f);
    per (j = f[I]; j <= f[III]; j++)
    {
        si (memcmp(vetus->quadrata + j * NOTITIAE_LATUS + f[ZEPHYRUM],
            nova->quadrata + j * NOTITIAE_LATUS + f[ZEPHYRUM],
            (memoriae_index)(f[II] - f[ZEPHYRUM] + I)) != ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_tessera_gradus (
    constans ChartaConsilium* t,
      constans ChartaNotitia* notitia,
                         s32  tx,
                         s32  ty,
                          i8  gradus)
{
    s32 f[IV];
    s32 j;
    s32 k;

    _quadrata_tesserae(t, tx, ty, f);
    per (j = f[I]; j <= f[III]; j++)
    {
        per (k = f[ZEPHYRUM]; k <= f[II]; k++)
        {
            si (notitia->quadrata[j * NOTITIAE_LATUS + k] >= gradus)
            {
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

b32
charta_tessera_nota (
    constans ChartaConsilium* t,
      constans ChartaNotitia* notitia,
                         s32  tx,
                         s32  ty)
{
    redde _tessera_gradus(t, notitia, tx, ty, CHARTA_CONSPECTUM);
}

b32
charta_tessera_silvosa (
    constans ChartaConsilium* t,
      constans ChartaNotitia* notitia,
                         s32  tx,
                         s32  ty)
{
    redde _tessera_gradus(t, notitia, tx, ty, CHARTA_VISUM);
}


/* ==================================================
 * Consilium
 * ================================================== */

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

    per (y = y0 < ZEPHYRUM ? ZEPHYRUM : y0; y <= y1
        && y < t->larvae; y++)
    {
        per (x = x0 < ZEPHYRUM ? ZEPHYRUM : x0; x <= x1
            && x < t->larvae;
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
_flumina_parare (
    Tabula* t)
{
    constans OrbisFlumina* f = t->orbis->flumina;
                      f32* q;
                      f32* latitudines;
                      s32  k;

    t->flumina = (Flumen*)piscina_allocare(t->piscina, (memoriae_index)
        ((f ? f->cursuum : ZEPHYRUM) + I) * magnitudo(Flumen));
    si (!t->flumina)
    {
        redde;
    }
    per (k = ZEPHYRUM; f && k < f->cursuum; k++)
    {
        constans OrbisCursus* u          = &f->cursus[k];
                         f32  longa      = 0.0f;
                         f32  latissima  = 0.0f;
                         s32  n          = ZEPHYRUM;
                         s32  j;
                      Flumen* r;

        q = (f32*)piscina_allocare(t->piscina, (memoriae_index)
            (u->numerus * II) * magnitudo(f32));
        latitudines = (f32*)piscina_allocare(t->piscina,
            (memoriae_index)
            u->numerus * magnitudo(f32));
        si (!q || !latitudines)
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
                f32 d_x  = x - q[n * II - II];
                f32 d_y  = y - q[n * II - I];
                f32 d    = (f32)sqrt((f64)(d_x * d_x + d_y * d_y));

                si (d < 6.0f && j + I < u->numerus)
                {
                    perge;
                }
                longa += d;
            }
            latitudines[n]  = l > 2.0f ? l : 2.0f;
            latissima       = l > latissima ? l : latissima;
            q[n * II]       = x;
            q[n * II + I]   = y;
            n++;
            _tenere(t, x, y + 3.0f, 9.0f + l * 0.5f, 9.0f + l * 0.5f);
        }
        si (n < II || (longa < 60.0f && u->finis != ORBIS_FINIS_FLUMEN))
        {
            perge;
        }
        r               = &t->flumina[t->fluminum++];
        r->puncta       = q;
        r->latitudines  = latitudines;
        r->numerus      = n;
        r->latissima    = latissima;
        r->acumen       = u->origo == ORBIS_FINIS_LACUS ? 0.8f : 0.30f;
        r->arca         = _arcam(q, n);
    }
}

/* viae in puncta; arbores et rupes locum eis dant */
interior b32
_vias_parare (
    Tabula* t)
{
    constans TerrenumVias* v = _viae_regionis(t);
                      f32  gradus = VIAE_GRADUS / t->scala;
                      s32  k;

    t->viae = (Semita*)piscina_allocare(t->piscina, VIAE_MAXIMAE
        * magnitudo(Semita));
    si (!t->viae)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; t->viarum < VIAE_MAXIMAE
        && terrenum_vias_genus(v, k) >= ZEPHYRUM;
        k++)
    {
           f32  longa  = terrenum_vias_longitudo(v, k);
           s32  n      = (s32)(longa / gradus) + II;
        Semita* s      = &t->viae[t->viarum];
           s32  j;

        s->genus    = terrenum_vias_genus(v, k);
        s->numerus  = ZEPHYRUM;
        s->puncta   = (f32*)piscina_allocare(t->piscina,
            (memoriae_index)(n * II) * magnitudo(f32));
        si (!s->puncta)
        {
            redde FALSUM;
        }
        per (j = ZEPHYRUM; j < n; j++)
        {
            f32 iter = longa * (f32)j / (f32)(n - I);
            f32 x;
            f32 z;
            f32 d_x;
            f32 d_z;
            f32 dimidium;

            si (terrenum_vias_iter(v, k, iter, &x, &z, &d_x, &d_z,
                &dimidium))
            {
                f32* p = s->puncta + s->numerus * II;

                p[ZEPHYRUM]  = _px(t, x);
                p[I]         = _py(t, z);
                _tenere(t, p[ZEPHYRUM], p[I] + 7.0f * t->magnum, 7.0f,
                    10.0f * t->magnum);
                s->numerus++;
            }
        }
        si (s->numerus > I)
        {
            s->arca = _arcam(s->puncta, s->numerus);
            t->viarum++;
        }
    }
    redde VERUM;
}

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
           f32  summa  = -PROCUL;
           f32  ima    = PROCUL;
           f32  px     = _px(t, v->x);
           f32  py     = _py(t, v->z);
           s32  k;
           s32  j;

    si (t->montium >= MONTES_MAXIMI)
    {
        redde FALSUM;
    }
    memset(m, ZEPHYRUM, magnitudo(*m));
    m->altitudo   = 24.0f + v->h * 0.27f + v->eminentia * 0.66f;
    m->altitudo   = m->altitudo > 200.0f ? 200.0f : m->altitudo;
    m->altitudo   *= pars;
    m->semilatus  = (26.0f + m->altitudo * 0.58f) * t->magnum;
    m->asperitas  = (m->altitudo - 45.0f) / 70.0f;
    m->asperitas  = m->asperitas < 0.05f ? 0.05f : m->asperitas > 1.0f
        ? 1.0f : m->asperitas;
    m->altitudo  *= t->magnum;
    m->x         = px;
    m->y         = py + m->altitudo * 0.34f;
    m->semen     = (i32)((s32)v->x * 7349 + (s32)v->z * 9151);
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
        f32 tentorium  = 1.0f - u;
        f32 cupula     = (f32)sqrt((f64)(1.0f - u * u));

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
            s32 q = j * t->retis + k;
            f32 h = t->lene[q];
            f32 e = h - latum[q];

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
    piscina_destruere(p);
}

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
    si (p->x != q->x)
    {
        redde p->x < q->x ? -I : I;
    }
    /* eadem arbor a duobus locis electa: altius signum primum, ut idem
     * ubique maneat */
    si (p->altitudo != q->altitudo)
    {
        redde p->altitudo > q->altitudo ? -I : I;
    }
    redde p->semen < q->semen ? -I : p->semen > q->semen ? I : ZEPHYRUM;
}

interior vacuum
_saxa_addere (
    Tabula* t)
{
    hic_manens constans i32 signa[ORBIS_LOCORUM_GENERA] = {
        0, CHARTA_SIGNUM_PINNAE, CHARTA_SIGNUM_IUGUM,
            CHARTA_SIGNUM_ACUS,
        CHARTA_SIGNUM_DIMIDIUS, CHARTA_SIGNUM_THOLUS,
        CHARTA_SIGNUM_STRUES, CHARTA_SIGNUM_CIRCUS
    };
    s32 k;

    per (k = ZEPHYRUM; k < t->orbis->locorum; k++)
    {
        constans OrbisInsulaLocus* l  = &t->orbis->loca[k];
        f32 px                        = _px(t, l->x);
        f32 py                        = _py(t, l->z);
        f32 h                         = l->altitudo * t->scala * 1.5f;
        f32 imum = l->genus == ORBIS_LOCUS_STRUES ? 27.0f
            : l->genus == ORBIS_LOCUS_PINNAE ? 50.0f
            : l->genus == ORBIS_LOCUS_IUGUM ? 44.0f : 66.0f;

        si (l->genus == ORBIS_LOCUS_CATARACTA)
        {
            si (t->cataractarum < CATARACTAE_MAXIMAE)
            {
                t->cataractae[t->cataractarum * II]      = px;
                t->cataractae[t->cataractarum * II + I]  = py;
                t->cataractarum++;
            }
            perge;
        }
        imum *= t->magnum;
        h  = h < imum ? imum : h > 96.0f * t->magnum ? 96.0f * t->magnum
            : h;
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
        f32 u = (f32)ORBIS_CELLA / (f32)ORBIS_INSULAE_MINUTA;
        f32 px = _px(t, (f32)f->ignifer.x * u);
        f32 py = _py(t, (f32)f->ignifer.z * u);
        f32 h = (f32)f->crater * u * t->scala / 0.62f;

        h   = h < 62.0f ? 62.0f : h > 170.0f * t->gradus
            ? 170.0f * t->gradus : h;
        py += h * 0.70f;
        _tenere(t, px, py - h * 0.45f, h * 1.15f, h * 0.55f);
        _ducendum_addere(t, ZEPHYRUM, CHARTA_SIGNUM_IGNIFER, px, py, h,
            XVII);
    }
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
_rupes_parare (
    Tabula* t)
{
    s32 n      = (s32)((f32)t->pixela / 9.0f);
    f32 limen  = 0.42f;
    s32 j;
    s32 k;

    per (j = I; j < n; j++)
    {
        per (k = I; k < n; k++)
        {
              f32  via[LXXXII * II];
              f32  px = ((f32)k + 0.5f) * 9.0f;
              f32  py = ((f32)j + 0.5f) * 9.0f;
              f32  gx;
              f32  gy;
              f32  x;
              f32  y;
              s32  m = ZEPHYRUM;
              s32  q;
            Rupes* r;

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
                g = _declivitas(t, x, y, &gx, &gy);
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
            r = t->rupium
                < RUPES_MAXIMAE ? &t->rupes[t->rupium] : NIHIL;
            si (r)
            {
                r->via      = (f32*)piscina_allocare(t->piscina,
                    (memoriae_index)(m * VI) * magnitudo(f32));
                r->numerus  = m;
                r->x        = px;
                r->y        = py;
            }
            per (q = ZEPHYRUM; r && r->via && q < m; q++)
            {
                f32 g = _declivitas(t, via[q * II], via[q * II + I],
                    &gx, &gy);
                f32 l = (t->gradus > 1.5f ? 1.35f : 1.0f) * (5.0f
                    + (g > 1.3f ? 1.3f : g) * 6.0f)
                    * (0.7f + 0.6f * charta_sors(79, q, m + j * 97));

                r->via[q * II]            = via[q * II];
                r->via[q * II + I]        = via[q * II + I];
                r->via[(m + q) * II]      = via[q * II] - gx * l;
                r->via[(m + q) * II + I]  = via[q * II + I] - gy * l;
            }
            si (r && r->via)
            {
                r->arca = _arcam(r->via, m * II);
                t->rupium++;
            }
            per (q = ZEPHYRUM; q < m; q++)
            {
                _tenere(t, via[q * II], via[q * II + I], 9.0f, 9.0f);
            }
        }
    }
}

/* locus operis in charta. Castra sub castello: iuxta id, ne signa se
 * tegant */
interior vacuum
_opus_locare (
    constans Tabula* t,
      constans Opus* o,
                f32* px,
                f32* py)
{
    f32 e_x = 56.0f * t->magnum;
    s32 j;

    *px = _px(t, o->x);
    *py = _py(t, o->z);
    per (j = ZEPHYRUM; o->signum == CHARTA_SIGNUM_CASTRA
        && j < t->operum;
        j++)
    {
        f32 d_x = *px - _px(t, t->opera[j].x);
        f32 d_y = *py - _py(t, t->opera[j].z);

        si (   t->opera[j].signum == CHARTA_SIGNUM_CASTELLUM
            && fabs((f64)d_x) < (f64)e_x
            && fabs((f64)d_y) < (f64)e_x * 0.75)
        {
            *px += (d_x < 0.0f ? -e_x : e_x) - d_x;
        }
    }
}

ChartaConsilium*
charta_consilium_facere (
                  Piscina* piscina,
    constans ChartaFundus* fundus,
                      s32  gradus)
{
    Tabula* t;
       s32  k;

    si (   !piscina || !fundus || gradus < I || gradus
        > (s32)CHARTA_GRADUS_MAXIMUS)
    {
        redde NIHIL;
    }
    t = (Tabula*)piscina_allocare(piscina, magnitudo(Tabula));
    si (!t)
    {
        redde NIHIL;
    }
    *t          = *fundus;
    t->piscina  = piscina;
    t->pixela             = gradus * CHARTA_TESSERAE_LATUS
        * CHARTA_TESSERA;
    t->scala              = (f32)t->pixela / t->latus;
    t->gradus             = (f32)gradus;
    t->magnum             = (f32)pow((f64)t->gradus, 0.6);
    t->larvae             = t->pixela / TESSERA + II;
    t->ducendorum_maxima  = MONTES_MAXIMI + M;
    t->tenentur           = (i8*)piscina_allocare(piscina,
        (memoriae_index)(t->larvae * t->larvae));
    t->montes             = (ChartaMons*)piscina_allocare(piscina,
        MONTES_MAXIMI * magnitudo(ChartaMons));
    t->ducenda            = (Ducendum*)piscina_allocare(piscina,
        (memoriae_index)t->ducendorum_maxima * magnitudo(Ducendum));
    t->rupes              = (Rupes*)piscina_allocare(piscina,
        RUPES_MAXIMAE * magnitudo(Rupes));
    si (!t->tenentur || !t->montes || !t->ducenda || !t->rupes)
    {
        redde NIHIL;
    }
    memset(t->tenentur, ZEPHYRUM, (memoriae_index)(t->larvae
        * t->larvae));
    /* vites eaedem in omni gradu: scala sola differt */
    t->limbus    = pampinus_orae_mores((i64)t->semen_chartae,
        PAMPINUS_ORA_LATUS, PAMPINUS_ORA_EXTRA, PAMPINUS_ORA_INTRA);
    t->pampinus  = pampinus_oram_facere(piscina, &t->limbus, NIHIL);
    _flumina_parare(t);
    si (!t->flumina)
    {
        redde NIHIL;
    }
    _saxa_addere(t);
    per (k = ZEPHYRUM; k < t->operum; k++)
    {
        constans Opus* o = &t->opera[k];
                  f32  r = o->signum == CHARTA_SIGNUM_CASTELLUM
                      || o->signum == CHARTA_SIGNUM_OPPIDUM ? 34.0f
                      : o->signum == CHARTA_SIGNUM_PORTUS ? 20.0f
                      : o->signum
                          == CHARTA_SIGNUM_CASTRA ? 18.0f : 0.0f;

        r *= t->magnum;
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
                + 8.0f, 13.0f * t->magnum, 12.0f * t->magnum);
        }
    }
    si (!_vias_parare(t))
    {
        redde NIHIL;
    }
    _rupes_parare(t);
    redde t;
}

s32
charta_consilii_latus (
    constans ChartaConsilium* t)
{
    redde t->pixela / CHARTA_TESSERA;
}

vacuum
charta_consilii_locus (
    constans ChartaConsilium* t,
                         f32  x,
                         f32  z,
                         f32* px,
                         f32* py)
{
    *px = _px(t, x);
    *py = _py(t, z);
}


/* ==================================================
 * Silva
 * ================================================== */

/* primus index cuius locus (index x passus) in tessera est */
interior s32
_primum_in (
    s32 tessera,
    f32 passus)
{
    redde (s32)ceil((f64)((f32)(tessera * CHARTA_TESSERA) / passus));
}

interior s32
_arboris_signum (
    constans character* titulus)
{
    si (   strcmp(titulus, "picea")       == ZEPHYRUM
        || strcmp(titulus, "abies")       == ZEPHYRUM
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
    Tabula* t,
       s32  tx,
       s32  ty)
{
    s32 ordo;
    s32 k;
    b32 prope     = t->gradus > 1.5f;
    f32 passus_y  = prope ? 20.0f : 17.0f;
    f32 passus_x  = prope ? 27.0f : 23.0f;
    /* fenestra numerandi, cellae: prope signum in arbore vera stat */
    s32 lata     = prope ? (s32)ceil((f64)(passus_x / t->scala
        / TERRENUM_CELLA)) : VIII;
    s32 alta_c   = prope ? (s32)ceil((f64)(passus_y / t->scala
        / TERRENUM_CELLA)) : VIII;
    s32 saltus    = prope ? I : II;
    s32 versus    = _primum_in(ty + I, passus_y);
    s32 columnae  = _primum_in(tx + I, passus_x);

    per (ordo = _primum_in(ty, passus_y); ordo < versus; ordo++)
    {
        per (k = _primum_in(tx, passus_x); k < columnae; k++)
        {
            s32 genera[CHARTA_SIGNA];
            f32 px = ((f32)k + ((ordo & I) ? 0.5f : 0.0f)
                + (charta_sors(t->semen_chartae, k, ordo) - 0.5f)
                * 0.62f) * passus_x;
            f32 py = ((f32)ordo + (charta_sors(t->semen_chartae, k,
                ordo + 5000) - 0.5f) * 0.5f) * passus_y;
            f32 x        = t->x0 + px / t->scala;
            f32 z        = t->z0 + py / t->scala;
            s32 arbores  = ZEPHYRUM;
            s32 optimum  = ZEPHYRUM;
            s32 cx;
            s32 c_z;
            s32 j;
            s32 q;
            f32 sors;
            f32 alta;
            f32 sedes[II];

            si (   _in_pixelis(t, t->mare, px, py) > -9.0f
                || _in_pixelis(t, t->lacus, px, py) > -7.0f
                || _tenetur(t, px, py))
            {
                perge;
            }
            cx   = (s32)floor((f64)(x / TERRENUM_CELLA));
            c_z  = (s32)floor((f64)(z / TERRENUM_CELLA));
            memset(genera, ZEPHYRUM, magnitudo(genera));
            per (j = ZEPHYRUM; j < lata * alta_c; j++)
            {
                TerrenumRes res;

                si (   terrenum_res_cellae(t->regio, cx
                           + (j % lata) * saltus, c_z + (j / lata)
                           * saltus, &res)
                    && res.genus == TERRENUM_RES_ARBOR)
                {
                    constans TerrenumSpecies* s = terrenum_species(
                        t->regio, res.arbor);

                    si (s && s->procul)
                    {
                        genera[_arboris_signum(s->titulus)]++;
                        arbores++;
                        /* una ex omnibus, aequa sorte */
                        si (charta_sors(res.arbor + 211,
                            cx + j, c_z) * (f32)arbores < 1.0f)
                        {
                            sedes[ZEPHYRUM]  = _px(t, res.x);
                            sedes[I]         = _py(t, res.z);
                        }
                    }
                }
            }
            sors = charta_sors(t->semen_chartae, k, ordo + 9000);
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
                }
                perge;
            }
            si (arbores < II && sors < 0.05f && _rete(t, t->solum, x, z)
                < 60.0f)
            {
                _ducendum_addere(t, ZEPHYRUM, CHARTA_SIGNUM_HERBA, px,
                    py, 9.0f, (i32)(k * 37 + ordo * 1013));
                perge;
            }
            si (prope ? (f32)(arbores * LXIV) / (f32)(lata * alta_c)
                < 0.5f + sors * 5.0f : (f32)arbores < 2.0f
                    + sors * 7.0f)
            {
                perge;
            }
            si (prope)
            {
                px = sedes[ZEPHYRUM];
                py = sedes[I];
                si (   _tenetur(t, px, py)
                    || _in_pixelis(t, t->mare, px, py) > -9.0f
                    || _in_pixelis(t, t->lacus, px, py) > -7.0f)
                {
                    perge;
                }
            }
            /* sors inter arbores ipsas: silva mixta mixta manet */
            q = (s32)(charta_sors(t->semen_chartae, k, ordo + 13000)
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
            alta = (prope ? 30.0f : 25.0f)
                + (prope ? 9.0f : 6.0f) * charta_sors(t->semen_chartae,
                k,
                ordo + 17000);
            si (optimum == CHARTA_SIGNUM_CUPRESSUS)
            {
                alta *= 1.15f;
            }
            _ducendum_addere(t, ZEPHYRUM, (i32)optimum, px, py + 5.0f,
                alta, (i32)(k * 131 + ordo * 7907));
        }
    }
}

ChartaSilva*
charta_silvam_facere (
                     Piscina* piscina,
    constans ChartaConsilium* consilium,
                         s32  tx,
                         s32  ty)
{
    ChartaSilva* s;
         Tabula* t;

    si (!piscina || !consilium)
    {
        redde NIHIL;
    }
    s = (ChartaSilva*)piscina_allocare(piscina,
        magnitudo(ChartaSilva));
    t = (Tabula*)piscina_allocare(piscina, magnitudo(Tabula));
    si (!s || !t)
    {
        redde NIHIL;
    }
    *t                    = *consilium;
    t->ducendorum         = ZEPHYRUM;
    t->ducendorum_maxima  = MM;
    t->ducenda            = (Ducendum*)piscina_allocare(piscina,
        MM * magnitudo(Ducendum));
    si (!t->ducenda)
    {
        redde NIHIL;
    }
    _silvam_addere(t, tx, ty);
    s->signa    = t->ducenda;
    s->numerus  = t->ducendorum;
    redde s;
}

s32
charta_silvae_numerus (
    constans ChartaSilva* silva)
{
    redde silva ? silva->numerus : ZEPHYRUM;
}

ChartaSilva*
charta_silvam_transcribere (
                 Piscina* piscina,
    constans ChartaSilva* silva)
{
       ChartaSilva* s;
    memoriae_index  n;

    si (!piscina || !silva)
    {
        redde NIHIL;
    }
    n = (memoriae_index)silva->numerus * magnitudo(Ducendum);
    s = (ChartaSilva*)piscina_allocare(piscina,
        magnitudo(ChartaSilva));
    si (!s)
    {
        redde NIHIL;
    }
    s->numerus  = silva->numerus;
    s->signa    = (Ducendum*)piscina_allocare(piscina, n
        + magnitudo(Ducendum));
    si (!s->signa)
    {
        redde NIHIL;
    }
    memcpy(s->signa, silva->signa, n);
    redde s;
}


/* ==================================================
 * Tessera
 * ================================================== */

interior vacuum
_mare_ducere (
    Tabula* t,
 constans f32* mare,
 constans f32* lacus)
{
    hic_manens constans f32 undae[VI][III] = {
        /* distantia, latitudo, copia */
        { 9.0f, 1.9f, 0.92f }, { 20.0f, 1.7f, 0.86f },
        { 34.0f, 1.5f, 0.76f }, { 51.0f, 1.35f, 0.62f },
        { 71.0f, 1.2f, 0.48f }, { 94.0f, 1.1f, 0.34f }
    };
    Charta* c      = t->charta;
       i32  semen  = c->semen;
       s32  n      = LATUS_CAMPI;
       s32  x;
       s32  y;
       s32  k;

    per (y = MARGO_CAMPI; y < n - MARGO_CAMPI; y++)
    {
        per (x = MARGO_CAMPI; x < n - MARGO_CAMPI; x++)
        {
            memoriae_index q = (memoriae_index)y * (memoriae_index)n
                + (memoriae_index)x;
            f32 d     = mare[q];
            f32 l     = lacus[q];
            s32 gx_i  = x - MARGO_CAMPI + c->x0;
            s32 gy_i  = y - MARGO_CAMPI + c->y0;
            f32 px    = (f32)gx_i;
            f32 py    = (f32)gy_i;

            si (d > -14.0f && d < 130.0f)
            {
                f32 e  = (charta_strepitus(semen + V, px / 11.0f,
                    py / 11.0f) - 0.5f) * 3.4f;
                f32 gx = mare[q + I] - mare[q - I];
                f32 gy = mare[q + (memoriae_index)n]
                    - mare[q - (memoriae_index)n];
                /* litus in umbra (ad orientem et meridiem) gravius */
                f32 w  = 1.55f + 1.15f * (gx + gy) * 0.35f
                    + 0.9f * charta_strepitus(semen + VI, px / 30.0f,
                    py / 30.0f);

                charta_punctum(c, CHARTA_FUSCUM, gx_i, gy_i,
                    w + 0.5f - (f32)fabs((f64)(d + e)));
                si (d + e > 0.0f)
                {
                    charta_punctum(c, CHARTA_LAVATIO_CAERULEA, gx_i,
                        gy_i,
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
                    charta_punctum(c, CHARTA_CAERULEUM, gx_i, gy_i,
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

                charta_punctum(c, CHARTA_FUSCUM, gx_i, gy_i,
                    1.6f - (f32)fabs((f64)(l + e)));
                si (l + e > 0.0f)
                {
                    charta_punctum(c, CHARTA_LAVATIO_CAERULEA, gx_i,
                        gy_i,
                        0.85f);
                    si (l > 5.0f && pars > 0.42f)
                    {
                        charta_punctum(c, CHARTA_CAERULEUM, gx_i, gy_i,
                            1.15f - (f32)fabs((f64)(r - 4.0f)));
                    }
                }
            }
        }
    }
}

/* aqua et litora iam ducta: quod ignotum est tollitur; litus procul
 * conspectum tenue manet */
interior vacuum
_ignota_tollere (
    Tabula* t)
{
    s32 n   = CHARTA_TESSERA;
    s32 x0  = t->charta->x0;
    s32 y0  = t->charta->y0;
    s32 x;
    s32 y;
    i32 k;

    per (y = ZEPHYRUM; t->notitia && y < n; y++)
    {
        per (x = ZEPHYRUM; x < n; x++)
        {
            memoriae_index q = (memoriae_index)y * (memoriae_index)n
                + (memoriae_index)x;
            f32 v = -1.0f;

            per (k = ZEPHYRUM; k < CHARTA_ATRAMENTA; k++)
            {
                 i8* p = &t->charta->strata[k][q];
                f32  w;

                si (*p == ZEPHYRUM)
                {
                    perge;
                }
                si (v < 0.0f)
                {
                    v = _notum(t, (f32)(x + x0),
                        (f32)(y + y0), II);
                }
                w = k == CHARTA_FUSCUM ? 0.42f * _notum(t, (f32)(x
                    + x0),
                    (f32)(y + y0), I) : 0.0f;
                *p = (i8)((f32)*p * (v > w ? v : w));
            }
        }
    }
}

/* flumen latum: lavatio inter ripas duas */
interior vacuum
_ripas_ducere (
          Tabula* t,
    constans f32* q,
    constans f32* latitudines,
             s32  n)
{
             f32* ripa = (f32*)piscina_allocare(t->piscina,
                 (memoriae_index)(n * IV) * magnitudo(f32));
    ChartaStilus s    = charta_stilus(CHARTA_CAERULEUM, 2.2f);
             s32 k;

    si (!ripa)
    {
        redde;
    }
    s.tremor = 1.2f;
    per (k = ZEPHYRUM; k < n; k++)
    {
        s32 a    = k > ZEPHYRUM ? k - I : k;
        s32 b    = k + I < n ? k + I : k;
        f32 d_x  = q[b * II] - q[a * II];
        f32 d_y  = q[b * II + I] - q[a * II + I];
        f32 d    = (f32)sqrt((f64)(d_x * d_x + d_y * d_y)) + 0.001f;
        f32 l    = latitudines[k] * 0.5f / d;

        ripa[k * II]            = q[k * II] - d_y * l;
        ripa[k * II + I]        = q[k * II + I] + d_x * l;
        ripa[(n + k) * II]      = q[k * II] + d_y * l;
        ripa[(n + k) * II + I]  = q[k * II + I] - d_x * l;
    }
    per (k = ZEPHYRUM; k + I < n; k++)
    {
        f32 p[VIII];

        memcpy(p, ripa + k * II, magnitudo(f32) * IV);
        p[IV]   = ripa[(n + k + I) * II];
        p[V]    = ripa[(n + k + I) * II + I];
        p[VI]   = ripa[(n + k) * II];
        p[VII]  = ripa[(n + k) * II + I];
        charta_implere(t->charta, CHARTA_LAVATIO_CAERULEA, 0.85f, p,
            IV);
    }
    charta_ducere(t->charta, &s, ripa, n);
    charta_ducere(t->charta, &s, ripa + n * II, n);
}

/* media trium, bis in quoque axe. Summa CURRENS hic non licet:
 * rotundatio eius ab initio versus penderet, et tesserae vicinae
 * discreparent */
interior vacuum
_lenire_parvum (
    f32* campus,
    f32* alter,
    s32  n)
{
    s32 gyrus;
    s32 j;
    s32 k;

    per (gyrus = ZEPHYRUM; gyrus < IV; gyrus++)
    {
        per (j = ZEPHYRUM; j < n; j++)
        {
            constans f32* p = campus + j * n;

            per (k = ZEPHYRUM; k < n; k++)
            {
                alter[k * n + j] = (p[k > ZEPHYRUM ? k - I : k] + p[k]
                    + p[k + I < n ? k + I : k]) / 3.0f;
            }
        }
        memcpy(campus, alter, (memoriae_index)(n * n) * magnitudo(f32));
    }
}

/* distantiae in pixelis circa tesseram: mare, lacus */
interior b32
_campos_tesserae (
    Tabula*  t,
        s32  x0,
        s32  y0,
        f32** campi)
{
    f32* udum[II];
    f32* alter = (f32*)piscina_allocare(t->piscina, SEMIS_CAMPI
        * SEMIS_CAMPI * magnitudo(f32));
    s32 quot[II];
    s32 g;
    s32 j;
    s32 k;

    per (g = ZEPHYRUM; g < II; g++)
    {
        quot[g]   = ZEPHYRUM;
        udum[g]   = (f32*)piscina_allocare(t->piscina, SEMIS_CAMPI
            * SEMIS_CAMPI * magnitudo(f32));
        campi[g]  = (f32*)piscina_allocare(t->piscina, LATUS_CAMPI
            * LATUS_CAMPI * magnitudo(f32));
        si (!alter || !udum[g] || !campi[g])
        {
            redde FALSUM;
        }
    }
    per (j = ZEPHYRUM; j < SEMIS_CAMPI; j++)
    {
        per (k = ZEPHYRUM; k < SEMIS_CAMPI; k++)
        {
            /* duo puncta extra: ora mediae trium quater repetitae */
            f32 x = t->x0 + (f32)(x0 - MARGO_CAMPI + (k - II) * II)
                / t->scala;
            f32 z = t->z0 + (f32)(y0 - MARGO_CAMPI + (j - II) * II)
                / t->scala;
            s32 u = _udum(t, x, z);

            per (g = ZEPHYRUM; u == II && g < t->circorum; g++)
            {
                f32 d_x  = x - t->circi[g * III];
                f32 d_z  = z - t->circi[g * III + I];
                f32 r    = t->circi[g * III + II];

                u = d_x * d_x + d_z * d_z < r * r ? ZEPHYRUM : u;
            }
            per (g = ZEPHYRUM; g < II; g++)
            {
                udum[g][j * SEMIS_CAMPI + k] = u == g
                    + I ? 1.0f : 0.0f;
                quot[g] += u == g + I;
            }
        }
    }
    per (g = ZEPHYRUM; g < II; g++)
    {
        si (quot[g] == ZEPHYRUM || quot[g] == SEMIS_CAMPI * SEMIS_CAMPI)
        {
            per (k = ZEPHYRUM; k < LATUS_CAMPI * LATUS_CAMPI; k++)
            {
                campi[g][k] = quot[g] == ZEPHYRUM ? -1.0e3f : 1.0e3f;
            }
            perge;
        }
        _lenire_parvum(udum[g], alter, SEMIS_CAMPI);
        per (j = ZEPHYRUM; j < LATUS_CAMPI; j++)
        {
            per (k = ZEPHYRUM; k < LATUS_CAMPI; k++)
            {
                constans f32* p = udum[g] + (j / II + II) * SEMIS_CAMPI
                    + k / II + II;
                f32 u = (f32)(k & I) * 0.5f;
                f32 v = (f32)(j & I) * 0.5f;

                campi[g][j * LATUS_CAMPI + k] = (p[ZEPHYRUM] * (1.0f
                    - u)
                    + p[I] * u) * (1.0f - v) + (p[SEMIS_CAMPI]
                    * (1.0f - u) + p[SEMIS_CAMPI + I] * u) * v;
            }
        }
        si (!_distantiam(LATUS_CAMPI, campi[g], 0.45f))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_flumina_ducere (
    Tabula* t)
{
    s32 k;

    per (k = ZEPHYRUM; k < t->fluminum; k++)
    {
        constans Flumen* r = &t->flumina[k];
           ChartaStilus  s;

        si (!_tangit(t->charta, &r->arca, r->latissima + 20.0f))
        {
            perge;
        }
        si (r->latissima > 9.0f)
        {
            _ripas_ducere(t, r->puncta, r->latitudines, r->numerus);
            perge;
        }
        s = charta_stilus(CHARTA_CAERULEUM, 1.6f + r->latissima * 0.65f
            > 6.5f ? 6.5f : 1.6f + r->latissima * 0.65f);
        s.acumen_primum   = r->acumen;
        s.acumen_ultimum  = 1.0f;
        s.tremor          = 1.6f;
        s.tremoris_unda   = 15.0f;
        charta_ducere(t->charta, &s, r->puncta, r->numerus);
    }
    per (k = ZEPHYRUM; k < t->circorum; k++)
    {
        f32 p[XXXII * II];
        s32 j;

        per (j = ZEPHYRUM; j < XXXII; j++)
        {
            f64 a = (f64)j * 0.19634954;
            f32 r = t->circi[k * III + II] * t->scala;

            p[j * II]      = _px(t, t->circi[k * III])
                + r * (f32)cos(a);
            p[j * II + I]  = _py(t, t->circi[k * III + I]) + r
                * (f32)sin(a);
        }
        charta_tegere(t->charta, p, XXXII);
    }
}

/* puncta a .. b viae: plena linea, aut partes 'plena' cum hiatu. Post
 * quodque punctum unum, ut puncta acuta ne fiant */
interior vacuum
_lineam_viae (
                Tabula* t,
      constans  Semita* v,
 constans ChartaStilus* s,
                   s32  plena,
                   s32  vacua)
{
    s32 a;

    si (plena == ZEPHYRUM)
    {
        charta_ducere(t->charta, s, v->puncta, v->numerus);
        redde;
    }
    per (a = ZEPHYRUM; a + I < v->numerus; a += plena + vacua)
    {
                 f32* p = v->puncta + a * II;
                 s32  n = a + plena < v->numerus ? plena + I
                     : v->numerus - a;
                Arca  q = _arcam(p, n);

        si (_tangit(t->charta, &q, 12.0f))
        {
            charta_ducere(t->charta, s, p, n);
        }
    }
}

/* medium, directio, semis longitudinis in pixelis: signum etiam ponti
 * brevi legi debet */
interior f32
_transitum_locare (
                   constans Tabula* t,
    constans TerrenumViaeTransitus* u,
                               f32  imum,
                               f32* c,
                               f32* d)
{
    f32 d_x    = (u->x1 - u->x0) * t->scala * 0.5f;
    f32 d_y    = (u->z1 - u->z0) * t->scala * 0.5f;
    f32 longa  = (f32)sqrt((f64)(d_x * d_x + d_y * d_y)) + 0.0001f;

    c[ZEPHYRUM]  = _px(t, (u->x0 + u->x1) * 0.5f);
    c[I]         = _py(t, (u->z0 + u->z1) * 0.5f);
    d[ZEPHYRUM]  = d_x / longa;
    d[I]         = d_y / longa;
    redde longa > imum ? longa : imum;
}

/* quadrangulum circa medium: semis longus l, semis latus w */
interior vacuum
_quadrangulum (
    constans f32* c,
    constans f32* d,
             f32  l,
             f32  w,
             f32* p)
{
    s32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 a = k == ZEPHYRUM || k == III ? -l : l;
        f32 b = k < II ? -w : w;

        p[k * II]      = c[ZEPHYRUM] + d[ZEPHYRUM] * a - d[I] * b;
        p[k * II + I]  = c[I] + d[I] * a + d[ZEPHYRUM] * b;
    }
}

interior vacuum
_transitus_ducere (
                            Tabula* t,
    constans TerrenumViaeTransitus* u)
{
             f32  m     = t->magnum;
             b32  pons  = u->genus == (i32)ORBIS_TRANSITUS_PONS;
             f32  c[II];
             f32  d[II];
             f32  p[VIII];
             f32  l = _transitum_locare(t, u, (pons ? 8.0f : 7.0f) * m,
                 c, d);
             f32  w = (u->via_genus == (i32)ORBIS_VIA_SEMITA ? 3.2f
                 : 4.6f) * m;
            Arca  a;
    ChartaStilus  s = charta_stilus(CHARTA_RUBRUM, 2.5f);
             s32  k;

    a.x0 = a.x1 = c[ZEPHYRUM];
    a.y0 = a.y1 = c[I];
    si (!_tangit(t->charta, &a, l + 24.0f * m))
    {
        redde;
    }
    s.tremor          = 0.3f;
    s.acumen_primum   = s.acumen_ultimum = 0.9f;
    si (!pons)
    {
        /* VADUM: via in aqua puncta tantum */
        _quadrangulum(c, d, l, 3.0f * m, p);
        charta_tegere(t->charta, p, IV);
        s.latitudo = 3.2f;
        per (k = -I; k <= I; k++)
        {
            f32 x = c[ZEPHYRUM] + d[ZEPHYRUM] * l * 0.62f * (f32)k;
            f32 y = c[I] + d[I] * l * 0.62f * (f32)k;

            charta_lineam(t->charta, &s, x - d[ZEPHYRUM] * 1.3f,
                y - d[I] * 1.3f, x + d[ZEPHYRUM] * 1.3f,
                y + d[I] * 1.3f);
        }
        redde;
    }
    _quadrangulum(c, d, l, w, p);
    charta_tegere(t->charta, p, IV);
    charta_lineam(t->charta, &s, c[ZEPHYRUM] - d[ZEPHYRUM] * (l + 3.0f),
        c[I] - d[I] * (l + 3.0f), c[ZEPHYRUM] + d[ZEPHYRUM] * (l
        + 3.0f), c[I] + d[I] * (l + 3.0f));
    per (k = -I; k <= I; k += II)
    {
        /* latus pontis, alae foras */
        f32 q[VIII];
        s32 j;

        per (j = ZEPHYRUM; j < IV; j++)
        {
            f32 x = j == ZEPHYRUM ? -l - 3.4f * m : j == I ? -l
                : j == II ? l : l + 3.4f * m;
            f32 y = (f32)k * (j == I || j == II ? w : w + 3.4f * m);

            q[j * II]      = c[ZEPHYRUM] + d[ZEPHYRUM] * x - d[I] * y;
            q[j * II + I]  = c[I] + d[I] * x + d[ZEPHYRUM] * y;
        }
        charta_ducere(t->charta, &s, q, IV);
    }
}

/* VIA plena; CALLIS secta; SEMITA punctis */
interior vacuum
_vias_ducere (
    Tabula* t)
{
    constans TerrenumViaeTransitus* u;
                               s32  n = ZEPHYRUM;
                               s32  k;

    per (k = ZEPHYRUM; k < t->viarum; k++)
    {
        constans Semita* v = &t->viae[k];
           ChartaStilus  s = charta_stilus(CHARTA_RUBRUM,
               v->genus == (s32)ORBIS_VIA_STRATA ? 3.8f
               : v->genus == (s32)ORBIS_VIA_COMMUNIS ? 3.3f
               : v->genus == (s32)ORBIS_VIA_CALLIS ? 2.7f : 2.3f);
           b32  plena = v->genus >= (s32)ORBIS_VIA_COMMUNIS;

        si (!_tangit(t->charta, &v->arca, 12.0f))
        {
            perge;
        }
        s.tremor          = plena ? 0.8f : 0.3f;
        s.acumen_primum   = s.acumen_ultimum = 0.9f;
        _lineam_viae(t, v, &s, plena ? ZEPHYRUM
            : v->genus == (s32)ORBIS_VIA_CALLIS ? III : I, II);
    }
    u = terrenum_vias_transitus(_viae_regionis(t), &n);
    per (k = ZEPHYRUM; u && k < n; k++)
    {
        _transitus_ducere(t, &u[k]);
    }
}

interior vacuum
_rupes_ducere (
    Tabula* t)
{
    ChartaStilus s;
             s32 j;
             s32 k;

    per (k = ZEPHYRUM; k < t->cataractarum; k++)
    {
        f32 px  = t->cataractae[k * II];
        f32 py  = t->cataractae[k * II + I];
        f32 u   = t->magnum;

        s               = charta_stilus(CHARTA_CAERULEUM, 2.4f);
        t->charta->vis  = _notum(t, px, py, II);
        per (j = -I; j <= I; j++)
        {
            charta_lineam(t->charta, &s, px + (f32)j * 5.0f * u,
                py - 9.0f * u, px + (f32)j * 5.0f * u, py + 9.0f * u);
        }
    }
    per (k = ZEPHYRUM; k < t->rupium; k++)
    {
        constans Rupes* r = &t->rupes[k];
          constans f32* f = r->via + r->numerus * II;

        si (!_tangit(t->charta, &r->arca, 12.0f))
        {
            perge;
        }
        t->charta->vis  = _notum(t, r->x, r->y, II);
        s               = charta_stilus(CHARTA_FUSCUM, 2.3f);
        s.tremor        = 1.5f;
        charta_ducere(t->charta, &s, r->via, r->numerus);
        s                 = charta_stilus(CHARTA_FUSCUM, 1.5f);
        s.acumen_primum   = 1.0f;
        s.acumen_ultimum  = 0.1f;
        s.tremor          = 0.5f;
        per (j = ZEPHYRUM; j < r->numerus; j++)
        {
            charta_lineam(t->charta, &s, r->via[j * II],
                r->via[j * II + I], f[j * II], f[j * II + I]);
        }
    }
    t->charta->vis = 1.0f;
}

/* signum integrum aut nullum: ora notitiae id non secat */
interior vacuum
_signum_ducere (
               Tabula* t,
    constans Ducendum* d)
{
           f32 v       = _notum(t, d->x, d->y, II);
           b32 procul  = FALSUM;
    ChartaMons mons;

    si (   v < 0.45f && (d->mons > ZEPHYRUM
        || d->signum == CHARTA_SIGNUM_IGNIFER))
    {
        /* cacumen, non pes, procul videtur */
        procul = _notum(t, d->x, d->y - (d->mons > ZEPHYRUM ? 0.34f
            : 0.70f) * d->altitudo, I) > 0.3f;
    }
    si (v < 0.2f && !procul)
    {
        redde;
    }
    t->charta->vis = procul ? 0.50f : 0.4f + 0.6f * v;
    si (d->mons > ZEPHYRUM)
    {
        mons         = t->montes[d->mons - I];
        mons.tenuis  = procul;
        charta_montem(t->charta, &mons);
        redde;
    }
    charta_signum(t->charta, d->signum, d->x, d->y, d->altitudo,
        d->semen);
}

interior s32
_ducenda_colligere (
             Tabula*  t,
constans ChartaSilva* constans* silvae,
           Ducendum*  exitus)
{
    s32 n = ZEPHYRUM;
    s32 j;
    s32 k;

    per (j = -I; j < (s32)CHARTA_VICINIA; j++)
    {
        constans Ducendum* d = j < ZEPHYRUM ? t->ducenda : silvae[j]
            ? silvae[j]->signa : NIHIL;
        s32 m = j < ZEPHYRUM ? t->ducendorum : silvae[j]
            ? silvae[j]->numerus : ZEPHYRUM;

        per (k = ZEPHYRUM; k < m; k++)
        {
            f32 l = d[k].mons > ZEPHYRUM
                ? t->montes[d[k].mons - I].semilatus
                : d[k].altitudo * 2.6f;
            Arca a;

            a.x0 = d[k].x - l;
            a.x1 = d[k].x + l;
            a.y0 = d[k].y - d[k].altitudo * 1.4f;
            a.y1 = d[k].y + d[k].altitudo * 0.5f;
            si (_tangit(t->charta, &a, 12.0f))
            {
                exitus[n++] = d[k];
            }
        }
    }
    redde n;
}

interior vacuum
_opera_ducere (
    Tabula* t)
{
    hic_manens constans i32 SIGNA[V] = {
        CHARTA_SIGNUM_ANTRUM, CHARTA_SIGNUM_CASTRA,
        CHARTA_SIGNUM_CASTELLUM, CHARTA_SIGNUM_PORTUS,
        CHARTA_SIGNUM_OPPIDUM
    };
    hic_manens constans f32 ALTA[V] = {
        15.0f, 27.0f, 50.0f, 34.0f, 46.0f
    };
    s32 gyrus;
    s32 k;

    /* antra, castra, castella, portus, oppidum: maius supra */
    per (gyrus = ZEPHYRUM; gyrus < V; gyrus++)
    {
        i32 signum = SIGNA[gyrus];
        f32 h      = ALTA[gyrus] * t->magnum;

        per (k = ZEPHYRUM; k < t->operum; k++)
        {
            constans Opus* o = &t->opera[k];
                     Arca  a;
                      f32  px;
                      f32  py;

            si (   o->signum != signum
                || (t->notitia && t->notitia[_quadratum_operis(t, o)]
                       != CHARTA_INVENTUM))
            {
                perge;
            }
            _opus_locare(t, o, &px, &py);
            a.x0 = a.x1 = px;
            a.y0 = a.y1 = py;
            si (_tangit(t->charta, &a, h * 2.0f))
            {
                charta_signum(t->charta, signum, px, py + h * 0.3f, h,
                    o->semen);
            }
        }
    }
}

interior vacuum
_marginem_ducere (
    Tabula* t)
{
                    f32 n    = (f32)t->pixela;
                    f32 ora  = (f32)CHARTA_ORA * t->gradus;
                    s32 g;
    PampinusChartaMores m = pampinus_chartae_mores();

    per (g = ZEPHYRUM; g < III; g++)
    {
        f32 a = ora + (n - ora * 2.0f) * (g == ZEPHYRUM ? 0.022f : g
            == I ? 0.0275f : 0.0315f);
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
    si (t->pampinus)
    {
        m.scala = t->gradus;
        pampinus_oram_ducere(t->charta, t->pampinus, &t->limbus, &m);
    }
}

Imago
charta_fenestram_facere (
                      Piscina*  piscina,
     constans ChartaConsilium*  consilium,
       constans ChartaNotitia*  notitia,
constans ChartaSilva* constans* silvae,
                           s32  px,
                           s32  py)
{
       Imago  nulla;
      Tabula* t;
    Ducendum* ducenda;
         f32* campi[II];
         f32  ora;
         f32  intra;
         s32  summa;
         s32  n;
         s32  k;

    memset(&nulla, ZEPHYRUM, magnitudo(nulla));
    si (!piscina || !consilium || !silvae)
    {
        redde nulla;
    }
    summa = consilium->ducendorum;
    per (k = ZEPHYRUM; k < (s32)CHARTA_VICINIA; k++)
    {
        summa += silvae[k] ? silvae[k]->numerus : ZEPHYRUM;
    }
    t        = (Tabula*)piscina_allocare(piscina, magnitudo(Tabula));
    ducenda  = (Ducendum*)piscina_allocare(piscina,
        (memoriae_index)(summa + I) * magnitudo(Ducendum));
    si (!t || !ducenda)
    {
        redde nulla;
    }
    *t          = *consilium;
    t->piscina  = piscina;
    t->notitia  = notitia ? notitia->quadrata : NIHIL;
    t->charta   = charta_creare(piscina, CHARTA_TESSERA, CHARTA_TESSERA,
        t->semen_chartae);
    si (!t->charta)
    {
        redde nulla;
    }
    charta_fenestram_ponere(t->charta, px, py, (i32)t->pixela,
        (i32)t->pixela);
    si (   !notitia || px % CHARTA_TESSERA || py % CHARTA_TESSERA
        || charta_tessera_nota(consilium, notitia, px / CHARTA_TESSERA,
               py / CHARTA_TESSERA))
    {
        si (!_campos_tesserae(t, px, py, campi))
        {
            redde nulla;
        }
        _mare_ducere(t, campi[ZEPHYRUM], campi[I]);
        _flumina_ducere(t);
        _vias_ducere(t);
        _ignota_tollere(t);
        _rupes_ducere(t);
        n = _ducenda_colligere(t, silvae, ducenda);
        qsort(ducenda, (memoriae_index)n, magnitudo(Ducendum),
            _ducenda_conferre);
        per (k = ZEPHYRUM; k < n; k++)
        {
            /* duo loci reticuli eandem arborem eligere possunt: semel
             * ducitur, et semper altior, ne tesserae discrepent */
            si (   k > ZEPHYRUM && ducenda[k].x == ducenda[k - I].x
                && ducenda[k].y == ducenda[k - I].y)
            {
                perge;
            }
            _signum_ducere(t, &ducenda[k]);
        }
        t->charta->vis = 1.0f;
        _opera_ducere(t);
    }
    _marginem_ducere(t);
    ora    = (f32)CHARTA_ORA * t->gradus;
    intra  = (f32)t->pixela - ora * 2.0f;
    charta_rosam(t->charta, ora + intra * 0.115f, ora + intra * 0.150f,
        intra * 0.052f);
    redde charta_imaginem_facere(t->charta, piscina);
}

Imago
charta_tesseram_facere (
                      Piscina*  piscina,
     constans ChartaConsilium*  consilium,
       constans ChartaNotitia*  notitia,
constans ChartaSilva* constans* silvae,
                           s32  tx,
                           s32  ty)
{
    redde charta_fenestram_facere(piscina, consilium, notitia, silvae,
        tx * CHARTA_TESSERA, ty * CHARTA_TESSERA);
}
