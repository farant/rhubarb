/* viae.c - rete viarum insulae novae (orbis_viae.h): fines ex insula
 * ipsa quaerere, vias computare, super chartam pingere
 *
 * Usus: viae [-charta VIA -imago VIA] [-gradus G] [-px P -py P]
 *            [-semen N] [-castella 0|1] [-lineae 0|1]
 *
 *   -charta    imago insulae (tools/charta.c) super quam viae ducuntur;
 *              -imago exitus eius
 *   -gradus    ut in charta (ordinarie I: tota in 3072 pixelis)
 *   -px -py    angulus imaginis in charta tota, si pars sola est
 *   -castella  0: castella non quaeruntur (celerius)
 *   -lineae    I: transitus et puncta viarum in unitatibus, et quam alte quaeque
 *              fodiatur
 *
 * Oppida nondum in mundo stant: primum locus electus est, tria cetera
 * ex tabula oppidum_situs proposita. Cetera (portus, fodinae, pascua,
 * lacus crateris, castella) ex terra inveniuntur.
 *
 * SUMMA in ultimo versu omnia puncta complectitur: eadem in omni
 * machina esse debet. Codex exitus: 0 bene; 1 fractum; 2 usus.
 * Aedificatio in Windows: ./tools/windows/instrumentum_struere.sh viae */
#include "postulata_posix.h"
#include "latina.h"
#include "ambulator_mundi.h"
#include "ambulator_sedes.h"
#include "ambulator_silva.h"
#include "ambulator_viae.h"
#include "ambulator_viae_opera.h"
#include "imago.h"
#include "imago_png.h"
#include "orbis.h"
#include "orbis_terrenum.h"
#include "orbis_viae.h"
#include "piscina.h"
#include "terrenum.h"
#include "terrenum_petra.h"
#include "terrenum_tofi_solum.h"
#include "terrenum_tofus.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MARGO_MARIS     0.085f       /* tools/charta.c */
#define CHARTA_LATUS    3072

nomen structura {
    constans character* charta;
    constans character* imago;
                   s32  gradus;
                   s32  px;
                   s32  py;
                   s32  semen;
                   s32  castella;
                   s32  lineae;
} Optiones;

hic_manens constans character* constans TITULI[AMBULATOR_FINIUM_GENERA] =
    {
    "oppidum", "portus", "fodina", "pascua", "crater", "castellum",
    "semita_oppidi"
};

nomen structura {
                        Piscina* piscina;
                       Optiones  o;
  constans AmbulatorMundusDatum* datum;
                    OrbisMundus  mundus;
                  TerrenumRegio  regio;
                  OrbisTerrenum* orbis;
                 TerrenumPetrae  petrae;
                  TerrenumTofus  tofus;
                     OrbisClima  clima;
                 AmbulatorSedes  sedes;
                  AmbulatorViae  v;
} Opus;

interior vacuum
_horam (
    constans character* quid,
               clock_t* ante)
{
    clock_t nunc = clock();

    fprintf(stderr, "viae: %s %ld ms\n", quid, (longus)((f64)(nunc
        - *ante) * 1000.0 / (f64)CLOCKS_PER_SEC));
    *ante = nunc;
}

