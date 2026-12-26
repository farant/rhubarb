/* mundus_latus.h - latus mundi: persona per locum ambulat, in latere
 * vici (project-specs/mundus-spec.md IV.8)
 *
 * PICTURA latus implet sub ordine capitis: pars loci desuper oblique
 * visa (visus fixus, mundus_pictura.h), persona in medio. CAPUT:
 * sagittae et numerus (prior 2/5 proxima) et titulus personae.
 *
 * LOCUS et PERSONAE ex volumine (statuae_repositorium.h): locus est
 * inscriptio prima generis LOCUS; personae sunt inscriptiones generis
 * STATUA, ordine additionis. Latus volumen_seq_ultimum semel per
 * secundam inspicit. Persona initio: titulus status; aliter prima
 * cuius titulus "mushroom" continet; aliter prima. Locus initii:
 * cella gressibilis medio loci proxima (mundus_solum_initium).
 *
 * HUMUS: dithering Atkinson (ordinarium) aut exemplaria; 'g' aut
 * globulus in fine capitis commutat. Regiones humi servatae tunc
 * abiciuntur et modo novo denuo fiunt cum visus eas attingit; persona
 * ubi stat manet.
 *
 * CLAVES: W A S D tentae ambulant, ad SCHIRMUM relatae (W sursum in
 * pictura); duae simul oblique; contrariae se tollunt. [ ] persona
 * prior / proxima (persona nova ubi vetus stabat stat). Claves tentae
 * purgantur cum latus focum amittit (mundus_latus_focus_amissus;
 * VicusFacies.focus_amissus) - liberatio clavis tunc fortasse numquam
 * venit.
 *
 * TEMPUS ex horologio (porta): mundus tempore vero promovetur, gradus
 * ad 0.1 s coactus. Pulsus: XXXIII ms dum clavis tenetur aut persona
 * movetur; LXVI ms dum persona stat et cyclum quietis ("idle")
 * habet - cyclus ille tunc currit; aliter M ms (inspectio voluminis
 * sola).
 *
 * VISUS LIBER (experimentum, mundus_oculus.h): 'v' inter visum fixum
 * et oculum post personam commutat (status 'visus'). Oculo libero
 * quadrum TOTUM quoque pulsu pingitur, Atkinson semel; humus servata
 * non adhibetur. Pictura latior quam MUNDUS_LATUS_OCULI_LATITUDO
 * minor pingitur et pixelis integris augetur. Sagittae tentae (aut
 * mundus_latus_oculum_vertere: baculus dexter) oculum vertunt:
 * sinistra et dextra circum personam, sursum et deorsum
 * inclinationem (intra fines). W A S D tunc ad OCULUM referuntur (W
 * ab oculo abit). Gyrus et inclinatio oculi kinetica sunt; initio
 * gyrus visus fixi. Signum ostii per oculum proicitur; ostium post
 * oculum: signum in medio imo picturae.
 *
 * OSTIA (project-specs/ostium-spec.md): ostia loci ex volumine
 * leguntur (mundus_ostia.h) cum indicibus - quotiens seq voluminis
 * mutatur, etiam si locus ipse idem manet. Ostium PROPINQUUM est
 * cuius punctum a centro personae non plus radio suo distat (in
 * plano x z); ex pluribus proximum, ex paribus prius in indice.
 * Kineticum: quoque pulsu post gradum mundi computatur.
 *
 * SIGNUM: dum ostium propinquum est, "[E]" in capsa parva pingitur
 * (fundus thematis, limbus et litterae coloris textus), medio
 * horizontali supra punctum ostii: punctum in altitudine soli sui
 * (si ibi solum gressibile non est - ostium in pariete - in
 * altitudine personae) plus MUNDUS_LATUS_SIGNI_ALTITUDO, visu mundi
 * proiectum; capsa ima in puncto proiecto stat. In mundo fixum manet
 * dum persona movetur. Capsa quae extra picturam caderet ad marginem
 * picturae cogitur: ostium propinquum signum SEMPER visibile habet.
 * Area ictus "ostium" capsam tegit.
 *
 * Signum nullum: locus aut persona deest, ostia nulla, nullum
 * propinquum.
 *
 * INTRARE: E dum ostium propinquum est, aut ictus sinister in
 * signo: latus scaenam ostii ostendit. Scribuntur 'prospectus'
 * (titulus scaenae ostii), 'tactum' (vacuum), 'ostium' (punctum et
 * radius ostii). Claves tentae purgantur. E sine ostio propinquo:
 * nihil.
 *
 * INTUS (status 'prospectus' non vacuus): latus est scaena hospitis
 * (scaena_latus.h HOSPES) - caput, pictura, descriptio, res, mus,
 * j k Enter. W A S D, 'g', [ ] et sagittae nihil agunt; mundus non
 * promovetur; signum non pingitur. Titulus loci: titulus prospectus.
 * Locus iterum conditus dum intus: latus intus manet.
 *
 * SCAENA QUAE OSTENDI NON POTEST (deest, remota dum intus, massa
 * recusata): nuntius scaenae cum monito "E: go back". E aut ictus
 * sinister ubivis in latere exit.
 *
 * EXIRE: exitus "mundus" scaenae (aut E ut supra). 'prospectus',
 * 'tactum', 'ostium' vacantur; persona in cella gressibili puncto
 * 'ostium' proxima stat, intra radium eius; si nulla talis (locus
 * mutatus) aut 'ostium' legi non potest, in loco initii. Persona
 * quiescit: clavis ante introitum tenta post exitum non ambulat.
 *
 * RESTITUTIO: latus montatum cum 'prospectus' non vacuo intus
 * incipit; exitus ut supra.
 *
 * NUNTII loco picturae: locus nullus in volumine; locus quem lector
 * recusat; locus sine cella gressibili; personae nullae; persona
 * recusata (sagittae tamen valent).
 *
 * STATUS in ramo (manifestum apps/mundus/organum.stml, persistens):
 *   persona     titulus personae quae ambulat
 *   humus       dithering humi
 *   visus       "oculus" = oculus liber; aliter visus fixus
 *   prospectus  scaena ostensa; vacuum = foris (in mundo)
 *   tactum      ut in scaena_latus.h
 *   ostium      "x z radius" in millesimis: ostium per quod
 *               intratum est
 * Locus personae in mundo, claves tentae et quadrum
 * KINETICA sunt: in montatione, numquam in statu (latus clausum et
 * iterum apertum ab initio incipit).
 */
