/* lampyrides.h - LAMPYRIDES: muscae lucentes vesperis aestivi, quae
 * de herba surgunt et suo quaeque genere micant
 *
 * EX LOCO ET TEMPORE: nulla lampyris servatur. Quisque locus mundi
 * (cella, ordo) semper eandem habet: domum, phasim, sortem; ubi nunc
 * sit et quantum luceat, ex tempore solo computatur. Idem locus et
 * tempus eandem picturam dant, quacumque via spectator venit. Sola
 * TERRA circa spectatorem (altitudines, copiae cellarum) in tabula
 * manet, ne quoque quadro quaeratur.
 *
 * GENERA:
 *   PRATENSIS   prata aperta, primo vespere. Per sex fere secundas
 *               semel micat et dum lucet deorsum, deinde sursum fertur
 *               (littera J). FEMINA in herba sedens duabus secundis
 *               post marem vicinum hebetius respondet
 *   PALUSTRIS   loca umida et ripae: flavior, lumen tremulum
 *   SILVESTRIS  margines silvae, altius, serius: viridis, ter celeriter
 *
 * CONCENTUS: interdum pratum totum paulatim in eundem numerum cadit,
 * per minutum fere, et rursus solvitur.
 *
 * SPECTATOR propior eas fugat: recedunt et exstinguuntur.
 *
 * Bibliotheca terram non novit: vocans altitudinem et locum dat.
 *
 * USUS:
 *   lampyrides_initiare(&l, piscina);
 *   mores = lampyrides_mores_ordinarii();
 *   quoque quadro:
 *     lux.scintillarum = lampyrides_locare(&l, &mores, &caelum,
 *         &spectator, tempus, &terra, scintillae, capacitas);
 *     lux.scintillae = scintillae;
 */
/* <aedilis corpus="lib/lampyrides.c"/> */
#ifndef LAMPYRIDES_H
#define LAMPYRIDES_H

#include "latina.h"
#include "piscina.h"
#include "statua_pictrix.h"

/* latus cellae in unitatibus mundi; cellae memoriae per latus */
#define LAMPYRIDES_CELLA     8.0f
#define LAMPYRIDES_LATUS     XXXII
/* finis distantiae morum: tabula ultra non sufficit */
#define LAMPYRIDES_PROCUL_MAXIMUM   112.0f
/* cellae novae quaesitae per vocationem */
#define LAMPYRIDES_QUAESTIONES      XVI

#define LAMPYRIS_PRATENSIS   ZEPHYRUM
#define LAMPYRIS_PALUSTRIS   I
#define LAMPYRIS_SILVESTRIS  II
#define LAMPYRIDUM_GENERA    III

/* quid temperari possit */
nomen structura {
    f32 copia;          /* quot adsint: I ordinaria, 0 nullae */
    f32 claritas;       /* vis lucis cuiusque */
    f32 procul;         /* ultra hanc distantiam nullae */
    f32 concentus;      /* pars temporis qua pratum in concentum cadit */
    f32 fuga;           /* spectator hinc propior fugat */
} LampyridumMores;

/* caelum nunc: ex hora, aura, tempore anni */
nomen structura {
    f32 hora;           /* 0 .. 24; sol hora XVIII occidit */
    s32 tempus_anni;    /* 0 ver, I aestas, II autumnus, III hiems */
    f32 pluvia;         /* 0 .. 1; nix quoque */
    f32 ventus;         /* factor venti aurae: I ordinarius */
} LampyridumCaelum;

/* quod vocans de loco dicit; omnia 0 .. 1 */
nomen structura {
    f32 gramen;         /* herba aperta */
    f32 umidum;         /* ripa, palus */
    f32 margo;          /* margo silvae */
} LampyridumLocus;

nomen structura {
    /* altitudo soli, aut aquae ubi aqua supra solum stat */
        f32 (*altitudo) (constans vacuum* datum, f32 x, f32 z);
     vacuum (*locus) (constans vacuum* datum, f32 x, f32 z,
                  LampyridumLocus* locus);
    constans vacuum* datum;
} LampyridumTerra;

/* quem fugiunt (pedes) et unde spectatur */
nomen structura {
    f32 x;
    f32 y;
    f32 z;
    f32 oculus_x;
    f32 oculus_z;
} LampyridumSpectator;

nomen structura {
    b32 nota;
    s32 x;
    s32 z;
    f32 solum[IX];                      /* III x III per cellam */
    f32 copia[LAMPYRIDUM_GENERA];       /* 0 .. 1 */
} LampyridumCella;

/* campi lecti a vocante, scripti a bibliotheca sola. @cellae NIHIL:
 * nullae (structura vacua valet) */
nomen structura {
    LampyridumCella* cellae;
                i32  quaesitae;     /* ultima vocatione */
                i32  adsunt;        /* volantes aut sedentes, */
                i32  lucentes;      /* et quot earum nunc luceant */
} Lampyrides;

LampyridumMores
lampyrides_mores_ordinarii (vacuum);

/* FALSUM: memoria deest, nullae lucent */
b32
lampyrides_initiare (
    Lampyrides* l,
       Piscina* piscina);

/* terra mutata est: cellae omnes denuo quaerantur */
vacuum
lampyrides_oblivisci (
    Lampyrides* l);

/* quota pars generis hoc caelo volet, 0 .. 1. Functio pura */
f32
lampyrides_vis (
    constans LampyridumCaelum* caelum,
                          s32  genus);

/* 0 .. 1: quantum pratum loci (x, z) hoc tempore in concentu sit */
f32
lampyrides_concentus (
    constans LampyridumMores* mores,
                         f32  x,
                         f32  z,
                         f64  tempus);

/*
 * lampyrides_locare - lucentes circa spectatorem
 *
 * @tempus: secundae ludi, numquam retro
 *
 * Redde: numerus scriptarum in @scintillae; 0 (nulla cella
 * quaeritur) ubi hoc caelo nullae volant
 */
i32
lampyrides_locare (
                      Lampyrides* l,
        constans LampyridumMores* mores,
       constans LampyridumCaelum* caelum,
    constans LampyridumSpectator* spectator,
                             f64  tempus,
        constans LampyridumTerra* terra,
                 StatuaScintilla* scintillae,
                             i32  capacitas);

#endif /* LAMPYRIDES_H */
