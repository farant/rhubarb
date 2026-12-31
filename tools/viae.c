/* viae.c - rete viarum insulae novae (orbis_viae.h): fines ex insula
 * ipsa quaerere, vias computare, super chartam pingere
 *
 * Usus: viae [-charta VIA -imago VIA] [-gradus G] [-px P -py P]
 *            [-semen N] [-castella 0|1]
 *
 *   -charta    imago insulae (tools/charta.c) super quam viae ducuntur;
 *              -imago exitus eius
 *   -gradus    ut in charta (ordinarie I: tota in 3072 pixelis)
 *   -px -py    angulus imaginis in charta tota, si pars sola est
 *   -castella  0: castella non quaeruntur (celerius)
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
#include "castella_situs.h"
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

#define PASSUS          VIII
#define MARGO_MARIS     0.085f       /* tools/charta.c */
#define CHARTA_LATUS    3072
#define OPPIDORUM       IV

nomen structura {
    constans character* charta;
    constans character* imago;
                   s32  gradus;
                   s32  px;
                   s32  py;
                   s32  semen;
                   s32  castella;
} Optiones;

enumeratio {
    FINIS_OPPIDUM = 0,
    FINIS_PORTUS,
    FINIS_FODINA,
    FINIS_PASCUA,
    FINIS_CRATER,
    FINIS_CASTELLUM,
    FINIS_SACELLUM,
    FINIUM_GENERA
};

hic_manens constans character* constans TITULI[FINIUM_GENERA] = {
    "oppidum", "portus", "fodina", "pascua", "crater", "castellum",
    "semita_oppidi"
};

nomen structura {
    s32 x;
    s32 z;
    s32 d_x;           /* quo descendit, partes ex 1024 */
    s32 d_z;
    s32 pondus;
} Oppidulum;

/* I: locus a Frano electus; ceteri ex oppidum_situs (loca VI, XIII,
 * IV tabulae) */
