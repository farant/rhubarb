/* terrenum_vivum.h - TERRENUM VIVUM: terra infinita circa punctum quod
 * movetur, dum luditur
 *
 * Copias tres et ordinem operum earum tenet:
 *   tesserae   terra propinqua (terrenum_tesserae.h), necessaria
 *   longinqua  anulus tesserarum latarum (terrenum_longinqua.h)
 *   horizon    anulus latissimus, ultra longinquam
 *   opifices   fila operaria communia (opifices.h)
 * et FORAMINA: quadrata ubi terra propior iam vivit, ne pictor terram
 * remotiorem ibi pingat.
 *
 * Hospes copias directe legit (v->tesserae) ut res, gramen, opera
 * ponat et locatas pingat. Quid circa quod punctum vivat hospes
 * iubet: bibliotheca nec personam nec ludum novit.
 *
 * QUOQUE QUADRO: incipere; (hospes formas positas mutat);
 * longe_curare; prope_curare. Mensurae inter incipere et finem
 * cuiusque partis currunt, ergo opera hospitis intermissa parti
 * proximae adnumerantur.
 *
 * EXITUS: claudere ANTE quam machina graphica solvitur: dimissio
 * quamque statuam ei nuntiat. */

/* <aedilis corpus="lib/terrenum_vivum.c"/> */

#ifndef TERRENUM_VIVUM_H
#define TERRENUM_VIVUM_H

#include "latina.h"
#include "mundus_solum.h"
#include "opifices.h"
#include "piscina.h"
#include "terrenum.h"
#include "terrenum_longinqua.h"
#include "terrenum_tesserae.h"

/* horologium verum mensurarum, ms */
nomen s64 (*TerrenumVivumMetrum)(vacuum);

/* campi lecti a vocante, scripti a bibliotheca sola */
nomen structura {
                     Piscina* piscina;
    TerrenumTesseraeDimissio  dimissio;
                      vacuum* contextus;
         TerrenumVivumMetrum  metrum;
            TerrenumTesserae* tesserae;     /* NIHIL: nondum parata */
           TerrenumLonginqua* longinqua;    /* aut NIHIL */
           TerrenumLonginqua* horizon;      /* aut NIHIL */
                    Opifices* opifices;     /* aut NIHIL: opera in
                                             * filo vocantis */
                         i32 longinquae_radius;
    /* x0 z0 x1 z1: ubi tesserae propinquae OMNES vivunt, una facie
     * lata contractum */
                         f32 foramen[IV];
                         s64 foraminis_tempus; /* ms lenitionis
                                                 * ultimae */
                         f32 foramen_horizontis[IV];
    /* quadrum currens */
                         s64 initium_ms;
                         i32 vestitae;
    /* mensurae ab initio */
                         s64 ms_longinquae;
                         s64 ms_longinquae_maximum;
                         i32 tesserae_in_quadro;
                         s64 ms_tesserarum;
                         s64 ms_tesserae_maximum;
                         i32 moles_structae;
                         s64 ms_molium;
                         s64 ms_molis_maximum;
} TerrenumVivum;

/* nulla terra: omnes functiones infra sine terra nihil faciunt */
vacuum
terrenum_vivum_initiare (
               TerrenumVivum* v,
                     Piscina* piscina,
    TerrenumTesseraeDimissio  dimissio,
                      vacuum* contextus,
         TerrenumVivumMetrum  metrum);

/* terra propinqua; @radius: tesserae pictae in quamque partem. FALSUM:
 * argumenta prava aut memoria */
b32
terrenum_vivum_parare (
             TerrenumVivum* v,
    constans TerrenumRegio* regio,
                       i32  radius);

/* anulus longinquus. FALSUM: deest, terra sine eo pergit */
b32
terrenum_vivum_longinquam_parare (
             TerrenumVivum* v,
    constans TerrenumRegio* regio,
                       i32  radius);

/* anulus horizontis (circa 8700 unitates in quamque partem); post
 * longinquam. FALSUM: deest */
b32
terrenum_vivum_horizontem_parare (
             TerrenumVivum* v,
    constans TerrenumRegio* regio);

/* ordinem operum creare et copiis omnibus iam paratis dare.
 * @operarii ut in opifices_creare. FALSUM: deest, opera in filo
 * vocantis fiunt */
b32
terrenum_vivum_operarios_parare (
    TerrenumVivum* v,
              s32  operarii);

/* solum gressus circa (x, z) STATIM, exspectando (initium, saltus).
 * NIHIL: nusquam paratum */
MundusSolum*
terrenum_vivum_solum_circa (
    TerrenumVivum* v,
              f32  x,
              f32  z);

/* quadrum incipit: mensurae ab hoc loco currunt */
vacuum
terrenum_vivum_incipere (
    TerrenumVivum* v);

/* longinqua et horizon circa (x, z), et foramina.
 * @nunc: tempus LUDI, ms (foramen lene)
 * @ora:  latitudo transitus; 0: foramen statim ad metam it */
vacuum
terrenum_vivum_longe_curare (
    TerrenumVivum* v,
              f32  x,
              f32  z,
              s64  nunc,
              f32  ora);

/* tesserae propinquae circa (x, z), fenestra gressus circa (gressus_x,
 * gressus_z); ad summum una struitur. VERUM: aliquid structum */
b32
terrenum_vivum_prope_curare (
    TerrenumVivum* v,
              f32  x,
              f32  z,
              f32  gressus_x,
              f32  gressus_z);

/* quam longe a (x, z) in quamque partem tesserae propinquae OMNES
 * vivant, unitates: latus proximum quadrati. 0: nulla terra, aut
 * tessera ipsa deest */
f32
terrenum_vivum_propinqua_usque (
    constans TerrenumVivum* v,
                       f32  x,
                       f32  z);

/* opera filorum nondum messa */
i32
terrenum_vivum_opera_pendentia (
    constans TerrenumVivum* v);

/* copias destruere (dimissio vocatur), deinde ordinem. Iterum vocari
 * licet */
vacuum
terrenum_vivum_claudere (
    TerrenumVivum* v);

#endif /* TERRENUM_VIVUM_H */