#ifndef MUNDUS_LATUS_H
#define MUNDUS_LATUS_H

/* <aedilis corpus="lib/mundus_latus.c"/> */

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "internamentum.h"
#include "insula.h"
#include "actio.h"
#include "figura.h"
#include "dispensator.h"
#include "fasti.h"
#include "imago_typus.h"
#include "volumen.h"
#include "organum_montatio.h"
#include "statua.h"
#include "mundus_solum.h"
#include "mundus.h"
#include "mundus_pictura.h"
#include "mundus_ostia.h"
#include "mundus_oculus.h"
#include "tormentum.h"
#include "scaena_latus.h"

/* solum procul: altitudo in (x, z) et licetne ibi descendere */
nomen b32 (*MundusLatusSolumProcul) (
    vacuum* ctx,
       f32  x,
       f32  z,
       f32* y);

/* pulsus (ms): dum movetur aut transitus inter cyclos restat; dum
 * stat et cyclum quietis habet; inspectio voluminis */
#define MUNDUS_LATUS_MORA_MOTUS        XXXIII
#define MUNDUS_LATUS_MORA_QUIETIS      LXVI
#define MUNDUS_LATUS_MORA_INSPECTIONIS M

/* oculus liber: gradus per secundam dum vertitur; fines
 * inclinationis; latitudo maxima quadri picti */
#define MUNDUS_LATUS_OCULI_CELERITAS        120.0f
/* tormentum dirigens: celeritas metae (unitates per s), oculus altus
 * (inclinatio deorsum; distantia a medio = basis + pars itineris),
 * radius signi metae */
