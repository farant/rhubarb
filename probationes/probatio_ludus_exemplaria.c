/* probatio_ludus_exemplaria.c - exemplaria servati: quando fiant, quae
 * maneant, quid offeratur cum servatum laesum est, et reditus
 * quolibet loco interruptus */
#include "latina.h"
#include "constitutio.h"
#include "constitutio_acta.h"
#include "credo.h"
#include "fasti.h"
#include "filum.h"
#include "ludus_exemplaria.h"
#include "ludus_exemplaria_index.h"
#include "ludus_servatus.h"
#include "piscina.h"
#include "xar.h"
#include <stdio.h>
#include <string.h>

#define DIES_MS  ((s64)86400 * 1000)
#define PRIMUS   ((s64)1767268800 * 1000)   /* 2026-01-01, meridies */

hic_manens constans ConstitutioDeclaratio VALORES[] = {
    { "ludus.nummi", CONSTITUTIO_NUMERUS, "0", NIHIL, NIHIL, NIHIL,
      NIHIL, NIHIL, NIHIL, I, VERUM }
};

hic_manens constans LudusServatusForma FORMA = { "proba", II, NIHIL };

interior constans character*
_via (
         CredoContextus* c,
     constans character* titulus)
{
    character via[DXII];

    sprintf(via, "%.300s/%.100s", credo_area(c), titulus);
    redde chorda_ut_cstr(chorda_ex_literis(via, c->piscina),
        c->piscina);
}

interior chorda
_octeti (
         CredoContextus* c,
     constans character* via)
{
    redde filum_existit(via) ? filum_legere_totum(via, c->piscina)
        : chorda_ex_literis("", c->piscina);
}

/* servatum aperire, @nummos scribere, claudere */
interior vacuum
_scribere (
                  CredoContextus* c,
              constans character* via,
     constans LudusServatusForma* forma,
                             s32  nummi,
                             s64  tempus)
{
             Constitutio* t = constitutio_creare(c->piscina);
           LudusServatus* s;
    LudusServatusNotitia  n;
      LudusServatusIndex  index;
         ConstitutioGrex* g;

    CREDO_VERUM(constitutio_modulum_instituere(t, "ludus", I, NIHIL));
    CREDO_VERUM(constitutio_valores_declarare(t, "ludus", VALORES, I,
        NIHIL));
    s = ludus_servatus_aperire(via, forma, t, c->piscina, &n);
    CREDO_NECESSE_NON_NIHIL(s);
    g = ludus_servatus_gregem_incipere(s, "", tempus, c->piscina);
    constitutio_grex_ponere(g, "ludus.nummi",
        constitutio_valor_numerus(nummi));
    memset(&index, ZEPHYRUM, magnitudo(index));
    index.summa   = chorda_ex_s64((s64)nummi, c->piscina);
    index.tempus  = tempus;
    CREDO_VERUM(ludus_servatus_committere(s, g, &index, NIHIL));
    ludus_servatus_claudere(s);
    constitutio_destruere(t);
}

/* quod nec rescribi nec deleri potest: directorium non vacuum */
interior vacuum
_impedire (
         CredoContextus* c,
     constans character* via)
{
    character intus[DCCC];

    sprintf(intus, "%.700s/intus", via);
    CREDO_VERUM(filum_directorium_creare(via));
    CREDO_VERUM(filum_scribere(intus, chorda_ex_literis("x",
        c->piscina)));
}

interior vacuum
_vacuam_facere (
         CredoContextus* c,
     constans character* via)
{
    CREDO_VERUM(!filum_existit(via) || filum_delere(via));
    CREDO_VERUM(filum_appendere_firmiter(via, chorda_ex_literis("",
        c->piscina)));
    CREDO_VERUM(filum_existit(via));
}

interior i32
_quot (
         CredoContextus* c,
     constans character* via,
     constans character* genus)
{
    redde xar_numerus(ludus_exemplaria_enumerare(via, genus,
        c->piscina));
}