/* ut tools/charta.c: insula eadem quam ambulator facit */
interior b32
_insulam_parare (
    Opus* t)
{
      constans character* vitium = NIHIL;
                     s32  latus;
                     s32  semen;
     AmbulatorSedesMores  mores;

    t->datum = ambulator_mundus_datum(ambulator_mundus_petitus(I));
    latus = t->datum->latus;
    semen = t->o.semen > ZEPHYRUM ? t->o.semen : t->datum->semen;
    t->mundus = orbis_mundus(semen);
    t->mundus.formula.insulae_latus = latus;
    t->regio = ambulator_regio((i32)semen, TERRENUM_PLAGA_PINETUM);
    t->orbis  = orbis_terrenum_insulam_parare(t->piscina, &t->mundus,
        latus + latus / XVI * II, &t->regio, &vitium);
    si (!t->orbis)
    {
        fprintf(stderr, "viae: %s\n", vitium ? vitium : "orbis deest");
        redde FALSUM;
    }
    t->regio.calor = (f32)t->datum->calor * 0.01f;
    si (t->datum->calor > ZEPHYRUM)
    {
        orbis_terrenum_clima_dare(t->orbis, &t->mundus, t->regio.calor,
            &t->clima, &t->regio);
    }
    t->petrae           = terrenum_petrae_ordinariae((i32)semen);
    t->petrae.schistus  = 1.0f;
    t->tofus            = terrenum_tofus_ordinarius((i32)semen);
    (vacuum)orbis_terrenum_saxa_dare(t->orbis, &t->petrae, &t->tofus,
        &t->regio);
    terrenum_petrae_regioni_dare(&t->petrae, &t->regio);
    t->tofus.pars = 1.0f;
    terrenum_tofi_regioni_dare(&t->tofus, &t->regio);
    mores = ambulator_sedes_mores_ordinarii(semen, latus);
    (vacuum)ambulator_sedes_parare(&t->sedes, t->piscina, t->orbis,
        &mores, &t->regio);
    redde VERUM;
}


/* ==================================================
 * Tabula
 * ================================================== */

interior vacuum
_enumerare (
    constans Opus* t)
{
    constans OrbisViae* v = t->v.viae;
    hic_manens constans character* constans GENERA[ORBIS_VIARUM_GENERA]
        = { "semita", "callis", "via", "strata" };
    f64 longitudo[ORBIS_VIARUM_GENERA];
    f64 mollis[ORBIS_VIARUM_GENERA];
    f64 cava      = 0.0;
    f64 ardua[ORBIS_VIARUM_GENERA];
    s32 vada   = ZEPHYRUM;
    i32 summa  = 2166136261U;
    s32 k;
    s32 j;

    per (k = ZEPHYRUM; k < ORBIS_VIARUM_GENERA; k++)
    {
        longitudo[k]  = 0.0;
        mollis[k]     = 0.0;
        ardua[k]      = 0.0;
    }
    per (k = ZEPHYRUM; k < t->v.finium; k++)
    {
        printf("finis %2d %-14s %6d %6d pondus %d\n", k,
            TITULI[t->v.genera[k]], t->v.fines[k].x, t->v.fines[k].z,
            t->v.fines[k].pondus);
    }
    per (k = ZEPHYRUM; k < v->viarum; k++)
    {
        constans OrbisVia* w = &v->viae[k];

        per (j = ZEPHYRUM; j + I < w->numerus; j++)
        {
            constans OrbisViaePunctum* a = &v->puncta[w->primum + j];
            constans OrbisViaePunctum* b = a + I;
            f64 d_x = (f64)(b->x - a->x) / 64.0;
            f64 d_z = (f64)(b->z - a->z) / 64.0;
            f64 l = sqrt(d_x * d_x + d_z * d_z);
            f64 h = fabs((f64)(b->y - a->y)) / 64.0;
            s32 n    = ambulator_viae_punctum(&t->v, (f32)a->x / 64.0f,
                (f32)a->z
                / 64.0f);

            longitudo[w->genus] += l;
            si (l > 0.0 && h / l > 0.25 && t->v.aqua[n] == ZEPHYRUM)
            {
                ardua[w->genus] += l;
            }
            si (t->v.genus[n] == ORBIS_TERRA_MOLLIS)
            {
                mollis[w->genus] += l;
                si (orbis_viarum_clivus(&t->v.terra, n) > 700)
                {
                    cava += l;
                }
            }
        }
    }
    per (k = ZEPHYRUM; k < v->punctorum; k++)
    {
        summa = (summa ^ (i32)v->puncta[k].x) * 16777619U;
        summa = (summa ^ (i32)v->puncta[k].z) * 16777619U;
        summa = (summa ^ (i32)v->puncta[k].y) * 16777619U;
    }
    per (k = ORBIS_VIARUM_GENERA - I; k >= ZEPHYRUM; k--)
    {
        printf("%-7s %7.0f unitates, in tofo %6.0f, clivus > 25/100:"
            " %5.0f\n", GENERA[k], longitudo[k], mollis[k], ardua[k]);
    }
    per (k = ZEPHYRUM; k < v->transituum; k++)
    {
        vada += v->transitus[k].genus == ORBIS_TRANSITUS_VADUM;
        si (v->transitus[k].genus == ORBIS_TRANSITUS_PONS)
        {
            printf("pons %6d %6d latitudo %4.1f usus %d\n",
                v->transitus[k].x / LXIV, v->transitus[k].z / LXIV,
                (f64)v->transitus[k].latitudo / 64.0,
                v->transitus[k].usus);
        }
    }
    printf("via cava per tofum arduum %.0f unitates\n", cava);
    printf("viae %d, bivia %d, vada %d, pontes %d, nexus %d, relicti %d,"
        " disiuncti %d\n", v->viarum, v->biviorum, vada, v->transituum
        - vada, v->nexuum, v->relicti, v->disiuncti);
    printf("puncta %d summa %08x\n", v->punctorum, summa);
}


