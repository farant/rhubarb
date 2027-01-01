/*
 * mundus_oculi_situs.h - ubi oculus tertiae personae stet
 *
 * Geometria sola: oculus post corpus, impedimenta inter eum et
 * scopum, reditus lenis. Quid oculus videat pictoris est
 * (mundus_oculus.h pictor programmatus, statua_pictrix machina).
 *
 * USUS:
 *   situs = mundus_oculi_situs(gyrus);
 *   libera = mundus_oculi_distantia_libera(&mundus, 0, altitudo,
 *       &situs);
 *   praesens = mundus_oculi_distantiam_lenire(praesens, libera,
 *       secundae);
 *   situs.distantia = praesens;
 *   mundus_oculum_ponere(&mundus, 0, altitudo, &situs, &oculus);
 *   Persona a lusore ducta: mundus_lusor.h haec ipse facit.
 */

#ifndef MUNDUS_OCULI_SITUS_H
#define MUNDUS_OCULI_SITUS_H

/* <aedilis corpus="lib/mundus_oculi_situs.c"/> */

#include "latina.h"
#include "statua_pictura.h"
#include "stereometria.h"
#include "mundus_solum.h"
#include "mundus.h"

/* visus mundi FIXUS (mundus_pictura.h); lux mundi ex eo venit et
 * eadem manet dum oculus vertitur */
#define MUNDUS_GYRUS               45.0f
#define MUNDUS_INCLINATIO          35.0f

/* situs ordinarius */
#define MUNDUS_OCULI_CAMPUS            55.0f
#define MUNDUS_OCULI_DISTANTIA         7.0f
#define MUNDUS_OCULI_INCLINATIO        18.0f
#define MUNDUS_OCULI_PROPE             0.2f
/* fines inclinationis (gradus) */
#define MUNDUS_OCULI_INCLINATIO_MAXIMA 80.0f
/* oculus tantum infra scopum descendit; ultra, SURSUM spectans, loco
 * suo manet et visum solum attollit (aliter in solum post corpus
 * mergeretur) */
#define MUNDUS_OCULI_INCLINATIO_INFIMA (-5.0f)
/* scopus: haec pars altitudinis corporis supra pedes */
#define MUNDUS_OCULI_SCOPUS            0.75f
/* oculus tantum supra superficiem cellae suae manet */
#define MUNDUS_OCULI_SUPRA_SOLUM       0.5f
/* scopus corporis NATANTIS saltem tantum supra aquam: ipse ad eam
 * demersus linearum omnium initium impediret */
#define MUNDUS_OCULI_SUPRA_AQUAM       1.0f
/* propius scopo oculus non trahitur: tunc tollitur */
#define MUNDUS_OCULI_DISTANTIA_MINIMA  2.0f
/* corpus SCANDENS muro haeret: initium lineae usque ad hanc distantiam
 * impeditum esse potest et neglegitur (saxum supra caput prominens) */
#define MUNDUS_OCULI_SCANDENTIS        2.0f
/* gradus quo linea a scopo ad oculum probatur (unitates) */
#define MUNDUS_OCULI_GRADUS            0.25f
/* bisectiones inter punctum liberum ultimum et impeditum primum:
 * distantia libera ad GRADUS / 2 ^ VI (4 mm) exacta */
#define MUNDUS_OCULI_BISECTIONES       VI
/* tempus (secundae) quo oculus post impedimentum sublatum foras
 * redit (constans lenitionis exponentialis) */
#define MUNDUS_OCULI_REDITUS           0.35f
/* ELATIO: ubi a tergo locus deest (domus in vico), oculus super corpus
 * scandit: gradus quibus quaeritur, et tempus ascensus */
#define MUNDUS_OCULI_ELATIONIS_GRADUS   4.0f
#define MUNDUS_OCULI_ELATIONIS_ASCENSUS 0.12f
/* sub lamina (tecto super viam) oculus tantum abest */
#define MUNDUS_OCULI_SUB_LAMINA         0.3f

