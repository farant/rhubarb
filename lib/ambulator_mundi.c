/* ambulator_mundi.c - vide ambulator_mundi.h */

#include "ambulator_mundi.h"
#include "stelae_notae.h"
#include <math.h>
#include <string.h>

#define CLIVUS_TUTUS     0.9f    /* ubi stetit, ibi manet nisi rupes */
#define CLIVUS_QUAESITI  0.5f
#define SICCUM           0.5f
#define ANULI_PASSUS     4.0f
#define DIRECTIONES      XVI
#define LIBERI_PASSUS    0.5f     /* inter anulos loci liberi */
#define EXITUS_LATUS     XXXIII   /* semipassus: octo unitates */
#define EXITUS_MEDIUM    XVI
#define GRADUS_EXITUS    0.6f     /* ascensus pedibus */
#define SOLO_PROPE       1.5f     /* via super solum incisum iacet */
#define EXTRA_OPUS       3.0f     /* extra oppidum rupes ut erat */

/* VETUS: campus apertus, silva et mare prope. NOVUS: labrum tofi,
 * castellum et castra in conspectu */
hic_manens constans AmbulatorMundusDatum MUNDI[AMBULATORIS_MUNDI] = {
    { 0, 0, FALSUM, 0, 0, 0, 0, 0 },
    { 7, 256, FALSUM, 0, 129, 1386, 327, 0 },
    { 1, 512, VERUM, 50, 174, 1735, 330, 2 }
};

AmbulatorMundus
ambulator_mundus_petitus (
    s64 insula)
{
    si (insula < ZEPHYRUM)
    {
        redde AMBULATOR_MUNDUS_ORDINARIUS;
    }
    redde insula > ZEPHYRUM ? AMBULATOR_MUNDUS_NOVUS
        : AMBULATOR_MUNDUS_VETUS;
}

AmbulatorMundus
ambulator_mundus_notus (
    s64 semen,
    s64 latus,
    b32 ex_saxis)
{
    i32 k;

    per (k = (i32)AMBULATOR_MUNDUS_VETUS; k < (i32)AMBULATORIS_MUNDI;
        k++)
    {
        si (   semen                == (s64)MUNDI[k].semen
            && latus                == (s64)MUNDI[k].latus
            && (ex_saxis != FALSUM) == (MUNDI[k].ex_saxis != FALSUM))
        {
            redde (AmbulatorMundus)k;
        }
    }
    redde AMBULATOR_MUNDUS_ALIUS;
}

constans AmbulatorMundusDatum*
ambulator_mundus_datum (
    AmbulatorMundus mundus)
{
    redde mundus == AMBULATOR_MUNDUS_VETUS
        || mundus == AMBULATOR_MUNDUS_NOVUS ? &MUNDI[mundus] : NIHIL;
}

PossessionesLocus*
ambulator_mundi_locus (
    AmbulatorMundus  mundus,
       Possessiones* p)
{
    redde mundus == AMBULATOR_MUNDUS_VETUS ? &p->locus
        : mundus == AMBULATOR_MUNDUS_NOVUS ? &p->locus_insulae : NIHIL;
}

b32
ambulator_mundi_locus_valet (
          AmbulatorMundus  mundus,
    constans Possessiones* p)
{
    constans AmbulatorMundusDatum* d = ambulator_mundus_datum(mundus);
       constans PossessionesLocus* l
           = mundus == AMBULATOR_MUNDUS_NOVUS ? &p->locus_insulae
           : &p->locus;

    redde d && l->notus && l->terrenum == d->semen
        && l->orbis == stelae_orbis_clavis(d->latus, d->ex_saxis)
        && l->gyrus >= ZEPHYRUM && l->gyrus < 360;
}

vacuum
ambulator_mundi_locum_notare (
    AmbulatorMundus  mundus,
       Possessiones* p,
                f32  x,
                f32  z,
                s32  gyrus,
                b32  oppidum)
{
    constans AmbulatorMundusDatum* d = ambulator_mundus_datum(mundus);
                PossessionesLocus* l = ambulator_mundi_locus(mundus, p);

    si (!d || !l)
    {
        redde;
    }
    l->notus     = I;
    l->terrenum  = d->semen;
    l->orbis     = stelae_orbis_clavis(d->latus, d->ex_saxis);
    l->x         = (s32)floor((f64)x * 100.0 + 0.5);
    l->z         = (s32)floor((f64)z * 100.0 + 0.5);
    l->gyrus     = gyrus;
    l->oppidum   = oppidum ? I : ZEPHYRUM;
}

interior b32
_tutum (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  siccum,
                       f32  clivus)
{
    redde terrenum_altitudo(regio, x, z)
            >= terrenum_aqua_loci(regio, x, z) + siccum
        && terrenum_clivus(regio, x, z) <= clivus;
}