/* ==================================================
 * Super chartam
 * ================================================== */

nomen structura {
      Imago  imago;
         i8* tegmen;       /* stratum unum, 0 .. 255 */
        f32  scala;
        f32  x0;
        f32  z0;
} Tabula;

nomen structura {
    f32 semi;             /* pixela ad gradum I */
    f32 plenum;           /* 0: linea continua */
    f32 vacuum_post;
} Stilus;

/* segmentum: tegmen maximum; @via: longitudo iam ducta */
interior vacuum
_segmentum (
             Tabula* m,
    constans Stilus* s,
                f32  semi,
                f32  x0,
                f32  y0,
                f32  x1,
                f32  y1,
                f32  via)
{
    f32 l    = (f32)sqrt((f64)((x1 - x0) * (x1 - x0) + (y1 - y0) * (y1
        - y0)));
    s32 i0 = (s32)floor((f64)((x0 < x1 ? x0 : x1) - semi - 1.0f));
    s32 i1 = (s32)ceil((f64)((x0 > x1 ? x0 : x1) + semi + 1.0f));
    s32 j0 = (s32)floor((f64)((y0 < y1 ? y0 : y1) - semi - 1.0f));
    s32 j1 = (s32)ceil((f64)((y0 > y1 ? y0 : y1) + semi + 1.0f));
    s32 i;
    s32 j;

    si (l < 0.001f)
    {
        redde;
    }
    i0 = i0 < ZEPHYRUM ? ZEPHYRUM : i0;
    j0 = j0 < ZEPHYRUM ? ZEPHYRUM : j0;
    i1 = i1 >= (s32)m->imago.latitudo ? (s32)m->imago.latitudo - I : i1;
    j1 = j1 >= (s32)m->imago.altitudo ? (s32)m->imago.altitudo - I : j1;
    per (j = j0; j <= j1; j++)
    {
        per (i = i0; i <= i1; i++)
        {
            f32  u = (f32)i + 0.5f - x0;
            f32  v = (f32)j + 0.5f - y0;
            f32  p = (u * (x1 - x0) + v * (y1 - y0)) / (l * l);
            f32  d;
            f32  c;
             i8* q   = &m->tegmen[(memoriae_index)j * m->imago.latitudo
                 + (memoriae_index)i];

            p = p < 0.0f ? 0.0f : p > 1.0f ? 1.0f : p;
            u -= p * (x1 - x0);
            v -= p * (y1 - y0);
            d = (f32)sqrt((f64)(u * u + v * v));
            c = semi + 0.5f - d;
            si (s->plenum > 0.0f)
            {
                f32 w = (f32)fmod((f64)(via + p * l), (f64)(s->plenum
                    + s->vacuum_post));
                f32 e = s->plenum + 0.5f - w;

                c = e < c ? e : c;
            }
            c = c < 0.0f ? 0.0f : c > 1.0f ? 1.0f : c;
            si ((f32)*q < c * 255.0f)
            {
                *q = (i8)(c * 255.0f);
            }
        }
    }
}

