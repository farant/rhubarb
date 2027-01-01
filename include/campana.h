/* campana.h - CAMPANA: sonus aeris pulsati, ex numeris factus
 *
 * Campana summa est PARTIUM: quaeque sinus est qui sponte evanescit.
 * Acutae celeriter tacent, gravissima (murmur) diu manet. Fusio numquam
 * aequalis est: quaeque pars in duas paulo diversas scinditur, et inter
 * se PULSANT. Malleus durus partes acutas excitat, mollis graves solas.
 *
 *   FORMA    tabula partium (ecclesiae, manualis, vaccae ...): data
 *   MORES    haec campana: magnitudo aut nota, crassitudo, malleus,
 *            fissura, inaequalitas
 *   CAMPANA  partes computatae, legi et metiri possunt
 *   ICTUS    quando, quam fortiter, ex qua distantia, quae fascia
 *
 * Ictus ad exempla ADDUNTUR: campana quae adhuc sonat iterum pulsata
 * vere sic sonat (systema lineare est).
 *
 * Omnia valores in memoria vocantis: sine piscina, sine statu. Eadem
 * campana et idem ictus semper eadem exempla dant.
 *
 * USUS:
 *   campana_parare(&c, &forma, &mores);
 *   campana_ictum_parare(&ictus);
 *   ictus.initium = 2.5f;
 *   campana_ictum_addere(&c, &ictus, exempla, n);
 *
 * Textu scribitur: campana_liber.h. Horas numerat: campana_horae.h
 */
#ifndef CAMPANA_H
#define CAMPANA_H

/* <aedilis corpus="lib/campana.c"/> */

#include "latina.h"
#include "sonus.h"

#define CAMPANAE_PARTES     XXIV
#define CAMPANAE_MODI       XLVIII     /* quaeque pars bis */

/* pars formae. Ratio ad TONUM (nota quam auris nominat) */
nomen structura {
    f32 ratio;
    f32 vis;
    f32 mora;               /* secundae ad -60 dB, in campana cuius
                             * diametrum forma.diametrum est */
} CampanaPars;

nomen structura {
    CampanaPars partes[CAMPANAE_PARTES];
            i32 numerus;
            f32 tonus;      /* Hz campanae cuius diametrum unum metrum
                             * est, crassitudo I */
            f32 diametrum;  /* metra: ad quae morae pertinent */
            f32 pondus;     /* chiliogrammata campanae unius metri */
} CampanaForma;

nomen structura {
    f32 tonus;              /* Hz; ZEPHYRUM: ex diametro */
    f32 diametrum;          /* metra; ZEPHYRUM: ex tono */
    f32 crassitudo;         /* I ordinaria; crassior: acutior eadem
                             * magnitudine, gravior eadem nota */
    f32 duritia;            /* mallei: 0 lignum corio tectum .. 1 ferrum */
    f32 inaequalitas;       /* pulsatio toni, Hz */
    f32 fissura;            /* 0 integra .. 1 fissa */
    f32 resonantia;         /* factor morarum, ordinarie I */
    i64 semen;
} CampanaMores;

/* sinus evanescens */
nomen structura {
    f32 frequentia;         /* Hz */
    f32 vis;
    f32 mora;               /* secundae ad -60 dB */
    f32 signum;             /* +I aut -I: quam partem undae auris
                             * videat */
    i32 pars;               /* index in forma */
} CampanaModus;

nomen structura {
    CampanaMores mores;     /* tonus et diametrum ambo impleta */
             f32 pondus;    /* chiliogrammata */
             f32 malleus;   /* Hz: supra hoc malleus parum excitat */
    CampanaModus modi[CAMPANAE_MODI];
             i32 numerus;
} Campana;

nomen structura {
    f32 initium;            /* secundae */
    f32 vis;                /* 0 .. I; levior etiam surdior est */
    i32 ordo;               /* quotus ictus: malleus latera mutat,
                             * nullus ictus alteri par est */
    f32 distantia;          /* metra: aer acuta tollit; lucrum ipsum
                             * vocantis est */
    f32 frequentia_ab;      /* fascia: modi inter haec soli */
    f32 frequentia_ad;      /* ZEPHYRUM: sine fine */
} CampanaIctus;

/* campana ecclesiae mediocris, tonus CDXL Hz */
CampanaMores
campanae_mores_ordinarii (vacuum);

/* FALSUM: forma sine partibus, aut nec tonus nec diametrum datum */
b32
campana_parare (
                  Campana* c,
    constans CampanaForma* forma,
    constans CampanaMores* mores);

/* initium 0, vis I, prope, fascia tota */
vacuum
campana_ictum_parare (
    CampanaIctus* ictus);

/* secundae donec modi fasciae infra @decibella (negativa) cadant */
f32
campana_mora (
         constans Campana* c,
    constans CampanaIctus* ictus,
                      f32  decibella);

/* ictum ad exempla (SONUS_FREQUENTIA, mono) addere. Summa omnium
 * modorum ictus pleni I non excedit. Quod ultra @longitudinem cadit
 * amittitur: vocans finem ipse lenit */
vacuum
campana_ictum_addere (
         constans Campana* c,
    constans CampanaIctus* ictus,
                      f32* exempla,
                      i32  longitudo);

/* pars vis quam aer relinquit: I prope. Distantiae in ludis breves
 * sunt: vocans metra augeat si placet */
f32
campana_aeris_pars (
    f32 frequentia,
    f32 distantia);

/* ECHO in loco: post @mora secundas redit, @vis (0 .. I) minutus et
 * surdior, iterum iterumque */
vacuum
campanae_echo_addere (
    f32* exempla,
    i32  longitudo,
    f32  mora,
    f32  vis);

/* secundas ultimas ad silentium lenire */
vacuum
campanae_finem_lenire (
    f32* exempla,
    i32  longitudo,
    f32  secundae);

#endif /* CAMPANA_H */