hic_manens constans Oppidulum OPPIDA[OPPIDORUM] = {
    {  292,  1436, -1024,     0, 100 },
    { 2364,  2636,   392,   946,  60 },
    {  948, -1796,   724,  -724,  45 },
    { 1072, -2488,   724,  -724,  45 }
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
               OrbisViarumTerra  terra;
                            s32* altitudo;
                            s32* aqua;
                             i8* genus;
               OrbisViarumFinis  fines[ORBIS_VIARUM_FINES];
                            s32  genera[ORBIS_VIARUM_FINES];
                            s32  finium;
                      OrbisViae* viae;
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
 * Craticula
 * ================================================== */

interior s32
_punctum (
    constans Opus* t,
              f32  x,
              f32  z)
{
    s32 a = (s32)floor((f64)(x - (f32)t->terra.x0) / PASSUS + 0.5);
    s32 b = (s32)floor((f64)(z - (f32)t->terra.z0) / PASSUS + 0.5);

    redde a < ZEPHYRUM || b < ZEPHYRUM || a >= t->terra.latus || b
        >= t->terra.latus ? -I : b * t->terra.latus + a;
}

/* flumina ut catenae sine hiatu: gradus obliquus angulum quoque tenet */
interior vacuum
_flumina_ponere (
    Opus* t)
{
    constans OrbisFlumina* f = t->orbis->flumina;
                      s32  k;
                      s32  j;

    per (k = ZEPHYRUM; f && k < f->cursuum; k++)
    {
        constans OrbisFluminisPunctum* q =
            &f->puncta[f->cursus[k].primum];
        s32 prior = -I;

        per (j = ZEPHYRUM; j < f->cursus[k].numerus * IV - III; j++)
        {
            s32 a                             = j / IV;
            f32 pars                          = (f32)(j % IV) * 0.25f;
            constans OrbisFluminisPunctum* u  = &q[a];
            constans OrbisFluminisPunctum* v  = pars > 0.0f ? u + I : u;
            f32 x       = ((f32)u->x + (f32)(v->x - u->x) * pars)
                / (f32)ORBIS_FLUMINIS_UNITAS;
            f32 z       = ((f32)u->z + (f32)(v->z - u->z) * pars)
                / (f32)ORBIS_FLUMINIS_UNITAS;
            s32 lata    = (s32)((f32)u->latitudo / (f32)FIXUS_UNUM
                * (f32)ORBIS_VIARUM_UNITAS);
            s32 n       = _punctum(t, x, z);
            s32 m;

            lata = lata < I ? I : lata;
            si (n < ZEPHYRUM)
            {
                perge;
            }
            si (t->aqua[n] >= ZEPHYRUM && t->aqua[n] < lata)
            {
                t->aqua[n] = lata;
            }
            m = prior >= ZEPHYRUM ? prior / t->terra.latus
                * t->terra.latus + n % t->terra.latus : n;
            si (t->aqua[m] >= ZEPHYRUM && t->aqua[m] < lata)
            {
                t->aqua[m] = lata;
            }
            prior = n;
        }
    }
}

interior b32
_craticulam_struere (
    Opus* t)
{
    s32 latus = t->orbis->aqua->latus * ORBIS_CELLA / PASSUS;
    s32 n;
    s32 k;

    latus = latus > ORBIS_VIARUM_LATUS_MAXIMUM
        ? ORBIS_VIARUM_LATUS_MAXIMUM : latus;
    n             = latus * latus;
    t->altitudo   = (s32*)piscina_allocare(t->piscina,
        (memoriae_index)n * magnitudo(s32));
    t->aqua       = (s32*)piscina_allocare(t->piscina,
        (memoriae_index)n * magnitudo(s32));
    t->genus      = (i8*)piscina_allocare(t->piscina,
        (memoriae_index)n);
    si (!t->altitudo || !t->aqua || !t->genus)
    {
        redde FALSUM;
    }
    t->terra.x0        = t->orbis->aqua->x0 * ORBIS_CELLA;
    t->terra.z0        = t->orbis->aqua->z0 * ORBIS_CELLA;
    t->terra.latus     = latus;
    t->terra.passus    = PASSUS;
    t->terra.altitudo  = t->altitudo;
    t->terra.aqua      = t->aqua;
    t->terra.genus     = t->genus;
    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 x    = (f32)(t->terra.x0 + k % latus * PASSUS);
        f32 z    = (f32)(t->terra.z0 + k / latus * PASSUS);
        s32 c_x  = k % latus * PASSUS / ORBIS_CELLA;
        s32 c_z  = k / latus * PASSUS / ORBIS_CELLA;
        s32 c    = c_z * t->orbis->aqua->latus + c_x;
        f32 h;
        f32 w;

        t->genus[k]  = ORBIS_TERRA_COMMUNIS;
        t->aqua[k]   = ZEPHYRUM;
        si (t->orbis->aqua->lacus[c] == ORBIS_MARE)
        {
            /* mare apertum: solum non legitur */
            t->altitudo[k]  = ZEPHYRUM;
            t->aqua[k]      = ORBIS_VIARUM_MARE;
            perge;
        }
        h = terrenum_altitudo_nuda(&t->regio, x, z);
        w = orbis_aquae_planae_in(t->orbis->libra, x, z);
        t->altitudo[k] = (s32)floor((f64)h * ORBIS_VIARUM_UNITAS + 0.5);
        si (w > h + 0.1f || h < 0.2f)
        {
            t->aqua[k] = ORBIS_VIARUM_MARE;
        }
        alioquin si (   t->orbis->solum && (t->orbis->solum->plaga[c]
                     == ORBIS_PLAGA_PALUS || t->orbis->solum->plaga[c]
                     == ORBIS_PLAGA_LITUS))
        {
            t->genus[k] = ORBIS_TERRA_UDA;
        }
        alioquin si (orbis_insulae_tofus_in(t->orbis->insula, x, z)
                     > 0.0f)
        {
            t->genus[k] = ORBIS_TERRA_MOLLIS;
        }
    }
    _flumina_ponere(t);
    redde VERUM;
}


/* ==================================================
 * Fines
 * ================================================== */

interior vacuum
_finem_addere (
    Opus* t,
     s32  genus,
     f32  x,
     f32  z,
     s32  pondus)
{
    si (t->finium < ORBIS_VIARUM_FINES)
    {
        t->fines[t->finium].x       = (s32)floor((f64)x + 0.5);
        t->fines[t->finium].z       = (s32)floor((f64)z + 0.5);
        t->fines[t->finium].pondus  = pondus;
        t->genera[t->finium++]      = genus;
    }
}

/* punctum oppidi: @dextra trans clivum, @infra secundum eum */
interior vacuum
_in_oppido (
    constans Oppidulum* o,
                   s32  dextra,
                   s32  infra,
                   f32* x,
                   f32* z)
{
    *x = (f32)(o->x + (dextra * o->d_z + infra * o->d_x) / 1024);
    *z = (f32)(o->z + (-dextra * o->d_x + infra * o->d_z) / 1024);
}

/* portae ut in oppidum.c: via carraria in latere humiliore, semita in
 * altero; terra ipsa oppidi vetita */
