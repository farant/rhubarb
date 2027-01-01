/* stelae.c - vide stelae.h */

#include "stelae.h"
#include "antrum.h"
#include "castella_situs.h"
#include "mathematica.h"
#include "piscina.h"
#include <math.h>
#include <string.h>

#define PI                 3.14159265358979
#define SEMEN_STELARUM     0x57E1A3
#define CELLAE_LATUS       III
#define ORA                14.0f     /* a margine cellae */
#define CONATUS            XLVIII    /* per gradum */
#define CONATUS_CASTRORUM  CC
#define SICCUM             0.45f     /* supra aquam */
#define PEDIS_RADIUS       1.1f
#define PLANUM_PEDIS       0.24f
#define FRONS_LONGE        5.0f      /* spatium oculo ante faciem */
#define FRONS_SURSUM       0.40f
#define FRONS_DEORSUM      0.95f
#define OCULUS_LONGE       4.6f      /* finito ludo a facie recedit */
#define SEMITAE_DIMIDIUM   1.5f
#define FLORIS_SPATIUM     1.7f
#define ARBORIS_SPATIUM    4.2f      /* rami, ad altitudinem oculi */
#define FRUTICIS_SPATIUM   2.5f
#define SAXI_SPATIUM       1.1f      /* praeter radium saxi */
#define RES_LONGE          7.0f
#define PERSONA_IUXTA      1.52f     /* ubi viator exspectat */
#define RUPES_LONGE        9.0f
#define RUPES_ALTA         4.0f      /* paries: ibi os antri esse
                                      * possit, aut umbra faciem
                                      * premat */
#define SILVA_SUMMA        0.55f
#define AB_OPERE           1.5f      /* pes a muris formae positae */
#define VIA_SUMMA          0.25f     /* in via trita lapis non stat */
#define A_CASTRIS          17.0f
#define A_CASTELLO         5.0f
#define A_CASTELLO_SUMMUM  46.0f
#define AQUA_PROXIMA       4.0f
#define AQUA_ULTIMA        11.0f
#define COLLIS_EMINET      3.0f      /* super circulum XXVIII */
#define COLLIS_LONGE       28.0f
#define SILVA_LONGE        9.0f
#define SILVA_DENSA        0.62f
#define SILVA_APERTA       0.38f
#define LOCI_PETENDI       V         /* praeter pratum et castra */
#define GRADUS_PRATI       (LOCI_PETENDI + I)
#define GRADUS_ULTIMUS     (GRADUS_PRATI + II)

hic_manens constans f32 ANULUS[VIII][II] = {
    { 1.0f, 0.0f }, { 0.7071f, 0.7071f }, { 0.0f, 1.0f },
    { -0.7071f, 0.7071f }, { -1.0f, 0.0f }, { -0.7071f, -0.7071f },
    { 0.0f, -1.0f }, { 0.7071f, -0.7071f }
};

interior f32
_altum (
    constans TerrenumRegio* r,
                       f32  x,
                       f32  z)
{
    redde terrenum_altitudo_nuda(r, x, z);
}

interior b32
_siccum (
    constans TerrenumRegio* r,
                       f32  x,
                       f32  z,
                       f32  y)
{
    redde y >= terrenum_aqua_loci(r, x, z) + SICCUM;
}

/* quadratum distantiae a via oculi: a lapide usque ad OCULUS_LONGE */
interior f32
_a_via_oculi (
    f32 d_x,
    f32 d_z)
{
    f32 ultra = d_z < 0.0f ? d_z : d_z > OCULUS_LONGE
        ? d_z - OCULUS_LONGE : 0.0f;

    redde d_x * d_x + ultra * ultra;
}

/* quantum res a via oculi abesse debeat. Rami arborum longe ultra
 * truncum exeunt; saxum radium suum habet */
