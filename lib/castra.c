/* castra.c - vide castra.h */

#include "castra.h"
#include "antrum.h"
#include "castella_situs.h"
#include "mathematica.h"
#include "piscina.h"
#include "sors.h"
#include <math.h>
#include <string.h>

#define PI                3.14159265358979
#define SEMEN_CASTRORUM   0xCA57A2
#define CELLAE_LATUS      III
#define ORA               12.0f     /* a margine cellae */
#define CONATUS           LXIV
#define CONATUS_PRATI     XLVIII
#define SICCUM            0.7f      /* supra aquam */
#define PLANUM_INTUS      0.4f      /* sub tentorio */
#define PLANUM_FORIS      0.95f     /* in margine areae */
#define SILVA_SUMMA       0.6f
#define VACUUM_INTUS      3.2f      /* nulla res omnino */
#define VACUUM_FORIS      5.2f      /* nec arbor nec saxum */
#define A_CASTELLO        8.0f      /* extra formam eius */
#define A_CASTELLO_SUMMUM 60.0f
#define PARTES_CASTELLI   IV        /* gradus, CONATUS quisque */
#define GRADUS_ANTRI      (PARTES_CASTELLI + I)
#define GRADUS_PRATI      (PARTES_CASTELLI + III)
#define RIPA_PROXIMA      8.0f
#define RIPA_ULTIMA       15.0f

interior b32
_area_vacua (
    constans TerrenumRegio* r,
                       f32  x,
                       f32  z)
{
    s32 media_x = (s32)floor((f64)(x / TERRENUM_CELLA));
    s32 media_z = (s32)floor((f64)(z / TERRENUM_CELLA));
    s32 i;
    s32 j;

    per (j = -III; j <= III; j++)
    {
        per (i = -III; i <= III; i++)
        {
            TerrenumRes res;
                    f32 d_x;
                    f32 d_z;
                    f32 d;

            si (!terrenum_res_cellae(r, media_x + i, media_z + j, &res))
            {
                perge;
            }
            d_x  = res.x - x;
            d_z  = res.z - z;
            d    = d_x * d_x + d_z * d_z;
            si (   d < VACUUM_INTUS * VACUUM_INTUS
                || (d < VACUUM_FORIS * VACUUM_FORIS
                    && (res.genus == TERRENUM_RES_ARBOR
                        || res.genus == TERRENUM_RES_SAXUM)))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

b32
castra_locus_aptus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    hic_manens constans f32 ANULUS[VIII][II] = {
        { 1.0f, 0.0f }, { 0.7071f, 0.7071f }, { 0.0f, 1.0f },
        { -0.7071f, 0.7071f }, { -1.0f, 0.0f }, { -0.7071f, -0.7071f },
        { 0.0f, -1.0f }, { 0.7071f, -0.7071f }
    };
    f32 y = terrenum_altitudo_nuda(regio, x, z);
    i32 k;

    si (   y < terrenum_aqua_loci(regio, x, z) + SICCUM
        || terrenum_silva(regio, x, z) > SILVA_SUMMA)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        f32 radius  = k < VIII ? 2.2f : CASTRA_RADIUS;
        f32 error   = k < VIII ? PLANUM_INTUS : PLANUM_FORIS;
        f32 p_x     = x + ANULUS[k % VIII][ZEPHYRUM] * radius;
        f32 p_z     = z + ANULUS[k % VIII][I] * radius;
        f32 altum   = terrenum_altitudo_nuda(regio, p_x, p_z);

        si (   altum - y > error || y - altum > error
            || altum < terrenum_aqua_loci(regio, p_x, p_z) + SICCUM)
        {
            redde FALSUM;
        }
    }
    redde _area_vacua(regio, x, z)
        && terrenum_sedes_vacat(regio, x, z, CASTRA_RADIUS);
}

/* si locus aptus et in cella est, castra ibi ponit, ad (foco_x,
 * foco_z) spectantia */
interior b32
_temptare (
            CastraQuaesitio* q,
     constans TerrenumRegio* regio,
                CastraGenus  genus,
                        f32  x,
                        f32  z,
                        f32  foco_x,
                        f32  foco_z)
{
    f32 d_x  = foco_x - x;
    f32 d_z  = foco_z - z;
    f32 d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));

    si (   x < q->imum_x + ORA || x > q->imum_x + CASTRA_CELLA - ORA
        || z < q->imum_z + ORA || z > q->imum_z + CASTRA_CELLA - ORA
        || d < 0.01f || !castra_locus_aptus(regio, x, z))
    {
        redde FALSUM;
    }
    q->castra.x        = x;
    q->castra.y        = terrenum_altitudo_nuda(regio, x, z);
    q->castra.z        = z;
    q->castra.frons_x  = d_x / d;
    q->castra.frons_z  = d_z / d;
    q->castra.genus    = genus;
    redde VERUM;
}