#define MUNDUS_LATUS_TORMENTI_CELERITAS           40.0f
#define MUNDUS_LATUS_TORMENTI_INCLINATIO          52.0f
#define MUNDUS_LATUS_TORMENTI_DISTANTIA           30.0f
#define MUNDUS_LATUS_TORMENTI_DISTANTIA_PER_ITER  0.9f
#define MUNDUS_LATUS_TORMENTI_SIGNI_RADIUS        3.0f
/* altitudo arcus: pars eius quae mensuram visus dat, et pars ad quam
 * scopus oculi tollitur */
#define MUNDUS_LATUS_TORMENTI_ALTITUDINIS_PARS    1.5f
#define MUNDUS_LATUS_TORMENTI_SCOPI_PARS          0.35f
/* colores linearum ut pixela tabulae (a << 24 | b << 16 | g << 8 |
 * r): limbus obscurus sub linea, iactus validus, iactus vetitus */
#define MUNDUS_LATUS_TORMENTI_COLOR_LIMBI   0xFF201818u
#define MUNDUS_LATUS_TORMENTI_COLOR_VALIDI  0xFF78F0FFu
#define MUNDUS_LATUS_TORMENTI_COLOR_VETITI  0xFF3C46F0u
#define MUNDUS_LATUS_OCULI_CELERITAS_INCLINATIONIS 60.0f
#define MUNDUS_LATUS_OCULI_INCLINATIO_MINIMA (-5.0f)
#define MUNDUS_LATUS_OCULI_INCLINATIO_MAXIMA 60.0f
#define MUNDUS_LATUS_OCULI_LATITUDO         640

#define MUNDUS_LATUS_SIGNUM           "[E]"
/* altitudo signi supra solum ostii (persona II alta est) */
#define MUNDUS_LATUS_SIGNI_ALTITUDO   2.5f
/* limbus capsae circa litteras (pixela) */
#define MUNDUS_LATUS_SIGNI_LIMBUS     III
/* sub nuntio scaenae quae ostendi non potest */
#define MUNDUS_LATUS_MONITUM          "E: go back"

/* claves ambulandi: index in MundusLatusMontatio.tentae */
#define MUNDUS_LATUS_SURSUM    ZEPHYRUM   /* w */
#define MUNDUS_LATUS_SINISTRUM I          /* a */
#define MUNDUS_LATUS_DEORSUM   II         /* s */
#define MUNDUS_LATUS_DEXTRUM   III        /* d */

/* horologium (ms); probationes fictum dant */
nomen structura {
       s64  (*nunc)(vacuum* ctx);
    vacuum* ctx;
} MundusLatusPorta;

