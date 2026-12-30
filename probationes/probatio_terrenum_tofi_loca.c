/* probatio_terrenum_tofi_loca.c - mundi probationis tofi
 * (terrenum_tofi_loca.h): proprietates formae, plura semina
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "terrenum_tofi_loca.h"

#define SEMINA  V

/* transitus ab occidente ad orientem ad z datum: quot valles, quam
 * lata terra alta inter duas primas */
interior i32
_valles (
    constans TerrenumTofiLocus* l,
                           f32  z,
                           f32* inter)
{
    b32 in_valle   = FALSUM;
    i32 numerus    = ZEPHYRUM;
    f32 exitus     = 0.0f;
    f32 x;

    *inter = 0.0f;
    per (x = -160.0f; x < 160.0f; x += 0.25f)
    {
        b32 nunc = terrenum_tofi_loci_ripa(l, x, z) < 0.0f;

        si (nunc && !in_valle)
        {
            numerus++;
            si (numerus == II)
            {
                *inter = x - exitus;
            }
        }
        si (!nunc && in_valle)
        {
            exitus = x;
        }
        in_valle = nunc;
    }
    redde numerus;
}

interior vacuum
_sectio_vallis (
    CredoContextus* c)
{
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
        TerrenumRegio     regio = terrenum_regio(semen,
            TERRENUM_PLAGA_PINETUM);
        TerrenumTofiLocus l;
        f32               z;
        f32               inter;

        CREDO_VERUM (terrenum_tofi_locum_ponere(TERRENUM_TOFI_VALLIS,
            &regio, &l));
        per (z = -300.0f; z <= 300.0f; z += 20.0f)
        {
            b32 aqua = FALSUM;
            f32 x;

            CREDO_AEQUALIS_I32 (_valles(&l, z, &inter), I);
            per (x = -90.0f; x <= 90.0f; x += 0.5f)
            {
                f32 h    = terrenum_altitudo(&regio, x, z) - l.aqua;
                f32 ripa = terrenum_tofi_loci_ripa(&l, x, z);

                aqua = aqua || h < 0.0f;
                /* planities alta et fere plana; imum humile */
                CREDO_VERUM (ripa < 12.0f || (h > 27.0f && h < 35.0f));
                CREDO_VERUM (ripa > 0.0f || h < 6.0f);
            }
            /* rivus ubique fluit */
            CREDO_VERUM (aqua);
        }
    }
}

interior vacuum
_sectio_lingua (
    CredoContextus* c)
{
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
        TerrenumRegio     regio = terrenum_regio(semen,
            TERRENUM_PLAGA_PINETUM);
        TerrenumTofiLocus l;
        f32               cervix;
        f32               venter;
        f32               inter;

        CREDO_VERUM (terrenum_tofi_locum_ponere(TERRENUM_TOFI_LINGUA,
            &regio, &l));
        CREDO_AEQUALIS_I32 (_valles(&l, 40.0f, &inter), I);
        CREDO_AEQUALIS_I32 (_valles(&l, -100.0f, &venter), II);
        CREDO_AEQUALIS_I32 (_valles(&l, -190.0f, &cervix), II);
        /* via per cervicem transit, lingua ipsa multo latior */
        CREDO_VERUM (cervix > 8.0f);
        CREDO_VERUM (cervix < 30.0f);
        CREDO_VERUM (venter > 2.0f * cervix);
    }
}

/* terra propinqua et longinqua (nuda) eadem: aliter spinae procul */
interior vacuum
_sectio_terra (
    CredoContextus* c)
{
    TerrenumRegio     regio = terrenum_regio(VII,
        TERRENUM_PLAGA_PINETUM);
    TerrenumTofiLocus l;
    f32               x;

    (vacuum)c;
    CREDO_VERUM (terrenum_tofi_locum_ponere(TERRENUM_TOFI_LINGUA,
        &regio, &l));
    per (x = -900.0f; x < 900.0f; x += 7.3f)
    {
        f32 h = terrenum_tofi_loci_altitudo(&l, x, x * 0.7f);

        CREDO_VERUM (terrenum_altitudo(&regio, x, x * 0.7f) == h);
        CREDO_VERUM (terrenum_altitudo_nuda(&regio, x, x * 0.7f) == h);
    }
}

interior vacuum
_sectio_nihil (
    CredoContextus* c)
{
    TerrenumRegio     regio = terrenum_regio(I,
        TERRENUM_PLAGA_PINETUM);
    TerrenumTofiLocus l;

    (vacuum)c;
    CREDO_AEQUALIS_I32 (terrenum_tofi_locus_ex_titulo("vallis"),
        TERRENUM_TOFI_VALLIS);
    CREDO_AEQUALIS_I32 (terrenum_tofi_locus_ex_titulo("lingua"),
        TERRENUM_TOFI_LINGUA);
    CREDO_AEQUALIS_I32 (terrenum_tofi_locus_ex_titulo("mons"),
        TERRENUM_TOFI_LOCORUM);
    CREDO_AEQUALIS_I32 (terrenum_tofi_locus_ex_titulo(NIHIL),
        TERRENUM_TOFI_LOCORUM);
    CREDO_FALSUM (terrenum_tofi_locum_ponere(TERRENUM_TOFI_LOCORUM,
        &regio, &l));
    CREDO_FALSUM (terrenum_tofi_locum_ponere(ZEPHYRUM, NIHIL, &l));
    CREDO_FALSUM (terrenum_tofi_locum_ponere(ZEPHYRUM, &regio, NIHIL));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "vallis", _sectio_vallis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lingua", _sectio_lingua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "terra", _sectio_terra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nihil", _sectio_nihil, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum_tofi_loca", SECTIONES);
}