interior f32
_in_cella (
    CastraQuaesitio* q,
                f32  imum)
{
    redde imum + ORA + (CASTRA_CELLA - 2.0f * ORA) * sors_f32(&q->sors);
}

/* cella castelli quattuor cellas castrorum tenet */
interior s32
_dimidia (
    s32 v)
{
    redde (s32)floor((f64)v * 0.5);
}

/* castellum cellae; forma eius (radius cum margine) terram mutat */
interior vacuum
_castellum_quaerere (
            CastraQuaesitio* q,
     constans TerrenumRegio* regio)
{
    CastellaSitusLocus  locus;
               Piscina* labor = piscina_generare_dynamicum(
                   "castra_castellum", 1048576);

    si (!labor)
    {
        redde;
    }
    q->arx = castella_situs_struere(labor, regio, NIHIL,
        _dimidia(q->cella_x), _dimidia(q->cella_z), &locus);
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
            CastraQuaesitio* q,
     constans TerrenumRegio* regio)
{
    i32 k;

    per (k = ZEPHYRUM; k < CONATUS; k++)
    {
        f64 si_a;
        f64 co_a;
        f32 d = q->arx_spatium + A_CASTELLO + (A_CASTELLO_SUMMUM
            - A_CASTELLO)
            * sors_f32(&q->sors);

        mathematica_sinus_cosinus((f64)sors_f32(&q->sors) * 2.0 * PI,
            &si_a, &co_a);
        si (_temptare(q, regio, CASTRA_AD_CASTELLUM,
            q->arx_x + (f32)si_a * d, q->arx_z + (f32)co_a * d,
            q->arx_x, q->arx_z))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_ad_antrum (
            CastraQuaesitio* q,
     constans TerrenumRegio* regio)
{
    Antrum os;
       s32 cella_x;
       s32 cella_z;
       i32 k;

    cella_x = (s32)floor((f64)(_in_cella(q, q->imum_x)
        / ANTRUM_CELLA));
    cella_z = (s32)floor((f64)(_in_cella(q, q->imum_z)
        / ANTRUM_CELLA));
    si (!antrum_cellae(q->antrorum_semen, 1.0f, regio, cella_x, cella_z,
        &os))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < CONATUS; k++)
    {
        f32 ante   = 8.0f + 14.0f * sors_f32(&q->sors);
        f32 latus  = (sors_f32(&q->sors) - 0.5f) * 28.0f;

        si (_temptare(q, regio, CASTRA_AD_ANTRUM,
            os.x + os.foras_x * ante - os.foras_z * latus,
            os.z + os.foras_z * ante + os.foras_x * latus,
            os.x + os.foras_x * 4.0f, os.z + os.foras_z * 4.0f))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* aqua proxima circa punctum. FALSUM: nulla in ripae spatio */
interior b32
_aquam_quaerere (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32* aqua_x,
                       f32* aqua_z)
{
    f32 d;
    i32 k;

    per (d = RIPA_PROXIMA; d <= RIPA_ULTIMA; d += 3.5f)
    {
        per (k = ZEPHYRUM; k < VIII; k++)
        {
            f64 si_a;
            f64 co_a;

            mathematica_sinus_cosinus((f64)k * PI * 0.25, &si_a, &co_a);
            *aqua_x = x + (f32)si_a * d;
            *aqua_z = z + (f32)co_a * d;
            si (terrenum_altitudo_nuda(regio, *aqua_x, *aqua_z)
                < terrenum_aqua_loci(regio, *aqua_x, *aqua_z) - 0.3f)
            {
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

interior b32
_ad_lacum (
            CastraQuaesitio* q,
     constans TerrenumRegio* regio)
{
    i32 k;

    per (k = ZEPHYRUM; k < CONATUS * II; k++)
    {
        f32 x = _in_cella(q, q->imum_x);
        f32 z = _in_cella(q, q->imum_z);
        f32 aqua_x;
        f32 aqua_z;

        /* ripa parum supra aquam est: cetera statim omittuntur */
        si (   terrenum_altitudo_nuda(regio, x, z)
                   > terrenum_aqua_loci(regio, x, z) + 5.0f
            || !_aquam_quaerere(regio, x, z, &aqua_x, &aqua_z))
        {
            perge;
        }
        si (_temptare(q, regio, CASTRA_AD_LACUM, x, z, aqua_x, aqua_z))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* frons fere meridiem versus (+z) */
interior b32
_in_prato (
            CastraQuaesitio* q,
     constans TerrenumRegio* regio)
{
    i32 k;

    per (k = ZEPHYRUM; k < CONATUS_PRATI; k++)
    {
        f32 x        = _in_cella(q, q->imum_x);
        f32 z        = _in_cella(q, q->imum_z);
        f32 obliqua  = sors_f32(&q->sors) * 2.0f - 1.0f;

        si (q->arx)
        {
            f32 d_x  = x - q->arx_x;
            f32 d_z  = z - q->arx_z;
            f32 d    = q->arx_spatium + A_CASTELLO;

            si (d_x * d_x + d_z * d_z < d * d)
            {
                perge;
            }
        }
        si (_temptare(q, regio, CASTRA_IN_PRATO, x, z, x + obliqua, z
            + 1.0f))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

vacuum
castra_quaestionem_incipere (
    CastraQuaesitio* q,
                i64  semen,
                CastraMores  mores,
                s32  cella_x,
                s32  cella_z)
{
    i64 clavis = (i64)(i32)cella_x * 0x9E3779B1u
        + (i64)(i32)cella_z * 0x85EBCA77u + 0x27D4EB2Fu;

    memset(q, ZEPHYRUM, magnitudo(*q));
    sors_seminare(&q->sors, semen ^ SEMEN_CASTRORUM, clavis);
    q->antrorum_semen  = semen;
    q->cella_x         = cella_x;
    q->cella_z         = cella_z;
    q->imum_x          = (f32)cella_x * CASTRA_CELLA;
    q->imum_z          = (f32)cella_z * CASTRA_CELLA;
    q->castra.semen    = (i64)sors_proximum(&q->sors) | I;
    /* ex semine, non ex sorte: mores loca ceterorum non movent */
    q->prato_licet     = (f32)((q->castra.semen >> XVI) & 0xFFFF)
        / 65536.0f < mores.prata;
    q->primum          = sors_intra(&q->sors, II);
    si (sors_f32(&q->sors) >= mores.pars)
    {
        q->gradus = GRADUS_PRATI + I;       /* nihil quaeritur */
    }
}

CastraExitus
castra_quaestionem_gradui (
            CastraQuaesitio* q,
    constans TerrenumRegio* regio)
{
    i32 gradus   = q->gradus;
    b32 inventa  = FALSUM;

    si (   gradus > GRADUS_PRATI
        || !terrenum_sedes_licet(regio, TERRENUM_SEDES_CASTRA,
               q->cella_x, q->cella_z))
    {
        redde CASTRA_NULLA;
    }
    q->gradus++;
    si (gradus == ZEPHYRUM)
    {
        _castellum_quaerere(q, regio);
        /* sine castello conatus eius omittuntur */
        q->gradus = q->arx ? I : GRADUS_ANTRI;
    }
    alioquin si (gradus < GRADUS_ANTRI)
    {
        inventa = _ad_castellum(q, regio);
    }
    alioquin si (gradus < GRADUS_PRATI)
    {
        inventa = (gradus - GRADUS_ANTRI + q->primum) % II
            ? _ad_antrum(q, regio) : _ad_lacum(q, regio);
    }
    alioquin
    {
        inventa = q->prato_licet && _in_prato(q, regio);
    }
    redde inventa ? CASTRA_INVENTA
        : q->gradus > GRADUS_PRATI ? CASTRA_NULLA : CASTRA_QUAERUNTUR;
}

b32
castra_cellae (
                               i64  semen,
                       CastraMores  mores,
            constans TerrenumRegio* regio,
                               s32  cella_x,
                               s32  cella_z,
                            Castra* castra)
{
    CastraQuaesitio q;
       CastraExitus exitus;

    castra_quaestionem_incipere(&q, semen, mores, cella_x, cella_z);
    fac
    {
        exitus = castra_quaestionem_gradui(&q, regio);
    }
    dum (exitus == CASTRA_QUAERUNTUR);
    *castra = q.castra;
    redde exitus == CASTRA_INVENTA;
}


/* ==================================================
 * Index
 * ================================================== */

CastraMores
castra_mores_ordinarii (vacuum)
{
    CastraMores m;

    m.pars   = 0.75f;
    m.prata  = 0.15f;
    redde m;
}

vacuum
castra_mores_ponere (
             CastraIndex* index,
    constans CastraMores* mores)
{
    i64 semen = index->semen;

    si (   index->mores.pars  == mores->pars
        && index->mores.prata == mores->prata)
    {
        redde;
    }
    castra_indicem_incipere(index, semen);
    index->mores = *mores;
}

vacuum
castra_indicem_incipere (
    CastraIndex* index,
            i64  semen)
{
    memset(index, ZEPHYRUM, magnitudo(*index));
    index->semen = semen;
    index->mores = castra_mores_ordinarii();
}

vacuum
castra_responsum_quaerere (
                    vacuum* status,
    constans TerrenumRegio* regio)
{
    CastraResponsum* r = (CastraResponsum*)status;

    fac
    {
        r->exitus = castra_quaestionem_gradui(&r->quaesitio, regio);
    } dum (r->exitus == CASTRA_QUAERUNTUR);
}

b32
castra_responsum_ponere (
                 CastraIndex* index,
    constans CastraResponsum* responsum)
{
    CastraCella* c = &index->cellae[index->quaesita];

    index->quaeritur  = FALSUM;
    c->lecta          = VERUM;
    c->adsunt         = responsum->exitus == CASTRA_INVENTA;
    c->castra         = responsum->quaesitio.castra;
    redde c->adsunt;
}

b32
castra_indicem_curare (
               CastraIndex* index,
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    s32 media_x = (s32)floor((f64)(x / CASTRA_CELLA));
    s32 media_z = (s32)floor((f64)(z / CASTRA_CELLA));
    s32 ordo;
    s32 i;
    s32 j;

    si (index->quaeritur)
    {
        CastraResponsum r;

        r.exitus = castra_quaestionem_gradui(&index->quaesitio, regio);
        si (r.exitus == CASTRA_QUAERUNTUR)
        {
            redde FALSUM;
        }
        r.quaesitio = index->quaesitio;
        redde castra_responsum_ponere(index, &r);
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
                CastraCella* c = &index->cellae[k];
                        b32  aderant;

                si (c->lecta && c->cella_x == c_x && c->cella_z == c_z)
                {
                    perge;
                }
                aderant           = c->adsunt;
                c->cella_x        = c_x;
                c->cella_z        = c_z;
                c->lecta          = FALSUM;
                c->adsunt         = FALSUM;
                index->quaeritur  = VERUM;
                index->quaesita   = k;
                castra_quaestionem_incipere(&index->quaesitio,
                    index->semen, index->mores, c_x, c_z);
                redde aderant;
            }
        }
    }
    redde FALSUM;
}

b32
castra_index_quietus (
    constans CastraIndex* index)
{
    i32 k;

    per (k = ZEPHYRUM; k < CASTRA_VICINA; k++)
    {
        si (!index->cellae[k].lecta)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

constans Castra*
castra_proxima (
    constans CastraIndex* index,
                     f32  x,
                     f32  z)
{
    constans Castra* proxima  = NIHIL;
                f32  minima   = 0.0f;
                i32  k;

    per (k = ZEPHYRUM; k < CASTRA_VICINA; k++)
    {
        constans CastraCella* c    = &index->cellae[k];
                         f32  d_x  = c->castra.x - x;
                         f32  d_z  = c->castra.z - z;
                         f32  d    = d_x * d_x + d_z * d_z;

        si (c->adsunt && (!proxima || d < minima))
        {
            proxima  = &c->castra;
            minima   = d;
        }
    }
    redde proxima;
}