nomen structura {
             InsulaRamus  ramus;
          ActioRegistrum* actiones;
         FiguraRegistrum* figurae;
                 Piscina* piscina;
     InternamentumChorda* intern;
                 Volumen* volumen;      /* NIHIL = nihil ostenditur */
        MundusLatusPorta  porta;
                     i32  latitudo;     /* superficies montationis */
                     i32  altitudo;
                     b32  activi[XVI];  /* colores palettae */
    /* indices (relecti cum seq voluminis mutatur) */
                 Piscina* piscina_indicis;
                     Xar* personae;     /* de StatuaeInscriptio */
                     Xar* loci;         /* de StatuaeInscriptio */
                     Xar* ostia;        /* de MundusOstium; in
                                         * piscina_indicis; NIHIL =
                                         * nulla */
                     s32 ostium_propinquum;  /* index in ostia; -1 =
                                               * nullum (kineticum) */
                     s64 seq_visum;
                     s64 inspectio_ms;
                     b32 inspectum;
    /* locus lectus (statua, tabula gressus) */
                 Piscina* piscina_loci;
                  Statua* locus;        /* NIHIL: nullus aut
                                         * recusatus */
             MundusSolum* solum;
    /* locus a vocante datus (mundus_latus_locum_dare): locus
     * voluminis non legitur */
                     b32 locus_datus;
    /* pictor_superior vocantis
     * (mundus_latus_pictorem_superiorem_ponere) */
    vacuum (*pictor_superior)(vacuum*, vacuum*, s32, s32, s32, s32);
                  vacuum* pictoris_superioris_ctx;
    /* humus loci cum regionibus suis, in piscina propria (modus
     * mutatus: piscina vacatur, humus nova) */
                 Piscina* piscina_humi;
             MundusHumus* humus;        /* NIHIL dum locus nullus */
         MundusHumiModus  humi_modus;   /* modus humi factae */
                  chorda  sigillum_loci;
                  chorda  causa_loci;   /* recusatio aut "nowhere to
                                         * walk"; vacua si bonus */
    /* persona lecta */
                 Piscina* piscina_personae;
                  Statua* persona;      /* NIHIL: nulla aut recusata */
                  chorda  sigillum_personae;
                  chorda  causa_personae;
             MundusForma  forma;
    /* mundus (kineticus) */
                  Mundus mundus;
            MundusCorpus corpus;
                     b32 positum;      /* corpus in loco stat */
                     b32 tentae[IV];   /* claves ambulandi tentae */
                     f32 manus_dextrorsum;  /* intentum datum */
                     f32 manus_sursum;      /* (moderamen) */
                     b32 cursus_manus;  /* cursus a vocante datus */
                     b32 cursus_clavis; /* Shift cum clave ambulandi */
                     b32 saltus_manus;  /* bulla saltus tenta */
                     b32 saltus_clavis; /* Spatium tentum */
                     s64 hora_visa;    /* horologium pulsus ultimi */
                     s64 hora_gradus;  /* horologium gradus mundi
                                         * ultimi */
     constans character* signum;       /* MUNDUS_LATUS_SIGNUM */
    /* oculus liber (kineticus) */
        MundusOculiLocus* oculi_locus;  /* in piscina_loci; NIHIL =
                                         * visus fixus solus */
                     f32 oculi_gyrus;
                     f32 oculi_inclinatio;
                     f32 oculi_distantia;   /* lenita: impedimentum
                                             * statim intro trahit,
                                             * leniter foras redit */
                     b32 versae[IV];   /* sagittae tentae (index ut
                                         * claves ambulandi) */
                     f32 versio_dextrorsum;  /* a vocante data */
                     f32 versio_sursum;
            StatuaOculus oculus;       /* quadri ultimi */
                     b32 oculus_valet;
                     i32 oculi_divisor;  /* quadri ultimi */
    /* pictor machinae (mundus_latus_machinam_ponere) */
                     b32 machina;
                     b32 machinae_valet;     /* quadrum ultimum
                                              * machinae est */
            StatuaLocata* machinae_locatae;  /* in piscina_quadri */
                     i32  machinae_locatarum;
                   Fines  machinae_pictura;   /* pictionis ultimae */
                     i32  generatio_statuarum;
    /* quadrum ultimum et clavis eius */
                 Piscina* piscina_quadri;
                   Imago  quadrum;      /* pixela NIHIL = nullum */
                  chorda  quadri_titulus;  /* "mundus:<id rami>" */
               character  quadri_clavis[CCXL];
    /* tormentum (tormentum.h): meta dirigitur, arcus pingitur */
                 Tormentum  tormentum;
    MundusLatusSolumProcul  solum_procul;   /* NIHIL = solum loci */
                    vacuum* solum_procul_ctx;
    /* scaena hospitata (ostium-spec 12) */
     ScaenaLatusMontatio scaena;       /* valet dum scaena_montata */
                     b32 scaena_montata;
                  chorda scaenae_titulus;  /* "mundus-scaena:<id
                                             * rami>" */
} MundusLatusMontatio;

/*
 * mundus_latus_montare - latus parare
 *
 * @volumen: NIHIL licet (nuntius "no place")
 * @id:      id rami; NIHIL = radix repositorii
 * @porta:   horologium; NIHIL = horologium nullum (tempus 0)
 *
 * Redde: FALSUM si argumenta NIHIL, manifestum deest aut memoria
 * deficit
 */
b32
mundus_latus_montare (
              MundusLatusMontatio* m,
                          Piscina* piscina,
              InternamentumChorda* intern,
                          Volumen* volumen,
               InsulaRepositorium* repo,
               constans character* id,
        constans MundusLatusPorta* porta,
                              i32  latitudo,
                              i32  altitudo,
                  StatusSystemata* systemata);

