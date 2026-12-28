/* saltator_sonus.c - vide saltator_sonus.h */

#include "saltator_sonus.h"
#include "lectiones.h"
#include "sonitus.h"
#include <stdio.h>
#include <string.h>

#define HORA                9.0f
#define TEMPUS_ANNI         I
/* celeritas cadendi infra quam descensus tacet, et plena */
#define LAPSUS_MINIMUS      4.0f
#define LAPSUS_PLENUS       18.0f

hic_manens constans structura {
    constans character* titulus;
                   f32  lucrum;
      SonitusParametra  p;
} EFFECTUS[SALTATOR_SONI] = {
    /*   forma impet mora ictus remis freq cliv accel vib vibc saltus
     *   salt_t offic offcl grav acuta grad ret ampl varietas */
    { "saltator_saltus", 0.5f, { 0.0f, 0.004f, 0.05f, 0.0f, 0.13f,
        260.0f, 5.0f, -8.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.35f, 0.4f,
        3500.0f, 0.0f, 0.0f, 0.0f, 0.30f, 0.0f } },
    { "saltator_descensus", 0.7f, { 3.0f, 0.001f, 0.02f, 0.4f, 0.12f,
        130.0f, -5.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        500.0f, 0.0f, 0.0f, 0.0f, 0.55f, 0.0f } },
    { "saltator_nummus", 0.5f, { 0.0f, 0.002f, 0.10f, 0.2f, 0.22f,
        988.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.335f, 0.07f, 0.5f, 0.0f,
        6000.0f, 0.0f, 0.0f, 0.0f, 0.25f, 0.0f } },
    { "saltator_statio", 0.5f, { 3.0f, 0.005f, 0.20f, 0.0f, 0.35f,
        523.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.5f, 0.12f, 0.5f, 0.0f,
        5000.0f, 0.0f, 0.0f, 0.0f, 0.40f, 0.0f } },
    { "saltator_damnum", 0.6f, { 0.0f, 0.002f, 0.10f, 0.3f, 0.30f,
        330.0f, -3.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, -0.5f,
        2200.0f, 0.0f, 0.0f, 0.0f, 0.32f, 0.0f } },
    { "saltator_victoria", 0.6f, { 0.0f, 0.005f, 0.55f, 0.0f, 0.60f,
        523.0f, 0.0f, 0.0f, 0.25f, 6.0f, 1.5f, 0.18f, 0.5f, 0.0f,
        5000.0f, 0.0f, 0.0f, 0.0f, 0.30f, 0.0f } }
};

#define SEMPER  { 0.0f, 0.0f }