nomen structura {
    f32 gyrus;        /* quo oculus spectat: 0 = ad -z, XC = ad +x */
    f32 inclinatio;   /* positiva deorsum; ad +- MAXIMAM cogitur */
    f32 distantia;    /* a scopo, > 0 */
    f32 campus;       /* angulus verticalis totus (gradus) */
    f32 umerus;       /* scopus dextrorsum a corpore (unitates): oculus
                       * super umerum; muri eum ad corpus trahunt */
    f32 elatio;       /* gradus additi lineae oculi, non visui petito;
                       * 0 ordinarium (mundus_oculi_elatio) */
    b32 lenitur;      /* vocans ipse elationem lenit: oculus numquam
                       * per saltum levatur, sed prope manet */
} MundusOculiSitus;

/* situs ordinarius gyro dato */
MundusOculiSitus
mundus_oculi_situs (
    f32 gyrus);

/* gyrus oculi qui POST corpus stat cuius facies data est (0 = +z,
 * crescit versus +x): oculus quo corpus spectat spectat */
f32
mundus_oculi_gyrus_post (
    f32 facies);

/*
 * mundus_oculum_ponere - oculum post corpus 'sequens' ponere
 *
 * Scopus: (x, y + altitudo * MUNDUS_OCULI_SCOPUS, z) corporis. Oculus
 * in scopus - axis * distantia stat, nisi impeditur: linea a scopo
 * retro gradibus probatur, et punctum impeditum est quod minus quam
 * MUNDUS_OCULI_SUPRA_SOLUM supra superficiem cellae suae iacet
 * (mundus_solum_summum: solum, aqua, solidum; extra locum nihil
 * impedit). Oculus in puncto libero ultimo ante impedimentum primum
 * sistit (mundus_oculi_distantia_libera: locus impedimenti per
 * bisectionem quaeritur, ne oculus gradatim saliat). Si id propius
 * quam MUNDUS_OCULI_DISTANTIA_MINIMA est, oculus ad distantiam
 * minimam manet et SUPRA superficiem tollitur; inclinatio tunc ad
 * scopum denuo dirigitur (ad MAXIMAM coacta). Si inde corpus non
 * videtur (domus, rupes alta interposita), oculus non tollitur sed
 * super corpus scandit (mundus_oculi_elatio). Lamina (tegmen) lineam
 * quoque impedit.
 *
 * NATANTIS scopus ad MUNDUS_OCULI_SUPRA_AQUAM supra aquam tollitur,
 * si humilior est: continue dum pedes a MUNDUS_VADO ad
 * MUNDUS_NATANDI_PROFUNDUM descendunt. In solo et in vado nihil
 * mutatur.
 *
 * SURSUM: infra MUNDUS_OCULI_INCLINATIO_INFIMAM locus idem ac ad IMAM
 * est, et visus solus attollitur: scopus per imum picturae exit.
 * Visus continuus est et ad -MAXIMAM semper pervenit, etiam ubi
 * clivus oculum sustulit et deorsum direxit.
 *
 * SCANDENTIS (corpus.scandit) linea ab aere primo intra
 * MUNDUS_OCULI_SCANDENTIS incipit: aliter saxum prominens oculum in
 * corpus ipsum traheret.
 *
 * UMERUS: scopus tantum ad dextram oculi transfertur quantum liberum
 * est; 0 (ordinarium): in corpore ipso.
 *
 * @altitudo: altitudo corporis (MundusForma.altitudo)
 * @oculus:   scribitur: locus, gyrus, inclinatio, campus, prope
 *            MUNDUS_OCULI_PROPE, illuminatus, lux mundi visus fixi
 *
 * Redde: FALSUM (nihil scribitur) si argumenta NIHIL, sequens extra
 * fines, aut distantia non positiva
 */
b32
mundus_oculum_ponere (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs,
                 StatuaOculus* oculus);

