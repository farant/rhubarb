/* servata_conferre.c - duo servata ambulatoris conferre: quis valor in
 * altero alius sit
 *
 * Usus: servata_conferre A.volumen B.volumen
 *
 * Linea per discrimen: clavis TAB valor A TAB valor B; ultima linea
 * summam dicit. Personae et tempus scriptionis plagulae ipsius (non
 * ludi) non conferuntur.
 *
 * Plagulae LEGUNTUR tantum (possessiones_inspicere): nec creantur nec
 * tenentur. Quam ludus currens tenet, ea legi non potest.
 *
 * Codex exitus: 0 idem; 1 differunt; 2 usus aut plagula non legitur.
 *
 * Aedificatio: ./tools/servata_conferre_struere.sh; in Windows
 * ./tools/windows/instrumentum_struere.sh servata_conferre */
/* <aedilis obiectum="build/fabrica/provenientia/servata_conferre.c"/> */
#include "latina.h"
#include "possessiones.h"
#include "possessiones_discrimen.h"
#include "provenientia.h"
#include <stdio.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_servata_conferre;

/* magnae: non in acervo */
hic_manens PossessionesConspectus PRIMA;
hic_manens PossessionesConspectus ALTERA;

interior vacuum
_imprimere_discrimen (
                vacuum* contextus,
    constans character* clavis,
    constans character* a,
    constans character* b)
{
    (vacuum)contextus;
    imprimere("%s\t%s\t%s\n", clavis, a, b);
}

interior b32
_legere (
        constans character* via,
    PossessionesConspectus* c)
{
    hic_manens constans character* constans CAUSAE[] = {
        "nulla est aut vacua", "", "ab alio ludo tenetur",
        "a versione noviore scripta est", "ludi alius est",
        "laesa est", "aperiri non potest" };

    possessiones_inspicere(via, c);
    si (c->status == LUDUS_SERVATUS_BONUS)
    {
        redde VERUM;
    }
    fprintf(stderr, "servata_conferre: '%s' %s\n", via,
        CAUSAE[c->status]);
    redde FALSUM;
}

s32
principale (
      integer   argc,
    character** argv)
{
    i32 discrimina;

    si (provenientia_respondere((s32)argc, argv,
            &provenientia_servata_conferre))
    {
        redde ZEPHYRUM;
    }
    si (argc != III)
    {
        fprintf(stderr, "usus: servata_conferre A.volumen B.volumen\n");
        redde II;
    }
    si (!_legere(argv[I], &PRIMA) || !_legere(argv[II], &ALTERA))
    {
        redde II;
    }
    discrimina = possessiones_discernere(&PRIMA.p, &ALTERA.p,
        _imprimere_discrimen, NIHIL);
    imprimere(discrimina == ZEPHYRUM ? "idem\n" : "differunt: %lu\n",
        (insignatus longus)discrimina);
    redde discrimina == ZEPHYRUM ? ZEPHYRUM : I;
}
