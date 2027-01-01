/* servatum_adde.c - personam ex servato separato in loculum liberum
 * servatorum ludi adducere
 *
 * Usus: servatum_adde SEPARATUM POSSESSIONES
 *
 * SEPARATUM: servatum unius personae, ut cum '-possessiones VIA'
 *            ludebatur.
 * POSSESSIONES: plagula prima ludi; ceteri loculi iuxta eam iacent
 * ("persona-2.volumen" ..., ambulator_servata.h).
 *
 * Persona tota transcribitur (possessiones_transferre): nomen, figura,
 * artes, res, locus, tempus. SEPARATUM manet ut est, loculi pleni
 * numquam tanguntur. Nomina aequalia licent: loculi, non nomina,
 * personas discernunt. Persona eadem bis non adducitur.
 *
 * Ludus interea clausus sit: plagula quam ludus tenet recusatur.
 *
 * Codex exitus: 0 adducta; 1 nihil mutatum est (causa nominatur);
 *                2 usus.
 *
 * Aedificatio: ./tools/servatum_adde_struere.sh; in Windows
 * ./tools/windows/instrumentum_struere.sh servatum_adde */
/* <aedilis obiectum="build/fabrica/provenientia/servatum_adde.c"/> */
#include "latina.h"
#include "ambulator_servata.h"
#include "hora_hybrida.h"
#include "piscina.h"
#include "possessiones.h"
#include "possessiones_discrimen.h"
#include "provenientia.h"
#include <stdio.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_servatum_adde;

/* magnae: non in acervo */
hic_manens PossessionesConspectus FONS;
hic_manens PossessionesConspectus COPIA;
hic_manens AmbulatorServata       SERVATA;

interior integer
_negare (
    constans character* causa,
    constans character* via)
{
    fprintf(stderr, "servatum_adde: nothing was changed: %s (%s)\n",
        causa, via);
    redde I;
}

/* loculi: nemo ab alio teneatur, et persona nondum adsit */
interior constans character*
_loculos_iudicare (vacuum)
{
    i32 k;

    per (k = ZEPHYRUM; k < SERVATA.numerus; k++)
    {
        constans AmbulatorServatum* q = &SERVATA.servata[k];

        si (q->visum.status == LUDUS_SERVATUS_OCCUPATUS)
        {
            redde "a game is open; close it first";
        }
        si (   q->visum.status == LUDUS_SERVATUS_BONUS
            && possessiones_discernere(&FONS.p, &q->visum.p, NIHIL,
                   NIHIL) == ZEPHYRUM)
        {
            redde "this character is already there";
        }
        imprimere("slot kept: %s  %s\n", q->visum.p.titulus[ZEPHYRUM]
            ? q->visum.p.titulus : "(no name)", q->via);
    }
    redde SERVATA.libera[ZEPHYRUM] ? NIHIL : "all eight slots are full";
}

s32
principale (
      integer   argc,
    character** argv)
{
                   Piscina* piscina;
        constans character* causa;
       LudusServatusStatus  status;
    PossessionesTranslatio  exitus;

    si (provenientia_respondere((s32)argc, argv,
            &provenientia_servatum_adde))
    {
        redde ZEPHYRUM;
    }
    si (argc != III)
    {
        fprintf(stderr, "usus: servatum_adde SEPARATUM.volumen"
            " POSSESSIONES.volumen\n");
        redde II;
    }
    possessiones_inspicere(argv[I], &FONS);
    si (FONS.status != LUDUS_SERVATUS_BONUS)
    {
        redde _negare("the separate save cannot be read, or a game"
            " has it open", argv[I]);
    }
    si (!ambulator_servata_legere(&SERVATA, argv[II]))
    {
        redde _negare("the path is too long", argv[II]);
    }
    causa = _loculos_iudicare();
    si (causa)
    {
        redde _negare(causa, argv[II]);
    }
    piscina = piscina_generare_dynamicum("servatum_adde",
        (memoriae_index)M * M);
    si (!piscina)
    {
        redde _negare("no memory", argv[I]);
    }
    exitus = possessiones_transferre(argv[I], SERVATA.libera, piscina,
        (s64)hora_hybrida_physica(), &status);
    piscina_destruere(piscina);
    si (exitus != POSSESSIONES_TRANSLATAE)
    {
        redde _negare("the copy failed", SERVATA.libera);
    }
    possessiones_inspicere(SERVATA.libera, &COPIA);
    si (   COPIA.status != LUDUS_SERVATUS_BONUS
        || possessiones_discernere(&FONS.p, &COPIA.p, NIHIL, NIHIL)
               != ZEPHYRUM)
    {
        fprintf(stderr, "servatum_adde: the copy differs: %s\n",
            SERVATA.libera);
        redde I;
    }
    imprimere("brought in: %s  %s\n", FONS.p.titulus[ZEPHYRUM]
        ? FONS.p.titulus : "(no name)", SERVATA.libera);
    redde ZEPHYRUM;
}
