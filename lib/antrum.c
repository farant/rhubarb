/* antrum.c - vide antrum.h */

#include "antrum.h"
#include "sors.h"
#include <math.h>
#include <string.h>

#define PI                 3.14159265358979
#define SEMEN_ANTRORUM     0xA47B05
#define CONATUS            CLX       /* puncta per cellam */
#define DIRECTIONES        XII
#define CIRCUITUS          XL       /* conatus circa locum aptum */
#define CLIVUS_LIMINIS     0.45f
#define SILVA_SUMMA        0.75f
#define SICCUM             0.8f      /* supra aquam */
#define RUPES_ORTUS        1.0f      /* a limine introrsum: hic adhuc
                                      * humus esse potest */
#define RUPES_FINIS        5.0f      /* hic paries supra ostium est */
#define PARIES_MINIMUS     3.2f
#define PARIES_SATIS       7.0f
#define BONITAS_MINIMA     3.8f      /* rupes vestita minora tegit */
#define AREA               5.0f      /* ante limen, plana */
#define AREAE_GRADUS       1.1f
#define CELLAE_LATUS       V
/* VIA: porta tota (postes cum facibus) et area ante eam. Post limen
 * rupes ad tenebras portae accedit, non ultra */
#define ANTRUM_AB_SERVATIS 8.0f  /* ne porta loco servato incidat */
#define VIAE_RETRO         0.45f
#define VIAE_LONGITUDO     10.0f
#define VIAE_DIMIDIUM      2.4f
#define VIAE_EXPANSIO      0.12f

interior f32
_altum (
    constans TerrenumRegio* r,
                       f32  x,
                       f32  z)
{
    redde terrenum_altitudo(r, x, z);
}

interior b32
_liber (
    constans TerrenumRegio* r,
                       f32  x,
                       f32  z)
{
    redde terrenum_altitudo(r, x, z)
            > terrenum_aqua_loci(r, x, z) + SICCUM
        && !terrenum_formae_arcent(r, x, z);
}

f32
antrum_locus_aptus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  foras_x,
                       f32  foras_z)
{
    f32 y       = _altum(regio, x, z);
    f32 paries  = PARIES_SATIS;
    f32 pravum  = 0.0f;
    s32 k;

    /* paries: medius et ambo latera post ostium altiora sunt */
    per (k = -I; k <= I; k++)
    {
        f32 latus = (f32)k * ANTRUM_DIMIDIUM * 0.8f;
        f32 altior = _altum(regio,
            x - foras_x * RUPES_FINIS - foras_z * latus,
            z - foras_z * RUPES_FINIS + foras_x * latus) - y;

        si (altior < paries)
        {
            paries = altior;
        }
        si (paries < PARIES_MINIMUS)
        {
            redde 0.0f;
        }
    }
    /* area: ante limen planum et siccum */
    per (k = -I; k <= I; k++)
    {
        f32 latus = (f32)k * ANTRUM_DIMIDIUM;
        i32 j;

        per (j = ZEPHYRUM; j < III; j++)
        {
            f32 ante   = (f32)j * AREA * 0.5f;
            f32 p_x    = x + foras_x * ante - foras_z * latus;
            f32 p_z    = z + foras_z * ante + foras_x * latus;
            f32 error  = (f32)fabs((f64)(_altum(regio, p_x, p_z) - y));

            si (error > AREAE_GRADUS || !_liber(regio, p_x, p_z))
            {
                redde 0.0f;
            }
            pravum = error > pravum ? error : pravum;
        }
    }
    redde paries - pravum * 2.0f;
}

