/* terrenum_vivum.c - terra infinita circa punctum quod movetur
 * Vide terrenum_vivum.h. */

#include "terrenum_vivum.h"
#include <string.h>

/* foramen lene: unitates in secunda */
#define FORAMINIS_CELERITAS  48.0f

/* HORIZON: tesserae MXXIV unitatum, VIII in quamque partem (circa
 * 8700 unitates); vertices paulum demissi ne cum terra longinqua in
 * ora foraminis certent */
#define HORIZONTIS_LATUS     1024.0f
#define HORIZONTIS_RADIUS    VIII
#define HORIZONTIS_DEMISSIO  4.0f

vacuum
terrenum_vivum_initiare (
               TerrenumVivum* v,
                     Piscina* piscina,
    TerrenumTesseraeDimissio  dimissio,
                      vacuum* contextus,
         TerrenumVivumMetrum  metrum)
{
    memset(v, ZEPHYRUM, magnitudo(*v));
    v->piscina    = piscina;
    v->dimissio   = dimissio;
    v->contextus  = contextus;
    v->metrum     = metrum;
}

b32
terrenum_vivum_parare (
             TerrenumVivum* v,
    constans TerrenumRegio* regio,
                       i32  radius)
{
    v->tesserae = terrenum_tesserae_creare(regio, radius, I,
        v->piscina);
    si (!v->tesserae)
    {
        redde FALSUM;
    }
    terrenum_tesserae_dimissionem_ponere(v->tesserae, v->dimissio,
        v->contextus);
    redde VERUM;
}

b32
terrenum_vivum_longinquam_parare (
             TerrenumVivum* v,
    constans TerrenumRegio* regio,
                       i32  radius)
{
    v->longinqua = terrenum_longinqua_creare(regio, radius, v->piscina);
    v->longinquae_radius = radius;
    terrenum_longinqua_dimissionem_ponere(v->longinqua, v->dimissio,
        v->contextus);
    redde v->longinqua != NIHIL;
}

b32
terrenum_vivum_horizontem_parare (
             TerrenumVivum* v,
    constans TerrenumRegio* regio)
{
    TerrenumLonginquaMensura m;

    memset(&m, ZEPHYRUM, magnitudo(m));
    m.latus       = HORIZONTIS_LATUS;
    m.facies      = XVI;
    m.pixela      = LXIV;
    m.demissio    = HORIZONTIS_DEMISSIO;
    m.horizontis  = VERUM;
    v->horizon    = terrenum_longinqua_creare_mensura(regio,
        HORIZONTIS_RADIUS, v->piscina, &m);
    terrenum_longinqua_dimissionem_ponere(v->horizon, v->dimissio,
        v->contextus);
    redde v->horizon != NIHIL;
}

b32
terrenum_vivum_operarios_parare (
    TerrenumVivum* v,
              s32  operarii)
{
    v->opifices = opifices_creare(operarii, v->piscina);
    si (!v->opifices)
    {
        redde FALSUM;
    }
    terrenum_tesserae_opifices_ponere(v->tesserae, v->opifices);
    terrenum_longinqua_opifices_ponere(v->longinqua, v->opifices);
    terrenum_longinqua_opifices_ponere(v->horizon, v->opifices);
    redde VERUM;
}

MundusSolum*
terrenum_vivum_solum_circa (
    TerrenumVivum* v,
              f32  x,
              f32  z)
{
    MundusSolum* solum;
            i32  k;

    (vacuum)terrenum_tesserae_curare(v->tesserae, x, z, IX);
    solum = terrenum_tesserae_solum(v->tesserae);
    /* rupes vestitae: fenestra gressus moles tesserarum suarum
     * exspectat (una per vocatum) */
    per (k = ZEPHYRUM; !solum && k < XXXII; k++)
    {
        (vacuum)terrenum_tesserae_curare(v->tesserae, x, z, I);
        solum = terrenum_tesserae_solum(v->tesserae);
    }
    redde solum;
}

vacuum
terrenum_vivum_incipere (
    TerrenumVivum* v)
{
    TerrenumTesseraeNumeri numeri;

    si (!v->tesserae)
    {
        redde;
    }
    terrenum_tesserae_numeri(v->tesserae, &numeri);
    v->vestitae    = numeri.vestitae;
    v->initium_ms  = v->metrum();
}