interior f32
_spatium_rei (
    constans TerrenumRegio* r,
      constans TerrenumRes* res,
                       s32  cx,
                       s32  c_z)
{
    constans TerrenumSpecies* species;

    commutatio (res->genus)
    {
        casus TERRENUM_RES_SAXUM:
            redde SAXI_SPATIUM + terrenum_saxi_radius(r, cx, c_z,
                res->scala);
        casus TERRENUM_RES_ARBOR:
            species = terrenum_species(r, res->arbor);
            redde species && !species->procul ? FRUTICIS_SPATIUM
                : ARBORIS_SPATIUM;
        casus TERRENUM_RES_HARUNDO:
            redde FRUTICIS_SPATIUM;
        ordinarius:
            redde 0.0f;
    }
}

/* nec sub lapide, nec inter oculum et faciem, nec ubi viator stat res
 * ulla */
interior b32
_area_vacua (
    constans TerrenumRegio* r,
                       f32  x,
                       f32  z)
{
    s32 x0 = (s32)floor((f64)((x - RES_LONGE) / TERRENUM_CELLA));
    s32 x1 = (s32)floor((f64)((x + RES_LONGE) / TERRENUM_CELLA));
    s32 z0 = (s32)floor((f64)((z - RES_LONGE) / TERRENUM_CELLA));
    s32 z1 = (s32)floor((f64)((z + OCULUS_LONGE + RES_LONGE)
        / TERRENUM_CELLA));
    s32 cx;
    s32 c_z;

    per (c_z = z0; c_z <= z1; c_z++)
    {
        per (cx = x0; cx <= x1; cx++)
        {
            TerrenumRes res;
                    f32 d_x;
                    f32 d_z;
                    f32 d;

            si (!terrenum_res_cellae(r, cx, c_z, &res))
            {
                perge;
            }
            d_x = res.x - x;
            d_z = res.z - z;
            si (d_x * d_x + d_z * d_z < FLORIS_SPATIUM * FLORIS_SPATIUM)
            {
                redde FALSUM;
            }
            d = _spatium_rei(r, &res, cx, c_z);
            si (_a_via_oculi(d_x, d_z) < d * d)
            {
                redde FALSUM;
            }
            d_x += PERSONA_IUXTA;
            si (   res.genus == TERRENUM_RES_SAXUM
                && d_x * d_x + d_z * d_z < d * d)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

b32
stelae_locus_aptus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32* y)
{
    f32 medium  = _altum(regio, x, z);
    f32 imum    = medium;
    f32 t;
    i32 k;

    si (   !_siccum(regio, x, z, medium)
        || terrenum_silva(regio, x, z) > SILVA_SUMMA
        || !terrenum_sedes_vacat(regio, x, z, PEDIS_RADIUS)
        || terrenum_formae_spatium(regio, x, z) < AB_OPERE
        || terrenum_nuditas(regio, x, z) > VIA_SUMMA)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 altum = _altum(regio, x + ANULUS[k][ZEPHYRUM]
            * PEDIS_RADIUS, z + ANULUS[k][I] * PEDIS_RADIUS);

        si (   altum - medium > PLANUM_PEDIS
            || medium - altum > PLANUM_PEDIS)
        {
            redde FALSUM;
        }
        imum = altum < imum ? altum : imum;
    }
    per (t = 1.5f; t <= FRONS_LONGE; t += 1.1f)
    {
        per (k = ZEPHYRUM; k < III; k++)
        {
            f32 p_x    = x + ((f32)k - 1.0f) * SEMITAE_DIMIDIUM;
            f32 altum  = _altum(regio, p_x, z + t);

            si (   altum - medium > FRONS_SURSUM
                || medium - altum > FRONS_DEORSUM
                || terrenum_formae_spatium(regio, p_x, z + t) < 0.0f
                || !_siccum(regio, p_x, z + t, altum))
            {
                redde FALSUM;
            }
        }
    }
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        si (_altum(regio, x + ANULUS[k][ZEPHYRUM] * RUPES_LONGE,
            z + ANULUS[k][I] * RUPES_LONGE) - medium > RUPES_ALTA)
        {
            redde FALSUM;
        }
    }
    *y = imum;
    redde _area_vacua(regio, x, z);
}

interior b32
_procul (
    f32 a_x,
    f32 a_z,
    f32 b_x,
    f32 b_z,
    f32 d)
{
    redde (a_x - b_x) * (a_x - b_x) + (a_z - b_z) * (a_z - b_z)
        >= d * d;
}

