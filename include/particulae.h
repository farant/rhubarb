/*
 * particulae.h - particulae: res parvae breves quae emittuntur,
 * moventur et pereunt (pulvis sub pedibus, folia cadentia, nix,
 * scintillae)
 *
 * Bibliotheca SIMULAT tantum: locum, celeritatem, aetatem et mensuram
 * cuiusque particulae tenet et gradu promovet. Nihil pingit et mundum
 * non novit: vocans particulas vivas legit (particulae_legere) et eas
 * ut vult ostendit; altitudinem soli, si opus est, per functionem dat.
 *
 * RECEPTUM (ParticulaeRecepta) effectum describit: vita, celeritas
 * initialis et dispersio, gravitas, resistentia aeris, pondus venti,
 * mensura per vitam, gyrus, mores in solo. Receptum cum emissione
 * TRANSCRIBITUR: vocans suum mutare aut delere potest.
 *
 * COPIA FIXA: capacitas in creatione datur; nulla memoria postea
 * petitur. Copia plena: emissiones ultra eam omittuntur et numerantur
 * (particulae_omissae).
 *
 * DETERMINATA: idem semen et eaedem vocationes easdem particulas
 * dant.
 */

#ifndef PARTICULAE_H
#define PARTICULAE_H

/* <aedilis corpus="lib/particulae.c"/> */

#include "latina.h"
#include "piscina.h"

/* mores in solo (functio altitudinis data) */
#define PARTICULAE_HUMUS_NULLA   ZEPHYRUM   /* solum neglegitur */
#define PARTICULAE_HUMUS_SISTIT  I          /* in solo iacet donec
                                             * vita finit */
#define PARTICULAE_HUMUS_PERIT   II         /* solum tangens perit */

/* recepta diversa simul viva; ultra ea emissio negatur */
#define PARTICULAE_RECEPTA_MAXIMA  XXXII

/* gradus longior in partes non maiores dividitur; ultra
 * PARTICULAE_GRADUS_MAXIMUS secundas tempus truncatur */
#define PARTICULAE_GRADUS_PARS     0.05f
#define PARTICULAE_GRADUS_MAXIMUS  0.25f

nomen structura Particulae Particulae;

/* altitudo soli in (x, z) */
nomen f32 (*ParticulaeAltitudo) (
    vacuum* datum,
       f32  x,
       f32  z);

nomen structura {
    s32 genus;              /* index vocantis (quae forma, quae
                             * materia); bibliotheca eum non legit */
    f32 vita_minima;        /* secundae; quaeque particula inter */
    f32 vita_maxima;        /* minimam et maximam vivit */
    f32 directio[III];      /* directio emissionis; nulla: sursum */
    f32 dispersio;          /* 0: omnes recta secundum directionem;
                             * I: late circa eam; magna: quoquoversus */
    f32 celeritas_minima;   /* unitates per secundam secundum */
    f32 celeritas_maxima;   /* directionem dispersam */
    f32 radius;             /* loca initialia in disco iacente huius
                             * radii circa punctum emissionis */
    f32 gravitas;           /* unitates per secundam quadratam
                             * deorsum; negativa: surgit */
    f32 resistentia;        /* pars celeritatis per secundam amissa */
    f32 venti_pondus;       /* quam cito celeritas iacens ad ventum
                             * tendit (per secundam); 0: ventum
                             * neglegit */
    f32 mensura_initio;     /* mensura cum nascitur, */
    f32 mensura_summa;      /* in summo, */
    f32 mensura_fine;       /* et cum perit */
    f32 summum;             /* pars vitae (0 .. 1) qua summa mensura
                             * attingitur */
    f32 mensurae_varietas;  /* 0 .. 1: quaeque particula mensuram per
                             * factorem in [1 - v, 1 + v] mutat */
    f32 gyrus;              /* gradus per secundam summi; quaeque
                             * particula inter -gyrus et +gyrus */
    s32 humus;              /* PARTICULAE_HUMUS_* */
    /* RES CADENTES (nix, folia). Omnia ZEPHYRUM: nihil mutant */
    b32 quadrata;           /* loca initialia in QUADRATO iacente
                             * cuius dimidium latus radius est, non
                             * in disco */
    f32 spatium_altum;      /* loca initialia a puncto sursum usque
                             * ad hanc altitudinem sparguntur */
    f32 fluctus;            /* celeritas (unitates per secundam) qua
                             * particula huc illuc iacens fertur dum
                             * cadit; quaeque phasim suam habet */
    f32 fluctus_tempus;     /* secundae unius fluctus; non positivum
                             * fit I */
    f32 arca;               /* dimidium latus arcae circa CENTRUM
                             * (particulae_centrum_ponere): particula
                             * quae per latus exit per oppositum
                             * redit, ut res cadentes spectatorem
                             * sequantur. Iacens quae exit perit.
                             * ZEPHYRUM: nulla arca */
} ParticulaeRecepta;