interior vacuum
_oppida_ponere (
    Opus* t)
{
    s32 k;

    per (k = ZEPHYRUM; k < OPPIDORUM; k++)
    {
        constans Oppidulum* o = &OPPIDA[k];
                       f32  x;
                       f32  z;
                       f32  a;
                       f32  b;
                       s32  latus;
                       s32  i;
                       s32  j;

        _in_oppido(o, 90, 50, &x, &z);
        _in_oppido(o, -90, 50, &a, &b);
        latus = terrenum_altitudo_nuda(&t->regio, x, z)
            < terrenum_altitudo_nuda(&t->regio, a, b) ? I : -I;
        per (j = -12; j <= 100; j += IV)
        {
            per (i = -80; i <= 80; i += IV)
            {
                s32 n;

                _in_oppido(o, i, j, &x, &z);
                n = _punctum(t, x, z);
                si (n >= ZEPHYRUM)
                {
                    t->genus[n] = ORBIS_TERRA_VETITA;
                }
            }
        }
        _in_oppido(o, latus * 104, 92, &x, &z);
        _finem_addere(t, FINIS_OPPIDUM, x, z, o->pondus);
        _in_oppido(o, -latus * 96, 40, &x, &z);
        _finem_addere(t, FINIS_SACELLUM, x, z, ZEPHYRUM);
    }
}

/* ostium fluminis maioris insulae, quod sub oppido primo currit */
interior vacuum
_portum_ponere (
    Opus* t)
{
    constans OrbisInsulaPunctum* q = &t->orbis->insula->forma.flumen[V];

    _finem_addere(t, FINIS_PORTUS, (f32)q->x / ORBIS_INSULAE_MINUTA
        * ORBIS_CELLA, (f32)q->z / ORBIS_INSULAE_MINUTA * ORBIS_CELLA,
        XL);
}

interior f64
_spatium (
    f32 x,
    f32 z,
    s32 a,
    s32 b)
{
    f64 u = (f64)x - (f64)a;
    f64 v = (f64)z - (f64)b;

    redde sqrt(u * u + v * v);
}

/* locus oppido @o proximus qui @genus convenit, ab aliis finibus eiusdem
 * generis procul */
interior vacuum
_locum_quaerere (
    Opus* t,
     s32  oppidum,
     s32  genus,
     s32  pondus)
{
    f64 optimum  = 1.0e9;
    s32 locus    = -I;
    s32 k;
    s32 j;

    per (k = ZEPHYRUM; k < t->terra.latus * t->terra.latus; k++)
    {
        f32 x = (f32)(t->terra.x0 + k % t->terra.latus * PASSUS);
        f32 z = (f32)(t->terra.z0 + k / t->terra.latus * PASSUS);
        s32 h = t->altitudo[k] / ORBIS_VIARUM_UNITAS;
        s32 c = k / t->terra.latus * PASSUS / ORBIS_CELLA
            * t->orbis->aqua->latus + k % t->terra.latus * PASSUS
            / ORBIS_CELLA;
        f64 d;

        si (t->aqua[k] != ZEPHYRUM || t->genus[k] == ORBIS_TERRA_VETITA)
        {
            perge;
        }
        d = _spatium(x, z, OPPIDA[oppidum].x, OPPIDA[oppidum].z);
        si (d >= optimum || orbis_viarum_clivus(&t->terra, k) > 350)
        {
            perge;
        }
        si (genus == FINIS_FODINA)
        {
            f32 s = orbis_insulae_schistus_in(t->orbis->insula, x, z);

            /* vena in contactu graniti novi et schisti */
            si (   s < 0.0f || s > 24.0f || h < XL
                || t->orbis->insula->granum[c] < ORBIS_GRANI_GRANITUM
                - FIXUS_UNUM / V)
            {
                perge;
            }
        }
        alioquin si (   !t->orbis->solum || (t->orbis->solum->plaga[c]
                     != ORBIS_PLAGA_ALPINA
                     && !(t->orbis->solum->plaga[c]
                     == ORBIS_PLAGA_PRATUM && h > 150)))
        {
            perge;
        }
        per (j = ZEPHYRUM; j < t->finium; j++)
        {
            si (_spatium(x, z, t->fines[j].x, t->fines[j].z)
                < (t->genera[j] == genus ? 900.0 : 400.0))
            {
                frange;
            }
        }
        si (j == t->finium)
        {
            optimum  = d;
            locus    = k;
        }
    }
    si (locus >= ZEPHYRUM)
    {
        _finem_addere(t, genus, (f32)(t->terra.x0 + locus
            % t->terra.latus * PASSUS), (f32)(t->terra.z0 + locus
            / t->terra.latus * PASSUS), pondus);
    }
}

