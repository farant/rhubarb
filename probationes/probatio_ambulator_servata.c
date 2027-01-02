/* probatio_ambulator_servata.c - servata plura iuxta plagulam primam:
 * quod homo iam habuit integrum manet, nihil deletur
 */
#include "latina.h"
#include "ambulator_servata.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include <stdio.h>
#include <string.h>

/* locus sectionis: servata eius sola */
hic_manens character DIRECTORIUM[DXII];
hic_manens character PRIMA[DCC];

/* magna (MiB et ultra): non in acervo; ante sectionem reponitur */
hic_manens AmbulatorServata SERVATA;

interior vacuum
_viam (
          character* via,
 constans character* titulus)
{
    sprintf(via, "%s/%s", DIRECTORIUM, titulus);
}

interior vacuum
_locum_parare (
    CredoContextus* c)
{
    sprintf(DIRECTORIUM, "%.400s", credo_area(c));
    sprintf(PRIMA, "%.400s/possessiones.volumen", DIRECTORIUM);
    memset(&SERVATA, ZEPHYRUM, magnitudo(SERVATA));
}

/* servatum plenum ad viam, tempore dato */
interior b32
_scribere (
      constans character* via,
      constans character* persona,
      constans character* titulus,
                     s32  nummi,
                     s64  tempus,
                 Piscina* piscina)
{
             Possessiones  p;
      LudusServatusStatus  status;
     PossessionesServatae* s;
                      b32  bene;

    s = possessiones_aperire(via, piscina, &p, &status);
    si (!s)
    {
        redde FALSUM;
    }
    possessiones_nominare(&p, persona, titulus);
    p.peculium.nummi  = nummi;
    bene              = possessiones_servare(s, &p, tempus);
    possessiones_claudere(s);
    redde bene;
}

interior vacuum
_sectio_primum (
    CredoContextus* c)
{
           character via[DCCC];
              chorda ante;
              chorda post;

    /* nihil adhuc */
    CREDO_VERUM(ambulator_servata_legere(&SERVATA, PRIMA));
    CREDO_AEQUALIS_I32(SERVATA.numerus, ZEPHYRUM);
    CREDO_AEQUALIS_I32(SERVATA.novissimum, ZEPHYRUM);
    CREDO_VERUM(strcmp(SERVATA.libera, PRIMA) == ZEPHYRUM);
    CREDO_FALSUM(filum_existit(PRIMA));
    CREDO_FALSUM(ambulator_servata_prima_seposita(PRIMA));

    /* servatum vetus, sine figura: totum apparet, plagula intacta */
    CREDO_VERUM(_scribere(PRIMA, "", "", CXXIII, C, c->piscina));
    ante = filum_legere_totum(PRIMA, c->piscina);
    CREDO_VERUM(ambulator_servata_legere(&SERVATA, PRIMA));
    post = filum_legere_totum(PRIMA, c->piscina);
    CREDO_VERUM(ante.mensura > ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis(ante, post));
    CREDO_AEQUALIS_I32(SERVATA.numerus, I);
    CREDO_AEQUALIS_S32(SERVATA.servata[ZEPHYRUM].visum.p.peculium.nummi,
        CXXIII);
    CREDO_AEQUALIS_I32((i32)strlen(
        SERVATA.servata[ZEPHYRUM].visum.p.persona), ZEPHYRUM);
    _viam(via, "persona-2.volumen");
    CREDO_VERUM(strcmp(SERVATA.libera, via) == ZEPHYRUM);
    CREDO_FALSUM(filum_existit(via));
}

interior vacuum
_sectio_plura (
    CredoContextus* c)
{
               character  via[DCCC];
            Possessiones  p;
     LudusServatusStatus  status;
    PossessionesServatae* tentum;

    CREDO_VERUM(_scribere(PRIMA, "", "", CXXIII, C, c->piscina));
    _viam(via, "persona-2.volumen");
    CREDO_VERUM(_scribere(via, "fox", "Hazel", VII, CC, c->piscina));
    _viam(via, "persona-4.volumen");
    CREDO_VERUM(_scribere(via, "golem", "Moss", IX, CL, c->piscina));
    CREDO_VERUM(ambulator_servata_legere(&SERVATA, PRIMA));
    CREDO_AEQUALIS_I32(SERVATA.numerus, III);
    CREDO_VERUM(strcmp(SERVATA.servata[I].visum.p.persona, "fox")
        == ZEPHYRUM);
    CREDO_VERUM(strcmp(SERVATA.servata[II].visum.p.titulus, "Moss")
        == ZEPHYRUM);
    CREDO_AEQUALIS_I32(SERVATA.novissimum, I);
    CREDO_AEQUALIS_I32(ambulator_servatum_invenire(&SERVATA, via), II);
    CREDO_AEQUALIS_I32(ambulator_servatum_invenire(&SERVATA, "alia"),
        III);
    _viam(via, "persona-3.volumen");
    CREDO_VERUM(strcmp(SERVATA.libera, via) == ZEPHYRUM);

    /* ab alio ludo tentum: dicitur, non seponitur */
    tentum = possessiones_aperire(SERVATA.servata[I].via, c->piscina,
        &p,
        &status);
    CREDO_NON_NIHIL(tentum);
    CREDO_VERUM(ambulator_servata_legere(&SERVATA, PRIMA));
    CREDO_AEQUALIS_I32(SERVATA.numerus, III);
    CREDO_VERUM(SERVATA.servata[I].visum.status
        == LUDUS_SERVATUS_OCCUPATUS);
    CREDO_AEQUALIS_I32(SERVATA.novissimum, II);
    CREDO_FALSUM(ambulator_servatum_seponere(&SERVATA, I, c->piscina));
    CREDO_AEQUALIS_I32(SERVATA.numerus, III);
    possessiones_claudere(tentum);
}

