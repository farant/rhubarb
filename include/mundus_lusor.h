/*
 * mundus_lusor.h - persona quam lusor in mundo ducit
 *
 * Corpus (mundus.h), iussa lusoris (claves tentae, manus =
 * moderamen) et oculus tertiae personae. Nec fenestram nec pictorem
 * nec claves ipsas novit: ludus iussa scribit, gradum vocat, oculum
 * petit.
 *
 * USUS:
 *   MundusLusor l;
 *   mundus_lusor_initiare(&l, NIHIL);
 *   mundus_lusor_solum_ponere(&l, solum);
 *   mundus_lusor_ponere(&l, x, z);
 *   l.forma        = mundus_forma(statua, piscina);
 *   l.oculus_liber = VERUM;
 *   ... quoque gradu:
 *       l.tentae[MUNDUS_LUSOR_SURSUM] = ...;  aut l.manus_sursum
 *       mundus_lusor_oculum_curare(&l, dt);
 *       mundus_lusor_gradi(&l, dt);
 *   ... quoque quadro:
 *       mundus_lusor_oculum_ponere(&l, &oculus);
 *
 * NE MOVEATUR: mundus.corpora in structuram ipsam monstrat.
 *
 * ORDO GRADUS: oculus ANTE mundum - "sursum" ad oculum huius gradus
 * refertur. Quod ludus intentum ipse consumit (tormentum_lusor.h)
 * inter eos facit et 'statur' scribit.
 *
 * DIRECTIO: iussa ad schirmum referuntur (dextrorsum, sursum) et per
 * gyrum oculi in mundum vertuntur; oculo non libero per gyrum visus
 * fixi (MUNDUS_GYRUS). Clavis tenta manum vincit.
 */

#ifndef MUNDUS_LUSOR_H
#define MUNDUS_LUSOR_H

/* <aedilis corpus="lib/mundus_lusor.c"/> */

#include "latina.h"
#include "mundus.h"
#include "mundus_forma.h"
#include "mundus_oculi_situs.h"
#include "mundus_solum.h"
#include "statua_pictura.h"

/* directiones: index in tentae et versae */
#define MUNDUS_LUSOR_SURSUM    ZEPHYRUM
#define MUNDUS_LUSOR_SINISTRUM I
#define MUNDUS_LUSOR_DEORSUM   II
#define MUNDUS_LUSOR_DEXTRUM   III

/* fines temporis gradus unius (secundae): oculi; mundi */
#define MUNDUS_LUSOR_GRADUS_OCULI 0.1f
#define MUNDUS_LUSOR_VESTIGIA     XXXII
#define MUNDUS_LUSOR_GRADUS_MUNDI 1.0f

/* mores: quomodo persona et oculus ad manum respondeant. Quoque
 * gradu leguntur, ergo per cursum mutari possunt */
nomen structura {
    f32 oculi_distantia;       /* a scopo (unitates) */
    f32 oculi_campus;          /* angulus verticalis totus (gradus) */
    f32 oculi_celeritas;       /* circum personam (gradus per s) */
    f32 oculi_celeritas_inclinationis;
    f32 oculi_inclinatio_minima;       /* gradus, deorsum positiva */
    f32 oculi_inclinatio_maxima;
    f32 oculi_umerus;                  /* dextrorsum a persona; 0: post
                                        * eam */
    b32 oculus_vicorum;                /* inter domus: oculus locum in
                                        * mundo servat, et pictor quod
                                        * tegit excidere debet
                                        * (oculi_velum) */
} MundusLusorMores;

