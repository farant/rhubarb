/* ambulator_tactus.h - ambulator SUB DIGITIS, et acta mensurae eius
 *
 * Digiti ut moderamen verum loquuntur (moderamen_tactile.h): quaeque
 * bulla vitri bulla moderaminis est, ergo ludus eadem facit. Quae
 * bullae adsint ex eo pendet quid persona faciat (MODUS): quod nunc
 * nihil agit non videtur. Figura a Frano probata 2026-12-31.
 *
 * ROTA ET CHARTA digito ipsae tanguntur: ictum rotae vocans ex
 * moderamen_tactile_ictum legit (ambulator_rotam_tangere); dum charta
 * patet, digiti extra bullas eventus manent et ad chartam eunt
 * (charta_visus_eventum). Baculus tunc tacet.
 *
 * LAPIS SCRIPTUS item, sed digitus UNUS eum ducit: primus qui extra
 * bullas tangit. Ceteri nihil faciunt, ne linea saliat.
 *
 * TELUM sub caelo: "Throw" non est bulla moderaminis. Vocans 'iacit'
 * legit et telum ipse promit (ambulator_nexus_tactus_telum); telo
 * prompto baculus cursum trahenti dextro non mandat, qui tum iactus est.
 *
 * MENSURA: linea quaque X secundarum in AMBULATOR_MENSURAE_VIA, quia
 * in telephono nemo terminale videt.
 *
 * USUS:
 *   ambulator_tactum_initiare(&t, pictrix);
 *   eventu quoque:  si (ambulator_tactus_eventum(&t, &e, l, a)) perge;
 *   per gradum:     ambulator_tactum_modum_ponere(&t, &status);
 *                   dum (ambulator_tactum_haurire(&t, nunc, &n)) ...
 *   per quadrum:    ambulator_tactum_pingere(&t, l, a, piscina);
 *                   ambulator_mensuram_addere(&m, ...);
 */

#ifndef AMBULATOR_TACTUS_H
#define AMBULATOR_TACTUS_H

/* <aedilis corpus="lib/ambulator_tactus.c"/> */

#include "latina.h"
#include "eventus.h"
#include "moderamen.h"
#include "moderamen_tactile.h"
#include "moderamen_tactile_pictura.h"
#include "pictrix.h"
#include "piscina.h"

#define AMBULATOR_MENSURAE_VIA      "build/ambulator/mensura.txt"
#define AMBULATOR_MENSURAE_SPATIUM  10000     /* ms per lineam */

nomen enumeratio {
    AMBULATOR_TACTUS_PEDIBUS = ZEPHYRUM,
    AMBULATOR_TACTUS_UNDA,
    AMBULATOR_TACTUS_VOLAT,
    AMBULATOR_TACTUS_SCANDIT,
    AMBULATOR_TACTUS_ROTA,
    AMBULATOR_TACTUS_CHARTA,
    AMBULATOR_TACTUS_LAPIS,          /* lapis scriptus luditur */
    AMBULATOR_TACTUS_QUAESTIO,       /* castra: manere aut non */
    AMBULATOR_TACTUS_CASTRA,         /* nox ad focum */
    AMBULATOR_TACTUS_ARTES,          /* tabella artium */
    AMBULATOR_TACTUS_PERSONAE,       /* index personarum */
    AMBULATOR_TACTUS_CREATIO,
    AMBULATOR_TACTUS_CREATIO_PRIMA,  /* nulla servata: nemo redit */
    AMBULATOR_TACTUS_SEPONENDA,      /* tollere aut servare */
    AMBULATOR_TACTUS_TABELLA,        /* index quilibet: elige, redi */
    AMBULATOR_TACTUS_MODI,
    AMBULATOR_TACTUS_ALIENUS         /* ludus alius (hypogeum) bullas
                                      * suas ponit */
} AmbulatorTactusModus;

/* quid nunc fiat; vocans quoque gradu implet. Quod supra alia patet
 * vincit: rota, quaestio, charta, artes, tabella, deinde corpus */
