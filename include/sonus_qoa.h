/* sonus_qoa.h - Sonus compressus QOA ("Quite OK Audio")
 *
 * Specificatio: qoaformat.org/qoa-specification.pdf, versio 1.1
 * (2026-09-27). Exemplum XVI bitorum in 3.2 bitis: quinta pars WAV
 * eiusdem formae, cum iactura parva. Lectio celerrima (additiones,
 * multiplicationes IV per exemplum, nulla transformatio): sonus dum
 * sonat legi potest, et quodque quadrum per se.
 *
 * FORMA: caput plagulae VIII octetorum ("qoaf", exempla per canalem),
 * deinde QUADRA. Quadrum: caput VIII octetorum (canales, frequentia,
 * exempla, octeti), status praedictoris XVI octetorum per canalem,
 * segmenta ad CCLVI per canalem. Segmentum: VIII octeti = scala IV
 * bitorum et XX residua III bitorum. Omnia 'big-endian'.
 *
 * Forma imago_png et sonus_wav: codificare, decodificare = computatio
 * PURA in memoria; scribere, legere = commoditas (+ filum).
 *
 * DUO GRADUS:
 *   XVI bitorum (_xvi): valores ipsi plagulae, sine piscina, quadrum
 *     singulum. Hinc lectio per partes: quadrum k in
 *     sonus_qoa_quadri_locus (k) incipit et quadra alia non poscit.
 *   f32: plagula tota aut pars prima, mensura eadem ac sonus_wav
 *     (codex / 32767), ergo formae inter se commutantur.
 *
 * LIMES: gradus residui maximus 14336 est: strepitus albus PLENAE scalae
 * male servatur (circa V dB); ad quartam scalae partem iam XVI dB, toni
 * puri ad LXX dB.
 *
 * CANALES: I .. VIII (specificatio ad XXXI patitur, VIII poscit),
 * intercalati; ordo canalium ut in specificatione (II: L, R).
 *
 * RECUSANTUR causa nominata: non "qoaf", plagula fracta aut brevior
 * quam caput dicit, quadrum cuius octeti cum exemplis non congruunt,
 * canales aut frequentia inter quadra mutata, fluxus (exempla 0 in
 * capite: numerus ignotus) in lectione plagulae totius - fluxum
 * sonus_qoa_quadrum_decodificare_xvi per quadra legit. Recusatio nihil
 * in exitum scribit; octeti quivis numquam ruinam faciunt.
 *
 * USUS:
 *   chorda octeti = sonus_qoa_codificare(x, quadra, I, 48000, piscina);
 *   SonusQoa q;
 *   si (sonus_qoa_legere("soni/ventus.qoa", 0, piscina, &q, causa))
 *       q.exempla, q.quadra, q.canales, q.frequentia
 */
/* <aedilis corpus="lib/sonus_qoa.c"/> */
#ifndef SONUS_QOA_H
#define SONUS_QOA_H

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "chorda_aedificator.h"

#define SONUS_QOA_CAPUT             VIII    /* octeti capitis plagulae */
#define SONUS_QOA_CANALES_MAXIMI    VIII
#define SONUS_QOA_FREQUENTIA_MAXIMA 16777215
#define SONUS_QOA_SEGMENTI_EXEMPLA  XX
#define SONUS_QOA_QUADRI_SEGMENTA   CCLVI
#define SONUS_QOA_QUADRI_EXEMPLA    5120    /* CCLVI x XX, per canalem */


/* ==================================================
 * CAPUT ET LOCI
 * ================================================== */

nomen structura {
    i32 exempla;      /* per canalem; 0 = fluxus, numerus ignotus */
    i32 canales;
    i32 frequentia;
} SonusQoaCaput;

/* caput plagulae et quadri primi. FALSUM: forma non accepta */
b32
sonus_qoa_caput_legere (
               chorda  octeti,
        SonusQoaCaput* caput,
    ChordaAedificator* causa);

/* octeti plagulae totius; 0 si argumenta non valent aut numerus i32
 * excedit */