vacuum
terrenum_vivum_longe_curare (
    TerrenumVivum* v,
              f32  x,
              f32  z,
              s64  nunc,
              f32  ora)
{
    /* foramen terrae longinquae: quadratum ubi tesserae propinquae
     * OMNES vivunt, una facie lata contractum (ibi utraque pinguntur:
     * nullus hiatus) */
    f32 facies = TERRENUM_LONGINQUA_LATUS
        / (f32)TERRENUM_LONGINQUA_FACIES;
    f32 meta[IV];
    s64 ms;

    si (!v->tesserae || !v->longinqua)
    {
        redde;
    }
    (vacuum)terrenum_longinqua_curare(v->longinqua, x, z);
    memset(meta, ZEPHYRUM, magnitudo(meta));
    si (terrenum_tesserae_quadratum_vivum(v->tesserae, x, z,
        &meta[ZEPHYRUM], &meta[I], &meta[II], &meta[III]))
    {
        meta[ZEPHYRUM]  += facies;
        meta[I]         += facies;
        meta[II]        -= facies;
        meta[III]       -= facies;
    }
    si (ora > 0.0f)
    {
        /* foramen lene: latera ad metam FORAMINIS_CELERITAS
         * unitatibus in secunda eunt; extra metam minus quam tessera
         * una (anulus servatus) manere licet */
        f32 secundae = (f32)(nunc - v->foraminis_tempus) / 1000.0f;

        si (secundae < 0.0f || secundae > 0.25f)
        {
            secundae = 0.25f;
        }
        terrenum_longinqua_foramen_lenire(v->foramen, meta,
            FORAMINIS_CELERITAS * secundae,
            TERRENUM_TESSERAE_LATUS - facies - 1.0f);
        v->foraminis_tempus = nunc;
    }
    alioquin
    {
        memcpy(v->foramen, meta, magnitudo(meta));
    }
    si (v->horizon)
    {
        /* foramen horizontis: quadratum tesserarum longinquarum circa
         * focum, media tessera contractum; ubi terra longinqua adhuc
         * struitur (initio, aut volanti) quadrato VIVO coercetur, ne
         * inter eam et horizontem hiatus pateat */
        f32 radius = ((f32)v->longinquae_radius - 0.5f)
            * TERRENUM_LONGINQUA_LATUS;
        f32 dimidia = 0.5f * TERRENUM_LONGINQUA_LATUS;
        f32 vivum[IV];
        i32 k;

        (vacuum)terrenum_longinqua_curare(v->horizon, x, z);
        v->foramen_horizontis[ZEPHYRUM]  = x - radius;
        v->foramen_horizontis[I]         = z - radius;
        v->foramen_horizontis[II]        = x + radius;
        v->foramen_horizontis[III]       = z + radius;
        si (!terrenum_longinqua_quadratum_vivum(v->longinqua, x, z,
            vivum))
        {
            memset(v->foramen_horizontis, ZEPHYRUM,
                magnitudo(v->foramen_horizontis));
        }
        alioquin
        {
            per (k = ZEPHYRUM; k < II; k++)
            {
                f32 minimum = vivum[k] + dimidia;
                f32 maximum = vivum[k + II] - dimidia;

                si (v->foramen_horizontis[k] < minimum)
                {
                    v->foramen_horizontis[k] = minimum;
                }
                si (v->foramen_horizontis[k + II] > maximum)
                {
                    v->foramen_horizontis[k + II] = maximum;
                }
            }
        }
    }
    ms                = v->metrum() - v->initium_ms;
    v->ms_longinquae  += ms;
    si (ms > v->ms_longinquae_maximum)
    {
        v->ms_longinquae_maximum = ms;
    }
    v->initium_ms = v->metrum();
}

b32
terrenum_vivum_prope_curare (
    TerrenumVivum* v,
              f32  x,
              f32  z,
              f32  gressus_x,
              f32  gressus_z)
{
    TerrenumTesseraeNumeri numeri;
                       s64 ms;

    si (!v->tesserae)
    {
        redde FALSUM;
    }
    si (terrenum_tesserae_curare_circa(v->tesserae, x, z, gressus_x,
        gressus_z, I) == ZEPHYRUM)
    {
        /* nulla tessera soli structa: fortasse moles rupis una */
        ms = v->metrum() - v->initium_ms;
        terrenum_tesserae_numeri(v->tesserae, &numeri);
        si (numeri.vestitae == v->vestitae)
        {
            redde FALSUM;
        }
        v->ms_molium += ms;
        v->moles_structae++;
        si (ms > v->ms_molis_maximum)
        {
            v->ms_molis_maximum = ms;
        }
        redde VERUM;
    }
    ms                = v->metrum() - v->initium_ms;
    v->ms_tesserarum  += ms;
    v->tesserae_in_quadro++;
    si (ms > v->ms_tesserae_maximum)
    {
        v->ms_tesserae_maximum = ms;
    }
    redde VERUM;
}

f32
terrenum_vivum_propinqua_usque (
    constans TerrenumVivum* v,
                       f32  x,
                       f32  z)
{
    f32 q[IV];
    f32 minimum;

    si (!v->tesserae || !terrenum_tesserae_quadratum_vivum(v->tesserae,
        x, z, &q[ZEPHYRUM], &q[I], &q[II], &q[III]))
    {
        redde 0.0f;
    }
    minimum = x - q[ZEPHYRUM];
    minimum = z - q[I] < minimum ? z - q[I] : minimum;
    minimum = q[II] - x < minimum ? q[II] - x : minimum;
    redde q[III] - z < minimum ? q[III] - z : minimum;
}

i32
terrenum_vivum_opera_pendentia (
    constans TerrenumVivum* v)
{
    OpificesNumeri n;

    si (!v->opifices)
    {
        redde ZEPHYRUM;
    }
    opifices_numeri(v->opifices, &n);
    redde n.exspectantia + n.laborantia + n.parata;
}

vacuum
terrenum_vivum_claudere (
    TerrenumVivum* v)
{
    /* copiae prius (opera pendentia abiciunt), deinde ordo */
    terrenum_longinqua_destruere(v->longinqua);
    v->longinqua = NIHIL;
    terrenum_longinqua_destruere(v->horizon);
    v->horizon = NIHIL;
    /* tesserae destructae manent (numeri earum adhuc leguntur) */
    terrenum_tesserae_destruere(v->tesserae);
    opifices_destruere(v->opifices);
    v->opifices = NIHIL;
}