nomen structura {
    b32 rota;
    b32 quaestio;
    b32 castra;
    b32 charta;
    b32 lapis;
    b32 artes;
    b32 tabella;
    b32 personae;        /* index personarum ante mundum ... */
    b32 creatio;         /* ... persona nova creatur */
    b32 prima;           /* ... et nulla servata est */
    b32 seponenda;
    b32 in_unda;
    b32 volat;           /* machina volante vehitur ... */
    b32 in_solo;         /* ... quae in terra stat: descendi potest */
    b32 iuxta_aligerum;  /* bulla saltus ascendit */
    b32 scandit;
    b32 sine_charta;     /* hic charta nulla est */
    b32 ad_mercem;       /* emi potest */
    b32 ad_lapidem;      /* lapis scriptus legi potest */
    b32 pugna;           /* hic pugnari potest */
    b32 promptum;        /* telum in manu, oculus super umerum */
} AmbulatorTactusStatus;

nomen structura {
           ModeramenTactile tactile;
    ModeramenTactilePictura pictura;
       AmbulatorTactusModus modus;
                        b32 activus;          /* digitus hic fuit */
                        b32 tuber_petitum;    /* "Picture" tacta;
                                               * vocans legit et delet */
                        b32 tuber_tentum;
                        b32 currit;           /* baculo inclinato */
                        b32 iacit;            /* "Throw" tenetur */
                        b32 mutat;            /* "Weapon" tenetur */
                        b32 promptum;         /* ut in statu */
                        b32 ducitur;          /* digitus lapidem ducit */
                        s32 ducens;           /* ... hic */
} AmbulatorTactus;

vacuum
ambulator_tactum_initiare (
    AmbulatorTactus* t,
            Pictrix* pictrix);

AmbulatorTactusModus
ambulator_tactus_modus (
    constans AmbulatorTactusStatus* status);

/* bullae modi huius */
constans ModeramenTactileBulla*
ambulator_tactus_bullae (
    AmbulatorTactusModus modus,
                     i32* numerus);

/* bullae quae in statu hoc absunt, et baculus (MODERAMEN_TACTILE_*) */
i32
ambulator_tactus_latentes (
    constans AmbulatorTactusStatus* status);

vacuum
ambulator_tactum_modum_ponere (
                    AmbulatorTactus* t,
    constans AmbulatorTactusStatus* status);

/* ludus alius bullas in @t->tactile ponit: lectio tota eius est */
vacuum
ambulator_tactum_alienum_ponere (
    AmbulatorTactus* t);

vacuum
ambulator_tactum_solvere (
    AmbulatorTactus* t);

/* VERUM si eventus digiti est: vocans eum ultra non tradit. Dum charta
 * patet aut lapis luditur: FALSUM si digitus (lapidi: unus) extra bullas
 * est, charta aut lapis eum accipiat */
b32
ambulator_tactus_eventum (
     AmbulatorTactus* t,
    constans Eventus* e,
                 i32  latitudo,
                 i32  altitudo);

b32
ambulator_tactum_haurire (
      AmbulatorTactus* t,
                  s64  tempus,
    ModeramenNotitia*  notitia);

vacuum
ambulator_tactum_pingere (
    AmbulatorTactus* t,
                i32  latitudo,
                i32  altitudo,
            Piscina* officina);

nomen structura {
    b32 activa;
    s64 initium;      /* ms: cursus coeptus */
    s64 ante;         /* quadrum prius */
    s64 spatium;      /* summa quadrorum lineae huius */
    s64 pessimum;
    i32 quadra;
    i32 tarda;        /* supra XXV ms */
    f64 machinae_ms;
    i32 machinae;
    f64 processor_ante;       /* tempus processoris, filorum omnium */
    f64 processoris_ms;
} AmbulatorMensura;

/* caput scribit; @initium: quando programma coepit */
vacuum
ambulator_mensuram_initiare (
    AmbulatorMensura* m,
                 s64  initium,
                 s64  nunc);

/* quadrum unum praesentatum. @machinae_ms: tempus machinae graphicae,
 * aut negativum si ignotum */
vacuum
ambulator_mensuram_addere (
    AmbulatorMensura* m,
                 s64  nunc,
                 f64  machinae_ms,
  constans character* pictura,
                 f32  x,
                 f32  z);

#endif /* AMBULATOR_TACTUS_H */
