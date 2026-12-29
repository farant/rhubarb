/* <aedilis corpus="lib/cadentia_viva.c"/> */
/* cadentia_viva.h - RES CADENTES VIVAE: nix, pluvia, folia circa
 * spectatorem secundum mores (cadentia.h)
 *
 * In arca circa spectatorem vivunt quae eum sequitur (quae per latus
 * exit per oppositum redit). Vocans quoque quadro dicit quantum cadat
 * (CadentiaStatus) et, pro foliis, ubi arbores sint
 * (CadentiaArborLegere). Umbram non iaciunt.
 *
 * USUS:
 *   cadentia_viva_initiare(&v, piscina);
 *   quoque quadro:
 *     status.nix = aura_effectus(&aura).nix;    et cetera
 *     cadentia_viva_curare(&v, &mores, &status, NIHIL, NIHIL,
 *         NIHIL, ms);
 *     n = cadentia_viva_locare(&v, &mores, ventus, &lux, &lux,
 *         locatae, capacitas);
 */

#ifndef CADENTIA_VIVA_H
#define CADENTIA_VIVA_H

#include "latina.h"
#include "cadentia.h"
#include "particulae.h"
#include "sors.h"
#include "statua_pictrix.h"

/* particulae simul vivae */
#define CADENTIA_MAXIMA            2560
/* folia: cellae intra tot a spectatore temptantur */
#define CADENTIA_CELLARUM_RADIUS   IX

/* campi lecti a vocante, scripti a bibliotheca sola. @particulae
 * NIHIL: nihil cadit (structura vacua valet, nihil facit) */
nomen structura {
             Particulae* particulae;
        constans Statua* statuae[CADENTIA_GENERA];
     StereometriaMatrix* matrices[CADENTIA_GENERA];
                 Statua* nivis_statua;       /* color mutatur */
                 Statua* pluviae_statua;     /* color mutatur */
                   Sors  sors;
                    b32  nix_cadit;          /* quadro priore */
                    b32  pluvia_cadit;       /* quadro priore */
                    f32  foliorum_debitum;   /* temptamina debita */
                    i32  picta;              /* quadro ultimo */
                    i32  maxima;
} CadentiaViva;

nomen structura {
    b32 adest;      /* FALSUM: spectator abest; nihil novi cadit */
    f32 x;
    f32 y;
    f32 z;
    f32 ventus;     /* scaenae (flexio herbae) */
    f32 nix;        /* vis, 0 .. 1 */
    f32 pluvia;     /* vis, 0 .. 1 */
    b32 folia;      /* autumnus; ninguente nulla cadunt */
} CadentiaStatus;

/* arbor unde folium cadit */
nomen structura {
    f32 x;
    f32 solum;      /* altitudo pedis */
    f32 z;
    f32 scala;
    s32 genus;      /* CADENS_FOLIUM .. + III */
    b32 varia;      /* VERUM: dimidia foliorum genus proximum habent */
} CadentiaArbor;

/* VERUM si in cella (@a, @b) a cella spectatoris arbor latifolia
 * stat, in @arbor scripta */
nomen b32 (*CadentiaArborLegere) (
           vacuum* datum,
              s32  a,
              s32  b,
    CadentiaArbor* arbor);

/* statuas struere et particulas creare. FALSUM si memoria deficit:
 * nihil cadet */
b32
cadentia_viva_initiare (
    CadentiaViva* v,
         Piscina* piscina);

/* quoque quadro. @arbor NIHIL: nulla folia. @solum: altitudo sub
 * folio cadente (NIHIL: per vitam cadit). @datum utrique datur. VERUM
 * si particulae vivunt */
b32
cadentia_viva_curare (
               CadentiaViva* v,
     constans CadentiaMores* mores,
    constans CadentiaStatus* status,
        CadentiaArborLegere  arbor,
         ParticulaeAltitudo  solum,
                     vacuum* datum,
                        s64  ms);

/* res vivae ut locatae. @lux_nivis, @lux_pluviae: lux scaenae nunc,
 * ex qua color flocci et guttae fit (nocte obscuri, ne luceant).
 * Redde: numerus scriptarum */
i32
cadentia_viva_locare (
                 CadentiaViva* v,
       constans CadentiaMores* mores,
                          f32  ventus,
    constans StatuaPictrixLux* lux_nivis,
    constans StatuaPictrixLux* lux_pluviae,
                 StatuaLocata* locatae,
                          i32  capacitas);

#endif /* CADENTIA_VIVA_H */
