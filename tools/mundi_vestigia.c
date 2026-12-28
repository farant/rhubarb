/* mundi_vestigia.c - vestigia mundi generati imprimere, ut duae
 * machinae comparentur (include/mundi_vestigia.h)
 *
 * Usus: mundi_vestigia [-sectio S] [-valores CLAVIS]
 *
 *   -sectio   sectio sola (orbis, terra, facies, situs, castella,
 *             muri, res); ordinarie omnes
 *   -valores  pro clave data quisque numerus friatus: index et bita
 *             in sedecimali. Poscit -sectio
 *
 * Linea quaeque: clavis TAB friatio TAB quot numeri. Duae machinae
 * per 'diff' comparantur.
 *
 * Codex exitus: 0 bene; 1 fractum; 2 usus.
 *
 * Aedificatio: ./tools/mundi_vestigia_struere.sh; in Windows
 * ./tools/windows/instrumentum_struere.sh mundi_vestigia */
/* <aedilis obiectum="build/fabrica/provenientia/mundi_vestigia.c"/> */
#include "latina.h"
#include "mundi_vestigia.h"
#include "provenientia.h"
#include <stdio.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_mundi_vestigia;

interior vacuum
_bita_imprimere (
    i64 bita)
{
    imprimere("%08lX%08lX", (insignatus longus)(bita >> XXXII),
        (insignatus longus)(bita & (i64)0xFFFFFFFFUL));
}

interior vacuum
_vestigium (
                     vacuum* datum,
    constans MundiVestigium* v)
{
    si (datum)
    {
        redde;
    }
    imprimere("%s\t", v->clavis);
    _bita_imprimere(v->friatio);
    imprimere("\t%u\n", (insignatus integer)v->numerus);
}

interior vacuum
_valor (
                vacuum* datum,
    constans character* clavis,
                   i32  index,
                   i64  bita)
{
    si (strcmp((constans character*)datum, clavis) != ZEPHYRUM)
    {
        redde;
    }
    imprimere("%u\t", (insignatus integer)index);
    _bita_imprimere(bita);
    imprimere("\n");
}

s32
principale (
      integer   argc,
    character** argv)
{
         constans character* sectio   = NIHIL;
                  character* valores  = NIHIL;
    MundiVestigiorumAuditor  auditor;
                    integer  k;

    si (provenientia_respondere((s32)argc, argv,
            &provenientia_mundi_vestigia))
    {
        redde ZEPHYRUM;
    }
    per (k = I; k < argc; k += II)
    {
        si (k + I < argc && strcmp(argv[k], "-sectio") == ZEPHYRUM)
        {
            sectio = argv[k + I];
        }
        alioquin si (   k + I < argc
                     && strcmp(argv[k], "-valores") == ZEPHYRUM)
        {
            valores = argv[k + I];
        }
        alioquin
        {
            fprintf(stderr,
                "usus: mundi_vestigia [-sectio S] [-valores CLAVIS]\n");
            redde II;
        }
    }
    si (valores && !sectio)
    {
        fprintf(stderr, "mundi_vestigia: -valores poscit -sectio\n");
        redde II;
    }
    auditor.vestigium  = _vestigium;
    auditor.valor      = valores ? _valor : NIHIL;
    auditor.datum      = valores;
    si (!mundi_vestigia_computare(sectio, &auditor))
    {
        fprintf(stderr, "mundi_vestigia: sectio ignota aut fracta\n");
        redde I;
    }
    redde ZEPHYRUM;
}
