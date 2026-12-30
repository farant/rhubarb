/* vorago_sonus.c - vide vorago_sonus.h */

#include "vorago_sonus.h"
#include <string.h>

#define HORA         9.0f
#define TEMPUS_ANNI  I

#define SEMPER  { 0.0f, 0.0f }

/* exitus stratum poscit; hoc numquam sonat */
hic_manens constans SonusLociStratum STRATA[] = {
    { "silentium", "vorago_silentium", SONUS_LOCI_VOX, 0.0f,
        { 0.0f, 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f,
        { SEMPER, SEMPER, SEMPER, SEMPER, SEMPER, SEMPER }, 60.0f,
        60.0f }
};

/* nullae plagulae */
interior b32
_viam_soni (
              vacuum* contextus,
  constans character* fons,
           character* via,
                 i32  mensura)
{
    (vacuum)contextus;
    (vacuum)fons;
    si (mensura > ZEPHYRUM)
    {
        via[ZEPHYRUM] = '\0';
    }
    redde FALSUM;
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
vorago_sonum_aperire (
    VoragoSonus* s,
        Piscina* piscina,
            i32  gradus)
{
    SonusAmbiensForma forma;
                  i32 g;
                  i32 k;

    memset(s, ZEPHYRUM, magnitudo(*s));
    vorago_sonum_gradum_ponere(s, gradus);
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.titulus      = "vorago";
    forma.strata       = STRATA;
    forma.numerus      = I;
    forma.semen        = I;
    forma.volumen      = 1.0f;
    forma.tempus_anni  = TEMPUS_ANNI;
    forma.via          = _viam_soni;
    si (!sonus_ambiens_initiare(&s->ambiens, &forma, piscina))
    {
        redde FALSUM;
    }
    per (g = ZEPHYRUM; g < VORAGO_SONI; g++)
    {
        per (k = ZEPHYRUM; k < vorago_soni_variae((VoragoSonusGenus)g);
            k++)
        {
            s->soni[g][k].exempla = vorago_soni_exempla(
                (VoragoSonusGenus)g, k, piscina,
                &s->soni[g][k].longitudo);
        }
    }
    redde sonus_ambiens_aperire(&s->ambiens);
}

vacuum
vorago_sonum_gradum_ponere (
    VoragoSonus* s,
            i32  gradus)
{
    s->gradus = gradus < VORAGO_SONI_VOLUMINA ? gradus
        : VORAGO_SONI_VOLUMINA - I;
}

vacuum
vorago_sonum_incipere (
             VoragoSonus* s,
    constans VoragoLudus* ludus)
{
    vorago_aurem_parare(&s->auris, ludus);
}

interior vacuum
_sonare (
                   VoragoSonus* s,
    constans VoragoSonusIussum* iussa,
                           i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        s->sonati += sonus_brevis_sonare(&s->ambiens,
            &s->soni[iussa[k].genus][iussa[k].varia],
            iussa[k].lucrum * vorago_soni_lucrum(s->gradus),
            iussa[k].positio) ? I : ZEPHYRUM;
    }
}

vacuum
vorago_sonum_ludi (
             VoragoSonus* s,
    constans VoragoLudus* ludus)
{
    VoragoSonusIussum iussa[VORAGO_SONI_GRADUS];

    _sonare(s, iussa, vorago_soni_ludi(&s->auris, ludus, iussa));
}

vacuum
vorago_sonum_cavernae (
               VoragoSonus* s,
    constans VoragoCaverna* caverna)
{
    VoragoSonusIussum iussa[VORAGO_SONI_GRADUS];

    _sonare(s, iussa, vorago_soni_cavernae(&s->auris, caverna, iussa));
}

vacuum
vorago_sonum_curare (
    VoragoSonus* s,
            s64  ms)
{
    (vacuum)sonus_ambiens_curare(&s->ambiens, TEMPUS_ANNI, HORA, ms,
        _locum_legere, NIHIL);
}

vacuum
vorago_sonum_claudere (
    VoragoSonus* s)
{
    sonus_ambiens_claudere(&s->ambiens);
}