/* arbor aut saxum in area os occluderet */
interior b32
_impeditur (
    constans TerrenumRegio* r,
                       f32  x,
                       f32  z,
                       f32  foras_x,
                       f32  foras_z)
{
    s32 media_x = (s32)floor((f64)((x + foras_x * 2.5f)
        / TERRENUM_CELLA));
    s32 media_z = (s32)floor((f64)((z + foras_z * 2.5f)
        / TERRENUM_CELLA));
    s32 i;
    s32 j;

    per (j = -III; j <= III; j++)
    {
        per (i = -III; i <= III; i++)
        {
            TerrenumRes res;
                    f32 ante;
                    f32 latus;

            si (   !terrenum_res_cellae(r, media_x + i, media_z + j,
                       &res)
                || (res.genus != TERRENUM_RES_ARBOR
                    && res.genus != TERRENUM_RES_SAXUM))
            {
                perge;
            }
            ante   = (res.x - x) * foras_x + (res.z - z) * foras_z;
            latus  = (res.x - x) * foras_z - (res.z - z) * foras_x;
            si (   ante > -2.0f && ante < 6.0f
                && latus > -ANTRUM_DIMIDIUM && latus < ANTRUM_DIMIDIUM)
            {
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

vacuum
antrum_quaestionem_incipere (
    AntrumQuaestio* q,
               i64  semen,
               f32  pars,
               s32  cella_x,
               s32  cella_z)
{
    i64 clavis = (i64)(i32)cella_x * 0x9E3779B1u
        + (i64)(i32)cella_z * 0x85EBCA77u + 0x27D4EB2Fu;

    memset(q, ZEPHYRUM, magnitudo(*q));
    q->cella_x = cella_x;
    q->cella_z = cella_z;
    q->optimum = BONITAS_MINIMA;
    sors_seminare(&q->sors, semen ^ SEMEN_ANTRORUM, clavis);
    q->os.semen  = (i64)sors_proximum(&q->sors) | I;
    q->finita    = sors_f32(&q->sors) >= pars;
}

/* punctum unum cellae tentare. VERUM: locus aptus erat et vicini
 * quaesiti sunt (pretiosum) */
interior b32
_punctum_tentare (
            AntrumQuaestio* q,
    constans TerrenumRegio* regio)
{
    f32 x = ((f32)q->cella_x + 0.05f + 0.9f * sors_f32(&q->sors))
        * ANTRUM_CELLA;
    f32 z = ((f32)q->cella_z + 0.05f + 0.9f * sors_f32(&q->sors))
        * ANTRUM_CELLA;
    b32 aptum = FALSUM;
    i32 j;

    si (   terrenum_clivus(regio, x, z) > CLIVUS_LIMINIS
        || !_liber(regio, x, z)
        || terrenum_silva(regio, x, z) > SILVA_SUMMA)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < DIRECTIONES; j++)
    {
        f64 angulus  = (f64)j * 2.0 * PI / (f64)DIRECTIONES;
        i32 n;

        /* locus vix aptus: circa eum meliores quaeruntur */
        si (!(antrum_locus_aptus(regio, x, z, (f32)sin(angulus),
            (f32)cos(angulus)) > 0.0f))
        {
            perge;
        }
        aptum = VERUM;
        per (n = ZEPHYRUM; n <= CIRCUITUS; n++)
        {
            f32 p_x = n ? x + (sors_f32(&q->sors) - 0.5f) * X : x;
            f32 p_z = n ? z + (sors_f32(&q->sors) - 0.5f) * X : z;
            f64 flexus   = n ? angulus
                + ((f64)sors_f32(&q->sors) - 0.5) : angulus;
            f32 foras_x = (f32)sin(flexus);
            f32 foras_z = (f32)cos(flexus);
            f32 bonitas  = antrum_locus_aptus(regio, p_x, p_z, foras_x,
                foras_z);

            si (   bonitas > q->optimum
                && !_impeditur(regio, p_x, p_z, foras_x, foras_z)
                && terrenum_sedes_vacat(regio, p_x, p_z,
                       ANTRUM_AB_SERVATIS))
            {
                q->optimum     = bonitas;
                q->os.x        = p_x;
                q->os.y        = _altum(regio, p_x, p_z);
                q->os.z        = p_z;
                q->os.foras_x  = foras_x;
                q->os.foras_z  = foras_z;
            }
        }
    }
    redde aptum;
}

b32
antrum_quaestionem_gradui (
            AntrumQuaestio* q,
    constans TerrenumRegio* regio,
                       i32  puncta)
{
    b32 aptum = FALSUM;
    i32 k;

    si (   q->tentata == ZEPHYRUM && !q->finita
        && !terrenum_sedes_licet(regio, TERRENUM_SEDES_ANTRUM,
               q->cella_x, q->cella_z))
    {
        q->finita = VERUM;
    }
    per (k = ZEPHYRUM; k < puncta && !q->finita && !aptum; k++)
    {
        aptum = _punctum_tentare(q, regio);
        q->tentata++;
        q->finita = q->tentata >= CONATUS;
    }
    q->patet = q->optimum > BONITAS_MINIMA;
    redde q->finita;
}

vacuum
antrum_quaestionem_finire (
                    vacuum* status,
    constans TerrenumRegio* regio)
{
    AntrumQuaestio* q = (AntrumQuaestio*)status;

    dum (!antrum_quaestionem_gradui(q, regio, CONATUS))
    {
        /* post locum aptum gradus finitur, quaestio pergit */
    }
}

b32
antrum_cellae (
                       i64  semen,
                       f32  pars,
    constans TerrenumRegio* regio,
                       s32  cella_x,
                       s32  cella_z,
                    Antrum* os)
{
    AntrumQuaestio q;

    antrum_quaestionem_incipere(&q, semen, pars, cella_x, cella_z);
    dum (!antrum_quaestionem_gradui(&q, regio, CONATUS))
    {
        /* post locum aptum gradus finitur, quaestio pergit */
    }
    *os = q.os;
    redde q.patet;
}

vacuum
antra_incipere (
    Antra* a,
      i64  semen)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->semen  = semen;
    a->pars   = 1.0f;
}

interior s32
_cella (
    f32 v)
{
    redde (s32)floor((f64)(v / ANTRUM_CELLA));
}

/* cella (c_x, c_z) semper eundem locum memoriae tenet */
interior i32
_locus (
    s32 c_x,
    s32 c_z)
{
    s32 m_x = ((c_x % CELLAE_LATUS) + CELLAE_LATUS) % CELLAE_LATUS;
    s32 m_z = ((c_z % CELLAE_LATUS) + CELLAE_LATUS) % CELLAE_LATUS;

    redde (i32)(m_z * CELLAE_LATUS + m_x);
}

b32
antra_cellam_petere (
    constans Antra* a,
               f32  x,
               f32  z,
               s32* cella_x,
               s32* cella_z)
{
    s32 media_x = _cella(x);
    s32 media_z = _cella(z);
    s32 ordo;
    s32 i;
    s32 j;

    /* anuli a medio: proxima primum */
    per (ordo = ZEPHYRUM; ordo <= II; ordo++)
    {
        per (j = -ordo; j <= ordo; j++)
        {
            per (i = -ordo; i <= ordo; i++)
            {
                             s32  c_x  = media_x + i;
                             s32  c_z  = media_z + j;
            constans AntrumCella* c    = &a->cellae[_locus(c_x, c_z)];

                si (c->lecta && c->cella_x == c_x && c->cella_z == c_z)
                {
                    perge;
                }
                *cella_x = c_x;
                *cella_z = c_z;
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

b32
antra_curare (
                     Antra* a,
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    AntrumCella* c;
            s32  c_x;
            s32  c_z;

    si (!antra_cellam_petere(a, x, z, &c_x, &c_z))
    {
        redde FALSUM;
    }
    c           = &a->cellae[_locus(c_x, c_z)];
    c->cella_x  = c_x;
    c->cella_z  = c_z;
    c->lecta    = VERUM;
    c->patet    = antrum_cellae(a->semen, a->pars, regio, c_x, c_z,
        &c->os);
    redde c->patet;
}

b32
antra_responsum_ponere (
                      Antra* a,
    constans AntrumQuaestio* q)
{
    AntrumCella* c = &a->cellae[_locus(q->cella_x, q->cella_z)];

    c->cella_x  = q->cella_x;
    c->cella_z  = q->cella_z;
    c->lecta    = VERUM;
    c->patet    = q->patet;
    c->os       = q->os;
    redde c->patet;
}

b32
antra_quieta (
    constans Antra* a)
{
    i32 k;

    per (k = ZEPHYRUM; k < ANTRA_VICINA; k++)
    {
        si (!a->cellae[k].lecta)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

b32
antra_circa_nota (
    constans Antra* a,
               f32  x,
               f32  z,
               f32  radius)
{
    s32 c_x;
    s32 c_z;

    per (c_z = _cella(z - radius); c_z <= _cella(z + radius); c_z++)
    {
        per (c_x = _cella(x - radius); c_x <= _cella(x + radius); c_x++)
        {
            constans AntrumCella* c = &a->cellae[_locus(c_x, c_z)];

            si (!c->lecta || c->cella_x != c_x || c->cella_z != c_z)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

constans Antrum*
antra_proximum (
    constans Antra* a,
               f32  x,
               f32  z)
{
    constans Antrum* proximum  = NIHIL;
                f32  minima    = 0.0f;
                i32  k;

    per (k = ZEPHYRUM; k < ANTRA_VICINA; k++)
    {
        constans AntrumCella* c    = &a->cellae[k];
                         f32  d_x  = c->os.x - x;
                         f32  d_z  = c->os.z - z;
                         f32  d    = d_x * d_x + d_z * d_z;

        si (c->patet && (!proximum || d < minima))
        {
            proximum  = &c->os;
            minima    = d;
        }
    }
    redde proximum;
}

vacuum
antrum_apertura (
      constans Antrum* os,
     TerrenumApertura* apertura)
{
    apertura->x          = os->x;
    apertura->z          = os->z;
    apertura->foras_x    = os->foras_x;
    apertura->foras_z    = os->foras_z;
    apertura->retro      = VIAE_RETRO;
    apertura->longitudo  = VIAE_LONGITUDO;
    apertura->dimidium   = VIAE_DIMIDIUM;
    apertura->expansio   = VIAE_EXPANSIO;
}