b32
ambulator_mundi_solum_tutum (
    constans TerrenumRegio* regio,
                       f32* x,
                       f32* z)
{
    f32 radius;
    i32 k;

    si (_tutum(regio, *x, *z, 0.0f, CLIVUS_TUTUS))
    {
        redde VERUM;
    }
    per (radius = ANULI_PASSUS; radius <= AMBULATOR_MUNDI_TUTUM;
         radius += ANULI_PASSUS)
    {
        per (k = ZEPHYRUM; k < DIRECTIONES; k++)
        {
            f64 angulus  = (f64)k * 2.0 * 3.14159265358979
                / (f64)DIRECTIONES;
            f32 p_x = *x + (f32)sin(angulus) * radius;
            f32 p_z = *z + (f32)cos(angulus) * radius;

            si (_tutum(regio, p_x, p_z, SICCUM, CLIVUS_QUAESITI))
            {
                *x = p_x;
                *z = p_z;
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

/* libra ubi stetur: in tabula gressus, aut (solum NIHIL) in terra nuda,
 * qualis ante oppidum erat */
interior b32
_gradus_libra (
      constans MundusSolum* solum,
    constans TerrenumRegio* regio,
                       f32  radius,
                       f32  x,
                       f32  z,
                       f32* y)
{
    si (!solum)
    {
        *y = terrenum_altitudo_nuda(regio, x, z);
        redde VERUM;
    }
    redde mundus_solum_stare(solum, x, z, radius)
        && mundus_solum_altitudo(solum, x, z, y);
}

/* ex (x, z) ad octo unitates pedibus exiri potest: non in fovea inter
 * domos est. @solum NIHIL: in terra nuda */
interior b32
_exitur (
      constans MundusSolum* solum,
    constans TerrenumRegio* regio,
                       f32  radius,
                       f32  x,
                       f32  z)
{
    hic_manens constans s32 D_X[IV] = { 1, -1, 0, 0 };
    hic_manens constans s32 D_Z[IV] = { 0, 0, 1, -1 };
                         i8 visa[EXITUS_LATUS * EXITUS_LATUS];
                        s32 agmen[EXITUS_LATUS * EXITUS_LATUS];
                        s32 caput = ZEPHYRUM;
                        s32 cauda = I;

    memset(visa, ZEPHYRUM, magnitudo(visa));
    agmen[ZEPHYRUM] = EXITUS_MEDIUM * EXITUS_LATUS + EXITUS_MEDIUM;
    visa[agmen[ZEPHYRUM]] = I;
    dum (caput < cauda)
    {
        s32 a = agmen[caput] % EXITUS_LATUS;
        s32 b = agmen[caput] / EXITUS_LATUS;
        f32 y = 0.0f;
        s32 k;

        caput++;
        si (   a == ZEPHYRUM || b == ZEPHYRUM || a == EXITUS_LATUS - I
            || b == EXITUS_LATUS - I)
        {
            redde VERUM;
        }
        (vacuum)_gradus_libra(solum, regio, radius, x + (f32)(a
            - EXITUS_MEDIUM) * 0.5f, z + (f32)(b - EXITUS_MEDIUM)
            * 0.5f, &y);
        per (k = ZEPHYRUM; k < IV; k++)
        {
            s32 q = agmen[caput - I] + D_Z[k] * EXITUS_LATUS
                + D_X[k];
            f32 p_x  = x + (f32)(a + D_X[k] - EXITUS_MEDIUM) * 0.5f;
            f32 p_z  = z + (f32)(b + D_Z[k] - EXITUS_MEDIUM) * 0.5f;
            f32 h    = 0.0f;

            si (   !visa[q]
                && _gradus_libra(solum, regio, radius, p_x, p_z, &h)
                && fabs((f64)(h - y)) < GRADUS_EXITUS)
            {
                visa[q]         = I;
                agmen[cauda++]  = q;
            }
        }
    }
    redde FALSUM;
}

/* stari licet; cum regione: in solo nudo, sicco, unde exitur.
 * @servatus: locus ubi persona iam stabat: aqua et fovea quae ante
 * oppidum erant eam non movent */
interior b32
_liberum (
      constans MundusSolum* solum,
    constans TerrenumRegio* regio,
                       f32  radius,
                       b32  servatus,
                       f32  x,
                       f32  z)
{
    f32 y = 0.0f;
    f32 aqua;

    si (   !mundus_solum_stare(solum, x, z, radius)
        || !mundus_solum_altitudo(solum, x, z, &y))
    {
        redde FALSUM;
    }
    si (   !regio || (servatus
            && terrenum_formae_spatium(regio, x, z) > EXTRA_OPUS))
    {
        redde VERUM;
    }
    aqua = terrenum_aqua_loci(regio, x, z);
    redde fabs((f64)(y - terrenum_altitudo(regio, x, z))) < SOLO_PROPE
        && (y > aqua || (servatus
            && terrenum_altitudo_nuda(regio, x, z) <= aqua))
        && (_exitur(solum, regio, radius, x, z)
            || (servatus && !_exitur(NIHIL, regio, radius, x, z)));
}

interior b32
_liberum_quaerere (
      constans MundusSolum* solum,
    constans TerrenumRegio* regio,
                       f32  radius,
                       f32* x,
                       f32* z)
{
    f32 anulus;

    per (anulus = LIBERI_PASSUS; anulus <= AMBULATOR_MUNDI_LIBERUM;
         anulus += LIBERI_PASSUS)
    {
        i32 n = (i32)(anulus * 8.0f) + VIII;
        i32 k;

        per (k = ZEPHYRUM; k < n; k++)
        {
            f64 angulus  = (f64)k * 2.0 * 3.14159265358979 / (f64)n;
            f32 p_x      = *x + (f32)sin(angulus) * anulus;
            f32 p_z      = *z + (f32)cos(angulus) * anulus;

            si (_liberum(solum, regio, radius, FALSUM, p_x, p_z))
            {
                *x = p_x;
                *z = p_z;
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

b32
ambulator_mundi_locum_liberum (
      constans MundusSolum* solum,
    constans TerrenumRegio* regio,
                       f32  radius,
                       b32  vetus,
                       f32* x,
                       f32* z)
{
    si (!solum || !regio || !x || !z)
    {
        redde FALSUM;
    }
    redde _liberum(solum, vetus ? regio : NIHIL, radius, VERUM, *x, *z)
        || _liberum_quaerere(solum, regio, radius, x, z)
        || _liberum_quaerere(solum, NIHIL, radius, x, z);
}