/* piscinas proprias lateris destruere */
vacuum
mundus_latus_dimittere (
    MundusLatusMontatio* m);

Componens*
mundus_latus_componere (
     InsulaRepositorium* repo,
         constans Motus* motus,
                Piscina* piscina,
    InternamentumChorda* intern,
                 vacuum* ctx);

/* pulsus: volumen inspicit, mundum promovet, quadrum reficit. VERUM
 * si quid mutatum */
b32
mundus_latus_pulsare (
    vacuum* ctx);

/* mora usque ad pulsum proximum necessarium (ms); -1 = nullus */
Mora
mundus_latus_mora (
    vacuum* ctx);

constans Imago*
mundus_latus_imago_fons (
    chorda  provenientia,
    vacuum* ctx);

/* titulus loci humanus: titulus personae */
chorda
mundus_latus_titulus (
     vacuum* ctx,
    Piscina* piscina);

/*
 * mundus_latus_signum - ubi signum ostii propinqui pingitur
 *
 * @fines: capsa in spatio radicis lateris
 *
 * Redde: FALSUM (fines non scripti) si nullum ostium propinquum est
 * aut quadrum deest
 */
b32
mundus_latus_signum (
    constans MundusLatusMontatio* m,
                           Fines* fines);

/* VERUM si latus scaenam ostendit (status 'prospectus' non vacuus) */
b32
mundus_latus_intus (
    constans MundusLatusMontatio* m);

/*
 * mundus_latus_intentum_ponere - directio schirmi ab hospite data
 * (baculus moderaminis); valet usque ad proximam. Clavis ambulandi
 * tenta eam vincit; celeritas longitudinem non sequitur (mundus.h).
 * Intus (in scaena) nihil agit.
 *
 * @dextrorsum, @sursum: ZEPHYRUM ambo = persona sistit
 */
/*
 * mundus_latus_cursum_ponere - cursus (impetus, mundus.h) ab hospite
 * datus (trahens moderaminis); valet usque ad proximum. Cursus solus,
 * sine directione, personam recta secundum faciem agit. In claviario
 * Shift cum clave ambulandi idem facit. Intus nihil agit.
 */
vacuum
mundus_latus_cursum_ponere (
    MundusLatusMontatio* m,
                    b32  cursus);

/*
 * mundus_latus_salire - saltum petere (mundus.h: in solo saltus, in
 * aere saltus alter). In claviario Spatium idem facit.
 *
 * Redde: FALSUM (nihil petitum) si m NIHIL, latus intus est, persona
 * non posita, aut ostium propinquum est (signum ostii ostenditur:
 * vocans tunc agat, non saliat)
 */
b32
mundus_latus_salire (
    MundusLatusMontatio* m);

/*
 * mundus_latus_prosilire - persona quae murum tenet sursum prosilit
 * (mundus.h, SCANSIO). In claviario X idem facit.
 *
 * Redde: FALSUM (nihil petitum) si m NIHIL, latus intus est, persona
 * non posita, aut murum non tenet
 */
b32
mundus_latus_prosilire (
    MundusLatusMontatio* m);

/*
 * TORMENTUM (tormentum.h) - persona metam procul eligit.
 Dum metam
 * dirigit: persona stat, intentum (claves ambulandi aut manus) METAM
 * movet secundum oculum, oculus altus super medium inter personam et
 * metam stat (gyrus eius verti potest), et in pictura arcus et signum
 * metae pinguntur (color erroris ubi descendere non licet aut meta
 * attingi non potest). mundus_latus_icere tunc DESINIT, non icit;
 * mundus_latus_salire metam CONFIRMAT (si iactus valet): numeratio
 * trium secundarum currit, numerus magnus (III, II, I) in pictura,
 * meta fixa; icere adhuc desinit. Deinde persona per arcum fertur
 * (mundus_corpus_ferre: ascendens cyclus ictus qui in fine manet,
 * descendens cyclus cadendi; facies secundum iter), oculus post eam.
 * Ascendens non abrumpitur; DESCENDENS mundus_latus_icere exit: ictus
 * aeris inde fit (si paratus est) et refectio incipit. In meta
 * dimittitur et more solito descendit aut natat. Post adventum
 * tormentum 5.33 secundas reficitur: virga sub signis ictus
 * impletur. In claviario C incipit et desinit, Spatium confirmat. Solum oculo libero.

 *
 * mundus_latus_tormentum_incipere - Redde: FALSUM si m NIHIL, latus
 * intus, persona non posita, visus non liber, persona non in solo
 * stans aut ambulans, aut tormentum non paratum
 */
