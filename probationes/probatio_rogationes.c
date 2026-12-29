/* probatio_rogationes.c - verba ludi, iussa, tabula communis et
 * auxilium; portus verus in 127.0.0.1 */
#include "latina.h"
#include "credo.h"
#include "constitutio.h"
#include "filum.h"
#include "rogationes.h"
#include "tcp.h"
#include <stdio.h>
#include <string.h>

#define CONATUS     200000

nomen structura {
    i32 rogata;
    i32 iussa;
} Ludus;

/* via sub area sectionis (credo_area), non in build/ arboris: fabrica
 * scripturam extra aream membri recusat ('scripsit extra vestigium') */
interior constans character*
_portus_via (
    CredoContextus* c)
{
    constans character* area = credo_area(c);
                chorda  via;

    si (area == NIHIL)
    {
        area = "build";
    }
    via = chorda_concatenare(chorda_ex_literis(area, c->piscina),
        chorda_ex_literis("/portus.txt", c->piscina), c->piscina);
    redde chorda_ut_cstr(via, c->piscina);
}

interior vacuum
_locus (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
    ((Ludus*)datum)->rogata++;
    sprintf(responsum, "locus [%s] %u\n", argumentum,
        (insignatus integer)capacitas);
}

interior vacuum
_imago (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
    (vacuum)capacitas;
    ((Ludus*)datum)->rogata++;
    sprintf(responsum, "imago [%s]\n", argumentum);
}

