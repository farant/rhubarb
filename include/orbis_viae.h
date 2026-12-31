/*
 * orbis_viae.h - VIAE mundi generati: rete inter loca hominum
 *
 * Via ibi est ubi homo CAUSAM eundi habet. Vocans FINES dat (oppida,
 * portus, castella, pascua ...) cum pondere; hic itinera minimi laboris
 * inter eos quaeruntur et in unum rete coeunt:
 *
 *   I.   VICINI: quinam fines sibi proximi sint (labor, non linea recta)
 *   II.  NEXUS: arbor minima, deinde circuitus breviores ubi iter per
 *        rete multo longius esset quam recta via
 *   III. USUS: quantum inter omnes paria finium eatur (pondera per
 *        distantiam); nexus frequentissimi primi struuntur
 *   IV.  ITER: nexus quisque per terram; via quae iam est VILIS est, ergo
 *        itinera coeunt et bivia sponte nascuntur
 *   V.   TRAMITES: idem inter eosdem fines clivo iumentorum; trames per
 *        montes fit ubi plaustrum multo longius circumit
 *   VI.  Opera minora per calles, cetera per SEMITAS ad rete proximum,
 *        semitae solum si non nimis longe
 *
 * LABOR: clivus leniter carus, ultra clivum viae mox carissimus (via
 * ergo in clivo arduo flectitur); latus arduum fodiendum est; rupes fere
 * numquam, nisi in petra MOLLI, ubi via CAVA incidi potest; aqua per
 * vadum angustum aut per pontem.
 *
 * Omnia in numeris integris: terra eadem, viae eaedem in omni machina.
 * Terram ipsam non legit nec mutat: vocans tabulam altitudinum dat.
 *
 * USUS:
 *   mores  = orbis_viarum_mores_ordinarii();
 *   v      = orbis_vias_computare(piscina, &terra, &mores, fines, n);
 *   per (k = 0; k < v->viarum; k++)
 *       v->viae[k]: v->puncta[primum .. primum + numerus - I]
 */

#ifndef ORBIS_VIAE_H
#define ORBIS_VIAE_H

/* <aedilis corpus="lib/orbis_viae.c"/> */

#include "latina.h"
#include "piscina.h"

/* partes unitatis mundi in altitudinibus et punctis */
#define ORBIS_VIARUM_UNITAS     LXIV
#define ORBIS_VIARUM_FINES      XCVI
#define ORBIS_VIARUM_LATUS_MAXIMUM  MMXLVIII
/* in OrbisViarumTerra.aqua: nec vado nec ponte transitur */
#define ORBIS_VIARUM_MARE       (-I)

enumeratio {
    ORBIS_TERRA_COMMUNIS = 0,
    ORBIS_TERRA_MOLLIS,       /* tofus: via cava incidi potest */
    ORBIS_TERRA_UDA,          /* palus aut arena: rotae haerent */
    ORBIS_TERRA_VETITA        /* solum alienum (oppidum ipsum): via
                               * circum it, nisi finis ibi est */
};

/* craticula: punctum k in (x0 + k % latus * passus, z0 + ...) */
nomen structura {
             s32  x0;          /* unitates mundi */
             s32  z0;
             s32  latus;       /* puncta per latus */
             s32  passus;      /* unitates inter puncta */
    constans s32* altitudo;    /* partes */
    constans s32* aqua;        /* 0 siccum; latitudo fluminis, partes;
                                * ORBIS_VIARUM_MARE */
     constans i8* genus;       /* ORBIS_TERRA_*; NIHIL: communis */
} OrbisViarumTerra;

nomen structura {
    s32 x;                     /* unitates mundi */
    s32 z;
    s32 pondus;                /* quot fere homines eum petant: a
                                * mores.pondus_viae oppidum aut portus;
                                * infra id opus (fodina, pascua): callis
                                * ad viam proximam; 0: semita */
} OrbisViarumFinis;

