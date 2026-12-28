/* probatio_mundi_vestigia.c - idem mundus in omni machina: friationes
 * partium mundi cum plagula AUREA comparantur, quae in MSVC, gcc,
 * clang eadem est (probationes/fixa/mundi_vestigia.txt; effusio
 * instrumenti bin/mundi_vestigia ipsa).
 *
 * FRIATIO MUTATA: aut generator de industria mutatus est (tunc plagula
 * iterum scribitur: bin/mundi_vestigia > probationes/fixa/
 * mundi_vestigia.txt, et 'git diff' dicit quid mutatum sit) aut machina
 * haec mundum alium gignit (tunc in alia machina eadem sectio curratur
 * et per -valores comparetur). Illud in UNA machina non discernitur. */

#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "mundi_vestigia.h"
#include "piscina.h"
#include <stdio.h>
#include <string.h>

#define VIA_AUREA  "probationes/fixa/mundi_vestigia.txt"

nomen structura {
            chorda aurea;
               i32 positio;   /* linea proxima: ordo idem est */
               i32 visa;
} Audita;

/* linea exspectata plagulae et linea computata octetim eaedem */
interior vacuum
_audire (
                     vacuum* datum,
    constans MundiVestigium* v)
{
              Audita* a = (Audita*)datum;
           character  linea[CXXVIII];
                 i32  n;
                 i32  finis  = a->positio;

    n = (i32)sprintf(linea, "%s\t%08lX%08lX\t%u", v->clavis,
        (insignatus longus)(v->friatio >> XXXII),
        (insignatus longus)(v->friatio & (i64)0xFFFFFFFFUL),
        (insignatus integer)v->numerus);
    dum (finis < a->aurea.mensura && a->aurea.datum[finis] != (i8)'\n')
    {
        finis++;
    }
    CREDO_GRADUS(v->clavis);
    CREDO_VERUM(finis - a->positio == n
        && memcmp(a->aurea.datum + a->positio, linea, n) == ZEPHYRUM);
    a->positio = finis + I;
    a->visa++;
}

interior vacuum
_aurea (
    CredoContextus* c)
{
    MundiVestigiorumAuditor auditor;
                     Audita audita;

    audita.aurea       = filum_legere_totum(VIA_AUREA, c->piscina);
    audita.positio     = ZEPHYRUM;
    audita.visa        = ZEPHYRUM;
    auditor.vestigium  = _audire;
    auditor.valor      = NIHIL;
    auditor.datum      = &audita;
    CREDO_NECESSE(audita.aurea.mensura > ZEPHYRUM);
    CREDO_VERUM(mundi_vestigia_computare(NIHIL, &auditor));
    CREDO_GRADUS("plagula tota lecta");
    CREDO_AEQUALIS_I32(audita.positio, audita.aurea.mensura);
    CREDO_MAIOR_I32(audita.visa, D);
}

interior vacuum
_sectio_usus (
    CredoContextus* c)
{
    MundiVestigiorumAuditor auditor;
                     Audita audita;
                        i32 k;

    (vacuum)c;
    memset(&audita, ZEPHYRUM, magnitudo(audita));
    auditor.vestigium  = NIHIL;
    auditor.valor      = NIHIL;
    auditor.datum      = &audita;
    CREDO_FALSUM(mundi_vestigia_computare("terra", NIHIL));
    CREDO_FALSUM(mundi_vestigia_computare("terra", &auditor));
    auditor.vestigium = _audire;
    CREDO_FALSUM(mundi_vestigia_computare("ignota", &auditor));
    CREDO_AEQUALIS_I32(audita.visa, ZEPHYRUM);
    per (k = ZEPHYRUM; mundi_vestigiorum_sectio(k); k++)
    {
    }
    CREDO_AEQUALIS_I32(k, VII);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "aurea", _aurea, NIHIL, NIHIL, NIHIL, NIHIL },
    { "usus", _sectio_usus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("mundi_vestigia", SECTIONES);
}
