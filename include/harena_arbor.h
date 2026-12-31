/* harena_arbor.h - TABELLA ARTIUM MANIBUS REGITUR: claves et baculus
 * hypogei in actus tabellae (artes_tabella.h) vertuntur
 *
 * Idem in ludo harenae et in hypogeis ambulatoris. Dum patet, vocans
 * pugnam non movet.
 *
 * USUS, gradu quoque (LX in secunda; repetitio clavis tentae gradus
 * numerat):
 *   si (ligamina_ictum(l, HARENA_ACTIO_ARBOR))
 *       harena_arborem_aperire(&a, &l, ZEPHYRUM);
 *   si (a.patet && harena_arborem_curare(&a, l, &artes)) mutatae sunt
 *   quoque quadro: harena_arborem_pingere(&a, &artes, &scriptor)
 */
#ifndef HARENA_ARBOR_H
#define HARENA_ARBOR_H

/* <aedilis corpus="lib/harena_arbor.c"/> */

#include "latina.h"
#include "artes.h"
#include "experientia.h"
#include "artes_tabella.h"
#include "harena_merces.h"
#include "harena_artes.h"
#include "harena_scriptura.h"
#include "ligamina.h"

nomen structura {
    ArtesTabella tabella;
             b32 patet;
             i32 tenta_gradus;     /* directio eadem tenta */
      ArtesActio tenta_actio;
             b32 claudit;          /* fuga pressa: soluta claudet */
} HarenaArbor;

/* @l claves lusoris: ictus ante pressi, quos ludus non legit (F, Y in
 * antro), delentur, aliter tabella eos sequeretur (artes omnes
 * redderet) */
vacuum
harena_arborem_aperire (
    HarenaArbor* a,
       Ligamina* l,
            i32  lusor);

/* idem, pagina teli quod lusor in manu habet */
vacuum
harena_arborem_teli_aperire (
       HarenaArbor* a,
          Ligamina* l,
    constans Artes* artes,
               i32  lusor);

/* bulla teli pressa: @artes mutantur. VERUM: servandae sunt */
b32
harena_arbor_telum_curare (
    Ligamina* l,
       Artes* artes,
         i32  lusor);

/* claves lusoris qui eam aperuit; pausa, tabella, ipsa clavis aut fuga
 * (B, K) eam claudit. Fuga cum solvitur claudit: aliter bulla adhuc
 * tenta statim in ludo fugeret. Umeri aut I .. IV paginam mutant.
 * F aut Y TENTA (ARTES_REDDENDI_MORA) artes omnes reddit.
 * Ictus hic pressi in ludo non valent. VERUM: @artes mutatae sunt */
b32
harena_arborem_curare (
    HarenaArbor* a,
       Ligamina* l,
          Artes* artes);

/* ictus omnes @l delere praeter pausam, clavem arboris et exitum: quod
 * dum tabella patet pressum est in ludo non valet */
vacuum
harena_arbor_ictus_delere (
    Ligamina* l);

/* totam tabulam @s tegit */
vacuum
harena_arborem_pingere (
    constans HarenaArbor* a,
          constans Artes* artes,
         HarenaScriptura* s);

/* concursus modo inventus, dum novus est */
vacuum
harena_arbor_nuntiare (
    constans HarenaArtes* liber,
         HarenaScriptura* s);

/* lucrum hoc gradu collectum (@merces.victi) dare et lineam promovere.
 * VERUM: @artes servandae sunt (gradus crevit aut linea finita est) */
b32
harena_arbor_victos_curare (
             ExperientiaVisus* visus,
                        Artes* artes,
    constans ExperientiaMores* mores,
                 HarenaMerces* merces,
                          f32  dt);

/* ubi linea stet: summum schirmi, nisi locus ipse id tenet. In bello
 * vita dominorum imum quoque tenet */
#define HARENA_EXPERIENTIA_SUMMA   XIV
#define HARENA_EXPERIENTIA_BELLI   CXLVIII
#define HARENA_EXPERIENTIA_TURBAE  CLXXII

/* linea experientiae cum gradu, dum movetur; gradu novo nuntius quoque.
 * @monitum: quomodo tabella aperiatur; @y: HARENA_EXPERIENTIA_... */
vacuum
harena_arbor_experientiam_pingere (
    constans ExperientiaVisus* visus,
               constans Artes* artes,
           constans character* monitum,
                          i32  y,
              HarenaScriptura* s);

#endif /* HARENA_ARBOR_H */
