/*
 * corpora_articuli_solutor_interna.h - PRIVATUM: articuli per
 * subgradus
 *
 * corpora_solutor.c haec in subgradibus suis vocat, si pars articulos
 * habet: semper articuli ante tactus.
 *
 * RATIO: quisque articulus duas aequationes habet, vis (loci) et
 * momenti (anguli). Quod articulus liberum relinquit in matrice molis
 * efficacis ZEPHYRUM est; ergo genera omnia eadem via solvuntur, et
 * solum _geometria ea distinguit. Error ut elastro duro corrigitur,
 * deinde remissio sine errore, ut tactus.
 */

#ifndef CORPORA_ARTICULI_SOLUTOR_INTERNA_H
#define CORPORA_ARTICULI_SOLUTOR_INTERNA_H

/* <aedilis corpus="lib/corpora_articuli_solutor.c"/> */

#include "latina.h"
#include "corpora_articuli_tabula_interna.h"
#include "corpora_mobile_interna.h"
#include "corpora_solutor_interna.h"

nomen structura ArticulusSolutus ArticulusSolutus;

nomen structura {
            ArticulusSolutus* articuli;
    CorporaArticulusImpulsus* exitus;
                         i32  numerus;
                      Lentor  lentor;
                         f32  h;
                         f32  tempus;    /* gradus */
} ArticuliOpus;

memoriae_index
corpora_articuli_magnitudo (
    i32 articulorum);

/* @mobilia: ordine corporum partis, iam parata. Memoria: partis */
ArticuliOpus
corpora_articuli_parare (
    constans CorporaPars* pars,
                  Mobile* mobilia,
                     f32  h);

/* impulsus subgradus prioris iterum dare */
vacuum
corpora_articuli_iterare (
    ArticuliOpus* opus);

/* @remissio: sine correctione erroris */
vacuum
corpora_articuli_solvere (
    ArticuliOpus* opus,
             b32  remissio);

/* post motum mobilium: ducta et geometria */
vacuum
corpora_articuli_promovere (
    ArticuliOpus* opus);

/* exitus implere */
vacuum
corpora_articuli_finire (
    ArticuliOpus* opus);

#endif /* CORPORA_ARTICULI_SOLUTOR_INTERNA_H */