/* numerus exemplaris @k-ti, a novissimo */
interior s64
_numerus (
         CredoContextus* c,
     constans character* via,
                    i32  k)
{
    redde ((LudusExemplarIntroitus*)xar_obtinere(
        ludus_exemplaria_enumerare(via, "tuta", c->piscina), k))
        ->numerus;
}

interior constans character*
_exemplaris_via (
         CredoContextus* c,
     constans character* via,
                    i32  k)
{
    redde ((LudusExemplarIntroitus*)xar_obtinere(
        ludus_exemplaria_enumerare(via, "tuta", c->piscina), k))->via;
}

/* servatum cum exemplaribus I, II, III et laesum */
interior vacuum
_laesum_parare (
         CredoContextus* c,
     constans character* via)
{
    s32 k;

    per (k = I; k <= III; k++)
    {
        _scribere(c, via, &FORMA, k, PRIMUS + (s64)k * 1000);
        CREDO_AEQUALIS_I32(ludus_exemplar_condere(via, &FORMA),
            LUDUS_EXEMPLAR_CONDITUM);
    }
    CREDO_VERUM(filum_scribere(via, chorda_ex_literis("fractum",
        c->piscina)));
}

/* nihil temporarium iuxta servatum relictum est */
interior b32
_mundum (
         CredoContextus* c,
     constans character* via)
{
    hic_manens constans character* constans FINES[] = {
        ".probandum", ".probandum-wal", ".probandum-shm",
        ".probandum.sera", ".reddendum", ".reddendum-wal",
        ".reddendum-shm", ".reddendum.sera", ".laesa-fit", ".tuta-fit",
        ".tentamen"
    };
    character plena[DCCC];
          i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < XI; k++)
    {
        sprintf(plena, "%.600s%s", via, FINES[k]);
        si (filum_existit(plena))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_sectio_condere (
    CredoContextus* c)
{
     constans character* via = _via(c, "1.ludus");
                 chorda  ante;

    CREDO_GRADUS("sine servato nihil fit nec creatur");
    CREDO_AEQUALIS_I32(ludus_exemplar_condere(via, &FORMA),
        LUDUS_EXEMPLAR_SUPERVACUUM);
    CREDO_FALSUM(filum_existit(via));
    CREDO_FALSUM(filum_existit(_via(c, "1.ludus.sera")));

    _scribere(c, via, &FORMA, I, PRIMUS);
    ante = _octeti(c, via);
    CREDO_AEQUALIS_I32(ludus_exemplar_condere(via, &FORMA),
        LUDUS_EXEMPLAR_CONDITUM);
    CREDO_AEQUALIS_I32(_quot(c, via, "tuta"), I);
    CREDO_VERUM(_numerus(c, via, ZEPHYRUM) == PRIMUS);
    CREDO_VERUM(chorda_aequalis(ante, _octeti(c, _exemplaris_via(c,
        via, ZEPHYRUM))));
    CREDO_VERUM(chorda_aequalis(ante, _octeti(c, via)));

    CREDO_GRADUS("idem contentum: nihil novi");
    CREDO_AEQUALIS_I32(ludus_exemplar_condere(via, &FORMA),
        LUDUS_EXEMPLAR_IDEM);
    CREDO_AEQUALIS_I32(_quot(c, via, "tuta"), I);

    CREDO_GRADUS("tempus idem, contentum aliud: ambo manent");
    _scribere(c, via, &FORMA, II, PRIMUS);
    CREDO_AEQUALIS_I32(ludus_exemplar_condere(via, &FORMA),
        LUDUS_EXEMPLAR_CONDITUM);
    CREDO_AEQUALIS_I32(_quot(c, via, "tuta"), II);

    CREDO_GRADUS("quod scribi non potest servatum non tangit");
    _scribere(c, via, &FORMA, III, PRIMUS + 5000);
    ante = _octeti(c, via);
    _impedire(c, _via(c, "1.ludus.tuta-fit"));
    CREDO_AEQUALIS_I32(ludus_exemplar_condere(via, &FORMA),
        LUDUS_EXEMPLAR_FRACTUM);
    CREDO_VERUM(chorda_aequalis(ante, _octeti(c, via)));
    CREDO_AEQUALIS_I32(_quot(c, via, "tuta"), II);

    CREDO_GRADUS("laesum numquam transcribitur");
    CREDO_VERUM(filum_scribere(_via(c, "2.ludus"), chorda_ex_literis(
        "fractum", c->piscina)));
    CREDO_AEQUALIS_I32(ludus_exemplar_condere(_via(c, "2.ludus"),
        &FORMA), LUDUS_EXEMPLAR_SUPERVACUUM);
    CREDO_AEQUALIS_I32(_quot(c, _via(c, "2.ludus"), "tuta"), ZEPHYRUM);
}

/* tria novissima, et ultimum dierum duorum qui ante sunt */
interior vacuum
_sectio_manent (
    CredoContextus* c)
{
     constans character* via = _via(c, "1.ludus");
    /* non exemplaria huius: numquam tangantur */
    hic_manens constans character* constans ALIENA[] = {
        "1.ludus.tuta-", "1.ludus.tuta-12x", "1.ludus.tuta-7.sera",
        "1.ludus.tuta-007", "11.ludus.tuta-5", "1.ludus.prior-1",
        "1.ludus.prior-1.tuta-3", "1.ludus.ante-1",
        "1.ludus.tuta--4"
    };
    s32 dies;
    s32 k;
    i32 j;

    per (j = ZEPHYRUM; j < IX; j++)
    {
        CREDO_VERUM(filum_scribere(_via(c, ALIENA[j]),
            chorda_ex_literis("alienum", c->piscina)));
    }
    per (dies = ZEPHYRUM; dies < V; dies++)
    {
        per (k = ZEPHYRUM; k < IV; k++)
        {
            _scribere(c, via, &FORMA, dies * X + k, PRIMUS
                + (s64)dies * DIES_MS + (s64)k * 60000);
            CREDO_AEQUALIS_I32(ludus_exemplar_condere(via, &FORMA),
                LUDUS_EXEMPLAR_CONDITUM);
        }
    }
    CREDO_AEQUALIS_I32(_quot(c, via, "tuta"), V);
    per (k = ZEPHYRUM; k < III; k++)
    {
        CREDO_VERUM(_numerus(c, via, (i32)k) == PRIMUS + IV * DIES_MS
            + (s64)(III - k) * 60000);
    }
    CREDO_VERUM(_numerus(c, via, III) == PRIMUS + III * DIES_MS
        + III * 60000);
    CREDO_VERUM(_numerus(c, via, IV) == PRIMUS + II * DIES_MS
        + III * 60000);

    CREDO_GRADUS("horologium retro: exemplar novum tamen manet");
    _scribere(c, via, &FORMA, 99, PRIMUS - 30 * DIES_MS);
    CREDO_AEQUALIS_I32(ludus_exemplar_condere(via, &FORMA),
        LUDUS_EXEMPLAR_CONDITUM);
    CREDO_VERUM(_numerus(c, via, V) == PRIMUS - 30 * DIES_MS);

    CREDO_GRADUS("aliena manent");
    per (j = ZEPHYRUM; j < IX; j++)
    {
        CREDO_CHORDA_AEQUALIS_LITERIS(_octeti(c, _via(c, ALIENA[j])),
            "alienum");
    }
}

interior LudusExemplarInventio
_quaerere (
         CredoContextus* c,
     constans character* via,
          LudusExemplar* e)
{
    redde ludus_exemplar_quaerere(via, &FORMA, c->piscina, e);
}

interior vacuum
_sectio_quaerere (
    CredoContextus* c)
{
     constans character* via   = _via(c, "1.ludus");
     constans character* fons  = _via(c, "fons.ludus");
          LudusExemplar  e;
     LudusServatusForma  novior  = FORMA;
                 chorda  ante;
                 chorda  sana;
                 chorda  octeti;
                    i32  k;

    _laesum_parare(c, via);
    ante = _octeti(c, _exemplaris_via(c, via, ZEPHYRUM));

    CREDO_GRADUS("novissimum");
    CREDO_AEQUALIS_I32(_quaerere(c, via, &e), LUDUS_EXEMPLAR_INVENTUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(e.summa, "3");
    CREDO_VERUM(e.tempus == PRIMUS + 3000);
    CREDO_CHORDA_AEQUALIS_LITERIS(_octeti(c, via), "fractum");
    CREDO_VERUM(chorda_aequalis(ante, _octeti(c, e.via)));
    CREDO_FALSUM(filum_existit(chorda_ut_cstr(chorda_concatenare(
        chorda_ex_literis(e.via, c->piscina), chorda_ex_literis(
        ".sera", c->piscina), c->piscina), c->piscina)));
    CREDO_VERUM(_mundum(c, via));

    CREDO_GRADUS("novissimum laesum: proximum");
    sana            = chorda_transcribere(ante, c->piscina);
    octeti          = sana;
    octeti.mensura  = sana.mensura / II;
    CREDO_VERUM(filum_scribere(e.via, octeti));
    CREDO_AEQUALIS_I32(_quaerere(c, via, &e), LUDUS_EXEMPLAR_INVENTUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(e.summa, "2");

    CREDO_GRADUS("'ante' inter cetera tempore suo; 'prior' numquam");
    _scribere(c, fons, &FORMA, IX, PRIMUS + 9000);
    CREDO_VERUM(filum_copiare(fons, _via(c, "1.ludus.prior-1")));
    CREDO_AEQUALIS_I32(_quaerere(c, via, &e), LUDUS_EXEMPLAR_INVENTUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(e.summa, "2");
    CREDO_VERUM(filum_copiare(fons, _via(c, "1.ludus.ante-4")));
    CREDO_AEQUALIS_I32(_quaerere(c, via, &e), LUDUS_EXEMPLAR_INVENTUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(e.summa, "9");

    CREDO_GRADUS("copia fieri non potest");
    _impedire(c, _via(c, "1.ludus.probandum"));
    CREDO_AEQUALIS_I32(_quaerere(c, via, &e),
        LUDUS_EXEMPLAR_IMPEDITUM);
    CREDO_VERUM(filum_arborem_delere(_via(c, "1.ludus.probandum")));

    CREDO_GRADUS("discus plenus: laesum non dicitur, nihil offertur");
    _impedire(c, _via(c, "1.ludus.tentamen"));
    CREDO_AEQUALIS_I32(ludus_servatus_inspicere(via, &FORMA,
        c->piscina).status, LUDUS_SERVATUS_INACCESSUS);
    CREDO_AEQUALIS_I32(_quaerere(c, via, &e), LUDUS_EXEMPLAR_NULLUM);
    CREDO_VERUM(filum_arborem_delere(_via(c, "1.ludus.tentamen")));

    CREDO_GRADUS("omnia laesa");
    _vacuam_facere(c, _via(c, "1.ludus.ante-4"));
    per (k = ZEPHYRUM; k < III; k++)
    {
        CREDO_VERUM(filum_scribere(_exemplaris_via(c, via, k),
            chorda_ex_literis("SQLite format 3", c->piscina)));
    }
    CREDO_AEQUALIS_I32(_quaerere(c, via, &e), LUDUS_EXEMPLAR_NULLUM);
    CREDO_VERUM(_mundum(c, via));

    CREDO_GRADUS("nullum exemplar");
    CREDO_VERUM(filum_scribere(_via(c, "2.ludus"), chorda_ex_literis(
        "fractum", c->piscina)));
    CREDO_AEQUALIS_I32(_quaerere(c, _via(c, "2.ludus"), &e),
        LUDUS_EXEMPLAR_NULLUM);

    CREDO_GRADUS("sanum, novius, alienum, absens: nihil offertur");
    CREDO_AEQUALIS_I32(ludus_exemplar_condere(fons, &FORMA),
        LUDUS_EXEMPLAR_CONDITUM);
    CREDO_AEQUALIS_I32(_quaerere(c, fons, &e), LUDUS_EXEMPLAR_NULLUM);
    novior.versio = III;
    _scribere(c, _via(c, "3.ludus"), &novior, I, PRIMUS);
    CREDO_VERUM(filum_copiare(fons, _via(c, "3.ludus.tuta-5")));
    CREDO_AEQUALIS_I32(_quaerere(c, _via(c, "3.ludus"), &e),
        LUDUS_EXEMPLAR_NULLUM);
    CREDO_AEQUALIS_I32(ludus_exemplar_restituere(_via(c, "3.ludus"),
        _via(c, "3.ludus.tuta-5"), &FORMA, c->piscina, NIHIL),
        LUDUS_RESTITUTIO_VETITA);
    CREDO_VERUM(filum_copiare(fons, _via(c, "4.ludus.tuta-5")));
    CREDO_AEQUALIS_I32(_quaerere(c, _via(c, "4.ludus"), &e),
        LUDUS_EXEMPLAR_NULLUM);
    CREDO_FALSUM(filum_existit(_via(c, "4.ludus")));
}

/* plagula @via nunc exemplar III est, laesa sub nomine suo manet */
interior vacuum
_restitutum_credere (
         CredoContextus* c,
     constans character* via,
                 chorda  laesa)
{
    LudusServatusNotitia n = ludus_servatus_inspicere(via, &FORMA,
        c->piscina);

    CREDO_AEQUALIS_I32(n.status, LUDUS_SERVATUS_BONUS);
    CREDO_CHORDA_AEQUALIS_LITERIS(n.index.summa, "3");
    CREDO_CHORDA_AEQUALIS_LITERIS(_octeti(c, chorda_ut_cstr(laesa,
        c->piscina)), "fractum");
    CREDO_AEQUALIS_I32(_quot(c, via, "tuta"), III);
    CREDO_VERUM(_mundum(c, via));
}

interior vacuum
_sectio_restituere (
    CredoContextus* c)
{
      constans character* via = _via(c, "1.ludus");
           LudusExemplar  e;
                  chorda  laesa;
                  chorda  altera;
             Constitutio* t = constitutio_creare(c->piscina);
           LudusServatus* s;
    LudusServatusNotitia  n;

    _laesum_parare(c, via);
    CREDO_AEQUALIS_I32(_quaerere(c, via, &e), LUDUS_EXEMPLAR_INVENTUM);
    CREDO_AEQUALIS_I32(ludus_exemplar_restituere(via, e.via, &FORMA,
        c->piscina, &laesa), LUDUS_RESTITUTUS);
    _restitutum_credere(c, via, laesa);

    CREDO_GRADUS("servatum vacuum (octeti nulli)");
    _vacuam_facere(c, via);
    CREDO_AEQUALIS_I32(_quaerere(c, via, &e), LUDUS_EXEMPLAR_INVENTUM);
    CREDO_AEQUALIS_I32(ludus_exemplar_restituere(via, e.via, &FORMA,
        c->piscina, &altera), LUDUS_RESTITUTUS);
    CREDO_VERUM(filum_existit(chorda_ut_cstr(altera, c->piscina)));
    _restitutum_credere(c, via, laesa);

    CREDO_GRADUS("sanum non restituitur");
    CREDO_AEQUALIS_I32(ludus_exemplar_restituere(via, e.via, &FORMA,
        c->piscina, NIHIL), LUDUS_RESTITUTIO_VETITA);

    CREDO_GRADUS("iterum laesum: nomen prius numquam rescribitur");
    CREDO_VERUM(filum_scribere(via, chorda_ex_literis("aliter",
        c->piscina)));
    CREDO_AEQUALIS_I32(ludus_exemplar_restituere(via, e.via, &FORMA,
        c->piscina, &altera), LUDUS_RESTITUTUS);
    CREDO_FALSUM(chorda_aequalis(laesa, altera));
    _restitutum_credere(c, via, laesa);

    CREDO_GRADUS("exemplar laesum: servatum idem manet");
    CREDO_VERUM(filum_scribere(via, chorda_ex_literis("tertium",
        c->piscina)));
    CREDO_AEQUALIS_I32(ludus_exemplar_restituere(via,
        chorda_ut_cstr(laesa, c->piscina), &FORMA, c->piscina, NIHIL),
        LUDUS_RESTITUTIO_FRACTA);
    CREDO_AEQUALIS_I32(ludus_exemplar_restituere(via, _via(c, "nihil"),
        &FORMA, c->piscina, NIHIL), LUDUS_RESTITUTIO_FRACTA);
    CREDO_CHORDA_AEQUALIS_LITERIS(_octeti(c, via), "tertium");
    CREDO_VERUM(_mundum(c, via));

    CREDO_GRADUS("discus plenus: servatum idem manet");
    _impedire(c, _via(c, "1.ludus.laesa-fit"));
    CREDO_AEQUALIS_I32(ludus_exemplar_restituere(via, e.via, &FORMA,
        c->piscina, NIHIL), LUDUS_RESTITUTIO_FRACTA);
    CREDO_CHORDA_AEQUALIS_LITERIS(_octeti(c, via), "tertium");
    CREDO_FALSUM(filum_existit(_via(c, "1.ludus.reddendum")));

    CREDO_GRADUS("ab alio tentum: nec exemplar nec reditus");
    CREDO_VERUM(constitutio_modulum_instituere(t, "ludus", I, NIHIL));
    CREDO_VERUM(constitutio_valores_declarare(t, "ludus", VALORES, I,
        NIHIL));
    _scribere(c, _via(c, "2.ludus"), &FORMA, I, PRIMUS);
    s = ludus_servatus_aperire(_via(c, "2.ludus"), &FORMA, t,
        c->piscina, &n);
    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_AEQUALIS_I32(ludus_exemplar_condere(_via(c, "2.ludus"),
        &FORMA), LUDUS_EXEMPLAR_SUPERVACUUM);
    CREDO_AEQUALIS_I32(_quaerere(c, _via(c, "2.ludus"), &e),
        LUDUS_EXEMPLAR_NULLUM);
    CREDO_AEQUALIS_I32(ludus_exemplar_restituere(_via(c, "2.ludus"),
        _exemplaris_via(c, via, ZEPHYRUM), &FORMA, c->piscina, NIHIL),
        LUDUS_RESTITUTIO_VETITA);
    ludus_servatus_claudere(s);
    constitutio_destruere(t);
}

/* quod in disco est si ludus inter duos gradus reditus perit: semper
 * iterum offertur et laesa integra manet */
interior vacuum
_sectio_interitus (
    CredoContextus* c)
{
     constans character* via;
              character  titulus[XXXII];
          LudusExemplar  e;
                 chorda  laesa;
                 chorda  acta = chorda_ex_literis("acta laesa",
                     c->piscina);
                    i32 gradus;

    per (gradus = ZEPHYRUM; gradus < VI; gradus++)
    {
        character diarium[XLVIII];

        sprintf(titulus, "%u.ludus", gradus);
        sprintf(diarium, "%u.ludus-wal", gradus);
        via = _via(c, titulus);
        _laesum_parare(c, via);
        CREDO_AEQUALIS_I32(_quaerere(c, via, &e),
            LUDUS_EXEMPLAR_INVENTUM);
        si (gradus >= I)
        {
            /* copia exemplaris semifacta */
            sprintf(titulus, "%u.ludus.reddendum", gradus);
            CREDO_VERUM(filum_scribere(_via(c, titulus),
                chorda_ex_literis("semi", c->piscina)));
        }
        si (gradus >= II)
        {
            sprintf(titulus, "%u.ludus.reddendum", gradus);
            CREDO_VERUM(filum_copiare(e.via, _via(c, titulus)));
            sprintf(titulus, "%u.ludus.laesa-fit", gradus);
            CREDO_VERUM(filum_scribere(_via(c, titulus),
                chorda_ex_literis("fra", c->piscina)));
        }
        si (gradus == III)
        {
            /* acta quoque laesa adsunt */
            CREDO_VERUM(filum_scribere(_via(c, diarium), acta));
        }
        si (gradus == IV)
        {
            /* "-wal" iam abiit, plagula nondum mutata */
            CREDO_AEQUALIS_I32(ludus_exemplar_restituere(via, e.via,
                &FORMA, c->piscina, &laesa), LUDUS_RESTITUTUS);
            CREDO_VERUM(filum_scribere(via, chorda_ex_literis(
                "fractum", c->piscina)));
        }
        si (gradus == V)
        {
            /* plagula ipsa abest, acta orba manent */
            CREDO_VERUM(filum_delere(via));
            CREDO_VERUM(filum_scribere(_via(c, diarium), acta));
        }
        CREDO_AEQUALIS_I32(_quaerere(c, via, &e),
            LUDUS_EXEMPLAR_INVENTUM);
        CREDO_AEQUALIS_I32(ludus_exemplar_restituere(via, e.via,
            &FORMA, c->piscina, &laesa), LUDUS_RESTITUTUS);
        si (gradus == V)
        {
            CREDO_AEQUALIS_I32(ludus_servatus_inspicere(via, &FORMA,
                c->piscina).status, LUDUS_SERVATUS_BONUS);
            CREDO_CHORDA_AEQUALIS_LITERIS(_octeti(c, chorda_ut_cstr(
                chorda_concatenare(laesa, chorda_ex_literis("-wal",
                c->piscina), c->piscina), c->piscina)), "acta laesa");
            CREDO_VERUM(_mundum(c, via));
            perge;
        }
        _restitutum_credere(c, via, laesa);
        CREDO_FALSUM(filum_existit(_via(c, diarium)));
        si (gradus == IV)
        {
            /* eadem laesa bis non transcribitur */
            sprintf(titulus, "-%u", II);
            CREDO_FALSUM(filum_existit(chorda_ut_cstr(
                chorda_concatenare(chorda_sectio(laesa, ZEPHYRUM,
                laesa.mensura - II), chorda_ex_literis(titulus,
                c->piscina), c->piscina), c->piscina)));
        }
    }
}

interior vacuum
_sectio_temporis (
    CredoContextus* c)
{
    character textus[LUDUS_EXEMPLAR_TEMPUS_MENSURA];
     DiesHora d = fasti_ex_unix_localis(1798874645);
    character hora[XVI];

    (vacuum)c;
    /* 2027-01-02 07:24:05 UTC: dies loci I aut II aut III est */
    ludus_exemplar_tempus_scribere((s64)1798874645 * 1000, textus);
    sprintf(hora, " at %02d:%02d", (integer)d.hora.hora,
        (integer)d.hora.minutum);
    CREDO_VERUM(strncmp(textus, "Jan ", IV) == ZEPHYRUM);
    CREDO_VERUM(strstr(textus, ", 2027 at ") != NIHIL);
    CREDO_VERUM(strstr(textus, hora) != NIHIL);
    ludus_exemplar_tempus_scribere((s64)1798874645 * 1000
        - (s64)20 * 86400 * 1000, textus);
    CREDO_VERUM(strncmp(textus, "Dec 1", V) == ZEPHYRUM);
    CREDO_VERUM(strstr(textus, ", 2026 at ") != NIHIL);
}

/* quod homo removit exemplaria sua secum ducit */
interior vacuum
_sectio_seponere (
    CredoContextus* c)
{
     constans character* via = _via(c, "1.ludus");
          LudusExemplar  e;
                 chorda  nova;

    _laesum_parare(c, via);
    CREDO_VERUM(filum_scribere(_via(c, "1.ludus.ante-2"),
        chorda_ex_literis("x", c->piscina)));
    CREDO_VERUM(ludus_servatus_seponere(via, c->piscina, &nova));
    CREDO_AEQUALIS_I32(_quot(c, via, "tuta"), ZEPHYRUM);
    CREDO_AEQUALIS_I32(_quot(c, via, "ante"), ZEPHYRUM);
    CREDO_AEQUALIS_I32(_quot(c, chorda_ut_cstr(nova, c->piscina),
        "tuta"), III);
    CREDO_VERUM(filum_scribere(via, chorda_ex_literis("fractum",
        c->piscina)));
    CREDO_AEQUALIS_I32(_quaerere(c, via, &e), LUDUS_EXEMPLAR_NULLUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "condere", _sectio_condere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "manent", _sectio_manent, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quaerere", _sectio_quaerere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "restituere", _sectio_restituere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "interitus", _sectio_interitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "seponere", _sectio_seponere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tempus", _sectio_temporis, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ludus_exemplaria", SECTIONES);
}