/* tegmen colore in imaginem ferre et vacare */
interior vacuum
_colorare (
    Tabula* m,
       s32  r,
       s32  g,
       s32  b,
       f32  vis)
{
    memoriae_index n = (memoriae_index)m->imago.latitudo
        * m->imago.altitudo;
    memoriae_index k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        si (m->tegmen[k])
        {
            f32  a = (f32)m->tegmen[k] / 255.0f * vis;
             i8* p = m->imago.pixela + k * IV;

            p[ZEPHYRUM]  = (i8)((f32)p[ZEPHYRUM] * (1.0f - a) + (f32)r
                * a);
            p[I]          = (i8)((f32)p[I] * (1.0f - a) + (f32)g * a);
            p[II]         = (i8)((f32)p[II] * (1.0f - a) + (f32)b * a);
            m->tegmen[k]  = ZEPHYRUM;
        }
    }
}

interior vacuum
_genus_ducere (
      constans Opus* t,
             Tabula* m,
                i32  genus,
    constans Stilus* s,
                f32  additum)
{
    constans OrbisViae* v = t->v.viae;
                   s32  k;
                   s32  j;

    per (k = ZEPHYRUM; k < v->viarum; k++)
    {
        constans OrbisVia* w    = &v->viae[k];
                      f32  via  = 0.0f;

        si (w->genus != genus)
        {
            perge;
        }
        per (j = ZEPHYRUM; j + I < w->numerus; j++)
        {
            constans OrbisViaePunctum* a = &v->puncta[w->primum + j];
            f32 x0 = ((f32)a->x / 64.0f - m->x0) * m->scala;
            f32 y0 = ((f32)a->z / 64.0f - m->z0) * m->scala;
            f32 x1 = ((f32)a[I].x / 64.0f - m->x0) * m->scala;
            f32 y1 = ((f32)a[I].z / 64.0f - m->z0) * m->scala;

            _segmentum(m, s, s->semi + additum, x0, y0, x1, y1, via);
            via += (f32)sqrt((f64)((x1 - x0) * (x1 - x0) + (y1 - y0)
                * (y1 - y0)));
        }
    }
}

interior vacuum
_punctum_ducere (
    Tabula* m,
       s32  x,
       s32  z,
       f32  semi)
{
    Stilus s;
       f32 a = ((f32)x / 64.0f - m->x0) * m->scala;
       f32 b = ((f32)z / 64.0f - m->z0) * m->scala;

    memset(&s, ZEPHYRUM, magnitudo(s));
    _segmentum(m, &s, semi, a - 0.01f, b, a + 0.01f, b, 0.0f);
}

interior vacuum
_lineas_imprimere (
    constans AmbulatorViae* a)
{
    s32 k;
    s32 j;

    per (k = ZEPHYRUM; k < a->viae->viarum; k++)
    {
        constans OrbisVia* w       = &a->viae->viae[k];
                      f32  fossum  = 0.0f;
                      f32  agger   = 0.0f;
                      f32  clivus  = 0.0f;

        (vacuum)terrenum_vias_mensurare(a->solum, k, &fossum, &agger,
            &clivus);
        printf("linea %d genus %u usus %d fossa %.2f agger %.2f"
            " clivus %.2f\n",
            k, w->genus, w->usus, (f64)fossum, (f64)agger, (f64)clivus);
        per (j = ZEPHYRUM; j < w->numerus; j++)
        {
            constans OrbisViaePunctum* p =
                &a->viae->puncta[w->primum + j];

            printf("  %.1f %.1f %.1f\n", (f64)p->x / 64.0,
                (f64)p->z / 64.0, (f64)p->y / 64.0);
        }
    }
}

/* sectio soli et aquae secundum viam circa transitum quemque: s, solum,
 * aqua (ab eo ubi via transitum ponit) */
