/*
 * corpora_vis.h - corpora rigida: vis ex uno loco effusa (explosio)
 *
 * Corpora MOBILIA intra radium a loco repelluntur, in puncto quod loco
 * proximum est: ergo etiam volvuntur. Vis cum distantia aequaliter
 * decrescit. FIXA (muri) et solum sistunt: a loco ad corpus linea una
 * ducitur. Quae tacta sunt excitantur.
 *
 * METAE (corpora_iter.h) quae corpora non sunt (creaturae) in eadem
 * serie nuntiantur, sed non moventur: ludus eas laedit et pellit.
 *
 * IMPULSUS idem corpora levia celerius pellit quam gravia; summa
 * celeritas addita limitatur.
 *
 * CERTITUDO: + - * / sqrt solum. Series ordine indicum est: corpora,
 * deinde metae.
 *
 * USUS:
 *   vis = corpora_vis_ordinaria(locus, 4.0f, 900.0f);
 *   vis.auctor = dolium;
 *   n = corpora_vim_effundere(mundus, &vis, metae, metarum, tacti,
 *       TACTI_MAXIMI);
 */

#ifndef CORPORA_VIS_H
#define CORPORA_VIS_H

/* <aedilis corpus="lib/corpora_vis.c"/> */

#include "latina.h"
#include "corpora.h"
#include "corpora_iter.h"
#include "stereometria.h"

nomen structura {
    StereometriaVector locus;
                   f32 radius;
                   f32 impulsus;            /* N s, in medio */
                   f32 margo;               /* pars vis in radio
                                               ipso, 0 .. 1 */
                   f32 sursum;              /* additur directioni
                                               unitariae */
                   f32 celeritas_maxima;    /* addita */
      CorporaManubrium auctor;              /* non tangitur; nullum
                                               licet */
} CorporaVis;

nomen structura {
                   b32 est_meta;
                   i32 index;        /* metae, aut loci corporis */
      CorporaManubrium corpus;       /* metae: nullum */
                   f32 pars;         /* vis hic, > 0 .. 1 */
                   f32 distantia;
    StereometriaVector locus;        /* punctum proximum */
    StereometriaVector directio;     /* a vi ad rem, unitaria */
} CorporaVisTactus;

/* margo 0.25, sursum 0.35, celeritas maxima 14 */
CorporaVis
corpora_vis_ordinaria (
    StereometriaVector locus,
                   f32 radius,
                   f32 impulsus);

/* corpus unum tangeretur? Nihil pellitur. FALSUM: extra radium, post
 * murum, FIXUM, auctor ipse aut manubrium vetus */
b32
corpora_vis_tangit (
    constans CorporaMundus* mundus,
       constans CorporaVis* vis,
          CorporaManubrium  corpus,
          CorporaVisTactus* tactus);

/*
 * corpora_vim_effundere - inter gradus vocanda
 *
 * @metae: NIHIL licet si @metarum ZEPHYRUM
 * @tacti: @capacitate summa scribuntur; NIHIL licet si ZEPHYRUM
 *
 * Redde: numerus omnium quae tacta sunt; omnia pelluntur, etiam quae
 * series non capit. ZEPHYRUM si argumenta prava
 */
i32
corpora_vim_effundere (
          CorporaMundus* mundus,
    constans CorporaVis* vis,
   constans CorporaMeta* metae,
                    i32  metarum,
       CorporaVisTactus* tacti,
                    i32  capacitas);

#endif /* CORPORA_VIS_H */