/* si locus aptus et in cella est, lapidem ibi ponit */
interior b32
_temptare (
           StelaeQuaesitio* q,
    constans TerrenumRegio* regio,
               StelaeLocus  locus,
                       f32  x,
                       f32  z)
{
    f32 y;

    si (   x < q->imum_x + ORA || x > q->imum_x + STELARUM_CELLA - ORA
        || z < q->imum_z + ORA || z > q->imum_z + STELARUM_CELLA - ORA
        || (q->castra_adsunt && !_procul(x, z, q->castra.x,
               q->castra.z, A_CASTRIS))
        || (q->arx && !_procul(x, z, q->arx_x, q->arx_z,
               q->arx_spatium + A_CASTELLO))
        || !stelae_locus_aptus(regio, x, z, &y))
    {
        redde FALSUM;
    }
    q->stela.x      = x;
    q->stela.y      = y;
    q->stela.z      = z;
    q->stela.locus  = locus;
    redde VERUM;
}

interior f32
_in_cella (
    StelaeQuaesitio* q,
                f32  imum)
{
    redde imum + ORA + (STELARUM_CELLA - 2.0f * ORA)
        * sors_f32(&q->sors);
}

interior vacuum
_directio (
     Sors* sors,
      f32* x,
      f32* z)
{
    f64 si_a;
    f64 co_a;

    mathematica_sinus_cosinus((f64)sors_f32(sors) * 2.0 * PI, &si_a,
        &co_a);
    *x = (f32)si_a;
    *z = (f32)co_a;
}

/* ut in castra.c: cella castelli quattuor nostras tenet */
interior vacuum
_castellum_quaerere (
           StelaeQuaesitio* q,
    constans TerrenumRegio* regio)
{
    CastellaSitusLocus  locus;
               Piscina* labor = piscina_generare_dynamicum(
                   "stelae_castellum", 1048576);

    si (!labor)
    {
        redde;
    }
    q->arx = castella_situs_struere(labor, regio, NIHIL,
        (s32)floor((f64)q->cella_x * 0.5),
        (s32)floor((f64)q->cella_z * 0.5), &locus);
    si (q->arx)
    {
        q->arx_x        = locus.situs.x;
        q->arx_z        = locus.situs.z;
        q->arx_spatium  = locus.forma.radius + locus.forma.margo;
    }
    piscina_destruere(labor);
}

