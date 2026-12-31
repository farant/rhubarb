/* ambulator_mundi.c - vide ambulator_mundi.h */

#include "ambulator_mundi.h"
#include "stelae_notae.h"
#include <math.h>

#define CLIVUS_TUTUS     0.9f    /* ubi stetit, ibi manet nisi rupes */
#define CLIVUS_QUAESITI  0.5f
#define SICCUM           0.5f
#define ANULI_PASSUS     4.0f
#define DIRECTIONES      XVI

/* VETUS: campus apertus, silva et mare prope. NOVUS: labrum tofi,
 * castellum et castra in conspectu */
hic_manens constans AmbulatorMundusDatum MUNDI[AMBULATORIS_MUNDI] = {
    { 0, 0, FALSUM, 0, 0, 0, 0 },
    { 7, 256, FALSUM, 0, 129, 1386, 327 },
    { 1, 512, VERUM, 50, 174, 1735, 330 }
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
                s32  gyrus)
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