/* fundus semper idem: hora et tempus anni nihil mutant */
hic_manens constans SonusLociStratum STRATA[] = {
    { "ventus", "ventus", SONUS_LOCI_CONTINUUM, 0.16f,
        { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0.0f, 0.0f,
        { SEMPER, SEMPER, SEMPER, SEMPER, SEMPER, SEMPER }, 0.0f,
        0.0f },
    { "frondes", "frondes", SONUS_LOCI_CONTINUUM, 0.12f,
        { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0.0f, 0.0f,
        { SEMPER, SEMPER, SEMPER, SEMPER, SEMPER, SEMPER }, 0.0f,
        0.0f },
    { "aves", "aves_mane", SONUS_LOCI_CONTINUUM, 0.14f,
        { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0.0f, 0.0f,
        { SEMPER, SEMPER, SEMPER, SEMPER, SEMPER, SEMPER }, 0.0f,
        0.0f }
};

/* contextus: BibliothecaRerum aut NIHIL (nullae plagulae) */
interior b32
_viam_soni (
              vacuum* contextus,
  constans character* fons,
           character* via,
                 i32  mensura)
{
    character plagula[CXXVIII];

    via[ZEPHYRUM] = '\0';
    si (!contextus || strlen(fons) > C)
    {
        redde FALSUM;
    }
    sprintf(plagula, "soni/%s.wav", fons);
    redde bibliotheca_rerum_invenire(
        (constans BibliothecaRerum*)contextus,
        BIBLIOTHECA_RERUM_COMMUNIA, plagula, NIHIL, via, mensura);
}

interior vacuum
_locum_legere (
           vacuum* contextus,
   SonusLociLocus* locus)
{
    (vacuum)contextus;
    memset(locus->factores, ZEPHYRUM, magnitudo(locus->factores));
}

b32
saltator_sonum_aperire (
         SaltatorSonus* s,
               Piscina* piscina,
    constans character* res,
                   b32  sine_rebus,
                   f32  volumen)
{
    SonusAmbiensForma forma;
                  i32 k;

    memset(s, ZEPHYRUM, magnitudo(*s));
    s->in_solo = VERUM;
    si (!(volumen > 0.0f))
    {
        redde FALSUM;
    }
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    si (!sine_rebus)
    {
        (vacuum)bibliotheca_rerum_aperire(&s->bibliotheca, res,
            lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
        forma.contextus = &s->bibliotheca;
    }
    forma.titulus  = "saltator";
    forma.strata   = STRATA;
    forma.numerus      = (i32)(magnitudo(STRATA)
        / magnitudo(STRATA[ZEPHYRUM]));
    forma.semen        = I;
    forma.volumen      = volumen;
    forma.tempus_anni  = TEMPUS_ANNI;
    forma.via          = _viam_soni;
    si (!sonus_ambiens_initiare(&s->ambiens, &forma, piscina))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < SALTATOR_SONI; k++)
    {
        (vacuum)sonus_brevis_parare(&s->ambiens, EFFECTUS[k].titulus,
            &EFFECTUS[k].p, (i64)(k + I), &s->breves[k]);
    }
    redde sonus_ambiens_aperire(&s->ambiens);
}

i32
saltator_soni_gradus (
    i32 vexilla,
    b32 in_solo_prius,
    b32 in_solo,
    f32 lapsus)
{
    i32 soni = ZEPHYRUM;

    si (vexilla & SALTATOR_VICIT)
    {
        redde I << SALTATOR_SONUS_VICTORIA;
    }
    si (vexilla & SALTATOR_MORTUUS)
    {
        /* resurgit: descensus eius gradus non auditur */
        redde I << SALTATOR_SONUS_DAMNUM;
    }
    soni |= vexilla & SALTATOR_SALUIT ? I << SALTATOR_SONUS_SALTUS
        : ZEPHYRUM;
    soni |= vexilla & SALTATOR_CEPIT ? I << SALTATOR_SONUS_NUMMUS
        : ZEPHYRUM;
    soni |= vexilla & SALTATOR_STETIT ? I << SALTATOR_SONUS_STATIO
        : ZEPHYRUM;
    soni |= in_solo && !in_solo_prius && lapsus > LAPSUS_MINIMUS
        ? I << SALTATOR_SONUS_DESCENSUS : ZEPHYRUM;
    redde soni;
}

vacuum
saltator_sonum_gradui (
             SaltatorSonus* s,
    constans SaltatorLudus* ludus,
                       i32  vexilla)
{
    i32 soni = saltator_soni_gradus(vexilla, s->in_solo,
        ludus->lusor.in_solo, s->lapsus);
    i32 k;

    per (k = ZEPHYRUM; k < SALTATOR_SONI; k++)
    {
        f32 lucrum = EFFECTUS[k].lucrum;

        si (!(soni & ((i32)I << k)))
        {
            perge;
        }
        si (k == SALTATOR_SONUS_DESCENSUS && s->lapsus < LAPSUS_PLENUS)
        {
            lucrum *= s->lapsus / LAPSUS_PLENUS;
        }
        s->sonati[k]++;
        (vacuum)sonus_brevis_sonare(&s->ambiens, &s->breves[k], lucrum,
            0.0f);
    }
    s->in_solo  = ludus->lusor.in_solo;
    s->lapsus   = -ludus->lusor.vy;
}

vacuum
saltator_sonum_curare (
    SaltatorSonus* s,
              s64  ms)
{
    (vacuum)sonus_ambiens_curare(&s->ambiens, TEMPUS_ANNI, HORA, ms,
        _locum_legere, NIHIL);
}

vacuum
saltator_sonum_claudere (
    SaltatorSonus* s)
{
    sonus_ambiens_claudere(&s->ambiens);
}