interior vacuum
_sectio_seponere (
    CredoContextus* c)
{
           character via[DCCC];

    _viam(via, "persona-2.volumen");
    CREDO_VERUM(_scribere(PRIMA, "", "", CXXIII, C, c->piscina));
    CREDO_VERUM(_scribere(via, "fox", "Hazel", VII, CC, c->piscina));
    _viam(via, "persona-4.volumen");
    CREDO_VERUM(_scribere(via, "golem", "Moss", IX, CL, c->piscina));
    CREDO_VERUM(ambulator_servata_legere(&SERVATA, PRIMA));
    CREDO_FALSUM(ambulator_servatum_seponere(&SERVATA, SERVATA.numerus,
        c->piscina));
    CREDO_VERUM(ambulator_servatum_seponere(&SERVATA, I, c->piscina));
    CREDO_AEQUALIS_I32(SERVATA.numerus, II);
    _viam(via, "persona-2.volumen");
    CREDO_FALSUM(filum_existit(via));
    CREDO_VERUM(strcmp(SERVATA.libera, via) == ZEPHYRUM);
    strcat(via, ".prior-1");
    CREDO_VERUM(filum_existit(via));

    /* prima seposita: vetera in locum eius non redeunt */
    CREDO_FALSUM(ambulator_servata_prima_seposita(PRIMA));
    CREDO_VERUM(ambulator_servatum_seponere(&SERVATA, ZEPHYRUM,
        c->piscina));
    CREDO_VERUM(ambulator_servata_prima_seposita(PRIMA));
    CREDO_AEQUALIS_I32(SERVATA.numerus, I);
    CREDO_VERUM(strcmp(SERVATA.libera, PRIMA) == ZEPHYRUM);

    /* translatio interrupta: iterum licet */
    sprintf(via, "%s.transitus", PRIMA);
    CREDO_VERUM(filum_scribere_literis(via, "x"));
    CREDO_FALSUM(ambulator_servata_prima_seposita(PRIMA));
}

interior vacuum
_sectio_plenum (
    CredoContextus* c)
{
           character longa[AMBULATOR_SERVATORUM_VIA + I];
                 i32 k;

    per (k = ZEPHYRUM; k < AMBULATOR_SERVATA_MAXIMA; k++)
    {
        CREDO_VERUM(ambulator_servata_legere(&SERVATA, PRIMA));
        si (SERVATA.libera[ZEPHYRUM])
        {
            CREDO_VERUM(_scribere(SERVATA.libera, "fox", "Wren", I,
                (s64)(CCC + k), c->piscina));
        }
    }
    CREDO_VERUM(ambulator_servata_legere(&SERVATA, PRIMA));
    CREDO_AEQUALIS_I32(SERVATA.numerus, AMBULATOR_SERVATA_MAXIMA);
    CREDO_VERUM(SERVATA.libera[ZEPHYRUM] == '\0');
    /* loculi post octavum: nomina certa, programmati veteri aliena */
    _viam(longa, "persona-9.volumen");
    CREDO_VERUM(strcmp(SERVATA.servata[VIII].via, longa) == ZEPHYRUM);
    _viam(longa, "persona-32.volumen");
    CREDO_VERUM(strcmp(SERVATA.servata[XXXI].via, longa) == ZEPHYRUM);

    memset(longa, 'a', magnitudo(longa));
    longa[AMBULATOR_SERVATORUM_VIA] = '\0';
    CREDO_FALSUM(ambulator_servata_legere(&SERVATA, longa));
    CREDO_AEQUALIS_I32(SERVATA.numerus, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "primum", _sectio_primum, _locum_parare, NIHIL, NIHIL, NIHIL },
    { "plura", _sectio_plura, _locum_parare, NIHIL, NIHIL, NIHIL },
    { "seponere", _sectio_seponere, _locum_parare, NIHIL, NIHIL,
        NIHIL },
    { "plenum", _sectio_plenum, _locum_parare, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_servata", SECTIONES);
}
