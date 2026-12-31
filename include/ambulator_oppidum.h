#ifndef AMBULATOR_OPPIDUM_H
#define AMBULATOR_OPPIDUM_H

/*
 * ambulator_oppidum.h - oppidum in terra AMBULANTIS: partes graves
 * (texturae, statuae, puteus) ab operario fiunt cum persona accedit et
 * redduntur cum abit. Consilium oppidi (locus, munia, solum) ab initio
 * manet: solum, viae et ianuae ergo semper eadem sunt.
 *
 *   ultra ABEST       oppidum longinquum solum (sine texturis)
 *   intra INCIPIT     opus mittitur; longinquum adhuc pingitur
 *                     dum praeparatio partes machinae tradit
 *   intra PARATUM     partes adesse DEBENT: si nondum, exspectatur
 *                     (tesserae gressus prope struuntur)
 *
 * Distantia a circulo oppidi numeratur. Inter INCIPIT et ABEST nihil
 * mutatur: qui in limine it nihil bis struit. Texturae (solae tardae)
 * semel fiunt et manent; statuae et puteus quoque accessu denuo.
 *
 * <aedilis corpus="lib/ambulator_oppidum.c"/>
 */

#include "latina.h"
#include "ambulator_puteus.h"
#include "opifices.h"
#include "oppidum_locus.h"
#include "oppidum_materia.h"
#include "oppidum_munia.h"
#include "oppidum_statua.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "textura_genita.h"

#define AMBULATOR_OPPIDUM_PARATUM  210.0f
#define AMBULATOR_OPPIDUM_INCIPIT  330.0f
#define AMBULATOR_OPPIDUM_ABEST    460.0f

/* partes oppidi, munia bina, murus rupis */
#define AMBULATOR_OPPIDUM_PARTES   (OPPIDUM_PARTES_MAXIMAE + III)

/* res eius statuae in machina solvendae, dum statua adhuc vivit */
nomen vacuum (*AmbulatorOppidumDimissio) (
             vacuum* contextus,
    constans Statua* statua);

/* exitus operis: in piscina una, quae cum eo moritur */
nomen structura {
                i32  numerus;
       StatuaLocata  picturae[AMBULATOR_OPPIDUM_PARTES];
    constans Statua* gressus[AMBULATOR_OPPIDUM_PARTES];
                i32  triangula;
                i32  simplices;       /* arcus sine cuneis */
    AmbulatorPuteus  puteus;
} AmbulatorOppidumPartes;

/* partes acceptas paulatim machinae tradere, semel per quadrum: VERUM
 * cum omnes paratae sunt. Donec FALSUM reddit longinquum pingitur */
nomen b32 (*AmbulatorOppidumPraeparatio) (
                            vacuum* contextus,
    constans AmbulatorOppidumPartes* partes);

nomen structura {
        constans OppidumLocus* locus;
        constans OppidumMunia* munia;    /* aut NIHIL */
       constans TexturaGenita* rupes;    /* aut NIHIL */
              /* locus eius numquam mutatur; plena postquam parata est */
              OppidumMateria* materia;
                         b32  materia_parata;
                     Piscina* materiae;
                StatuaLocata  longinqua;
                         f32  x;         /* circulus in mundo */
                         f32  z;
                         f32  radius;
             OpificisTessera  tessera;
                     Piscina* piscina;
      AmbulatorOppidumPartes* partes;    /* NIHIL: longinquum valet */
                         b32  apertum;   /* partes ostenduntur */
                         b32  relictum;  /* partes manent donec opera
                                          * terrae quieta sint */
                         b32 defecit;   /* longinquum in perpetuum */
    AmbulatorOppidumDimissio dimissio;
     AmbulatorOppidumPraeparatio praeparatio;   /* post initiare ponatur;
                                          * NIHIL: statim apertum */
                      vacuum* contextus;
                         i32  accessus;  /* quoties partes acceptae */
                         i32  discessus;
} AmbulatorOppidum;

/*
 * ambulator_oppidum_initiare - oppidum longinquum struere; partes nulla
 *
 * @locus, @munia, @rupes: vivant neque mutentur dum @a vivit
 *
 * Redde: FALSUM si argumentum NIHIL aut memoria deficit
 */
b32
ambulator_oppidum_initiare (
            AmbulatorOppidum* a,
                     Piscina* piscina,
       constans OppidumLocus* locus,
       constans OppidumMunia* munia,
      constans TexturaGenita* rupes,
    AmbulatorOppidumDimissio  dimissio,
                      vacuum* contextus);

/*
 * ambulator_oppidum_curare - quoque quadro (et ante tesseras primas)
 *
 * Exspectat solum si punctum intra PARATUM est et partes desunt.
 *
 * @opifices: NIHIL ante operarios (aut sine eis): intra PARATUM partes
 * in vocatu ipso fiunt, ne tesserae primae sine oppido struantur
 *
 * Redde: VERUM si picturae mutatae sunt (vocans eas iterum tradat)
 */
b32
ambulator_oppidum_curare (
    AmbulatorOppidum* a,
            Opifices* opifices,
                 f32  x,
                 f32  z);

/* partes relictas reddere; vocetur cum NULLUM opus terrae pendet
 * (terrenum_tesserae_numeri) et picturae novae iam traditae sunt */
vacuum
ambulator_oppidum_purgare (
    AmbulatorOppidum* a);

/* partes adsunt: ianuae, puteus et tecta usurpari possunt */
b32
ambulator_oppidum_adest (
    constans AmbulatorOppidum* a);

/* NIHIL dum partes absunt */
AmbulatorPuteus*
ambulator_oppidum_puteus (
    AmbulatorOppidum* a);

/* quae nunc pingantur et calcentur; Redde: numerus */
i32
ambulator_oppidum_opera (
    constans AmbulatorOppidum*  a,
                 StatuaLocata*  picturae,
              constans Statua** gressus,
                          i32   capacitas);

f32
ambulator_oppidum_distantia (
    constans AmbulatorOppidum* a,
                          f32  x,
                          f32  z);

/* opus abicere, piscinas reddere (post opifices exspectatos) */
vacuum
ambulator_oppidum_finire (
    AmbulatorOppidum* a,
            Opifices* opifices);

#endif /* AMBULATOR_OPPIDUM_H */