/* quod vocans de particula viva legit */
nomen structura {
    f32 x;
    f32 y;
    f32 z;
    f32 mensura;        /* nunc; numquam negativa */
    f32 angulus;        /* gradus, [0, 360) */
    f32 aetas;          /* pars vitae peracta, [0, 1) */
    s32 genus;          /* ex recepto */
    i32 signum;         /* numerus fortuitus particulae proprius et
                         * constans (varietas vocantis: color, axis) */
    b32 iacet;          /* in solo sistit */
} ParticulaVisa;

/*
 * particulae_creare
 *
 * Redde: NIHIL si piscina NIHIL, capacitas ZEPHYRUM aut memoria
 * deficit
 */
Particulae*
particulae_creare (
    Piscina* piscina,
        i32  capacitas,
        i64  semen);

/* receptum pulveris lenis: vita I secunda, sursum, mensura I */
ParticulaeRecepta
particulae_recepta_ordinaria (
    vacuum);

/*
 * particulae_emittere - particulas novas in (x, y, z) emittere
 *
 * @impetus: celeritas (x, y, z) omnibus addita (motus emittentis);
 *           NIHIL: nulla
 *
 * Receptum pravum corrigitur: vita non positiva fit 0.01, maxima
 * infra minimam fit minima, mensurae et radius negativa fiunt 0,
 * summum in [0, 1] truncatur, humus ignota fit NULLA.
 *
 * Redde: quot emissae sint (minus quam @numerus si copia plena; 0 si
 * argumenta NIHIL aut recepta diversa nimia)
 */
i32
particulae_emittere (
                    Particulae* p,
    constans ParticulaeRecepta* recepta,
                           f32  x,
                           f32  y,
                           f32  z,
                           i32  numerus,
                  constans f32* impetus);

/*
 * particulae_gradi - omnes particulas tempore promovere
 *
 * @secundae: non positivae: nihil fit
 * @ventus:   celeritas venti (x, z), unitates per secundam; NIHIL:
 *            nullus
 * @altitudo: NIHIL: solum neglegitur (omnes ut HUMUS_NULLA)
 *
 * Particula cuius vita finita est perit; ordo ceterarum mutari
 * potest.
 */
vacuum
particulae_gradi (
            Particulae* p,
                   f32  secundae,
          constans f32* ventus,
    ParticulaeAltitudo  altitudo,
                vacuum* datum);

/* centrum arcae (x, z) receptorum quae arcam habent; initio 0, 0 */
vacuum
particulae_centrum_ponere (
    Particulae* p,
           f32  x,
           f32  z);

/* particulae vivae */
i32
particulae_numerus (
    constans Particulae* p);

/* particulae vivae quarum receptum hoc genus habet */
i32
particulae_numerus_generis (
    constans Particulae* p,
                    s32  genus);

i32
particulae_capacitas (
    constans Particulae* p);

/* Redde: FALSUM (visa non scripta) si argumenta NIHIL aut index extra
 * vivas */
b32
particulae_legere (
    constans Particulae* p,
                    i32  index,
          ParticulaVisa* visa);

/* emissiones ab initio omissae quia copia plena erat */
i32
particulae_omissae (
    constans Particulae* p);

/* omnes particulas delere (recepta quoque obliviscitur); numerus
 * omissarum manet */
vacuum
particulae_purgare (
    Particulae* p);

#endif /* PARTICULAE_H */