interior b32
_ad_castellum (
           StelaeQuaesitio* q,
    constans TerrenumRegio* regio)
{
    i32 k;

    per (k = ZEPHYRUM; q->arx && k < CONATUS * II; k++)
    {
        f32 d = q->arx_spatium + A_CASTELLO + (A_CASTELLO_SUMMUM
            - A_CASTELLO) * sors_f32(&q->sors);
        f32 u_x;
        f32 u_z;

        _directio(&q->sors, &u_x, &u_z);
        si (_temptare(q, regio, STELAE_AD_CASTELLUM, q->arx_x + u_x * d,
            q->arx_z + u_z * d))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_ad_antrum (
           StelaeQuaesitio* q,
    constans TerrenumRegio* regio)
{
    Antrum os;
       s32 cella_x = (s32)floor((f64)(_in_cella(q, q->imum_x)
           / ANTRUM_CELLA));
       s32 cella_z = (s32)floor((f64)(_in_cella(q, q->imum_z)
           / ANTRUM_CELLA));
       i32 k;

    si (!antrum_cellae(q->mundi_semen, 1.0f, regio, cella_x, cella_z,
        &os))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < CONATUS * II; k++)
    {
        f32 ante   = 9.0f + 13.0f * sors_f32(&q->sors);
        f32 latus  = 5.0f + 9.0f * sors_f32(&q->sors);

        /* via ab ore foras libera manet */
        latus = k % II ? -latus : latus;
        si (_temptare(q, regio, STELAE_AD_ANTRUM,
            os.x + os.foras_x * ante - os.foras_z * latus,
            os.z + os.foras_z * ante + os.foras_x * latus))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_ad_aquam (
           StelaeQuaesitio* q,
    constans TerrenumRegio* regio)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < CONATUS * II; k++)
    {
        f32 x = _in_cella(q, q->imum_x);
        f32 z = _in_cella(q, q->imum_z);
        f32 supra  = _altum(regio, x, z)
            - terrenum_aqua_loci(regio, x, z);

        si (supra < SICCUM || supra > 4.0f)
        {
            perge;
        }
        per (j = ZEPHYRUM; j < XVI; j++)
        {
            f32 d    = j < VIII ? AQUA_PROXIMA : AQUA_ULTIMA;
            f32 a_x  = x + ANULUS[j % VIII][ZEPHYRUM] * d;
            f32 a_z  = z + ANULUS[j % VIII][I] * d;

            si (_altum(regio, a_x, a_z)
                < terrenum_aqua_loci(regio, a_x, a_z) - 0.25f)
            {
                frange;
            }
        }
        si (j < XVI && _temptare(q, regio, STELAE_AD_AQUAM, x, z))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* locus qui altissimus est ex eis qui circa eminent */
interior b32
_in_colle (
           StelaeQuaesitio* q,
    constans TerrenumRegio* regio)
{
    Stela optima;
      f32 summum   = 0.0f;
      b32 inventa  = FALSUM;
      i32 k;
      i32 j;

    memset(&optima, ZEPHYRUM, magnitudo(optima));
    per (k = ZEPHYRUM; k < CONATUS * II; k++)
    {
        f32 x      = _in_cella(q, q->imum_x);
        f32 z      = _in_cella(q, q->imum_z);
        f32 y      = _altum(regio, x, z);
        f32 summa  = 0.0f;
        f32 altum;
        b32 patet  = VERUM;

        si (inventa && y <= summum)
        {
            perge;
        }
        per (j = ZEPHYRUM; patet && j < VIII; j++)
        {
            altum   = _altum(regio, x + ANULUS[j][ZEPHYRUM]
                * COLLIS_LONGE, z + ANULUS[j][I] * COLLIS_LONGE);
            patet = altum < y + 1.0f;
            summa += y - altum;
        }
        si (   patet && summa > COLLIS_EMINET * 8.0f
            && _temptare(q, regio, STELAE_IN_COLLE, x, z))
        {
            inventa  = VERUM;
            summum   = y;
            optima   = q->stela;
        }
    }
    si (inventa)
    {
        q->stela = optima;
    }
    redde inventa;
}

interior b32
_ad_silvam (
           StelaeQuaesitio* q,
    constans TerrenumRegio* regio)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < CONATUS; k++)
    {
        f32 x        = _in_cella(q, q->imum_x);
        f32 z        = _in_cella(q, q->imum_z);
        i32 densae   = ZEPHYRUM;
        i32 apertae  = ZEPHYRUM;

        si (terrenum_silva(regio, x, z) > SILVA_SUMMA)
        {
            perge;
        }
        per (j = ZEPHYRUM; j < VIII; j++)
        {
            f32 s = terrenum_silva(regio, x + ANULUS[j][ZEPHYRUM]
                * SILVA_LONGE, z + ANULUS[j][I] * SILVA_LONGE);

            densae   += s > SILVA_DENSA ? I : ZEPHYRUM;
            apertae  += s < SILVA_APERTA ? I : ZEPHYRUM;
        }
        si (   densae >= II && apertae >= II
            && _temptare(q, regio, STELAE_AD_SILVAM, x, z))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_in_prato (
           StelaeQuaesitio* q,
    constans TerrenumRegio* regio)
{
    i32 k;

    per (k = ZEPHYRUM; k < CONATUS; k++)
    {
        f32 x = _in_cella(q, q->imum_x);
        f32 z = _in_cella(q, q->imum_z);

        si (_temptare(q, regio, STELAE_IN_PRATO, x, z))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

vacuum
stelae_quaestionem_incipere (
    StelaeQuaesitio* q,
                i64  semen,
        StelaeMores  mores,
    constans Castra* castra,
                s32  cella_x,
                s32  cella_z)
{
    i64 clavis = (i64)(i32)cella_x * 0x9E3779B1u
        + (i64)(i32)cella_z * 0x85EBCA77u + 0x165667B1u;
    i32 k;

    memset(q, ZEPHYRUM, magnitudo(*q));
    sors_seminare(&q->sors, semen ^ SEMEN_STELARUM, clavis);
    q->mundi_semen    = semen;
    q->cella_x        = cella_x;
    q->cella_z        = cella_z;
    q->imum_x         = (f32)cella_x * STELARUM_CELLA;
    q->imum_z         = (f32)cella_z * STELARUM_CELLA;
    q->stela.semen    = (i64)sors_proximum(&q->sors) | I;
    q->stela.cella_x  = cella_x;
    q->stela.cella_z  = cella_z;
    si (castra)
    {
        q->castra         = *castra;
        q->castra_adsunt  = VERUM;
    }
    q->ordo[ZEPHYRUM]  = STELAE_AD_AQUAM;
    q->ordo[I]         = STELAE_IN_COLLE;
    q->ordo[II]        = STELAE_AD_SILVAM;
    q->ordo[III]       = STELAE_AD_CASTELLUM;
    q->ordo[IV]        = STELAE_AD_ANTRUM;
    per (k = LOCI_PETENDI - I; k > ZEPHYRUM; k--)
    {
                i32 j      = sors_intra(&q->sors, k + I);
        StelaeLocus alius  = q->ordo[k];

        q->ordo[k] = q->ordo[j];
        q->ordo[j] = alius;
    }
    si (sors_f32(&q->sors) >= mores.pars)
    {
        q->gradus = GRADUS_ULTIMUS;     /* nihil quaeritur */
    }
}

StelaeExitus
stelae_quaestionem_gradui (
           StelaeQuaesitio* q,
    constans TerrenumRegio* regio)
{
    i32 gradus   = q->gradus;
    b32 inventa  = FALSUM;

    si (gradus >= GRADUS_ULTIMUS)
    {
        redde STELA_NULLA;
    }
    q->gradus++;
    si (gradus == ZEPHYRUM)
    {
        _castellum_quaerere(q, regio);
        redde STELA_QUAERITUR;
    }
    si (gradus > LOCI_PETENDI)
    {
        inventa = _in_prato(q, regio);
    }
    alioquin
    {
        commutatio (q->ordo[gradus - I])
        {
            casus STELAE_AD_AQUAM:
                inventa = _ad_aquam(q, regio);
                frange;
            casus STELAE_IN_COLLE:
                inventa = _in_colle(q, regio);
                frange;
            casus STELAE_AD_SILVAM:
                inventa = _ad_silvam(q, regio);
                frange;
            casus STELAE_AD_CASTELLUM:
                inventa = _ad_castellum(q, regio);
                frange;
            casus STELAE_AD_ANTRUM:
                inventa = _ad_antrum(q, regio);
                frange;
            casus STELAE_IN_PRATO:
            casus STELAE_AD_CASTRA:
            casus STELAE_LOCI:
            ordinarius:
                frange;
        }
    }
    redde inventa ? STELA_INVENTA
        : q->gradus >= GRADUS_ULTIMUS ? STELA_NULLA : STELA_QUAERITUR;
}

b32
stela_cellae (
                       i64  semen,
               StelaeMores  mores,
    constans TerrenumRegio* regio,
           constans Castra* castra,
                       s32  cella_x,
                       s32  cella_z,
                     Stela* stela)
{
    StelaeQuaesitio q;
       StelaeExitus exitus;

    stelae_quaestionem_incipere(&q, semen, mores, castra, cella_x,
        cella_z);
    fac
    {
        exitus = stelae_quaestionem_gradui(&q, regio);
    }
    dum (exitus == STELA_QUAERITUR);
    *stela = q.stela;
    redde exitus == STELA_INVENTA;
}

b32
stela_castrorum (
    constans TerrenumRegio* regio,
           constans Castra* castra,
                       s32  cella_x,
                       s32  cella_z,
                     Stela* stela)
{
    Sors sors;
     i32 k;

    memset(stela, ZEPHYRUM, magnitudo(*stela));
    sors_seminare(&sors, castra->semen, SEMEN_STELARUM);
    stela->semen      = (i64)sors_proximum(&sors) | I;
    stela->cella_x    = cella_x;
    stela->cella_z    = cella_z;
    stela->castrorum  = VERUM;
    stela->locus      = STELAE_AD_CASTRA;
    per (k = ZEPHYRUM; k < CONATUS_CASTRORUM; k++)
    {
        f32 d = 6.4f + 4.4f * sors_f32(&sors);
        f32 u_x;
        f32 u_z;
        f32 x;
        f32 z;
        f32 ante;

        _directio(&sors, &u_x, &u_z);
        x = castra->x + u_x * d;
        z = castra->z + u_z * d;
        /* non post tentorium, et inter oculum et faciem castra non
         * stent */
        ante  = u_x * castra->frons_x + u_z * castra->frons_z;
        si (   ante < -0.25f
            || !_procul(x, z + 2.0f, castra->x, castra->z, 5.2f)
            || !_procul(x, z + 4.0f, castra->x, castra->z, 5.2f)
            || !stelae_locus_aptus(regio, x, z, &stela->y))
        {
            perge;
        }
        stela->x = x;
        stela->z = z;
        redde VERUM;
    }
    redde FALSUM;
}


/* ==================================================
 * Index
 * ================================================== */

StelaeMores
stelae_mores_ordinarii (vacuum)
{
    StelaeMores m;

    m.pars     = 0.75f;
    m.castra   = 1.0f;
    m.pampini  = 0.25f;
    redde m;
}

vacuum
stelarum_indicem_incipere (
    StelaeIndex* index,
            i64  semen)
{
    memset(index, ZEPHYRUM, magnitudo(*index));
    index->semen = semen;
    index->mores = stelae_mores_ordinarii();
}

vacuum
stelae_mores_ponere (
             StelaeIndex* index,
    constans StelaeMores* mores)
{
    i64 semen = index->semen;

    si (   index->mores.pars   == mores->pars
        && index->mores.castra == mores->castra)
    {
        /* loca eadem manent */
        index->mores = *mores;
        redde;
    }
    stelarum_indicem_incipere(index, semen);
    index->mores = *mores;
}

/* cella eadem in indice castrorum. FALSUM: nondum lecta */
interior b32
_castra_cellae (
    constans CastraIndex*  castra,
                     s32   cella_x,
                     s32   cella_z,
         constans Castra** inventa)
{
    i32 k;

    *inventa = NIHIL;
    si (!castra)
    {
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < CASTRA_VICINA; k++)
    {
        constans CastraCella* c = &castra->cellae[k];

        si (c->lecta && c->cella_x == cella_x && c->cella_z == cella_z)
        {
            *inventa = c->adsunt ? &c->castra : NIHIL;
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* lapides cellae: suus et castrorum */
interior vacuum
_lapides_colligere (
             StelaeResponsum* r,
      constans TerrenumRegio* regio,
                         b32  inventa)
{
    constans StelaeQuaesitio* q = &r->quaesitio;

    r->numerus = ZEPHYRUM;
    si (inventa)
    {
        r->stelae[r->numerus++] = q->stela;
    }
    /* sors ex semine castrorum, ne mores loca ceterorum moveant */
    si (   q->castra_adsunt
        && (f32)((q->castra.semen >> VIII) & 0xFFFF) / 65536.0f
            < r->mores.castra
        && stela_castrorum(regio, &q->castra, q->cella_x, q->cella_z,
            &r->stelae[r->numerus]))
    {
        r->numerus++;
    }
}

vacuum
stelae_responsum_incipere (
          StelaeResponsum* responsum,
     constans StelaeIndex* index)
{
    memset(responsum, ZEPHYRUM, magnitudo(*responsum));
    memcpy(&responsum->quaesitio, &index->quaesitio,
        magnitudo(responsum->quaesitio));
    memcpy(&responsum->mores, &index->mores,
        magnitudo(responsum->mores));
}

vacuum
stelae_responsum_quaerere (
                    vacuum* status,
    constans TerrenumRegio* regio)
{
    StelaeResponsum* r = (StelaeResponsum*)status;
       StelaeExitus  exitus;

    fac
    {
        exitus = stelae_quaestionem_gradui(&r->quaesitio, regio);
    } dum (exitus == STELA_QUAERITUR);
    _lapides_colligere(r, regio, exitus == STELA_INVENTA);
}

b32
stelae_responsum_ponere (
                 StelaeIndex* index,
    constans StelaeResponsum* responsum)
{
    StelaeCella* c = &index->cellae[index->quaesita];

    index->quaeritur  = FALSUM;
    c->lecta          = VERUM;
    c->numerus        = responsum->numerus;
    memcpy(c->stelae, responsum->stelae, magnitudo(c->stelae));
    redde c->numerus > ZEPHYRUM;
}

b32
stelarum_indicem_curare (
               StelaeIndex* index,
    constans TerrenumRegio* regio,
      constans CastraIndex* castra,
                       f32  x,
                       f32  z)
{
    s32 media_x = (s32)floor((f64)(x / STELARUM_CELLA));
    s32 media_z = (s32)floor((f64)(z / STELARUM_CELLA));
    s32 ordo;
    s32 i;
    s32 j;

    si (index->quaeritur)
    {
        StelaeResponsum r;
           StelaeExitus exitus = stelae_quaestionem_gradui(
               &index->quaesitio, regio);

        si (exitus == STELA_QUAERITUR)
        {
            redde FALSUM;
        }
        stelae_responsum_incipere(&r, index);
        _lapides_colligere(&r, regio, exitus == STELA_INVENTA);
        redde stelae_responsum_ponere(index, &r);
    }
    per (ordo = ZEPHYRUM; ordo <= I; ordo++)
    {
        per (j = -ordo; j <= ordo; j++)
        {
            per (i = -ordo; i <= ordo; i++)
            {
                            s32 c_x = media_x + i;
                            s32 c_z = media_z + j;
                            s32 m_x = ((c_x % CELLAE_LATUS)
                                + CELLAE_LATUS) % CELLAE_LATUS;
                            s32 m_z = ((c_z % CELLAE_LATUS)
                                + CELLAE_LATUS) % CELLAE_LATUS;
                            i32  k = (i32)(m_z * CELLAE_LATUS + m_x);
                    StelaeCella* c = &index->cellae[k];
                constans Castra* sua;
                            i64  semen;
                            b32  aderant;

                si (!_castra_cellae(castra, c_x, c_z, &sua))
                {
                    perge;             /* castra prius quaeruntur */
                }
                semen = sua ? sua->semen : ZEPHYRUM;
                si (   c->lecta && c->cella_x == c_x
                    && c->cella_z         == c_z
                    && c->castrorum_semen == semen)
                {
                    perge;
                }
                aderant             = c->numerus > ZEPHYRUM;
                c->cella_x          = c_x;
                c->cella_z          = c_z;
                c->castrorum_semen  = semen;
                c->lecta            = FALSUM;
                c->numerus          = ZEPHYRUM;
                index->quaeritur    = VERUM;
                index->quaesita     = k;
                stelae_quaestionem_incipere(&index->quaesitio,
                    index->semen, index->mores, sua, c_x, c_z);
                redde aderant;
            }
        }
    }
    redde FALSUM;
}

b32
stelarum_index_quietus (
    constans StelaeIndex* index)
{
    i32 k;

    per (k = ZEPHYRUM; k < STELARUM_VICINA; k++)
    {
        si (!index->cellae[k].lecta)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

constans Stela*
stela_proxima (
    constans StelaeIndex* index,
                     f32  x,
                     f32  z)
{
    constans Stela* proxima  = NIHIL;
               f32  minima   = 0.0f;
               i32  k;
               i32  j;

    per (k = ZEPHYRUM; k < STELARUM_VICINA; k++)
    {
        per (j = ZEPHYRUM; j < index->cellae[k].numerus; j++)
        {
            constans Stela* s    = &index->cellae[k].stelae[j];
                       f32  d_x  = s->x - x;
                       f32  d_z  = s->z - z;
                       f32  d    = d_x * d_x + d_z * d_z;

            si (!proxima || d < minima)
            {
                proxima  = s;
                minima   = d;
            }
        }
    }
    redde proxima;
}
