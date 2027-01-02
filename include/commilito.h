/* commilito.h - COMMILITO: athleta quem machina regit et qui iuxta
 * lusorem pugnat, artibus ex semine sortitis
 *
 * ARTES regulis arborum ipsis emuntur (artes.h): ramus principalis ab
 * imo ad summum, cetera puncta sorte, semper super nodum iam emptum.
 * Ergo aedificatio quaeque aliquid visibile facit, etiam mira.
 *
 * AGIT: hostem proximum petit nec longe a duce abit; glandibus et arcu
 * e spatio pugnat, ictibus comminus; ducem iacentem adit, ut vocans eum
 * levet. Ipse prostratus post moram sua sponte surgit.
 *
 * Locum nescit: pericula propria (gigantis ictus) vocans ante
 * commilito_velle tractat. Nihil pingit. Eadem lege ac pugna.h: idem
 * semen, idem cursus.
 *
 * USUS (athleta I machinae est):
 *   commilito_incipere(&c, semen, PERSONAE_LUDI, persona_lusoris, X);
 *   quoque gradu:
 *     commilito_velle(&c, &pugna, I, ZEPHYRUM, &voluntas, &iactus);
 *     modi athletae I: c.artes[COMMILITO_GLANS], ...
 *     pugna_gradi(...);
 *     commilito_gradi(&c, &pugna, &mores, I, PUGNA_DT);
 */
#ifndef COMMILITO_H
#define COMMILITO_H

/* <aedilis corpus="lib/commilito.c"/> */

#include "latina.h"
#include "iactus.h"
#include "pugna.h"
#include "pugna_mores.h"

#define COMMILITO_PUNCTA     X
#define COMMILITO_SURGIT     10.0f    /* secundae post casum */
#define COMMILITO_TITULI     VIII

/* ordine arborum in artes.h */
nomen enumeratio {
    COMMILITO_GLANS = ZEPHYRUM,
    COMMILITO_ARCUS,
    COMMILITO_ICTUS,
    COMMILITO_GENERA
} CommilitoGenus;

nomen structura {
               b32 adest;
               i32 persona;
    CommilitoGenus genus;               /* oppugnatio principalis */
               i32 artes[COMMILITO_GENERA];  /* vexilla nodorum */
               i32 telum;               /* Telum in manu */
               f32 tempus;              /* secundae ab adventu */
               f32 iacet;               /* secundae ex casu; 0: stat */
               b32 surrexit;            /* hoc gradu, sua sponte */
               i32 tendit;              /* gradus arcus tenti */
               f32 latus;               /* -1, 1: qua obstacula vitet */
               i32 haeret;              /* gradus sine motu */
               i32 vitat;               /* gradus adhuc a latere */
} Commilito;

/* persona ex @personarum praeter @vetitam; artes @puncta punctorum */
vacuum
commilito_incipere (
    Commilito* c,
          i64  semen,
          i32  personarum,
          i32  vetita,
          i32  puncta);

/* lusor personam mutavit: commilito numquam eadem est */
vacuum
commilito_personam_vitare (
    Commilito* c,
          i32  personarum,
          i32  vetita);

/* quid hoc gradu velit athleta @index iuxta @ducem */
vacuum
commilito_velle (
           Commilito* c,
      constans Pugna* pugna,
                 i32  index,
                 i32  dux,
       PugnaVoluntas* voluntas,
      IactusVoluntas* iactus);

/* post gradum pugnae: tempus, casus, reditus */
vacuum
commilito_gradi (
              Commilito* c,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i32  index,
                    f32  dt);

/* "Acorn", "Bow", "Melee" */
constans character*
commilito_generis_titulus (
    CommilitoGenus genus);

/* nodus summus rami cuiusque, principalis primus; @genera: cuius
 * arboris quisque sit. Quot */
i32
commilito_artes_enumerare (
        constans Commilito*  c,
    constans character*      tituli[COMMILITO_TITULI],
        CommilitoGenus       genera[COMMILITO_TITULI]);

i32
commilito_signatura (
    constans Commilito* c);

#endif /* COMMILITO_H */