interior vacuum
_transitus_imprimere (
    constans Opus* t)
{
                constans OrbisViae* v = t->v.viae;
                               s32  k;
                               s32  j;
                               s32  i;
                               s32  n;
    constans TerrenumViaeTransitus* u = terrenum_vias_transitus(
        t->v.solum, &n);

    per (k = ZEPHYRUM; k < n; k++)
    {
        printf("opus %d %s via %d genus %u: %.0f %.0f %.1f ad %.0f %.0f"
            " %.1f, aqua %.1f imum %.1f madida %.0f gyrus %.0f\n", k,
            u[k].genus == ORBIS_TRANSITUS_PONS ? "PONS" : "vadum",
            u[k].via, u[k].via_genus, (f64)u[k].x0, (f64)u[k].z0,
            (f64)u[k].y0, (f64)u[k].x1, (f64)u[k].z1, (f64)u[k].y1,
            (f64)u[k].aqua, (f64)u[k].imum, (f64)u[k].madida,
            atan2((f64)(u[k].x1 - u[k].x0), (f64)(u[k].z0 - u[k].z1))
                * 57.29578);
    }

    per (k = ZEPHYRUM; k < v->viarum; k++)
    {
        constans OrbisVia* w = &v->viae[k];

        per (j = ZEPHYRUM; j < w->numerus; j++)
        {
            constans OrbisViaePunctum* p = &v->puncta[w->primum + j];

            per (n = ZEPHYRUM; n < v->transituum; n++)
            {
                s32 d_x = v->transitus[n].x - p->x;
                s32 d_z = v->transitus[n].z - p->z;

                /* linea lenita est: punctum proximum, non idem */
                si (   d_x * d_x + d_z * d_z < IV * IV
                        * ORBIS_VIARUM_UNITAS * ORBIS_VIARUM_UNITAS)
                {
                    frange;
                }
            }
            si (n >= v->transituum)
            {
                perge;
            }
            printf("transitus %d via %d genus %u %s lat %.1f"
                " (%.1f %.1f)\n", n, k, w->genus,
                v->transitus[n].genus == ORBIS_TRANSITUS_PONS ? "PONS"
                : "vadum", (f64)v->transitus[n].latitudo / 64.0,
                (f64)p->x / 64.0, (f64)p->z / 64.0);
            per (i = j - V; i < j + V; i++)
            {
                constans OrbisViaePunctum* a;
                                      s32  q;

                si (i < ZEPHYRUM || i + I >= w->numerus)
                {
                    perge;
                }
                a = &v->puncta[w->primum + i];
                per (q = ZEPHYRUM; q < IV; q++)
                {
                    f32 x = ((f32)a->x + (f32)(a[I].x - a->x)
                        * (f32)q * 0.25f) / 64.0f;
                    f32 z = ((f32)a->z + (f32)(a[I].z - a->z)
                        * (f32)q * 0.25f) / 64.0f;
                    f32 h = terrenum_altitudo_nuda(&t->regio, x, z);
                    f32 u = terrenum_aqua_loci(&t->regio, x, z);

                    printf(" %.1f%s", (f64)h, u > h ? "~" : "");
                    si (i == j && q == ZEPHYRUM)
                    {
                        printf("[%.1f]", (f64)u);
                    }
                }
            }
            printf("\n");
        }
    }
}