nomen structura {
    s32 clivus_viae;           /* millesimae: ultra hoc via flectitur */
    s32 clivus_semitae;
    s32 latus_arduum;          /* millesimae: clivus soli ubi fossio
                                * laborem viae duplicat */
    s32 rupes;                 /* millesimae: ultra hoc rupes */
    s32 rupis_labor;           /* quotiens carior */
    s32 vetus_pars;            /* millesimae: quanti via iam strata
                                * constet */
    s32 vetus_iumentis;        /* idem tramiti: minus trahit, ne trames
                                * compendium suum relinquat */
    s32 flexus_labor;          /* unitates: flexus acutus; sine hoc via
                                * gradu quoque flectitur, et lenita
                                * recta ascendit */
    s32 introitus_labor;       /* unitates: iter novum in viam veterem
                                * redit; ne iuxta eam repat */
    s32 vadum_latissimum;      /* unitates */
    s32 vadi_labor;            /* unitates viae planae */
    s32 pontis_labor;          /* idem, praeter latitudinem */
    s32 pontis_unitas;         /* idem per unitatem latitudinis */
    s32 circuitus;             /* millesimae: nexus additur si iter per
                                * rete toties longius est */
    s32 circuitus_iumentis;    /* idem tramiti per montes */
    s32 semita_longissima;     /* labor maximus semitae, unitates */
    s32 pondus_viae;           /* finis levior plaustra non meretur */
    s32 usus_viae;             /* millesimae usus maximi: supra VIA */
    s32 usus_stratae;          /* idem: supra STRATA */
} OrbisViarumMores;

enumeratio {
    ORBIS_VIA_SEMITA = 0,      /* pedibus solis */
    ORBIS_VIA_CALLIS,          /* via minor: iumenta */
    ORBIS_VIA_COMMUNIS,        /* plaustra */
    ORBIS_VIA_STRATA,          /* frequentissima */
    ORBIS_VIARUM_GENERA
};

enumeratio {
    ORBIS_TRANSITUS_VADUM = 0,
    ORBIS_TRANSITUS_PONS
};

nomen structura {
    s32 x;                     /* partes */
    s32 z;
    s32 y;                     /* solum verum ibi, partes */
} OrbisViaePunctum;

/* inter bivia, fines, terminos: nusquam alia via medium tangit */
nomen structura {
    s32 primum;
    s32 numerus;               /* >= II */
    i32 genus;                 /* ORBIS_VIA_* */
    s32 usus;                  /* millesimae usus maximi */
    s32 caput;                 /* index bivii in 'bivia' */
    s32 finis;
} OrbisVia;

nomen structura {
    s32 x;                     /* partes */
    s32 z;
    s32 viarum;                /* I: via hic desinit */
    s32 locus;                 /* index finis dati; -I */
} OrbisBivium;

nomen structura {
    s32 x;                     /* partes */
    s32 z;
    i32 genus;                 /* ORBIS_TRANSITUS_* */
    s32 latitudo;              /* aquae, partes */
    s32 usus;
} OrbisTransitus;

nomen structura {
    OrbisViaePunctum* puncta;
                 s32  punctorum;
            OrbisVia* viae;
                 s32  viarum;
         OrbisBivium* bivia;
                 s32  biviorum;
      OrbisTransitus* transitus;
                 s32  transituum;
                 s32  nexuum;       /* inter fines maiores */
                 s32  relicti;      /* fines minores sine semita */
                 s32  disiuncti;    /* maiores ad quos nullum iter */
} OrbisViae;

OrbisViarumMores
orbis_viarum_mores_ordinarii (
    vacuum);

/* NIHIL si argumentum pravum aut memoria deest. Finis extra terram aut
 * in mari ad punctum siccum proximum movetur */
OrbisViae*
orbis_vias_computare (
                      Piscina* piscina,
    constans OrbisViarumTerra* terra,
    constans OrbisViarumMores* mores,
    constans OrbisViarumFinis* fines,
                          s32  finium);

/* clivus maximus soli in puncto craticulae, millesimae */
s32
orbis_viarum_clivus (
    constans OrbisViarumTerra* terra,
                          s32  index);

#endif /* ORBIS_VIAE_H */
