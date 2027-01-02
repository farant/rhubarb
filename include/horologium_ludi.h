/*
 * horologium_ludi.h - HOROLOGIUM LUDI: quid nunc in ludo sit, quando
 * quadrum proximum incipiat, et quanti quadra constiterint
 *
 * Tria genera, vocanti eadem:
 *   VERUM   tempus horologii veri; quadrum post moram incipit
 *   FIXUM   passus fixus (passus_fixus.h): quadrum quodque idem addit,
 *           nihil exspectat
 *   FICTUM  sine fenestra: vocans ipse quadra numerat
 *           (horologium_ludi_fictum_promovere)
 *
 * Hic quoque GRADUS AEQUI (gradus_aequi: gradus ludi semper aeque
 * longi) et CENSUS QUADRORUM (quadrorum_census: quam diu quadra
 * constiterint); neutrum horologio ipso eget.
 *
 * USUS (ansam ludus ipse tenet; bibliotheca nihil vocat):
 *   horologium_ludi_initiare(h, NIHIL, XVI, NIHIL);
 *   horologium_ludi_incipere(h, secundae);
 *   dum (!horologium_ludi_finitum(h))
 *   {
 *       eventus ad summum horologium_ludi_mora(h) ms exspectare
 *       si (!horologium_ludi_quadrum(h, &ms)) perge;
 *       gradus ludi per ms; pictio
 *   }
 */

#ifndef HOROLOGIUM_LUDI_H
#define HOROLOGIUM_LUDI_H

/* <aedilis corpus="lib/horologium_ludi.c"/> */

#include "latina.h"
#include "passus_fixus.h"

/* tempus fictum ante quadrum primum (ms) */
#define HOROLOGIUM_LUDI_FICTI_INITIUM  ((s64)M)

nomen enumeratio {
    HOROLOGIUM_LUDI_VERUM = ZEPHYRUM,
    HOROLOGIUM_LUDI_FIXUM,
    HOROLOGIUM_LUDI_FICTUM
} HorologiumLudiGenus;

/* horologium verum: ms monotona (fenestra_tempus_ms) */
nomen s64 (*HorologiumLudiFons)(vacuum);

/* campi legendi solum */
nomen structura {
    HorologiumLudiGenus genus;
            PassusFixus passus;        /* activus solum si FIXUM */
     HorologiumLudiFons fons;
                    s64 mora;          /* ms inter quadra vera */
                    s64 fictum;
                    s64 initium;       /* verum, ms creationis */
                    s64 ludi_initium;  /* tempus ludi eo momento */
                    s64 prius;         /* quadri ultimi */
                    s64 debitum;       /* quadri proximi: ordo morarum
                                        * manet etsi platforma sero
                                        * expergefacit */
                    s64 finis;         /* 0: sine fine */
                    b32 tentum;        /* horologium_ludi_tenere */
} HorologiumLudi;

/* @passus activus: FIXUM, aliter (aut NIHIL) VERUM. @mora: ms inter
 * quadra vera. @fons NIHIL: fenestra_tempus_ms */
vacuum
horologium_ludi_initiare (
          HorologiumLudi* h,
    constans PassusFixus* passus,
                     s64  mora,
      HorologiumLudiFons  fons);

/* in FICTUM vertere: tempus HOROLOGIUM_LUDI_FICTI_INITIUM. initium
 * et ludi_initium manent */
vacuum
horologium_ludi_fingere (
    HorologiumLudi* h);

/* quadrum fictum: mora una additur */
vacuum
horologium_ludi_fictum_promovere (
    HorologiumLudi* h);

/* tempus ludi (ms) */
s64
horologium_ludi_nunc (
    constans HorologiumLudi* h);

/* TENERE: horologium verum inter quadra stat; nunc = initium quadri
 * ultimi (initium ludi + summa transacta). Aliter functio quae in gradu
 * medio tempus legit horologium machinae legit, et gradus idem bis
 * actus eadem non reddit: cursus scriptus (memoriale.h) denuo agi non
 * potest. Vocetur post horologium_ludi_incipere. Mora et finis tempus
 * verum sequuntur */
vacuum
horologium_ludi_tenere (
    HorologiumLudi* h);

/* ms VERA ab initio (acta), quodcumque genus */
s64
horologium_ludi_transacta (
    constans HorologiumLudi* h);

/* ansa incipit; quadrum primum statim. @secundae 0: sine fine */
vacuum
horologium_ludi_incipere (
    HorologiumLudi* h,
               s64  secundae);