interior b32
_pingere (
    Opus* t)
{
    constans OrbisAqua* a = t->orbis->aqua;
    constans OrbisViae* v = t->v.viae;
          ImagoFructus  lecta;
                Tabula  m;
                Stilus  s;
                   f32  latus;
                   f32  u;
                   s32  x0 = a->latus;
                   s32  x1 = ZEPHYRUM;
                   s32  z0 = a->latus;
                   s32  z1 = ZEPHYRUM;
                   s32  k;

    per (k = ZEPHYRUM; k < a->latus * a->latus; k++)
    {
        si (a->lacus[k] != ORBIS_MARE)
        {
            s32 c_x = k % a->latus;
            s32 c_z = k / a->latus;

            x0 = c_x < x0 ? c_x : x0;
            x1 = c_x > x1 ? c_x : x1;
            z0 = c_z < z0 ? c_z : z0;
            z1 = c_z > z1 ? c_z : z1;
        }
    }
    lecta = imago_caricare_ex_file(t->o.charta, t->piscina);
    si (!lecta.successus)
    {
        fprintf(stderr, "viae: %s legi non potest\n", t->o.charta);
        redde FALSUM;
    }
    m.imago  = lecta.imago;
    latus    = (f32)((x1 - x0 > z1 - z0 ? x1 - x0 : z1 - z0) + I)
        * (f32)ORBIS_CELLA / (1.0f - 2.0f * MARGO_MARIS);
    m.scala  = (f32)(CHARTA_LATUS * t->o.gradus) / latus;
    m.x0     = ((f32)(x0 + x1 + I) * 0.5f + (f32)a->x0)
        * (f32)ORBIS_CELLA - latus * 0.5f + (f32)t->o.px / m.scala;
    m.z0     = ((f32)(z0 + z1 + I) * 0.5f + (f32)a->z0)
        * (f32)ORBIS_CELLA - latus * 0.5f + (f32)t->o.py / m.scala;
    m.tegmen = (i8*)piscina_allocare(t->piscina,
        (memoriae_index)m.imago.latitudo * m.imago.altitudo);
    si (!m.tegmen)
    {
        redde FALSUM;
    }
    memset(m.tegmen, ZEPHYRUM, (memoriae_index)m.imago.latitudo
        * m.imago.altitudo);
    u = (f32)(t->o.gradus + I) * 0.5f;

    /* papyrus sub viis: signa chartae non confunduntur */
    s.plenum       = 0.0f;
    s.vacuum_post  = 0.0f;
    s.semi         = 3.0f * u;
    _genus_ducere(t, &m, ORBIS_VIA_SEMITA, &s, 0.0f);
    _genus_ducere(t, &m, ORBIS_VIA_CALLIS, &s, 1.0f * u);
    _genus_ducere(t, &m, ORBIS_VIA_COMMUNIS, &s, 2.5f * u);
    _genus_ducere(t, &m, ORBIS_VIA_STRATA, &s, 4.5f * u);
    _colorare(&m, 240, 226, 190, 0.85f);

    s.semi         = 1.5f * u;
    s.plenum       = 3.0f * u;
    s.vacuum_post  = 6.0f * u;
    _genus_ducere(t, &m, ORBIS_VIA_SEMITA, &s, 0.0f);
    s.semi         = 1.9f * u;
    s.plenum       = 13.0f * u;
    s.vacuum_post  = 7.0f * u;
    _genus_ducere(t, &m, ORBIS_VIA_CALLIS, &s, 0.0f);
    s.semi    = 2.6f * u;
    s.plenum  = 0.0f;
    _genus_ducere(t, &m, ORBIS_VIA_COMMUNIS, &s, 0.0f);
    s.semi         = 5.2f * u;
    _genus_ducere(t, &m, ORBIS_VIA_STRATA, &s, 0.0f);
    _colorare(&m, 128, 44, 22, 1.0f);
    s.semi = 2.4f * u;
    _genus_ducere(t, &m, ORBIS_VIA_STRATA, &s, 0.0f);
    _colorare(&m, 236, 178, 96, 1.0f);

    per (k = ZEPHYRUM; k < v->transituum; k++)
    {
        si (v->transitus[k].genus == ORBIS_TRANSITUS_PONS)
        {
            _punctum_ducere(&m, v->transitus[k].x, v->transitus[k].z,
                9.0f * u);
        }
    }
    _colorare(&m, 30, 30, 30, 1.0f);
    per (k = ZEPHYRUM; k < v->transituum; k++)
    {
        si (v->transitus[k].genus == ORBIS_TRANSITUS_PONS)
        {
            _punctum_ducere(&m, v->transitus[k].x, v->transitus[k].z,
                6.5f * u);
        }
    }
    _colorare(&m, 255, 255, 255, 1.0f);
    per (k = ZEPHYRUM; k < v->transituum; k++)
    {
        si (v->transitus[k].genus == ORBIS_TRANSITUS_VADUM)
        {
            _punctum_ducere(&m, v->transitus[k].x, v->transitus[k].z,
                4.0f * u);
        }
    }
    _colorare(&m, 40, 100, 150, 1.0f);
    per (k = ZEPHYRUM; k < t->v.finium; k++)
    {
        printf("signum %s %d %.0f %.0f\n", TITULI[t->v.genera[k]], k,
            (f64)(((f32)t->v.fines[k].x - m.x0) * m.scala),
            (f64)(((f32)t->v.fines[k].z - m.z0) * m.scala));
    }
    redde imago_png_scribere_rgb(&m.imago, t->o.imago,
        t->piscina).successus;
}

