/* terrenum_moles.h - rupes terrae VESTITA: crusta voluminis petrae
 * secundum facies praeruptas unius tesserae, ex cellulis iuncturarum
 * graniti structa (project-specs/rupes-vestitae-spec.md)
 *
 * Fasciae rupium (terrenum.h) dicunt UBI rupes sit et quam alta;
 * haec bibliotheca FORMAM dat: cellulae iuncturarum quae intra
 * collem iacent servantur, pars earum proxime ante faciem quoque
 * (partes prominentes, campo strepitus lento electae). Iuncturae
 * erectae in quaque crusta demoventur (cursus, ut ordines lapidum),
 * facies inter cellulas frontis aut clausae sunt (moles una) aut
 * apertae (rima); deinde reticulum acutum (solidum.h).
 *
 * Omnia in coordinatis MUNDI computantur (craticula in craticula
 * mundi, cellulae iuncturarum mundi, fortuna ex loco et semine):
 * duae tesserae vicinae eandem petram in margine communi vident
 * neque altera alteram legit.
 *
 * GRADUS I consilii: reticulum solum, pro instrumento picturae.
 * Tabula gressuum, materia, pondera tempestatis nondum.
 */
/* <aedilis corpus="lib/terrenum_moles.c"/> */
#ifndef TERRENUM_MOLES_H
#define TERRENUM_MOLES_H

#include "latina.h"
#include "piscina.h"
#include "stereometria.h"
#include "terrenum.h"
#include "terrenum_petra.h"
#include "terrenum_tofus.h"

nomen structura {
    f32 cella;        /* gradus craticulae, in unitatibus (0.5) */
    f32 prominentia;  /* 0 .. 1: quanta pars cellularum ante faciem
                       * servatur ubi campus prominentiae plenus est */
    f32 iuncturae;    /* 0 .. 1: pars iuncturarum quae rima fit */
    f32 hiatus;       /* latitudo rimae in ore, in unitatibus */
    f32 rotunditas;   /* radius attritionis, in unitatibus */
    f32 cursus;       /* 0 .. 1: quantum iuncturae erectae cuiusque
                       * crustae demoventur et crustae totae recedunt
                       * (0: columnae rectae per totam rupem) */
    f32 inclinatio;   /* 0 .. 1: quantum facies sursum recedit */
    f32 ora;          /* 0 .. 1: quantum ora summa attrita est */
    b32 laminae;      /* cellulae tenues supra solum tolluntur */
    /* viae liberae (ora antrorum): cellulae quarum centrum in eis
     * iacet tolluntur, ceterae ad marginem praeciduntur. Tabula
     * vocantis; NIHIL et 0: nullae */
    constans TerrenumApertura* aperturae;
                          i32  aperturarum;
    /* quae petra ubi sit (terrenum_petra.h); NIHIL: granitum ubique */
      constans TerrenumPetrae* petrae;
    /* ubi tofus sit (terrenum_tofus.h): ibi nec granitum nec schistus.
     * NIHIL: nusquam */
       constans TerrenumTofus* tofus;
} TerrenumMolesForma;

/* genera triangulorum */
#define TERRENUM_MOLES_GRANITUM  ZEPHYRUM
#define TERRENUM_MOLES_LAMINA    I       /* schistus: planum laminae */
#define TERRENUM_MOLES_FRACTURA  II      /* schistus: margo fractus */
#define TERRENUM_MOLES_VENA      III     /* vena graniti in schisto */
#define TERRENUM_MOLES_CASUS     IV      /* margo tabulae DELAPSAE */
/* tofus: TERRENUM_MOLES_TOFUS + TERRENUM_TOFUS_* */
#define TERRENUM_MOLES_TOFUS     V
#define TERRENUM_MOLES_GENERA    IX

nomen structura {
    StereometriaVector* anguli;     /* tres per triangulum, in
                                     * coordinatis mundi; normalis
                                     * (b - a) x (c - a) extra */
                    i8* genera;     /* TERRENUM_MOLES_*, unum per
                                     * triangulum; NIHIL: granitum
                                     * omnia (forma sine petris) */
                   f32* pondera;    /* VI per triangulum, tofo solo
                                     * vera; NIHIL: forma sine tofo */
                   i32 triangula;
                   i32 puncta;     /* puncta craticulae laboris */
                   i32 cellulae;   /* cellulae iuncturarum servatae */
                   i32 prominentes; /* quot earum ante faciem */
                   /* cellulae sublatae (cum margine tesserae): */
                   i32 remotae;     /* in ora summa */
                   i32 tenues;     /* laminae tenues */
                   i32 pendentes;  /* sine fulcro */
} TerrenumMolesReticulum;

/* forma ordinaria */
TerrenumMolesForma
terrenum_moles_forma_ordinaria (vacuum);

/*
 * terrenum_molem_struere - crustam petrae tesserae struere
 *
 * @x0, @z0, @latus: quadratum tesserae in mundo
 * @forma: NIHIL = ordinaria
 * @piscina: reticulum in ea manet; labor in piscina propria quae
 *           ante reditum destruitur
 *
 * Triangula sola quorum medium intra quadratum iacet redduntur, et
 * quae sub solo latent omittuntur.
 *
 * Redde: FALSUM si argumenta prava aut memoria deficit. Tessera
 * sine facie praerupta: VERUM cum triangulis 0.
 */
b32
terrenum_molem_struere (
         constans TerrenumRegio* regio,
                            f32  x0,
                            f32  z0,
                            f32  latus,
    constans TerrenumMolesForma* forma,
                        Piscina* piscina,
         TerrenumMolesReticulum* exitus);

#endif /* TERRENUM_MOLES_H */