/* secundae transactae, aut quadrum ultimum passus fixi actum */
b32
horologium_ludi_finitum (
    constans HorologiumLudi* h);

/* quot ms ad quadrum proximum; 0: iam */
s64
horologium_ludi_mora (
    constans HorologiumLudi* h);

/* Quadrum incipit? VERUM: @transacta = ms ludi ab ultimo, et
 * horologium promotum est. FALSUM (nihil mutatum) si nondum tempus.
 * Quadrum minus quam mora una serum proximum tanto propius habet:
 * numerus quadrorum per secundam manet. Mora una aut amplius serum:
 * ordo de novo incipit, nihil recuperatur */
b32
horologium_ludi_quadrum (
    HorologiumLudi* h,
               s64* transacta);

/* GRADUS AEQUI: ludus cuius gradus semper aeque longus est, quacumque
 * celeritate pingatur (ergo acta eadem ludum eundem dant,
 * acta_ludi.h). Tempus in millesimis gradus tenetur: 60 per secundam
 * integra ms non sunt, nihil tamen perit.
 *
 *   per (n = gradus_aequi_quot(&g, ms); n > ZEPHYRUM; n--) gradus;
 *   pingere inter gradus duos, gradus_aequi_pars(&g) */
nomen structura {
    i32 per_secundam;
    i32 maximi;         /* in quadro */
    s64 reliquum;       /* millesimae gradus proximi */
} GradusAequi;

/* @maximi: machina tarda aut fenestra tracta: plures non aguntur et
 * tempus amissum non recuperatur */
vacuum
gradus_aequi_initiare (
    GradusAequi* g,
            i32  per_secundam,
            i32  maximi);

/* @ms transierunt: quot gradus agendi */
i32
gradus_aequi_quot (
    GradusAequi* g,
            s64  ms);

/* quanta pars gradus proximi iam transierit, [0, 1) */
f32
gradus_aequi_pars (
    constans GradusAequi* g);

/* CENSUS QUADRORUM: tempora vera quadrorum pictorum. Structura
 * nullata: vacuus */
nomen structura {
    i32 quadra;
    s64 ms;                 /* summa: pulsus, pictio, praesentatio */
    s64 ms_praesentationis;
    s64 ms_maximum;
    i32 quadrum_maximum;    /* quotum tardissimum fuerit, ab I */
} QuadrorumCensus;

/* quadrum unum @ms, quorum @praesentationis in praesentando */
vacuum
quadrorum_census_addere (
    QuadrorumCensus* census,
                s64  ms,
                s64  praesentationis);

/* 0.0 si nullum quadrum */
f64
quadrorum_census_medium (
    constans QuadrorumCensus* census);

f64
quadrorum_census_medium_praesentationis (
    constans QuadrorumCensus* census);

/* CAUDA QUADRORUM: medium quadrorum ULTIMORUM solum. In quadris primis
 * mundus adhuc struitur; cauda pretium quietum monstrat. Nullata:
 * vacua */
#define QUADRORUM_CAUDA C

nomen structura {
    s64 fines[QUADRORUM_CAUDA + I];   /* anulus: finis quadri cuiusque */
    i32 numerus;                      /* quot additi */
} QuadrorumCauda;

/* quadrum unum finitum esse @nunc (ms) */
vacuum
quadrorum_caudam_addere (
    QuadrorumCauda* cauda,
               s64  nunc);

/* ms per quadrum, QUADRORUM_CAUDA ultimorum aut quot sunt; 0.0 si
 * minus quam duo fines */
f64
quadrorum_cauda_medium (
    constans QuadrorumCauda* cauda);

/* TARDA: quot quadra homo haerentia sentit, intervallis inter fines
 * quadrorum. Quae ante QUADRORUM_TARDORUM_MORA ms a fine primo cadunt
 * non numerantur (mundus adhuc struitur). Nullata: vacua */
#define QUADRORUM_TARDORUM_MORA  20000
#define QUADRUM_TARDUM           25      /* ms */
#define QUADRUM_HAERENS          50

nomen structura {
    s64 initium;
    s64 prius;
    s64 ms_maximum;
    i32 fines;                        /* omnes, etiam ante moram */
    i32 quadra;                       /* post moram */
    i32 tarda;                        /* supra QUADRUM_TARDUM */
    i32 haerentia;                    /* supra QUADRUM_HAERENS */
} QuadrorumTardi;

/* quadrum unum finitum esse @nunc (ms) */
vacuum
quadrorum_tardos_addere (
    QuadrorumTardi* tardi,
               s64  nunc);

#endif /* HOROLOGIUM_LUDI_H */
