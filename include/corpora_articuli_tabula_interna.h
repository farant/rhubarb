/*
 * corpora_articuli_tabula_interna.h - PRIVATUM: tabula articulorum
 *
 * Status articulorum mundi unius: frustum unum octetorum sine locis
 * memoriae, ergo una copia servatur. Corpora sola per indices nota
 * sunt; situs eorum mundus (corpora.c) dat.
 *
 * NEXUS: articuli eiusdem corporis in ordine pendent. Nexus unus est
 * articulus * II + latus (0: a, 1: b); -I finis.
 */

#ifndef CORPORA_ARTICULI_TABULA_INTERNA_H
#define CORPORA_ARTICULI_TABULA_INTERNA_H

/* <aedilis corpus="lib/corpora_articuli_tabula.c"/> */

#include "latina.h"
#include "corpora.h"
#include "corpora_articuli.h"
#include "piscina.h"
#include "stereometria.h"

/* pro indice corporis: mundus fixus */
#define CORPUS_MUNDI       0xFFFFFFFFu

nomen structura {
                      i32 genus;
                      i32 vivus;
                      i32 generatio;
                      i32 collidunt;
                      i32 corpora[II];     /* aut CORPUS_MUNDI */
                      s32 sequentes[II];   /* nexus; liberorum:
                                              [0] articulus */
       StereometriaVector ancorae[II];     /* ab origine corporis, axibus
                                              eius; mundi: in mundo */
    StereometriaQuaternio bases[II];       /* in corpore; axis = z.
                                              Initio in mundo pares:
                                              angulus et via inde */
                      f32 longitudo;
                      f32 vis_maxima;
                      f32 momentum_maximum;
       StereometriaVector impulsus;        /* subgradus ultimi, mundi */
       StereometriaVector momentum;
                      f32 vis_gradus;
                      f32 momentum_gradus;
} CorporaArticulus;

/* CorporaRegimen.activum */
#define REGIMEN_DATUM      0x01u
#define REGIMEN_EXACTUM    0x02u    /* articulus exacte solvitur */

/* fines, elastrum, impulsor articuli eiusdem indicis. Tabula propria
 * est: articuli sine regimine idem digestum habent ac ante eam */
nomen structura {
    CorporaArticulusRegimen mores;
                        i32 activum;       /* REGIMEN_*; 0: cetera
                                              nulla */
                        f32 angulus;       /* [-pi, pi]; vertentium */
                        s32 gyri;          /* et praeterea integri */
                        f32 elastrum;      /* impulsus subgradus */
                        f32 impulsor;
                        f32 imus;
                        f32 summus;
                        f32 conus;
                        f32 vis_gradus;    /* impulsoris */
} CorporaRegimen;

nomen structura {
    i32 signum;
    i32 octeti;
    i32 capacitas;
    i32 corpora;        /* capacitas mundi */
    i32 vivi;
    i32 summa;          /* loci umquam adhibiti */
    s32 liber;
    i32 seiungentes;    /* vivi quorum corpora se non tangunt */
    i32 recusati;
    i32 rupti;
    i32 rupturae;       /* gradus ultimi */
    i32 omissi;         /* gradus ultimi: exacti qui iterati sunt */
} CorporaArticuliCaput;

nomen structura {
    CorporaArticuliCaput* caput;
        CorporaArticulus* articuli;
                     s32* primi;       /* corporum: nexus */
          CorporaRuptura* rupturae;
          CorporaRegimen* regimina;         /* tabula altera; ante eam
                                               caput octetorum VIII */
                     i32* adhibita;         /* regimen umquam datum */
          memoriae_index  octeti_regiminum; /* ab adhibita */
          memoriae_index  octeti;      /* frusti a capite */
} CorporaArticuli;

/* NIHIL si argumenta prava aut memoria deficit */
CorporaArticuli*
corpora_tabula_creare (
    Piscina* piscina,
        i32  capacitas,
        i32  corpora);

/* omnes abeunt; generationes manent */
vacuum
corpora_tabula_vacare (
    CorporaArticuli* tabula);

/* @novus: genus, corpora, ancorae, bases, mores; cetera hic ponuntur.
 * Redde: index, aut -I si plena (numeratur) */
s32
corpora_tabula_inserere (
              CorporaArticuli* tabula,
    constans CorporaArticulus* novus);

vacuum
corpora_tabula_tollere (
    CorporaArticuli* tabula,
                i32  articulus);

/* index, aut -I si manubrium vetus */
s32
corpora_tabula_invenire (
      constans CorporaArticuli* tabula,
     CorporaArticulusManubrium  manubrium);

/* articulus vivus duo corpora se tangere vetat */
b32
corpora_tabula_seiungit (
    constans CorporaArticuli* tabula,
                         i32  corpus_a,
                         i32  corpus_b);

b32
corpora_tabula_sana (
    constans CorporaArticuli* tabula);

/* quot primorum @numerus exacte solvantur */
i32
corpora_tabula_exacti (
    constans CorporaRegimen* regimina,
                        i32  numerus);

/* torsio basis b circa axem z basis a, [-pi, pi]; @conus: angulus
 * inter axes (NIHIL licet) */
f32
corpora_articuli_torsio (
    StereometriaQuaternio  basis_a,
    StereometriaQuaternio  basis_b,
                      f32* conus);

/* gyri integri novi: angulus novus a priore minus quam semigyrum abest
 * */
s32
corpora_articuli_gyri (
    f32 prior,
    f32 novus,
    s32 gyri);

#endif /* CORPORA_ARTICULI_TABULA_INTERNA_H */