/* ora lacus crateris versus oppidum primum */
interior vacuum
_craterem_ponere (
    Opus* t)
{
    constans OrbisInsulaForma* f = &t->orbis->insula->forma;
    f32 x = (f32)f->ignifer.x / ORBIS_INSULAE_MINUTA * ORBIS_CELLA;
    f32 z = (f32)f->ignifer.z / ORBIS_INSULAE_MINUTA * ORBIS_CELLA;
    f32 r = (f32)f->crater / ORBIS_INSULAE_MINUTA * ORBIS_CELLA;
    f64 d = _spatium(x, z, OPPIDA[ZEPHYRUM].x, OPPIDA[ZEPHYRUM].z);

    si (d > 1.0)
    {
        x += (f32)(((f64)OPPIDA[ZEPHYRUM].x - (f64)x) / d) * r;
        z += (f32)(((f64)OPPIDA[ZEPHYRUM].z - (f64)z) / d) * r;
        _finem_addere(t, FINIS_CRATER, x, z, ZEPHYRUM);
    }
}

interior vacuum
_castella_ponere (
    Opus* t)
{
    s32 n = (s32)ceil((f64)(t->datum->latus * ORBIS_CELLA) * 0.5
        / (f64)CASTELLA_SITUS_CELLA);
    s32 j;
    s32 k;

    per (j = -n; j < n; j++)
    {
        per (k = -n; k < n; k++)
        {
            CastellaSitus situs;

            si (   terrenum_sedes_licet(&t->regio,
                (i32)TERRENUM_SEDES_CASTELLUM, k, j)
                && castella_situs_quaerere(&t->regio, NIHIL, k, j,
                &situs))
            {
                _finem_addere(t, FINIS_CASTELLUM, situs.x, situs.z,
                    ZEPHYRUM);
            }
        }
    }
}


/* ==================================================
 * Tabula
 * ================================================== */

interior vacuum
_enumerare (
    constans Opus* t)
{
    constans OrbisViae* v = t->viae;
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
    per (k = ZEPHYRUM; k < t->finium; k++)
    {
        printf("finis %2d %-14s %6d %6d pondus %d\n", k,
            TITULI[t->genera[k]], t->fines[k].x, t->fines[k].z,
            t->fines[k].pondus);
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
            s32 n    = _punctum(t, (f32)a->x / 64.0f, (f32)a->z
                / 64.0f);

            longitudo[w->genus] += l;
            si (l > 0.0 && h / l > 0.25 && t->aqua[n] == ZEPHYRUM)
            {
                ardua[w->genus] += l;
            }
            si (t->genus[n] == ORBIS_TERRA_MOLLIS)
            {
                mollis[w->genus] += l;
                si (orbis_viarum_clivus(&t->terra, n) > 700)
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
    constans OrbisViae* v = t->viae;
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

interior b32
_pingere (
    Opus* t)
{
    constans OrbisAqua* a = t->orbis->aqua;
    constans OrbisViae* v = t->viae;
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
    per (k = ZEPHYRUM; k < t->finium; k++)
    {
        printf("signum %s %d %.0f %.0f\n", TITULI[t->genera[k]], k,
            (f64)(((f32)t->fines[k].x - m.x0) * m.scala),
            (f64)(((f32)t->fines[k].z - m.z0) * m.scala));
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

integer
principale (
      integer   argc,
    character** argv)
{
    hic_manens Opus t;
   OrbisViarumMores mores  = orbis_viarum_mores_ordinarii();
            clock_t hora   = clock();

    si (!_optiones_legere(argc, argv, &t.o))
    {
        fprintf(stderr, "usus: viae [-charta VIA -imago VIA]"
            " [-gradus G] [-px P -py P] [-semen N] [-castella 0|1]\n");
        redde II;
    }
    t.piscina = piscina_generare_dynamicum("viae",
        (memoriae_index)64 * MXXIV * MXXIV);
    si (!t.piscina || !_insulam_parare(&t))
    {
        redde I;
    }
    _horam("insula", &hora);
    si (!_craticulam_struere(&t))
    {
        redde I;
    }
    _horam("craticula", &hora);
    _oppida_ponere(&t);
    _portum_ponere(&t);
    _craterem_ponere(&t);
    _locum_quaerere(&t, ZEPHYRUM, FINIS_FODINA, XII);
    _locum_quaerere(&t, II, FINIS_FODINA, XII);
    _locum_quaerere(&t, ZEPHYRUM, FINIS_PASCUA, V);
    si (t.o.castella)
    {
        _castella_ponere(&t);
    }
    _horam("fines", &hora);
    t.viae = orbis_vias_computare(t.piscina, &t.terra, &mores, t.fines,
        t.finium);
    _horam("viae", &hora);
    si (!t.viae)
    {
        fprintf(stderr, "viae: rete computari non potest\n");
        redde I;
    }
    _enumerare(&t);
    si (t.o.charta && !_pingere(&t))
    {
        redde I;
    }
    piscina_destruere(t.piscina);
    redde ZEPHYRUM;
}
