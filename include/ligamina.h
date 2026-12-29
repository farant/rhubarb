/*
 * ligamina.h - claves et bullae ad ACTIONES TITULATAS ligatae
 *
 * Ludus tabulam dat (data mera): actio, genus, codex. Actiones sunt
 * numeri ludi ipsius (enumeratio eius), 0 .. actionum - 1.
 *
 *   TENTA  dum ligamen ULLUM actionis tenetur (duae claves eiusdem
 *          actionis: altera soluta, actio manet)
 *   ICTUS  ab ultima lectione pressa; lectio eum tollit. Ictus
 *          brevior quadro non perit; clavis tenta non iterat
 *
 * Eventus fenestrae per ligamina_eventum_accipere, notitiae moderaminis
 * per ligamina_notitiam_accipere (ex proscaenio aut
 * moderamen_frons_haurire). Focus amissus omnia liberat.
 *
 * PURUM: nec fenestram nec machinam tangit; probationes eventus
 * manu faciunt. Actiones quas lector scriptus aut iterum lectus dat
 * ludus ipse miscet.
 *
 * USUS:
 *   hic constans Ligamen TABULA[] = {
 *       { ACTIO_SALIT, LIGAMEN_RUNA, ' ' },
 *       { ACTIO_SALIT, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA } };
 *   ligamina_initiare(&l, TABULA, II, ACTIONUM);
 *   eventu quoque: ligamina_eventum_accipere(&l, &eventus);
 *   notitia quaque: ligamina_notitiam_accipere(&l, &notitia);
 *   gradu quoque:   si (ligamina_ictum(&l, ACTIO_SALIT)) salire
 */

#ifndef LIGAMINA_H
#define LIGAMINA_H

/* <aedilis nexus="purus"/> - clausura sine regula nexus */
/* <aedilis corpus="lib/ligamina.c"/> */

#include "latina.h"
#include "eventus.h"
#include "moderamen.h"
#include "moderamen_lusor.h"

#define LIGAMINA_MAXIMA   LXIV
#define ACTIONES_MAXIMAE  LXIV

nomen enumeratio {
    LIGAMEN_CLAVIS = ZEPHYRUM,  /* codex CLAVIS_* */
    LIGAMEN_RUNA,               /* littera, semper minuscula */
    LIGAMEN_BULLA,              /* ModeramenBulla, moderamen quodvis */
    /* baculus sinister ultra partes centesimas @codex inclinatus */
    LIGAMEN_BACULUS_SURSUM,
    LIGAMEN_BACULUS_DEORSUM,
    LIGAMEN_BACULUS_DEXTRORSUM,
    LIGAMEN_BACULUS_SINISTRORSUM
} LigamenGenus;

nomen structura {
             i32 actio;
    LigamenGenus genus;
             i32 codex;
} Ligamen;

nomen structura {
    constans Ligamen* tabula;            /* vocatoris, manet */
                 i32  numerus;
                 i32  actionum;
                 b32  tentae[LIGAMINA_MAXIMA];
                 b32  ictus[ACTIONES_MAXIMAE];
      ModeramenLusor  lusor;
} Ligamina;

/* FALSUM (et tabula vacua) si tabula nimis longa est aut actionem
 * extra fines nominat */
b32
ligamina_initiare (
            Ligamina* l,
    constans Ligamen* tabula,
                 i32  numerus,
                 i32  actionum);

/* VERUM si eventus ligamen ullum tetigit (clavis soluta quoque) */
b32
ligamina_eventum_accipere (
            Ligamina* l,
    constans Eventus* eventus);

/* Notitiam moderaminis accipere */
vacuum
ligamina_notitiam_accipere (
                     Ligamina* l,
    constans ModeramenNotitia* notitia);

/* Omnes actiones solvere, ictus non lectos delere */
vacuum
ligamina_liberare (
    Ligamina* l);

/* bulla moderaminis @actionis fortasse alibi pressa est et adhuc
 * tenetur: donec soluta videatur ictus non fit. Clavis tenta hoc non
 * eget: iteratio eius numquam ictus est */
vacuum
ligamina_bullam_tacere (
    Ligamina* l,
         i32  actio);

b32
ligamina_tenta (
    constans Ligamina* l,
                  i32  actio);

b32
ligamina_ictum (
    Ligamina* l,
         i32  actio);

/* AXIS ex duabus actionibus et baculo: +1 @plus sola tenta, -1 @minus
 * sola, 0 ambae, aliter @baculus */
f32
ligamina_axis (
    constans Ligamina* l,
                  i32  minus,
                  i32  plus,
                  f32  baculus);

/* baculus sinister moderaminis fortissimi (zona mortua iam dempta) */
ModeramenIntentum
ligamina_baculus (
    constans Ligamina* l);

#endif /* LIGAMINA_H */