b32
mundus_latus_tormentum_incipere (
    MundusLatusMontatio* m);

/* Redde: FALSUM si tormentum nec dirigit nec numerat */
b32
mundus_latus_tormentum_desinere (
    MundusLatusMontatio* m);

/*
 * mundus_latus_focus - punctum in solo circa quod mundus nunc
 * SPECTATUR: locus personae; dum tormentum dirigit, numerat aut
 * persona volat, medium inter originem et metam (oculus altus totum
 * iactum videt). Hospes qui solum per partes struit eas circa hoc
 * punctum struat. Redde: FALSUM si persona posita non est
 */
b32
mundus_latus_focus (
    constans MundusLatusMontatio* m,
                             f32* x,
                             f32* z);

/* tormentum metam nunc dirigit? */
b32
mundus_latus_tormentum_dirigit (
    constans MundusLatusMontatio* m);

/*
 * mundus_latus_solum_procul_ponere - quis de solo PROCUL respondeat
 *
 * Meta tormenti extra tabulam gressus loci iacere potest (solum sine
 * fine). Functio altitudinem soli in (x, z) scribit et reddit licetne
 * ibi descendere. NIHIL (ordinarium): tabula gressus loci - gressibile
 * aut aqua natabilis licet, cetera non.
 */
vacuum
mundus_latus_solum_procul_ponere (
       MundusLatusMontatio* m,
    MundusLatusSolumProcul  functio,
                    vacuum* ctx);

/*
 * mundus_latus_icere - ictum petere (mundus.h: impetus brevis
 * secundum faciem, ex copia quinque quae reficitur). In claviario F
 * idem facit. Copia in pictura monstratur: quinque signa in angulo
 * sinistro superiore (plenum = paratus, vacuum = consumptus, crescens
 * = refectio).
 *
 * Redde: FALSUM (nihil petitum) si m NIHIL, latus intus est aut
 * persona non posita
 */
b32
mundus_latus_icere (
    MundusLatusMontatio* m);

/*
 * mundus_latus_saltum_tenere - bulla saltus ab hospite tenetur?
 * Valet usque ad proximum. Dum nec haec nec Spatium tenetur, saltus
 * brevis est (mundus.h: altitudo ex bulla tenta).
 */
vacuum
mundus_latus_saltum_tenere (
    MundusLatusMontatio* m,
                    b32  tenetur);

vacuum
mundus_latus_intentum_ponere (
    MundusLatusMontatio* m,
                    f32  dextrorsum,
                    f32  sursum);

/* VERUM si latus oculo libero pingit (status 'visus' = "oculus" et
 * locus paratus) */
b32
mundus_latus_visus_liber (
    constans MundusLatusMontatio* m);

/*
 * mundus_latus_oculum_vertere - oculum liberum vertere iubere
 * (baculus dexter); valet usque ad proximam. Sagitta tenta eam
 * vincit. Visu fixo aut intus nihil agit.
 *
 * @dextrorsum: -1 .. 1; positivum oculum dextrorsum vertit
 * @sursum:     -1 .. 1; positivum oculum sursum (inclinatio minuitur)
 */
vacuum
mundus_latus_oculum_vertere (
    MundusLatusMontatio* m,
                    f32  dextrorsum,
                    f32  sursum);

/*
 * PICTOR MACHINAE (project-specs/pictura-gpu-spec.md, gradus III).
 * Latus machinam graphicam non novit: vocans eam tenet. Cum machina
 * posita est ET visus liber est (nec intus), latus picturam mundi
 * ipsum NON pingit: locum picturae in tabula PERLUCIDUM relinquit
 * (alpha ZEPHYRUM) et scaenam extractam praebet - locatas, oculum,
 * rectangulum. Vocans eam sub tabula pingit (statua_pictrix) et
 * tabulam cum mixtione superponit; caput et signum ostii in tabula
 * manent. Visu fixo et intus nihil mutatur.
 *
 * Pictura machinae coloribus plenis est: non in palettam redigitur.
 */
