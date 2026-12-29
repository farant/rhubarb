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
 *
 * REGIMEN (fines, elastrum, impulsor) ordines singulos addit, secundum
 * directionem quam articulus liberam relinquit. Moles eorum responsum
 * est quod restat postquam aequationes durae iterum satisfactae sunt:
 * ergo porta circa cardinem in margine totam inertiam suam habet et
 * frequentia elastri vera est.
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
              CorporaRegimen* regimina_exitus;
                         i32  numerus;
                      Lentor  lentor;
                         f32  h;
                         f32  tempus;    /* gradus */
                         f32  velocitas_expellendi;
                         f32  saltus_loci;     /* mutatio velocitatis
                                                  maxima quam ordo
                                                  regiminis per
                                                  subgradum dat */
                         f32  saltus_anguli;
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
