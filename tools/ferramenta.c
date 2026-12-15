/* ferramenta.c - bin/ferramenta: instrumenta parva scriptorum domus in
 * binario uno (ferramenta.h). Verbum primum ferramentum eligit:
 *
 *   bin/ferramenta json legere <via> [-ordinarium <textus>] < introitus
 *   bin/ferramenta json condere <clavis=valor>...
 *   bin/ferramenta horologium nunc [-ms]
 *   bin/ferramenta horologium differentia A B...
 *   bin/ferramenta horologium minor A B  (exitus 0 si A < B, I si non)
 *   bin/ferramenta horologium quotiens A B [N]
 *   bin/ferramenta infigere < plagula    (octeti ut corpus seriei C)
 *   bin/ferramenta sigillum [-256|-1|-5] [-nudum] [plagula...]
 *   bin/ferramenta status -via|-inodus|-tempus|-mensura|-modus...
 *                         plagula...
 *
 * Hic sola quae mundum externum tangunt: introitus ordinarius (usque
 * ad INTROITUS_MAXIMUS), plagulae, horologium, exitus.
 *
 * Horologium MONOTONUM est (fenestra_tempus: pulsus per frequentiam),
 * ab initio arbitrario: ad INTERVALLA valet, tempus civile non est.
 * Systematis totius est, ergo valores a processibus diversis lecti
 * inter se conferri possunt.
 *
 * Exitus: 0 bene; I negatum aut defectus; II usus.
 *
 * Aedificatio: ./tools/ferramenta_struere.sh -> bin/ferramenta. */
/* plagula provenientiae (fabrica T7): '-provenientia' respondetur */
/* <aedilis obiectum="build/fabrica/provenientia/ferramenta.c"/> */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "fenestra_tempus.h"
#include "ferramenta.h"
#include "lectiones.h"
#include "provenientia.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

#define PARS_MENSURA       ((memoriae_index)(LXIV * MXXIV))
#define INTROITUS_MAXIMUS  ((memoriae_index)(XVI * MXXIV * MXXIV))

externus constans ProvenientiaRelatio provenientia_ferramenta;

/* pulsus -> microsecundae, integris solis (residuum * 10^6 in i64
 * manet dum frequentia < 10^12) */
interior s64
_tempus_nunc (vacuum)
{
    i64 pulsus;
    i64 frequentia;
    i64 valor;

    pulsus      = fenestra_tempus_obtinere_pulsus();
    frequentia  = (i64)fenestra_tempus_obtinere_frequentiam();
    si (frequentia == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    valor = (pulsus / frequentia) * (i64)M * (i64)M
          + ((pulsus % frequentia) * (i64)M * (i64)M) / frequentia;
    redde (s64)valor;
}

/* introitus totus; FALSUM si limes exceditur */
interior b32
_introitum_legere (
     chorda* introitus,
    Piscina* piscina)
{
         character* alveus;
    memoriae_index  n;
    memoriae_index  r;

    alveus = (character*)piscina_allocare(piscina,
        INTROITUS_MAXIMUS + I);
    si (alveus == NIHIL)
    {
        redde FALSUM;
    }
    n = ZEPHYRUM;
    dum (n < INTROITUS_MAXIMUS + I)
    {
        r = fread(alveus + n, (memoriae_index)I,
            INTROITUS_MAXIMUS + I - n, stdin);
        si (r == ZEPHYRUM)
        {
            frange;
        }
        n += r;
    }
    si (n > INTROITUS_MAXIMUS)
    {
        redde FALSUM;
    }
    introitus->datum    = (i8*)alveus;
    introitus->mensura  = (i32)n;
    redde VERUM;
}

/* plagula (via NIHIL: introitus ordinarius) per partes; per librum
 * lectionum, ut fabrica sciat quae plagulae lectae sint */
interior b32
_fluere (
    constans character*  via,
       SigillumReceptor  receptor,
                 vacuum* contextus,
    constans character** causa)
{
     hic_manens i8 pars[LXIV * MXXIV];
              FILE* plagula;
    memoriae_index  n;
               b32  bene;

    plagula = via != NIHIL ? lectiones_fopen(via, "rb") : stdin;
    si (plagula == NIHIL)
    {
        *causa = strerror(errno);
        redde FALSUM;
    }
    dum ((n = fread(pars, (memoriae_index)I, PARS_MENSURA, plagula))
        > ZEPHYRUM)
    {
        receptor(contextus, pars, (i32)n);
    }
    bene = ferror(plagula) == ZEPHYRUM;
    si (!bene)
    {
        *causa = strerror(errno);
    }
    si (via != NIHIL)
    {
        fclose(plagula);
    }
    redde bene;
}

interior b32
_statum_legere (
     constans character*  via,
         StatusPlagulae*  status,
     constans character** causa)
{
    structura stat st;

    si (lectiones_stat(via, &st) != ZEPHYRUM)
    {
        *causa = strerror(errno);
        redde FALSUM;
    }
    status->inodus   = (i64)st.st_ino;
    status->mensura  = (i64)st.st_size;
    status->tempus   = (s64)st.st_mtime;
    status->modus    = (i32)(st.st_mode & 07777);
    redde VERUM;
}

interior b32
_emittere (
    chorda  textus,
      FILE* canalis)
{
    redde textus.mensura == ZEPHYRUM
        || fwrite(textus.datum, (memoriae_index)I,
            (memoriae_index)textus.mensura, canalis)
           == (memoriae_index)textus.mensura;
}

s32
principale (
      integer   argc,
    character** argv)
{
                Piscina* piscina;
      FerramentaVocatio  vocatio;
    FerramentaResponsum  responsum;
                    s32  status;

    si (provenientia_respondere((s32)argc, argv,
            &provenientia_ferramenta))
    {
        redde ZEPHYRUM;
    }
    vocatio.numerus = argc - I;
    vocatio.verba = (constans character* constans*)(argv
        + I);
    vocatio.introitum_legere  = _introitum_legere;
    vocatio.fluxus            = _fluere;
    vocatio.statum_legere     = _statum_legere;
    vocatio.tempus_nunc       = _tempus_nunc();

    piscina  = piscina_generare_dynamicum("ferramenta",
        (memoriae_index)(XVI * MXXIV));
    status   = ferramenta_exsequi(&vocatio, &responsum, piscina);
    (vacuum)_emittere(responsum.nuntius, stderr);
    si (   !_emittere(responsum.exitus, stdout)
        || fflush(stdout) != ZEPHYRUM)
    {
        fprintf(stderr, "ferramenta: emissio defecit\n");
        status = FERRAMENTA_NON;
    }
    piscina_destruere(piscina);
    redde status;
}
