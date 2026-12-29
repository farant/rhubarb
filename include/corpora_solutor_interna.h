/*
 * corpora_solutor_interna.h - PRIVATUM corporum rigidorum: status
 * mundi et solutor insularum
 *
 * corpora.c statum regit; corpora_solutor.c insulas movet. Omnia per
 * indices iunguntur, nullus locus memoriae in statu iacet.
 *
 * SOLUTOR statum LEGIT solum et exitum in memoriam suam scribit
 * (opifices.h R1, R8): dominus eum postea in statum refert. Ideo
 * bita a numero operariorum non pendent.
 *
 * RATIO: gradus in subgradus dividitur; quoque subgradu vires,
 * impulsus gradus prioris iterum dati, tactus ut elastra dura et
 * lenta (penetratio leniter solvitur), motus, deinde tactus iterum
 * sine elastro, ut vis expellendi in velocitate non maneat. Resultus
 * in fine.
 */

#ifndef CORPORA_SOLUTOR_INTERNA_H
#define CORPORA_SOLUTOR_INTERNA_H

/* <aedilis corpus="lib/corpora_solutor.c"/> */

#include "latina.h"
#include "corpora.h"
#include "corpora_articuli_tabula_interna.h"
#include "corpora_forma.h"
#include "corpora_tactus.h"
#include "stereometria.h"

/* vexilla corporis */
#define CORPUS_VIVUM       0x01u
#define CORPUS_QUIESCENS   0x02u
#define CORPUS_LAPSUM      0x04u    /* iam nuntiatum */
#define CORPUS_GYRANS      0x08u    /* inertia axibus inaequalis */

nomen structura {
        StereometriaVector centrum;       /* molis, in mundo */
     StereometriaQuaternio versio;
        StereometriaVector velocitas;
        StereometriaVector angularis;
        StereometriaVector centrum_intus; /* in corpore */
      StereometriaTernaria inertia;       /* in corpore */
      StereometriaTernaria inversa;
                       f32 moles;
                       f32 moles_inversa;
                       f32 radius;        /* a centro ad extremum */
                       f32 crassitudo;    /* semita qua murum transire
                                             non potest */
                       f32 quies;         /* secundae */
                       i32 genus;
                       i32 vexilla;
                       i32 generatio;
                       s32 forma_prima;   /* -I: nulla */
                       i32 insula;        /* quiescentis: minimum
                                             corpus insulae suae */
} CorporaCorpus;

nomen structura {
    StereometriaVector impulsus_frictio;  /* in mundo */
                   f32 impulsus;
                   i32 vestigium;
    StereometriaVector locus;
                   f32 profunditas;
} CorporaTactusStatus;

/* forma_b in tactu soli: a est solum, corpus_a et corpus_b idem
 * corpus */
#define FORMA_SOLI         0xFFFFFFFFu

nomen structura {
                     i32 forma_a;         /* minor */
                     i32 forma_b;
                     i32 corpus_a;
                     i32 corpus_b;
    CorporaTactusMemoria memoria;
      StereometriaVector normalis;
      StereometriaVector volutatio;       /* impulsus angularis */
                     i32 punctorum;
                     i32 novus;           /* ante non tangebat */
                     f32 frictio;
                     f32 resultus;
                     f32 resistentia;
                     f32 celeritas;       /* soli secundum normalem */
                     s32 sequens;         /* tactus soli eiusdem
                                             formae; -I: ultimus */
     CorporaTactusStatus puncta[CORPORA_TACTUS_PUNCTA_MAXIMA];
} CorporaIunctio;

/* pars insularum: corpora et iunctiones ordine insularum */
nomen structura {
      constans CorporaMores* mores;
     constans CorporaCorpus* corpora;
    constans CorporaIunctio* iunctiones;
               constans i32* ordo_corporum;    /* MOBILIA partis */
               constans i32* ordo_iunctionum;  /* tangentes partis */
               constans i32* sedes;            /* corpus -> index in
                                                  ordine gradus */
                        i32  initium;          /* sedes prima partis */
                        i32  corporum;
                        i32  iunctionum;
  constans CorporaArticulus* articuli;          /* ZEPHYRUM numero:
                                                  sequentia vacant */
               constans i32* ordo_articulorum;
                        i32  articulorum;
                     vacuum* memoria_articulorum;
    constans CorporaRegimen* regimina;          /* NIHIL si nullum
                                                  umquam datum est */
                        i32  exactorum;        /* inter articulos */
                     vacuum* memoria_exactorum;
                        i32  prima;            /* insulae partis */
                        i32  ultra;
               constans i32* initia_corporum;  /* insularum */
               constans i32* initia_iunctionum;
               constans i32* initia_articulorum;
                        i32  divisio;          /* cursus: subgradus
                                                  toties dividuntur */
} CorporaPars;

nomen structura {
        StereometriaVector centrum;
     StereometriaQuaternio versio;
        StereometriaVector velocitas;
        StereometriaVector angularis;
} CorporaMotus;

nomen structura {
    StereometriaVector volutatio;
    StereometriaVector frictio[CORPORA_TACTUS_PUNCTA_MAXIMA];
                   f32 impulsus[CORPORA_TACTUS_PUNCTA_MAXIMA];
                   f32 velocitas;    /* accessus maximus ante gradum */
                   f32 summa;        /* impulsus normalis gradus */
} CorporaImpulsus;

nomen structura {
    StereometriaVector impulsus;       /* subgradus ultimi */
    StereometriaVector momentum;
                   f32 vis;            /* media gradus, newtonia */
                   f32 vis_momenti;    /* media gradus, N m */
                   i32 vigil;          /* regimen dormire vetat */
                   i32 omissus;        /* exactus, sed iteratus */
} CorporaArticulusImpulsus;

/* ordine corporum, iunctionum, articulorum partis; articuli NIHIL si
 * nulli */
nomen structura {
                CorporaMotus* motus;
             CorporaImpulsus* impulsus;
    CorporaArticulusImpulsus* articuli;
              CorporaRegimen* regimina;    /* activa sola implentur */
} CorporaExitus;

/* octeti quos solvere pro parte tanta poscit (exitu incluso) */
memoriae_index
corpora_solutor_magnitudo (
    i32 corporum,
    i32 iunctionum);

/* octeti memoriae articulorum partis, praeterea */
memoriae_index
corpora_solutor_articulorum_magnitudo (
    i32 articulorum);

/* octeti exactorum partis, praeterea */
memoriae_index
corpora_solutor_exactorum_magnitudo (
    i32 exactorum);

/* @memoria: corpora_solutor_magnitudo octeti, ad VIII ordinati;
 * exitus intra eam iacet */
CorporaExitus
corpora_solutor_solvere (
    constans CorporaPars* pars,
                  vacuum* memoria);

#endif /* CORPORA_SOLUTOR_INTERNA_H */