nomen structura {
    MundusLusorMores mores;
    /* mundus */
              Mundus mundus;     /* corpora = &corpus */
        MundusCorpus corpus;
                 b32 positum;    /* corpus in solo stat (vocans
                                  * scribit) */
         MundusForma forma;      /* statua NIHIL = figura nulla */
    /* iussa */
                 b32 tentae[IV];       /* claves ambulandi */
                 f32 manus_dextrorsum; /* moderamen */
                 f32 manus_sursum;
                 b32 cursus_manus;     /* cursus: moderamen */
                 b32 cursus_clavis;    /* cursus: clavis */
                 b32 saltus_manus;     /* bulla saltus tenta */
                 b32 saltus_clavis;
                 b32 statur;           /* ludus intentum consumit:
                                        * persona non ambulat */
                 b32 versae[IV];       /* claves oculum vertendi */
                 f32 versio_dextrorsum;
                 f32 versio_sursum;
    /* oculus */
                 b32 oculus_liber;     /* vocans scribit; FALSUM =
                                        * visus fixus */
                 f32 oculi_gyrus;
                 f32 oculi_inclinatio;
                 f32 oculi_distantia;  /* lenita: impedimentum statim
                                        * intro trahit, leniter foras
                                        * redit; 0 = nondum quaesita */
                 f32 oculi_elatio;     /* lenita: super corpus ubi a
                                        * tergo locus deest */
    /* oculus vicorum */
  StereometriaVector oculi_locus;      /* in mundo */
  StereometriaVector oculi_corpus;     /* ubi corpus tum fuit */
  MundusOculiElectio oculi_electio;
                 b32 oculi_locatus;    /* FALSUM: statim ad petitum */
                 f32 oculi_angustiae;  /* secundae sine loco intra
                                        * fines, manu quiescente */
    f32 oculi_parietum;   /* quamdiu stat; -1: iam iudicatum */
    b32 oculi_lente;
                 b32 oculi_vertitur;   /* ipse ad viam se vertit */
    /* PROSPECTUS (vocans ponit; radius 0: nullus): qui in circulo stat,
     * manu quiescente, oculum lente ad gyrum eius versum habet */
                 f32 prospectus_x;
                 f32 prospectus_z;
                 f32 prospectus_radius;
                 f32 prospectus_gyrus;
                 f32 prospectus_inclinatio;
                 b32 oculi_prospicit;    /* ad prospectum vertitur */
                 f32 oculi_versus;     /* gyrus quo tunc it */
                 f32 oculi_visus_gyrus;       /* ut pingitur */
                 f32 oculi_visus_inclinatio;
                 f32 oculi_velum;      /* 0 .. 1: quantum inter oculum
                                        * et personam excidendum sit */
    /* via recta clausa: oculus circum personam it (arcus). Si nullus
     * arcus patet: caligo brevis, sub qua locus mutatur (sectio) */
    MundusOculiArcus oculi_arcus;
    /* VESTIGIA personae (locus scopi), annulus: circum angulum oculus
     * ea sequitur, nam qua persona iit aer liber est */
  StereometriaVector oculi_vestigia[MUNDUS_LUSOR_VESTIGIA];
                 i32 oculi_vestigiorum;       /* omnia, etiam deleta */
                 f32 oculi_impedita;   /* secundae via recta clausa */
                 f32 oculi_quaerendum; /* secundae ad arcum proximum
                                        * quaerendum */
                 f32 oculi_caligo;     /* 0 .. 1 nigrum: vocans pingit */
                 b32 oculi_secandus;   /* caligo crescit */
                 i32 oculi_arcuum;     /* census */
                 i32 oculi_sectiones;
} MundusLusor;

MundusLusorMores
mundus_lusor_mores_ordinarii (
    vacuum);

/* omnia purgata; oculus gyrum visus fixi et inclinationem ordinariam
 * habet. @mores: NIHIL = ordinarii */
vacuum
mundus_lusor_initiare (
                  MundusLusor* l,
    constans MundusLusorMores* mores);

/* corpus novum (nondum positum) in solo hoc; NIHIL = solum nullum.
 * Iussa et oculus manent; mundus.corporum ZEPHYRUM fit */
vacuum
mundus_lusor_solum_ponere (
             MundusLusor* l,
    constans MundusSolum* solum);

/* corpus in (x, z) ponere, aut, ubi non licet, in initio soli.
 * Redde: FALSUM si nusquam stare potest */
b32
mundus_lusor_ponere (
    MundusLusor* l,
            f32  x,
            f32  z);

/* intentum in mundo (x, z) ex iussis; VERUM si quid intenditur */
b32
mundus_lusor_intentum (
    constans MundusLusor* l,
                     f32* x,
                     f32* z);

/* oculum vertere et distantiam eius lenire; tempus ad GRADUS_OCULI
 * coactum, non positivum: nihil */
vacuum
mundus_lusor_oculum_curare (
    MundusLusor* l,
            f32  secundae);

/* iussa in corpus scribere, deinde mundum promovere; tempus ad
 * GRADUS_MUNDI coactum. Non positivum: iussa sola scribuntur */
vacuum
mundus_lusor_gradi (
    MundusLusor* l,
            f32  secundae);

/* oculus quadri post personam. Redde: FALSUM si poni non potest */
b32
mundus_lusor_oculum_ponere (
     constans MundusLusor* l,
             StatuaOculus* oculus);

/* lusor ambulare iubet (clavis tenta, manus aut cursus)? */
b32
mundus_lusor_ambulat (
    constans MundusLusor* l);

/* lusor oculum liberum vertere iubet? */
b32
mundus_lusor_vertit (
    constans MundusLusor* l);

/* persona aliquid agit quod sine iussis novis pergit (saltus, ictus,
 * refectio, natatio)? */
b32
mundus_lusor_agit (
    constans MundusLusor* l);

/* iussa omnia purgare: persona quiescit */
vacuum
mundus_lusor_quiescere (
    MundusLusor* l);

#endif /* MUNDUS_LUSOR_H */
