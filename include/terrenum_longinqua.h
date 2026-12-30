/* terrenum_longinqua.h - TERRA LONGINQUA: anulus tesserarum latarum
 * circa tesseras propinquas (project-specs/longinqua-spec.md gradus I)
 *
 * TESSERA LONGINQUA quadratum soli est TERRENUM_LONGINQUA_LATUS
 * unitatum (IV tesserae propinquae in latere, terrenum_tesserae.h),
 * indicibus integris nominatum ut tesserae propinquae. Statuam unam
 * tenet (terrenum_statuam_longinquam_struere): solum in facies latas
 * sectum, sine rebus; nulla tabula gressus, nullum gramen, nulla
 * rupes vestita. Ex semine et loco solis pendet.
 *
 * VERITAS UNA: altitudines et colores ex terrenum.h, ut tesserae
 * propinquae. FORMAE POSITAE regionis (castella) NEGLEGUNTUR: situs
 * procul nondum noti sunt (gradus IV); collis castelli procul visus
 * terra nuda est.
 *
 * CURARE (quoque quadro): tesserae ultra radium plus I dimittuntur;
 * opera finita recipiuntur; absentes intra radium mittuntur, proxima
 * primum, numquam plus TERRENUM_LONGINQUA_OPERA simul (ordo operum
 * prioritates non habet: tesserae propinquae ne esuriant). Sine
 * ordine operum: una per vocatum in filo vocantis.
 *
 * FORAMEN: tesserae longinquae SUB tesseris propinquis quoque vivunt
 * et dantur; pictor pixela earum intra foramen scaenae omittit
 * (StatuaPictrixLux.foramen), hospes foramen ex tesseris propinquis
 * vivis ponit (terrenum_tesserae_quadratum_vivum).
 *
 * Machinam graphicam nescit; dimissio ut in terrenum_tesserae.h.
 */
/* <aedilis corpus="lib/terrenum_longinqua.c"/> */
#ifndef TERRENUM_LONGINQUA_H
#define TERRENUM_LONGINQUA_H

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "terrenum.h"
#include "terrenum_statua.h"
#include "opifices.h"

#define TERRENUM_LONGINQUA_LATUS           128.0f
/* facies soli in latere tesserae (VIII unitates quaeque) */
#define TERRENUM_LONGINQUA_FACIES          XVI
/* pixela texturae in latere (II unitates quodque) */
#define TERRENUM_LONGINQUA_PIXELA          LXIV
/* vertices tot unitatibus demissi */
#define TERRENUM_LONGINQUA_DEMISSIO        1.0f
#define TERRENUM_LONGINQUA_RADIUS_MAXIMUS  VIII
/* (2 * (radius maximus + 1) + 1) quadratum */
#define TERRENUM_LONGINQUA_MAXIMAE         CCCLXI
/* opera simul in ordine */
#define TERRENUM_LONGINQUA_OPERA           II

nomen structura TerrenumLonginqua TerrenumLonginqua;

nomen vacuum (*TerrenumLonginquaDimissio)(
             vacuum* ctx,
    constans Statua* statua);

nomen structura {
    i32 vivae;       /* nunc */
    i32 structae;    /* ab initio */
    i32 dimissae;    /* ab initio */
    i32 pendentes;   /* opera in ordine, nondum recepta */
    i32 defectae;    /* ab initio: opera quae defecerunt */
} TerrenumLonginquaNumeri;

/*
 * terrenum_longinqua_creare
 *
 * @regio:   transcribitur; formae positae eius tolluntur
 * @radius:  tesserae longinquae in quamque partem a media (I ..
 *           TERRENUM_LONGINQUA_RADIUS_MAXIMUS)
 * @piscina: copia ipsa; tesserae piscinas suas habent
 *
 * Redde: NIHIL si argumenta prava aut memoria deficit
 */
TerrenumLonginqua*
terrenum_longinqua_creare (
    constans TerrenumRegio* regio,
                       i32  radius,
                   Piscina* piscina);

/* MENSURA tesserarum copiae. Ordinaria (terrenum_longinqua_creare):
 * TERRENUM_LONGINQUA_LATUS, _FACIES, _PIXELA, _DEMISSIO, non
 * horizontis. HORIZON (orbis-spec gradus IV b) copia altera est cum
 * tesseris multo latioribus circa terram longinquam: materiae eius
 * HORIZONTIS sunt (StatuaMateria.horizontis), non longinquae, et
 * pictor eas intra StatuaPictrixLux.foramen_horizontis omittit. */
nomen structura {
    f32 latus;       /* unitates in latere tesserae, > 0 */
    i32 facies;      /* facies soli in latere */
    i32 pixela;      /* pixela texturae in latere */
    f32 demissio;    /* vertices tot unitatibus demissi */
    b32 horizontis;
} TerrenumLonginquaMensura;

/* ut terrenum_longinqua_creare, mensura data. NIHIL si mensura prava
 * (latus non positivum, facies aut pixela nulla) */
TerrenumLonginqua*
terrenum_longinqua_creare_mensura (
               constans TerrenumRegio* regio,
                                  i32  radius,
                              Piscina* piscina,
    constans TerrenumLonginquaMensura* mensura);

/* latus tesserae copiae (unitates); NIHIL: 0 */
f32
terrenum_longinqua_latus (
    constans TerrenumLonginqua* t);

/* opera pendentia abiciuntur, omnes tesserae dimittuntur (dimissio
 * vocatur). NIHIL: nihil fit */
vacuum
terrenum_longinqua_destruere (
    TerrenumLonginqua* t);