i32
sonus_qoa_mensura (
    i32 quadra,
    i32 canales);

/* ubi quadrum 'index' (0 ..) in plagula incipiat. Valet quia quadra
 * omnia praeter ultimum plena sunt */
i32
sonus_qoa_quadri_locus (
    i32 index,
    i32 canales);


/* ==================================================
 * QUADRUM SINGULUM, XVI BITORUM
 * ================================================== */

/* Status praedictoris canalis unius. Codificator eum inter quadra
 * tenet; decodificator in quoque quadro denuo legit. */
nomen structura {
    s32 historia[IV];   /* recentissimum ultimum */
    s32 pondera[IV];
} SonusQoaStatus;

/* Codificator per partes: memoria vocantis, nulla allocatio */
nomen structura {
    SonusQoaStatus status[SONUS_QOA_CANALES_MAXIMI];
               i32 scalae[SONUS_QOA_CANALES_MAXIMI]; /* proximae priores */
               i32 canales;
               i32 frequentia;
} SonusQoaCodificator;

/* FALSUM: canales non I .. VIII, frequentia 0 aut nimia */
b32
sonus_qoa_codificatorem_parare (
    SonusQoaCodificator* codificator,
                    i32  canales,
                    i32  frequentia);

/* caput plagulae (VIII octeti) scribere; 'exempla' 0 = fluxus */
vacuum
sonus_qoa_caput_scribere (
    i32  exempla,
     i8* exitus);

/* Quadrum unum: 'quadra' exempla per canalem, I .. 5120, minus quam
 * 5120 in ultimo solo. Exitus capit sonus_qoa_mensura (quadra,
 * canales) - VIII octetos. Redde: octeti scripti, 0 si non valet */
i32
sonus_qoa_quadrum_codificare_xvi (
    SonusQoaCodificator* codificator,
           constans s16* exempla,
                    i32  quadra,
                     i8* exitus);

/* Quadrum quod in octeti[0] incipit. 'capacitas': quot exempla per
 * canalem exitus capiat (5120 semper sufficit). Redde: octeti quadri
 * (proximum post eos incipit), 0 si fractum est, non capitur aut finis
 * est. 'caput' exempla QUADRI fert, non plagulae */
i32
sonus_qoa_quadrum_decodificare_xvi (
           chorda  octeti,
              s16* exitus,
              i32  capacitas,
    SonusQoaCaput* caput);


/* ==================================================
 * PLAGULA TOTA, f32
 * ================================================== */

nomen structura {
    f32* exempla;      /* intercalata, quadra x canales (e piscina) */
    i32  quadra;       /* exempla per canalem */
    i32  canales;
    i32  frequentia;
} SonusQoa;

/* f32 ad XVI bita ut in sonus_wav: rotundatum(x * 32767), extra
 * [-1, 1] coercetur, NaN silentium fit. Chorda mensurae 0: quadra 0,
 * canales aut frequentia non valent, memoria deest */
chorda
sonus_qoa_codificare (
    constans f32* exempla,
             i32  quadra,
             i32  canales,
             i32  frequentia,
         Piscina* piscina);

/* codificare + filum_scribere */
b32
sonus_qoa_scribere (
    constans character* via,
          constans f32* exempla,
                   i32  quadra,
                   i32  canales,
                   i32  frequentia,
               Piscina* piscina);

/* octeti -> exempla. 'maxima' > 0: tot exempla prima per canalem,
 * cetera nec leguntur nec iudicantur; 0 = omnia. FALSUM: causa scripta
 * (si non NIHIL), exitus intactus */
b32
sonus_qoa_decodificare (
               chorda  octeti,
                  i32  maxima,
              Piscina* piscina,
             SonusQoa* exitus,
    ChordaAedificator* causa);

/* filum_legere_totum + decodificare */
b32
sonus_qoa_legere (
    constans character* via,
                   i32  maxima,
               Piscina* piscina,
              SonusQoa* exitus,
     ChordaAedificator* causa);

#endif /* SONUS_QOA_H */