nomen structura {
    constans StatuaLocata* locatae;   /* [0] locus, deinde persona */
                      i32  numerus;
             StatuaOculus  oculus;
                    Fines  pictura;   /* in spatio parentis lateris
                                       * (in ambulatore: tabula) */
                      i32 fundus;    /* pixelum sub mundo (thema) */
                      i32 generatio; /* crescit cum locus aut persona
                                       * denuo legitur: statuae priores
                                       * tunc mortuae sunt et vocans
                                       * eas dimittat */
} MundusLatusScaenaMachinae;

/* PICTOR SUPERIOR: vocans res suas (tabellam) SUPER picturam mundi
 * pingit, post signa lateris. @mandata: Mandata* quadri (mandatum.h);
 * (x, y, latitudo, altitudo): area picturae. NIHIL: nullus. Solum
 * foris et cum persona posita vocatur. */
nomen vacuum (*MundusLatusPictorSuperior) (
    vacuum* ctx,
    vacuum* mandata,
       s32  x,
       s32  y,
       s32  latitudo,
       s32  altitudo);

vacuum
mundus_latus_pictorem_superiorem_ponere (
          MundusLatusMontatio* m,
    MundusLatusPictorSuperior  pictor_superior,
                       vacuum* ctx);

vacuum
mundus_latus_machinam_ponere (
    MundusLatusMontatio* m,
                    b32  machina);

/* Scaena quadri ultimi. Valet usque ad pulsum proximum lateris.
 *
 * Redde: FALSUM (exitus non scribitur) si quadrum ultimum machinae
 * non est: machina non posita, visus fixus, intus, aut nihil
 * ostendendum */
b32
mundus_latus_scaena_machinae (
    constans MundusLatusMontatio* m,
       MundusLatusScaenaMachinae* exitus);

/*
 * mundus_latus_locum_dare - locum A VOCANTE accipere, non ex volumine
 * (solum sine fine: terrenum_tesserae.h). Ex hoc vocatu latus locum
 * voluminis non legit; personae ex volumine ut semper.
 *
 * @locus: statua finita; vivat dum latus vivit. Vacua esse potest
 *         (vocans solum ipse pingit: scaena machinae locatas[0]
 *         statuam hanc dat, quae nihil pingit).
 * @solum: tabula gressus; vivat dum latus vivit. Vocans eam IN LOCO
 *         inter pulsus rescribere potest (fenestra mota): corpus
 *         locum suum in mundo tenet.
 * @x, @z: ubi persona stet; si ibi stare non potest, in cella
 *         gressibili medio tabulae proxima
 *
 * Visus fixus et pictor programmatus statuam DATAM solam vident.
 *
 * Redde: FALSUM si argumenta NIHIL aut persona nusquam stare potest
 * (latus tunc sine loco manet)
 */
/* locum a vocante datum tollere: latus ad locum VOLUMINIS redit
 * (pulsu proximo legitur; persona in initio eius). Sine loco dato:
 * nihil */
vacuum
mundus_latus_locum_reddere (
    MundusLatusMontatio* m);

b32
mundus_latus_locum_dare (
    MundusLatusMontatio* m,
                 Statua* locus,
            MundusSolum* solum,
                    f32  x,
                    f32  z);

/*
 * mundus_latus_signum_ponere - quid ad ostium pingatur et quid scaena
 * moneat quae ostendi non potest, cum manus lusoris alia est
 * ("[A]", "A: go back"). Litterae diutius vivant quam montatio.
 */
vacuum
mundus_latus_signum_ponere (
    MundusLatusMontatio* m,
     constans character* signum,
     constans character* monitum);

/* latus focum amisit: intentum et claves purgantur, persona sistit */
vacuum
mundus_latus_focus_amissus (
    vacuum* ctx);

#endif /* MUNDUS_LATUS_H */