/*
 * mundus_oculi_distantia_libera - quam longe a scopo oculus liber est
 *
 * Linea eadem ac mundus_oculum_ponere: a scopo retro gradibus
 * MUNDUS_OCULI_GRADUS probatur ad impedimentum primum, deinde locus
 * eius MUNDUS_OCULI_BISECTIONES bisectionibus quaeritur. Fructus est
 * punctum LIBERUM (numquam impeditum), in [0, situs->distantia].
 *
 * Redde: 0 si argumenta NIHIL, sequens extra fines aut distantia non
 * positiva; situs->distantia si nihil impedit
 */
f32
mundus_oculi_distantia_libera (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs);

/*
 * mundus_oculi_distantiam_lenire - distantia oculi per tempus lenita
 *
 * Impedimentum oculum STATIM intro trahit (numquam in mole stat);
 * sublato impedimento oculus LENITER foras redit, constante
 * MUNDUS_OCULI_REDITUS. Vocans 'praesens' inter quadra servat et
 * fructum ut situs->distantia in mundus_oculum_ponere tradit.
 *
 * @praesens: distantia quadri prioris
 * @libera:   mundus_oculi_distantia_libera ad distantiam PLENAM
 * @secundae: tempus ab ultimo quadro; non positivum: nihil redit
 *
 * Redde: libera si libera <= praesens; aliter inter praesens et
 * libera
 */
f32
mundus_oculi_distantiam_lenire (
    f32 praesens,
    f32 libera,
    f32 secundae);

/*
 * mundus_oculi_elatio - quot gradus oculus super corpus scandere debet
 *
 * 0 si a tergo saltem MUNDUS_OCULI_DISTANTIA_MINIMA libera est, aut si
 * oculus supra impedimentum humile sublatus corpus videt. Aliter
 * elatio minima cum qua tantum liberum est; si nulla sufficit, ea quae
 * maximum dat. @situs: distantia PLENA; elatio eius neglegitur
 */
f32
mundus_oculi_elatio (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs);

/* elatio per tempus lenita: ascensus celer, descensus lentus */
f32
mundus_oculi_elationem_lenire (
    f32 praesens,
    f32 petita,
    f32 secundae);

/*
 * OCULUS VICORUM - inter domus altas. Oculus nec propius nec
 * praeruptius fines infra datos it; ubi linea libera deest, ultra
 * domum aut super tectum eius stat (semper in aere libero), et quod
 * interponitur pictor EXCIDIT (mundus_oculi_vici_tegitur). Locus eius
 * in mundo servatur et celeritate finita movetur: tectum supra scandit,
 * murum numquam intrat.
 */
/* ARCUS: via oculi circum personam (gyrus, altitudo in gradibus,
 * distantia a scopo), cum via recta clausa est: supra tecta, circum,
 * deorsum. Loci omnes ad personam relativi: cum ea moventur */
#define MUNDUS_OCULI_ARCUS_PUNCTA      IV
#define MUNDUS_OCULI_ARCUS_VERSIO      200.0f  /* gradus per s */

nomen structura {
    b32 valet;
    s32 segmentum;
    f32 pars;                                  /* segmenti emensa */
    f32 gyri[MUNDUS_OCULI_ARCUS_PUNCTA];       /* non reducti */
    f32 anguli[MUNDUS_OCULI_ARCUS_PUNCTA];
    f32 distantiae[MUNDUS_OCULI_ARCUS_PUNCTA];
} MundusOculiArcus;

#define MUNDUS_OCULI_VICI_MINIMA       4.0f
#define MUNDUS_OCULI_VICI_MAXIMA       11.0f
#define MUNDUS_OCULI_VICI_INCLINATIO   46.0f
#define MUNDUS_OCULI_VICI_CELERITAS    21.0f   /* unitates per s */
#define MUNDUS_OCULI_VICI_SEQUELA      0.14f   /* secundae */

/* electio prior: inclinatio addita et distantia manent nisi alia satis
 * melior est (ne oculus inter duas pares titubet) */
nomen structura {
    f32 elatio;
    f32 distantia;
    b32 valet;
} MundusOculiElectio;