interior b32
_optiones_legere (
      integer   argc,
    character** argv,
     Optiones*  o)
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->gradus    = I;
    o->castella  = I;
    per (k = I; k + I < argc; k += II)
    {
        constans character* q = argv[k];
                       s32  n = (s32)atoi(argv[k + I]);

        si (strcmp(q, "-charta") == ZEPHYRUM)
        {
            o->charta = argv[k + I];
        }
        alioquin si (strcmp(q, "-imago") == ZEPHYRUM)
        {
            o->imago = argv[k + I];
        }
        alioquin si (strcmp(q, "-gradus") == ZEPHYRUM)
        {
            o->gradus = n;
        }
        alioquin si (strcmp(q, "-px") == ZEPHYRUM)
        {
            o->px = n;
        }
        alioquin si (strcmp(q, "-py") == ZEPHYRUM)
        {
            o->py = n;
        }
        alioquin si (strcmp(q, "-semen") == ZEPHYRUM)
        {
            o->semen = n;
        }
        alioquin si (strcmp(q, "-lineae") == ZEPHYRUM)
        {
            o->lineae = n;
        }
        alioquin si (strcmp(q, "-castella") == ZEPHYRUM)
        {
            o->castella = n;
        }
        alioquin
        {
            redde FALSUM;
        }
    }
    redde k == argc && o->gradus >= I && !o->charta == !o->imago;
}

/* ubi miliaria stent: numerus lapidis ex ordine non patet, sed locus */
interior vacuum
_opera_imprimere (
    constans Opus* t)
{
    AmbulatorViaeOpera* o = (AmbulatorViaeOpera*)piscina_allocare(
        t->piscina, magnitudo(*o));
                   i32 k;

    si (   !o || !ambulator_viae_opera_parare(o, t->piscina, &t->v,
        &t->regio, NIHIL))
    {
        imprimere("opera viarum desunt\n");
        redde;
    }
    imprimere("opera: pontes %u, vada %u, miliaria %u\n", o->pontium,
        o->vadorum, o->miliariorum);
    per (k = o->pontium + o->vadorum; k < o->operum; k++)
    {
        imprimere("miliarium %.0f %.0f\n", (f64)o->opera[k].x,
            (f64)o->opera[k].z);
    }
}

integer
principale (
      integer   argc,
    character** argv)
{
    hic_manens Opus t;
            clock_t hora = clock();

    si (!_optiones_legere(argc, argv, &t.o))
    {
        fprintf(stderr, "usus: viae [-charta VIA -imago VIA]"
            " [-gradus G] [-px P -py P] [-semen N] [-castella 0|1]"
            " [-lineae 0|1]\n");
        redde II;
    }
    t.piscina = piscina_generare_dynamicum("viae",
        (memoriae_index)64 * MXXIV * MXXIV);
    si (!t.piscina || !_insulam_parare(&t))
    {
        redde I;
    }
    _horam("insula", &hora);
    si (!ambulator_vias_parare(&t.v, t.piscina, t.orbis, &t.regio,
        t.datum->latus, t.o.castella != ZEPHYRUM, NIHIL))
    {
        fprintf(stderr, "viae: rete computari non potest\n");
        redde I;
    }
    _horam("viae", &hora);
    si (!ambulator_vias_regioni_dare(&t.v, &t.regio))
    {
        redde I;
    }
    _horam("solum", &hora);
    _enumerare(&t);
    si (t.o.lineae)
    {
        _lineas_imprimere(&t.v);
        _transitus_imprimere(&t);
        _opera_imprimere(&t);
    }
    si (t.o.charta && !_pingere(&t))
    {
        redde I;
    }
    piscina_destruere(t.piscina);
    redde ZEPHYRUM;
}