/* ordo operum (vivat quamdiu copia aut donec alius ponitur); NIHIL:
 * in filo vocantis. Opera pendentia ordinis prioris abiciuntur */
vacuum
terrenum_longinqua_opifices_ponere (
    TerrenumLonginqua* t,
             Opifices* opifices);

/* dimissio NIHIL: nemo audit. Vocatur ANTE quam memoria tesserae
 * solvitur */
vacuum
terrenum_longinqua_dimissionem_ponere (
            TerrenumLonginqua* t,
    TerrenumLonginquaDimissio  dimissio,
                       vacuum* ctx);

/*
 * terrenum_longinqua_arbores_ponere - ARBORES LONGINQUAE (gradus II)
 *
 * Tesserae posthac structae arbores cellarum rerum ut formas
 * simplices ferunt (terrenum_statuam_longinquam_arboream_struere).
 * @arbores transcribitur; NIHIL: sine arboribus.
 *
 * Si SOLI COLORES et 'nivalis' a tabula priore differunt (tempus
 * anni mutatum): materiae tesserarum vivarum statim mutantur, nihil
 * restruitur; opera pendentia colores novos in receptione induunt.
 * Si mensurae, 'adest' aut 'maximae' differunt: omnes tesserae et
 * opera pendentia dimittuntur et vocatibus curare proximis
 * restruuntur. Ergo mensurae ante curare primum ponantur.
 */
vacuum
terrenum_longinqua_arbores_ponere (
                     TerrenumLonginqua* t,
    constans TerrenumArboresLonginquae* arbores);

/* index tesserae longinquae quae punctum tenet (pavimentum), mensura
 * ORDINARIA */
s32
terrenum_longinqua_index (
    f32 x);

/*
 * terrenum_longinqua_curare - copiam ad punctum (x, z) aptare
 *
 * Redde: numerus tesserarum quae hoc vocatu vivere coeperunt
 */
i32
terrenum_longinqua_curare (
    TerrenumLonginqua* t,
                  f32  x,
                  f32  z);

/*
 * terrenum_longinqua_formas_ponere - FORMAE POSITAE procul notae
 * (longinqua-spec gradus IV: colles castellorum; hospes eas ex
 * indice situum longinquo dat). Quaeque tessera in opere suo eas
 * accipit quae quadratum eius tangunt (non plus quam
 * TERRENUM_FORMAE_MAXIMAE). Tesserae (vivae aut in structione) quas
 * forma ADDITA aut SUBLATA tangit dimittuntur et denuo struuntur.
 *
 * Datum formae inter fila communicatur (terrenum.h): vivat donec
 * nullum opus pendet (terrenum_longinqua_numeri: pendentes 0)
 * postquam forma sublata est.
 *
 * @formae: aut NIHIL (nullae); plures quam
 *          TERRENUM_LONGINQUA_FORMAE neglectae
 */
#define TERRENUM_LONGINQUA_FORMAE  XLVIII

vacuum
terrenum_longinqua_formas_ponere (
         TerrenumLonginqua* t,
    constans TerrenumForma* formae,
                       i32  numerus);

/* VERUM si tessera (tx, t_z) vivit */
b32
terrenum_longinqua_vivit (
    constans TerrenumLonginqua* t,
                           s32  tx,
                           s32  t_z);

/*
 * terrenum_longinqua_quadratum_vivum - quadratum MAXIMUM tesserarum
 * circa tesseram puncti (x, z) cuius OMNES tesserae vivunt, in
 * unitatibus mundi (x0 z0 x1 z1), ut terrenum_tesserae_quadratum_vivum.
 * Hospes inde foramen HORIZONTIS ponit: ubi terra longinqua adhuc
 * struitur, horizon pingendus manet, ne hiatus pateat.
 *
 * Redde: FALSUM si tessera media non vivit (exitus non scribitur)
 */
b32
terrenum_longinqua_quadratum_vivum (
    constans TerrenumLonginqua* t,
                           f32  x,
                           f32  z,
                           f32  quadratum[IV]);

/* tesserae vivae ut locatae (locatio identitas: statua unitates
 * mundi tenet). Redde: numerus scriptarum */
i32
terrenum_longinqua_locatas (
    constans TerrenumLonginqua* t,
                  StatuaLocata* locatae,
                           i32  capacitas);

vacuum
terrenum_longinqua_numeri (
    constans TerrenumLonginqua* t,
       TerrenumLonginquaNumeri* numeri);

/*
 * terrenum_longinqua_foramen_lenire - FORAMEN LENE (longinqua-spec
 * gradus III). Foramen (x0 z0 x1 z1, ut StatuaPictrixLux.foramen) ad
 * metam movet: quodque latus ad summum `passus` unitatibus hoc
 * vocatu. Tessera propinqua adveniens ergo non subito apparet: ora
 * foraminis super eam transit.
 *
 * `extra`: quantum latus EXTRA metam manere licet (tesserae
 * propinquae uno anulo ultra quadratum vivum servantur: ibi adhuc
 * pingi possunt); ultra, latus statim ad metam + extra saltat, ne
 * foramen ubi nulla tessera propinqua est hiet.
 *
 * Statim meta fit: si foramen vacuum est (x1 non supra x0 aut z1 non
 * supra z0), si meta vacua, si post motum foramen vacuum fieret.
 * foramen aut meta NIHIL: nihil fit.
 */
vacuum
terrenum_longinqua_foramen_lenire (
             f32* foramen,
    constans f32* meta,
             f32  passus,
             f32  extra);

#endif /* TERRENUM_LONGINQUA_H */