/*
 * mundus_oculi_vici_petere - ubi oculus stare debeat
 *
 * @situs: distantia PLENA; elatio neglegitur
 * @electio: prior; nova scribitur
 * @petitus: locus in mundo, liber
 * Redde: FALSUM si argumenta mala; VERUM etiam cum nullus locus intra
 * fines liber est (tunc ut mundus_oculum_ponere)
 */
b32
mundus_oculi_vici_petere (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs,
           MundusOculiElectio* electio,
           StereometriaVector* petitus);

/* locum 'oculus' (liberum) versus 'petitum' per viam <= 'via' movere:
 * per aerem liberum, super tecta; numquam in molem */
vacuum
mundus_oculi_vici_movere (
    constans MundusSolum* solum,
      StereometriaVector* oculus,
      StereometriaVector  petitus,
                     f32  via);

/* gyrus quo oculus a tergo maxime liber est (secundum viam); inter
 * pares propior ad situs->gyrum. Post ianuam exitam */
f32
mundus_oculi_gyrus_liber (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs);

/* gyrus proximus ad situs->gyrum unde locus intra fines adest (murus
 * altus a tergo); situs->gyrus ipse si nullus */
f32
mundus_oculi_vici_gyrus (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs);

/* quota pars schirmae (0 .. 1) pariete IUXTA oculum tegatur */
f32
mundus_oculi_vici_parietes (
     constans MundusSolum* solum,
    constans StatuaOculus* oculus);

/* ut mundus_oculi_vici_gyrus, sed et parietes iuxta oculum vitat */
f32
mundus_oculi_vici_gyrus_patens (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs);

/* via recta ab @a ad @b patet (et @a et @b) */
b32
mundus_oculi_vici_patet (
    constans MundusSolum* solum,
      StereometriaVector  a,
      StereometriaVector  b);

/*
 * mundus_oculi_arcum_struere - via circum personam a loco @locus ad
 * @petitus, brevissima earum quae patent; loci unde persona videtur
 * praeferuntur
 *
 * Redde: FALSUM si nulla patet (@arcus tum non valet)
 */
b32
mundus_oculi_arcum_struere (
        constans Mundus* mundus,
                    i32  sequens,
                    f32  altitudo,
     StereometriaVector  locus,
     StereometriaVector  petitus,
       MundusOculiArcus* arcus);

/* per arcum 'secundae' progredi. In fine arcus->valet cadit.
 *
 * Redde: FALSUM si locus proximus impeditus est (@locus manet) */
b32
mundus_oculi_arcum_sequi (
        constans Mundus* mundus,
                    i32  sequens,
                    f32  altitudo,
                    f32  secundae,
       MundusOculiArcus* arcus,
     StereometriaVector* locus);

/* quanta pars lineae (0 .. 1) inter oculum et corpus in mole currit;
 * lamina transita saltem 0.02 dat; 0: nihil interponitur */
f32
mundus_oculi_vici_tegitur (
     constans MundusSolum* solum,
       StereometriaVector  oculus,
    constans MundusCorpus* corpus,
                      f32  altitudo);

/* oculus in loco dato ad corpus directus */
b32
mundus_oculum_vici_ponere (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs,
           StereometriaVector  locus,
                 StatuaOculus* oculus);

/*
 * mundus_oculum_in_punctum - oculum ad punctum datum dirigere, sine
 * corpore et sine impedimentis (visus altus: tormentum dirigens)
 *
 * Oculus in scopus - axis * distantia stat; inclinatio ad
 * +- MUNDUS_OCULI_INCLINATIO_MAXIMAM cogitur. Cetera ut
 * mundus_oculum_ponere.
 *
 * Redde: FALSUM (nihil scribitur) si argumenta NIHIL aut distantia
 * non positiva
 */
b32
mundus_oculum_in_punctum (
           StereometriaVector  scopus,
    constans MundusOculiSitus* situs,
                 StatuaOculus* oculus);

#endif /* MUNDUS_OCULI_SITUS_H */