/* "i ..." solum accipit */
interior b32
_iussum (
                vacuum* datum,
    constans character* linea,
             character* responsum,
                   i32  capacitas)
{
    (vacuum)capacitas;
    si (strncmp(linea, "i ", II) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    ((Ludus*)datum)->iussa++;
    strcpy(responsum, "itur\n");
    redde VERUM;
}

hic_manens constans RogatioVerbum VERBA[] = {
    { "locus", FALSUM, "locus", _locus },
    { "imago", VERUM, "imago NOMEN", _imago }
};

interior RogationesForma
_forma (
    Ludus* ludus)
{
    RogationesForma f;

    memset(&f, ZEPHYRUM, magnitudo(f));
    memset(ludus, ZEPHYRUM, magnitudo(*ludus));
    f.verba     = VERBA;
    f.verborum  = II;
    f.datum     = ludus;
    redde f;
}

interior vacuum
_sectio_distributio (
    CredoContextus* c)
{
    RogationesForma f;
              Ludus ludus;
          character r[ROGATIONES_RESPONSUM];

    (vacuum)c;
    f = _forma(&ludus);

    CREDO_GRADUS("verbum solum, et verbum cum argumento");
    rogationes_respondere(&f, "locus", r, ROGATIONES_RESPONSUM);
    CREDO_LITERAE_AEQUALES(r, "locus [] 16384\n");
    rogationes_respondere(&f, "imago a b.png", r,
        ROGATIONES_RESPONSUM);
    CREDO_LITERAE_AEQUALES(r, "imago [a b.png]\n");
    rogationes_respondere(&f, "imago ", r, ROGATIONES_RESPONSUM);
    CREDO_LITERAE_AEQUALES(r, "imago []\n");
    CREDO_AEQUALIS_I32(ludus.rogata, III);

    CREDO_GRADUS("verbum non integrum aut superfluum: auxilium");
    rogationes_respondere(&f, "locusta", r, ROGATIONES_RESPONSUM);
    CREDO_LITERAE_AEQUALES(r, "error: verbum ignotum\n"
        "verba: locus, imago NOMEN\n");
    rogationes_respondere(&f, "locus x", r, ROGATIONES_RESPONSUM);
    CREDO_VERUM(strncmp(r, "error: ", VII) == ZEPHYRUM);
    rogationes_respondere(&f, "imago", r, ROGATIONES_RESPONSUM);
    CREDO_VERUM(strncmp(r, "error: ", VII) == ZEPHYRUM);
    rogationes_respondere(&f, "", r, ROGATIONES_RESPONSUM);
    CREDO_VERUM(strncmp(r, "error: ", VII) == ZEPHYRUM);
    CREDO_AEQUALIS_I32(ludus.rogata, III);
}

interior vacuum
_sectio_iussa (
    CredoContextus* c)
{
    RogationesForma f;
              Ludus ludus;
          character r[ROGATIONES_RESPONSUM];

    f         = _forma(&ludus);
    f.iussum  = _iussum;
    f.iussa   = "iussa: i X Z";
    f.tabula  = constitutio_creare(c->piscina);
    CREDO_NECESSE(f.tabula);

    CREDO_GRADUS("iussa prima rogantur, cetera transeunt");
    rogationes_respondere(&f, "i 1 2", r, ROGATIONES_RESPONSUM);
    CREDO_LITERAE_AEQUALES(r, "itur\n");
    rogationes_respondere(&f, "locus", r, ROGATIONES_RESPONSUM);
    CREDO_LITERAE_AEQUALES(r, "locus [] 16384\n");
    CREDO_AEQUALIS_I32(ludus.iussa, I);

    CREDO_GRADUS("tabula communis sine opere ludi");
    rogationes_respondere(&f, "valor nihil.est", r,
        ROGATIONES_RESPONSUM);
    CREDO_VERUM(strncmp(r, "error: ", VII) == ZEPHYRUM);
    CREDO_NIHIL(strstr(r, "verbum ignotum"));

    CREDO_GRADUS("auxilium omnia nominat");
    rogationes_respondere(&f, "quid", r, ROGATIONES_RESPONSUM);
    CREDO_LITERAE_AEQUALES(r, "error: verbum ignotum\n"
        "verba: locus, imago NOMEN, valores [PRAEFIXUM], valor NOMEN,"
        " explica NOMEN\niussa: i X Z\n");
    constitutio_destruere(f.tabula);
}

interior vacuum
_sectio_portus (
    CredoContextus* c)
{
    RogationesForma f;
         Rogationes r;
         Rogationes altera;
              Ludus ludus;
        TcpResultus res;
          character textus[CXXVIII];
                i32 lectum = ZEPHYRUM;
                i32 k;

    CREDO_GRADUS("clausae: nihil fit");
    memset(&r, ZEPHYRUM, magnitudo(r));
    rogationes_curare(&r);
    rogationes_claudere(&r);

    CREDO_GRADUS("portus verus: linea missa, responsum datum");
    f = _forma(&ludus);
    CREDO_AEQUALIS_S32(rogationes_aperire(&r, &f, _portus_via(c)),
        ZEPHYRUM);
    CREDO_NECESSE(r.auscultator);
    res = tcp_connectere("127.0.0.1", auscultator_portus(r.auscultator),
        c->piscina);
    CREDO_NECESSE(res.successus);
    CREDO_VERUM(tcp_mittere_omnia(res.connexio,
        (constans i8*)(constans vacuum*)"imago x\n", VIII));
    per (k = ZEPHYRUM; k < CONATUS && ludus.rogata == ZEPHYRUM; k++)
    {
        rogationes_curare(&r);
    }
    CREDO_AEQUALIS_I32(ludus.rogata, I);
    per (;;)
    {
        s32 n = tcp_recipere(res.connexio,
            (i8*)(vacuum*)(textus + lectum), C - lectum);

        si (n <= 0)
        {
            frange;
        }
        lectum += (i32)n;
    }
    textus[lectum] = '\0';
    CREDO_LITERAE_AEQUALES(textus, "imago [x]\n");
    tcp_claudere(res.connexio);

    CREDO_GRADUS("alter portum tenentem non obruit");
    CREDO_VERUM(rogationes_aperire(&altera, &f, _portus_via(c))
        != ZEPHYRUM);
    CREDO_NIHIL(altera.auscultator);
    rogationes_claudere(&altera);
    CREDO_VERUM(filum_existit(_portus_via(c)));
    rogationes_claudere(&r);
    CREDO_NIHIL(r.auscultator);
    CREDO_FALSUM(filum_existit(_portus_via(c)));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "distributio", _sectio_distributio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iussa", _sectio_iussa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "portus", _sectio_portus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("rogationes", SECTIONES);
}
