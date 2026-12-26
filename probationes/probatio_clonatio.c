/* probatio_clonatio.c - Probationes clonationis (clonefile, pythonica
 * S3). Arbores in area SUITAE (credo_area sub TMPDIR: eadem area
 * APFS, et fabrica eam ingressum non putat). */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "credo.h"
#include "clonatio.h"
#include <stdio.h>
#include <errno.h>

/* radix = via areae suitae (c->suita; in parare_suitae credo_area) */
#define FONS      _in_suita(c, "/fons")
#define DESTINATA _in_suita(c, "/destinata")

interior constans character*
_in_suita (
         CredoContextus* c,
     constans character* titulus)
{
    constans character* radix = (constans character*)(c->suita
        != NIHIL ? c->suita : c->datum);

    redde chorda_ut_cstr(chorda_concatenare(chorda_ex_literis(radix,
        c->piscina), chorda_ex_literis(titulus, c->piscina),
        c->piscina), c->piscina);
}

interior b32
_textus_est (
       constans character* via,
       constans character* exspectatum,
                  Piscina* piscina)
{
    chorda contentum = filum_legere_totum(via, piscina);

    redde contentum.datum != NIHIL
        && chorda_aequalis_literis(contentum, exspectatum);
}

/* fixura suitae: fons communis (sectiones eum legunt, numquam mutant) */
interior vacuum
_suitam_parare (
    CredoContextus* c)
{
    c->datum = chorda_ut_cstr(chorda_ex_literis(credo_area(c),
        c->piscina), c->piscina);
    CREDO_VERUM(filum_directorium_creare_cum_parentibus(_in_suita(c,
        "/fons/sub")));
    CREDO_VERUM(filum_scribere_literis(_in_suita(c, "/fons/a.txt"),
        "alpha\n"));
    CREDO_VERUM(filum_scribere_literis(_in_suita(c, "/fons/sub/b.txt"),
        "beta\n"));
}


/* ========================================================
 * PROBARE: arbor tota uno vocamine
 * ======================================================== */

interior vacuum
_sectio_prima (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    /* ordine liber: destinata sectionis tertiae (si prior cucurrit)
     * removetur */
    (vacuum)filum_arborem_delere(DESTINATA);
    CREDO_VERUM(clonatio_facere(FONS, DESTINATA));
    CREDO_VERUM(_textus_est(_in_suita(c, "/destinata/a.txt"), "alpha\n",
        piscina));
    CREDO_VERUM(_textus_est(_in_suita(c, "/destinata/sub/b.txt"),
        "beta\n", piscina));

    /* copy-on-write: scriptura in clone fontem non tangit */
    CREDO_VERUM(filum_scribere_literis(_in_suita(c, "/destinata/a.txt"),
        "mutatum\n"));
    CREDO_VERUM(_textus_est(_in_suita(c, "/fons/a.txt"), "alpha\n",
        piscina));
    CREDO_VERUM(_textus_est(_in_suita(c, "/destinata/a.txt"),
        "mutatum\n", piscina));
}


/* ========================================================
 * PROBARE: plagula singula
 * ======================================================== */

interior vacuum
_sectio_secunda (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    CREDO_VERUM(clonatio_facere(_in_suita(c, "/fons/sub/b.txt"),
        _in_suita(c, "/b_clonata.txt")));
    CREDO_VERUM(_textus_est(_in_suita(c, "/b_clonata.txt"), "beta\n",
        piscina));
}


/* ========================================================
 * PROBARE: recusationes
 * ======================================================== */

interior vacuum
_sectio_tertia (
    CredoContextus* c)
{
    (vacuum)c;
    /* ordine liber: destinata iam exstans (olim a sectione prima) */
    si (!filum_existit(DESTINATA))
    {
        (vacuum)clonatio_facere(FONS, DESTINATA);
    }
    errno = ZEPHYRUM;
    CREDO_FALSUM(clonatio_facere(FONS, DESTINATA));
    CREDO_AEQUALIS_S32((s32)errno, (s32)EEXIST);
    errno = ZEPHYRUM;
    CREDO_FALSUM(clonatio_facere(_in_suita(c, "/nusquam"), _in_suita(c,
        "/alibi")));
    CREDO_AEQUALIS_S32((s32)errno, (s32)ENOENT);
    CREDO_FALSUM(filum_existit(_in_suita(c, "/alibi")));
    CREDO_FALSUM(clonatio_facere(NIHIL, _in_suita(c, "/alibi")));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "arbor directorii", _sectio_prima, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plagula singula", _sectio_secunda, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusationes", _sectio_tertia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere_cum("clonatio", SECTIONES,
        _suitam_parare, NIHIL);
}
