/* ambulator_cursus.h - CURSUS: status ludi ambulatoris
 *
 * (project-specs/ambulator-divisio.md) Structura una quam omnes partes
 * ludi (ambulator_nexus_*) legunt, constantes eius, et pauca munia
 * communia. Pars nova statum suum structura PROPRIA declarat et hic
 * membro uno addit.
 *
 * Ordo vocationum et ansa ludi in tools/ambulator.c manent.
 */
#ifndef AMBULATOR_CURSUS_H
#define AMBULATOR_CURSUS_H

/* <aedilis corpus="lib/ambulator_cursus.c"/> */

#include "latina.h"
#include "ambulator.h"
#include "ambulator_aliger.h"
#include "ambulator_antra.h"
#include "ambulator_artes.h"
#include "ambulator_aves.h"
#include "ambulator_campana.h"
#include "ambulator_castella.h"
#include "ambulator_castra.h"
#include "ambulator_charta.h"
#include "ambulator_circuli.h"
#include "ambulator_conclave.h"
#include "ambulator_constitutio.h"
#include "ambulator_corvi.h"
#include "ambulator_defectus.h"
#include "ambulator_electio.h"
#include "ambulator_electio_scaena.h"
#include "ambulator_fumaria.h"
#include "ambulator_graniti.h"
#include "ambulator_hypogeum.h"
#include "ambulator_lampyrides.h"
#include "ambulator_lapides.h"
#include "ambulator_lumina.h"
#include "ambulator_mundi.h"
#include "ambulator_nexus_oves.h"
#include "ambulator_nexus_scidulae.h"
#include "ambulator_officina.h"
#include "ambulator_oppidum.h"
#include "ambulator_pedes.h"
#include "ambulator_pernox.h"
#include "ambulator_pugna.h"
#include "ambulator_pugna_pictura.h"
#include "ambulator_pugna_sonus.h"
#include "ambulator_rota.h"
#include "ambulator_scansio.h"
#include "ambulator_schisti.h"
#include "ambulator_sedes.h"
#include "ambulator_sermones.h"
#include "ambulator_servata.h"
#include "ambulator_stelae.h"
#include "ambulator_tactus.h"
#include "ambulator_unda.h"
#include "ambulator_memoriale.h"
#include "ambulator_vallis.h"
#include "ambulator_viae.h"
#include "ambulator_viae_opera.h"
#include "ambulator_viatores.h"
#include "ambulator_vicani.h"
#include "ambulator_visor.h"
#include "ambulator_visor_pictura.h"
#include "heros_officina.h"
#include "arboretum.h"
#include "aspergo.h"
#include "aura.h"
#include "aura_lux.h"
#include "bibliotheca_rerum.h"
#include "cadentia_viva.h"
#include "captura.h"
#include "castella_loca.h"
#include "castella_situs.h"
#include "charta_visus.h"
#include "commentarius.h"
#include "commentarius_onus.h"
#include "cucullus_lusoris.h"
#include "lucerna_lusoris.h"
#include "fenestra.h"
#include "filum.h"
#include "genitores.h"
#include "gigas_pictura.h"
#include "gigas_sonus.h"
#include "gramen.h"
#include "grex.h"
#include "harena_ictus_pictura.h"
#include "harena_sonus.h"
#include "horologium_ludi.h"
#include "hortus_pictura.h"
#include "internamentum.h"
#include "itinerarium.h"
#include "ludus_fenestra.h"
#include "moderamen_fictum.h"
#include "oppidum_cedens.h"
#include "oppidum_conclave.h"
#include "oppidum_locus.h"
#include "oppidum_munia.h"
#include "orbis_terrenum.h"
#include "ornatus_lusoris.h"
#include "otium_lusoris.h"
#include "pannus_lusoris.h"
#include "piscina.h"
#include "praeda_pictura.h"
#include "proscaenium.h"
#include "pugna_ictus.h"
#include "rogationes.h"
#include "schistus_superficies.h"
#include "sermo_mercatoris.h"
#include "signatura.h"
#include "sonus_ambiens.h"
#include "sonus_ignis.h"
#include "sonus_terrae.h"
#include "statua_pictrix.h"
#include "statua_praeparatio.h"
#include "terrenum.h"
#include "terrenum_graniti_locus.h"
#include "terrenum_longinqua.h"
#include "terrenum_tesserae.h"
#include "terrenum_tofi_loca.h"
#include "terrenum_tofi_solum.h"
#include "terrenum_vivum.h"
#include "tofus_superficies.h"
#include "volumen.h"
#include "manus_lusoris.h"
#include "vultus_lusoris.h"

/* volumen ordinarium in bibliotheca rerum */
#define SARCINA_LINGUAE    "linguae/iaponica"
#define PERSONAE_COLLECTIO  "assets__harena"
#define PLUVIA_SERMONIS    0.2f   /* mercator de pluvia loquitur */
#define MERCATORIS_OCULI   0.4f   /* sub puncto bullae eius */
#define VOLUMEN_COLLECTIO    "assets__ambulator"
#define VOLUMEN_ORDINARIUM   "volumina/mundus.volumen"
/* bulla moderaminis ut signum: BITUM(INFERA) */
#define BITUM(b)  ((i32)I << MODERAMEN_BULLA_##b)
#define NUMMI_CONSPICUI      4.0f     /* secundae post captas */
#define MORA_QUADRI          XVI      /* ms */
#define VIA_MAXIMA           M
#define MENSURA_PISCINAE     (XVI * MXXIV * MXXIV)
#define FENESTRA_LATITUDO    960
#define FENESTRA_ALTITUDO    540
/* partes (pictiones) per quadrum summum: locus circa MDC habet */
#define ALIENA_MAXIMA  (ANTRA_VICINA + CASTRA_VICINA \
    + AMBULATOR_STELAE_MAXIMAE + AMBULATOR_OPPIDUM_PARTES \
    + AMBULATOR_VIAE_OPERA_PROPE + AMBULATOR_SCHISTI_VICINAE \
    + AMBULATOR_GRANITI_VICINAE + AMBULATOR_GRANITI_STRUES)
#define HOSTIS_PROPE   9.0f     /* tum bulla ferit, lapis exspectat */
#define PICTIONES_MAXIMAE    16384
#define HOROLOGIUM_TABULAE   ZEPHYRUM
#define HOROLOGIUM_QUADRI    XIV     /* -quadri-tempus */
#define QUADRI_TEMPORA       4096u
#define QUADRUM_LONGUM       40      /* ms */
#define QUADRI_INITIUM       LX      /* quadra prima non numerantur */
#define COMMENTARIORUM_SEDES ".rhubarb/commentarii"
#define PICTOR_PROGRAMMA     ZEPHYRUM
#define PICTOR_LUCIS         I
#define PICTOR_PLANUS        II
#define TRANSITUS_LUCIS      VII   /* transitus viae lucis */
/* modi et vis aciei visus: acies_visus.h */
#define ACIES_LONGE_MORA     0.45f /* secundae: acies it et redit */
#define PICTORES             III
/* solum sine fine: ubi persona incipit; locatae summae quadri */
#define TERRENI_INITIUM      128.0f
/* tesserae et moles earum, deinde corpora */
#define SAXA_LOCATA_MAXIMA   16384
#define ARBORES_LOCATAE_MAXIMAE  8192
/* quam umidus locus sit (aura): terra nondum loca umida et arida
 * distinguit, ergo ubique medius */
#define LOCUS_UMIDUS         0.5f
/* undae gigantis (lapides), saxa, notae, corpus */
#define GIGANTIS_LOCATAE     720
#define LOCATAE_MAXIMAE      (III * TERRENUM_TESSERAE_MAXIMAE + XXXII \
                              + PULVIS_MAXIMUS + CADENTIA_MAXIMA \
                              + UNDA_PICTURAE_LOCATAE \
                              + CASTELLA_SITUS_LOCI \
                              + SAXA_LOCATA_MAXIMA \
                              + AMBULATOR_PUGNAE_LOCATAE \
                              + GIGANTIS_LOCATAE \
                              + I \
                              + AMBULATOR_CORVI_LOCATAE \
                              + AMBULATOR_AVES_LOCATAE \
                              + ARBORES_LOCATAE_MAXIMAE \
                              + GREX_ANIMALIA_MAXIMA \
                              + TERRENUM_TESSERAE_OPERA_MAXIMA \
                              + TERRENUM_LONGINQUA_MAXIMAE \
                              + TERRENUM_LONGINQUA_MAXIMAE)
/* ora ulteriora quaerenda: puncta per quadrum */
#define CORVORUM_PUNCTA      VI
/* ROGATIONES: ambulator currens in portu locali (127.0.0.1 tantum)
 * rogationes textuales audit (auscultator.h); numerus portus hic
 * scribitur. Imagines rogatae in directorium idem tantum eunt */
#define ROGATIONUM_DIRECTORIUM  "build/ambulator"
/* in domo utentis; ordinaria via actorum defectuum */
#define DEFECTUUM_SEDES    ".rhubarb/ambulator"
#define DEFECTUUM_TITULUS  "defectus.acta"
#define ROGATIONUM_VIA          "build/ambulator/portus.txt"

/* tabula communis: acta editionum, additamenta lineae mandati */
#define EDITIONUM_DIRECTORIUM   "build/ambulator"
#define EDITIONUM_VIA           "build/ambulator/editiones.volumen"
/* in domo hominis: aedificia omnia idem servatum legunt */
#define ELECTIONIS_VELUM     0.35f      /* secundae */

#define POSSESSIONUM_VIA \
    ".rhubarb/servata/ambulator/possessiones.volumen"
#define TRAHENS_TENTUS       AMBULATOR_OFFICINA_TRAHENS

#define CONCLAVIA_MAXIMA  OPPIDUM_AEDIFICIA_MAXIMA

/* mundus in indice personarum mutatus: cursus finitur et alius cum
 * verbis mundi (ambulator_initium.h) statim incipit */
nomen structura {
          b32 petitus;
          i32 mundus;       /* index; mundorum(): nullus nominatus */
    character via[AMBULATOR_SERVATORUM_VIA];   /* persona quae
                                                * intrabat; "": nulla */
} MundiTransitus;

/* partes indicis scaenae, ordine quo adduntur (_scaenam_implere) */
nomen enumeratio {
    PARS_SOLUM = ZEPHYRUM,
    PARS_RUPES,
    PARS_GRAMEN,
    PARS_SAXA,
    PARS_ARBORES,
    PARS_OVES,
    PARS_OPERA,
    PARS_LONGINQUA,
    PARS_CASTELLA,
    PARS_PARTICULAE,
    PARS_PERSONA,
    PARTES_INDICIS
} ParsIndicis;

nomen structura Cursus {
                Piscina* piscina;
    InternamentumChorda* intern;
                Volumen* volumen;
        TabulaPixelorum* tabula;
          LudusFenestra* ludus;
     constans character* acta;
    /* tempus ludi: verum, passus fixus (-passus), fictum (-fumus) */
         HorologiumLudi tempus;
                    b32 motus;     /* persona aut latus gradu mutata:
                                    * pingendum */
        QuadrorumCensus census;          /* quadra picta */
         QuadrorumCauda cauda;           /* ultima eorum */
         QuadrorumTardi tardi;           /* post moram */
                Captura captura;
              Ambulator ambulator;
    /* quid pingi non potuit; index quadri in partes divisus (ubi
     * quaeque pars finit) ut dicatur quid absit */
      AmbulatorDefectus defectus;
                    i32 partium_fines[PARTES_INDICIS];
                    s64 persona_visa;    /* ms; -1 nondum exspectata */
                    b32 persona_micat;   /* certamen eam hoc quadro
                                          * celat */
                    i32 vapores_omissi;
                    s64 onus_lectum;     /* ms */
                    i32 statuae_plurimae;   /* tabulae, per cursum */
                    i32 texturae_plurimae;
                    i32 onus_notatum;    /* centesima limitis */
    /* fenestra, moderamen, machina graphica (pictrix NIHIL = via
     * vetus), index scaenae quadri */
            Proscaenium pro;
                    b32 machina;         /* pictor machinae electus */
                    i32 pictor;          /* PICTOR_* */
                    f64 ms_transituum[TRANSITUS_LUCIS];
                    f64 facies_focorum;     /* summae quadrorum */
                    f64 trianguli_focorum;
                                          /* summae: umbrae, caelum,
                                           * scaena, nebula, tonus */
                        i32 generatio;       /* statuarum paratarum */
                        i32 quadra_machinae;
        StatuaPictrixNumeri numeri;          /* quadri ultimi */
    StatuaPraeparatioNumeri praeparatio; /* item */
                        f64 ms_machinae;     /* summa temporum machinae:
                                           * statuae */
                    f64 ms_tabulae;      /* tabula superposita */
                    i32 mensurae;        /* horologia lecta */
                    b32 imago_scripta;   /* -imago ex machina */
    /* solum sine fine (-terrenum): NIHIL = locus voluminis */
          TerrenumVivum terra;
      /* LACUS (orbis-spec gradus IV d): libra aquae per locum; cum
       * -orbis sola. Textura librarum pictori semel fit */
       constans OrbisLibra* orbis_libra;      /* aut NIHIL */
    constans OrbisTerrenum* orbis;            /* aut NIHIL */
            AmbulatorSedes  sedes;            /* insula nova sola */
                OrbisClima  clima;            /* -calor N in insula */
              PictrixCopia  fluminum_vertices;
              PictrixCopia  fluminum_indices;
                       i32  fluminum_indicum;
            PictrixTextura  aquae_librae;
                       f32  aquae_maris;
      /* aqua scaenae probationis (statua_fluentum.h); fontes terrae
       * servantur dum scaena sua habet */
             PictrixCopia scaenae_vertices;
             PictrixCopia scaenae_indices;
                      i32 scaenae_indicum;
                      i32 scaenae_numerus;  /* officina.scaenarum;
                                              * 0 nulla */
                  Piscina* scaenae_aqua;     /* fontes eius */
     constans AspergoFons* terrae_fontes;
                      i32  terrae_fontium;
                      f32  transitus;      /* ora foraminis; 0 dura */
            TexturaGenita  rupis_tabulae;   /* tegula rupium terreni */
            TexturaGenita  schisti_tabulae[SCHISTUS_FACIERUM];
           TerrenumPetrae  petrae;          /* -schistus N */
                      f32  calor;           /* -calor N */
            TerrenumTofus  tofus;           /* -tofus N */
       TerrenumTofiFontes  fontes_tofi;     /* terra uda circa eos */
            TexturaGenita  tofi_tabulae[TOFUS_FACIERUM];
                    Imago  tofi_nudum;     /* dura iam tincta */
        TerrenumTofiLocus  locus_tofi;     /* regio eum monstrat */
                      b32  locus_tofi_valet;
             OppidumLocus  oppidum;        /* regio eum monstrat */
          OppidumCedentes  cedentes;       /* domus ante personam */
                      b32  oppidum_valet;
         AmbulatorLapides  oppidi_lapides; /* crustae prope oculum */
         AmbulatorOppidum  oppidi_onus;    /* partes quae accessu
                                            * veniunt */
                      b32  oppidi_texturae;    /* conclavibus datae */
                      i32  domus_quadra;   /* quadra foris picta */
                      i32  domus_nullae;   /* ex his: nulla domus */
                      i32  domus_ultimae;  /* trianguli quadri ultimi */
                      b32  oculus_vetus;   /* -oculus-vici 0 */
                      s64  secunda_prima;
                      i32  per_secundam[CXXVIII];
             OppidumMunia* oppidi_munia;   /* NIHIL: -munia 0 */
         AmbulatorCampana  campana;        /* in ecclesia oppidi */
          AmbulatorVicani  vicani;
     TerrenumGranitiLocus  locus_graniti;  /* regio eum monstrat */
                      b32  locus_graniti_valet;
          AmbulatorVallis* vallis;    /* NIHIL: nulla */
        AmbulatorSermones  sermones;       /* vicanorum */
         AmbulatorFumaria  fumaria;        /* camini oppidi */
          AmbulatorLumina  lumina;         /* -lumina-foris */
          StatuaScintilla  lumina_scintillae[AMBULATOR_LUCERNAE_MAXIMAE
                          + AMBULATOR_FOCULI];
                      i32  lumina_scintillarum;
                      b32  foculus_ponendus;
                      s32  luminum_datum;   /* -lumina-foris; -I: tabula */
                      b32  luminum_tentatum;
                      b32  quadri_tempus;
                      f32* quadri_ms;      /* QUADRI_TEMPORA */
                      i32  quadri_numerus;
                      b32  quadri_singuli;  /* -quadri-tempus 2 */
                      s64  quadri_ante;     /* ms, horologium muri */
                      i32  quadri_lecta;
                      i32  operum_fixorum;  /* post PARS_ARBORES et
                                            * oves: quae a tesseris */
                      i32 operum_primum;
                      b32 fumaria_accensa;  /* -fumaria */
                      f32 rupis_tegula;    /* latus eius in unitatibus;
                                           * ZEPHYRUM nondum genita */
                    s64 iter;         /* centrum tesserarum orientem
                                        * versus it (mensura sola) */
                    s64 iter_initium;  /* ms; 0 nondum */
    /* castellum iussum, situs terrae infinitae, situs longinqui */
       AmbulatorCastella castella;
                  Pulvis pulvis;             /* sub pedibus */
                 Aspergo aspergo;            /* lapsuum fluminum */
             StatuaVapor vapores[ASPERGO_MAXIMA];    /* lapsuum,
                                             * deinde pugnae */
                     i32 vaporum_pugnae;
           TerrenumRegio pulveris_regio;     /* color soli */
                     b32 pulveris_regio_valet;
            CadentiaViva cadentia;           /* nix, pluvia, folia */
                    Aura aura;               /* status caeli */
                     b32 aura_valet;         /* terra infinita */
                     b32 aura_coacta;        /* -aura: non mutatur */
                     i32 aurae_semen;
                     f32 ventus_basis;       /* ventus sine aura */
               AuraNubes nubes;             /* motus nubium */
              Rogationes rogationes;         /* portus */
                     b32 iussa_licent;       /* -rogationes II */
                     b32 aura_fluit;         /* iussum: aura coacta
                                              * lente ad metam it */
                    i32 quadra_quieta;      /* quadra continua sine
                                              * opere structo */
                    b32 saltus_pendet;      /* iussum 'i': tesserae
                                              * circa metam struuntur */
                    b32 saltus_fractus;     /* saltus ultimus metam
                                              * non attigit */
                    f32  saltus_x;
                    f32  saltus_z;
                    s64  saltus_initium;     /* tempus ludi, ms */
                integer  argumentorum;       /* linea mandati */
              character** argumenta;
                    f32  nubes_coactae;      /* -nubes; infra 0: ex aura */
    /* OVES (ambulator_nexus_oves.h) */
         AmbulatorOves oves;
    /* dies et nox (-hora, -dies, claves t T): FALSUM = lux fixa */
                    b32 horologium;
    /* clavis n: lux specularis (materiae physicae) tollitur */
                    i32 acies;           /* ACIES_* (clavis f) */
                    f32 acies_vis;       /* optio; negativa: tabula */
                    f32 ventus;          /* vis venti, unitates */
                    f32 lactea;          /* vis viae lacteae */
    /* TEMPUS ANNI terrae infinitae (0 ver .. III hiems): formae
     * arborum quattuor temporum initio gignuntur; mutatio sub velo
     * nigro fit (bulla X, clavis k, aut dies numerati ante ortum) */
                    i32 tempus_anni;
                    i32 tempus_dies;     /* dies per tempus; 0 numquam */
            GramenMores graminis_mores;
                    i32 graminis_radius;
    /* PICTURA SIMPLEX (pictura_constitutio.h; clavis F3, index
     * personarum, -tuber) */
                    b32 tuber;           /* nunc valet */
                    b32 media;           /* item, si non tuber */
                    b32 media_levis;     /* optio: media telephoni */
                    b32 antrum_plenum;   /* optio: antra picturam suam
                                           * habent, non eam quae foris */
                    f32  acuminis_scala;  /* nunc valet; I: plena */
                    s32  luminis_datum;   /* -lumen; -I: ex tabula */
                    b32  qualitas_data;   /* -qualitas vincit */
                    i32  picturae_radius; /* -radius */
     constans character* tuberis_series;  /* -tuber */
                    i32  dies_acti;       /* in tempore praesenti */
                    f32  hora_prior;      /* negativa: nondum lecta */
                    i32  veli_status;     /* VELUM_* */
                    f32  velum;           /* 0 apertum .. 1 nigrum */
                    i32* veli_pixela;
         memoriae_index  veli_capacitas;
        TabulaPixelorum  veli_tabula;
               Fenestra* limen_fenestra;  /* NIHIL: limen non
                                           * monstratur */
        TabulaPixelorum limen_tabula;    /* pixela propria */
                    i32 bullae_temporis; /* bullae lectionis prioris */
              Arboretum arboretum;      /* formae arborum, saxorum */
    /* via plagularum soni ("<via>/<fons>.wav") a -soni;
     * NIHIL: bibliotheca rerum, deinde build/soni */
       BibliothecaRerum bibliotheca;
    /* volumen quod cursus legit (datum aut ordinarium) */
              character  via_voluminis[BIBLIOTHECA_RERUM_VIA_MAXIMA];
     constans character* sonus_via;
           SonusAmbiens  sonus;         /* strata et balatus */
            SonusTerrae  sonus_terrae;  /* regio sua: formae castellorum */
                    f32  suspicere;       /* gradus, 0: non */
                    f32  specula;         /* unitates, 0: non */
        ModeramenFictum  fictum;         /* -ficta */
        AmbulatorTactus  tactus;         /* digiti in vitro */
       AmbulatorMensura  mensura;        /* -tactus */
                    s64  initium_ms;     /* cursus coeptus */
            Itinerarium* itinerarium;    /* -ficta @VIA, aut NIHIL */
              character  itineris_imago[LXIV];  /* petita, sine .png */
              Signatura  signatura;      /* -signatura */
          FilumScriptor* signaturae_scriptor;    /* NIHIL: nulla */
    /* ACIES LONGE: trahens sinister tentus (aut clavis l) aciem ad
     * horizontem trahit - persona hebescit, prospectus acuitur */
                    b32 longe_tenta;     /* trahens nunc tentus */
                    b32 longe_clavis;    /* clavis l commutavit */
                    f32 longe;           /* 0 prope .. 1 longe */
                    s64 longe_ms;        /* quadrum prius */
    /* numeri indicis picturae (relatio exitus): maxima per quadrum */
                    f32 umbrarum_radius; /* -umbrae; 0 ordinarius */
                    i32 saxa_maxima;
                    i32 arbores_maximae;
                    b32 sine_nitore;
                    b32 sine_tabulis;
    /* -nix: nix coacta (0 .. 1); negativa: nix plagulae mundi */
                    f32 nix_coacta;
                    f32 hora;            /* 0 .. XXIV */
                    f32 dies_secundae;   /* 0: horologium stat */
                    b32 dies_ex_tabula;      /* sine -dies; homo */
                    b32 tempora_ex_tabula;   /* sine -tempus-dies */
                    b32 dies_redditus;   /* dies personae apertae iam
                                          * positus est: nunc servari
                                          * licet */
                    f32 aquae_altitudo;  /* soli generati */
    /* tabella, index projectorum, mundi probationis (-genitor) */
              Genitores genitores;
      AmbulatorOfficina officina;
    /* tabula communis: mores modulorum et quae additamenta mutant */
    AmbulatorConstitutio constitutio;
    /* LIMACES ET CERTAMEN (ambulator_pugna.h; -pugna) */
                      b32  pugna_valet;
           AmbulatorPugna  pugna;
    AmbulatorPugnaPictura* pugnae_pictura;
    /* TELUM SUB CAELO (ambulator_visor.h): bulla aut clavis tenta */
            AmbulatorVisor  visor;
     AmbulatorVisorPictura* visoris_pictura;
                PugnaIctus  ictus;          /* artes ictuum */
        HarenaIctusPictura* ictuum_pictura;
               HarenaSonus  visoris_soni;
                       b32  iactus_bulla;
                       b32  iactus_clavis;
                       b32  adductus_bulla;
                       b32  adductus_clavis;
                       f32  telum_digiti;   /* secundae: telum vitro
                                             * promptum, mox conditur */
                       b32  lapis_licet;    /* lapis prope legi potest */
       AmbulatorPugnaSonus  pugnae_soni;
                SonusIgnis  ignis_sonus;     /* focus castrorum */
                       b32  pugnae_sonant;
              GigasPictura* gigantis_pictura;
                GigasSonus  gigantis_soni;
                       i32  gigantis_id;       /* creatura picta */
                       s32  gigantis_vita;     /* linea picta; -1 */
                       b32  gigantis_apertus;
             TerrenumRegio  regio_limacum;
    /* loca antrorum, castrorum, corvorum; NIHIL sine sitibus */
             CastellaLoca* castella_loca;
                      f32  personae_portata;    /* ad vulpem addita */
    /* -figura: plagula in ludo mutabilis; NIHIL: nulla */
            HerosOfficina* figurae_officina;
                      b32  corda_picta;
                      s32  cordum_pictorum;
    /* ORA ANTRORUM ET HYPOGEA (-antra). hypogeum primo introitu
     * struitur, deinde manet; dum in_hypogeo mundus stat */
           AmbulatorAntra antra;
    /* CASTRA MERCATORUM (-castra); cum portis antrorum traduntur */
           AmbulatorCastra castra;
           SermoMercatoris sermo;
    /* LAPIDES SCRIPTI (-stelae): dum unus luditur mundus stat */
          AmbulatorStelae stelae;
                      b32 cursor_occultus;  /* plena visio */
                      b32 cursor_lapidis;   /* interim monstratur */
    /* -verba, -kana: ad inspiciendum; non servantur */
                  Eruditio eruditio_addita;
    /* CHARTA INSULAE (-mappa) */
          AmbulatorCharta charta_insulae;
              ChartaVisus chartae_visus;
                      i32 chartae_bullae;
                      b32 charta_tacet;
    /* CORVI SUPRA ORA (-corvi) */
           AmbulatorCorvi corvi;
      AmbulatorLampyrides lampyrides;     /* -lampyrides */
            AmbulatorViae viae;           /* -viae */
       AmbulatorViaeOpera viae_opera;
        AmbulatorViatores viatores;
    /* AVES PARVAE (-aves) */
            AmbulatorAves  aves;
             StatuaLocata  aliena[ALIENA_MAXIMA];
          constans Statua* alienorum_gressus[ALIENA_MAXIMA];
    /* PINNAE ET IUGA SCHISTI (-insula 1) */
          AmbulatorSchisti  schisti;
          AmbulatorGraniti  graniti;
                       f32  schisti_radius;   /* figurae procul */
         AmbulatorHypogeum* hypogeum;
              Possessiones  possessiones;
           AsseclaePictura* asseclarum_pictura;   /* aut NIHIL */
          AsseclaeEffectus  asseclarum_effectus;
             PraedaPictura  praedae_pictura;
                       b32  praeda_pingitur;
                       f32  nummi_conspicui;  /* secundae */
                       b32  nummi_servandi;
         AmbulatorScidulae  scidulae;       /* scidulae verborum */
            AmbulatorArtes  artium;        /* tabella sub caelo */
             AmbulatorRota  rota;          /* crux sinistra, Tab */
           AmbulatorPernox  pernox;       /* castra lusoris */
      PossessionesServatae* servatae;      /* NIHIL: non servantur */
        constans character* servati_defectus;   /* cur hic cursus
                                            * non servetur, homini;
                                            * NIHIL: servatur aut
                                            * servandum non est */
           TabulaPixelorum* defectus_tabula;
                   Piscina* piscina_servati;    /* cum eis moritur */
    /* INITIUM LUDI (ambulator_electio.h; -electio). NIHIL: ludus sine
     * indice personarum currit. Dum in_electione mundus stat */
         AmbulatorElectio* electio;
   AmbulatorElectioScaena* electionis_scaena;
           MundiTransitus* mundi_transitus;    /* vocantis */
                      i32  mundus_indicis;     /* qui nunc patet */
              GradusAequi  electionis_aequi;
                      f32  electionis_mundi;
                      b32  in_electione;
                      b32  electio_intrat;     /* velum clauditur */
    /* sarcina linguae inventa; NIHIL: mercator tacet, lapides stant sed
     * ludi non possunt, hortus clausus est */
       constans character* sarcina;
       constans character* litterae;     /* fons in ea */
    /* HORTUS LAPIDUM (hortus_pictura.h): ex indice aperitur et in
     * indicem reditur (tum in_electione quoque verum manet), aut e
     * mundo per rotam, et in mundum: persona interim stat */
                      b32  hortus_petitur;
                      b32  in_horto;
            HortusPictura* hortus;
           OrnatusLusoris  ornatus;     /* cucullus et similia */
                 Eruditio  eruditio_horti;     /* cum -kana: ficta */
                      b32  electio_lusa;       /* mundus iam ab alia
                                                * persona calcatus */
                      s32 electio_ponit;      /* sub velo nigro persona
                                                * ad locum suum it (I)
                                                * aut ad initium (II);
                                                * III: terra circa eam
                                                * exspectatur; ZEPHYRUM:
                                                * nihil */
          AmbulatorMundus mundus_communis;    /* mundus hominis: ibi
                                                * solum locus lusoris
                                                * servatur */
                      b32 fenestra_clausa;
                      s32 servata_profunditas;
                      i32 amissionis_servata; /* ProscaeniumServata */
                      i32 antrorum_modus;
                      b32 in_hypogeo;
                      b32 intrandum;         /* velum clauditur */
                      b32 exeundum_antro;    /* velum super antrum
                                              * clauditur: pictura
                                              * mutatur sub nigro */
    /* CONCLAVIA oppidi: mundi parvi post ianuas. Dum in_conclavi
     * mundus exterior non pingitur, tempus autem eius pergit */
        AmbulatorConclave* conclave;
             OppidumMunia* munia;
          OppidumConclave  conclavia[CONCLAVIA_MAXIMA];
                      s32  conclaviorum;
         ConclaveTexturae  conclavis_texturae;
            TexturaGenita  conclavis_tectorium;
                      i32  conclavium_modus;
                      s32  conclavis_index;
                      b32  in_conclavi;
                      b32  conclave_intrandum;
                      b32  conclave_exeundum;
                      b32  ostium_tacet;        /* modo exitum est */
                      b32  velum_celere;
                      s64  conclavis_initium;   /* verum: ianua tacta */
                      b32  conclavis_mensurandum;
                      i32  conclavis_introitus; /* quoties */
                      /* tempora inter quadra: 0 foris, 1 intus */
                      i32 loci_quadra[II];
                      i32 loci_tarda[II];     /* ultra L ms */
                      s64 loci_ms[II];
                      s64 loci_maximum[II];
                      s64 loci_ante;
                   Antrum intrandi_os;
                      b32 bulla_intus;       /* tenta cum foras itur:
                                               * tacet donec solvitur */
                      i32 altitudo_petita;   /* tabulae: -altitudo */
    /* UNDA TERRAE (ambulator_unda.h): R, aut baculus sinister
     * pressus; B quoque finit */
                      b32  undae_valet;
            AmbulatorUnda  unda;
         AmbulatorCirculi  circuli;    /* ante undam: puncta */
           AmbulatorPedes* pedes;      /* NIHIL: -pedes 0 */
            PannusLusoris* pannus;     /* NIHIL: -pannus 0 */
            VultusLusoris* vultus;     /* loquentem aspicit */
             ManusLusoris* manus;
       StereometriaVector ansa;            /* ianuae quam persona adit */
                      b32 ansa_petitur;
             OtiumLusoris* otium;      /* diu stans aliquid agit */
          CucullusLusoris cucullus;     /* pictura ornatus */
           LucernaLusoris lucerna;      /* quam persona gerit */
       constans character* persona_titulus;  /* PersonaLudi; NIHIL */
       StereometriaVector  mercatoris_oculi;
    /* SCANSIO (ambulator_scansio.h): in aere, bulla saltus tenta,
     * versus murum */
                      b32 scansio_valet;
         AmbulatorScansio scansio;
    /* MACHINA VOLANS (ambulator_aliger.h): crux dextra aut G eam
     * vocat; A aut E ascendit, B aut E in solo descendit.
     * aliger_vocandus: -aliger 1, persona ab initio vehitur */
                      b32 aliger_valet;
                      b32 aliger_vocandus;
          AmbulatorAliger aliger;
                      i32 aligeri_bullae;    /* consumptae: tacent
                                              * donec solvuntur */
    /* commentarius quadrorum: NIHIL sine -commentarius */
               Commentarius* commentarius;
           CommentariusOnus  onus;
                        b32  graphum;      /* clavis F5, -graphum */
           CommentariiLinea* notae;
    /* sub velo initii: ex quo terra propinqua exspectatur, ms */
                        s64 terrae_exspectatio;
    /* figura personae pingi non potest: nunc (ZEPHYRUM: potest);
     * umquam hoc cursu */
                        i32 persona_absens;     /* sigillum friatum */
                        b32 persona_defuit;
    /* MEMORIALE ludi (ambulator_nexus_memoriale.h) */
         AmbulatorMemoriale memoriale;
} Cursus;

/* velum nigrum: status et tempora */
#define VELUM_NULLUM      ZEPHYRUM
#define VELUM_CLAUDITUR   I
#define VELUM_APERITUR    II
#define VELI_SECUNDAE     0.6f   /* in utramque partem */
#define VELI_OSTII        0.16f  /* item, ad ianuam domus */

/* persona in terra infinita est (non in loco voluminis nec in mundo
 * probationis) */
b32
ambulator_in_terra (
    constans Cursus* cursus);

s64
ambulator_nunc (
    vacuum* ctx);

/* linea una: ms ab initio et nuntius */
vacuum
ambulator_notare (
                Cursus* cursus,
    constans character* nuntius);

b32
ambulator_maiuscula (
    constans Eventus* e);

/* officina genitoris patet: Tab eam claudit, rotam non aperit */
b32
ambulator_index_patet (
    constans Cursus* cursus);

/* cur hic nunc persona libera non sit; NIHIL: libera est */
constans character*
ambulator_occupatio (
    constans Cursus* cursus);

/* quadra QUIETA numerare: nulla tessera hoc quadro structa et nullum
 * opus pendet. Rogatio 'status' numerum dat: qui imaginem post
 * saltum vult, quietem exspectat */
vacuum
ambulator_quietem_numerare (
    Cursus* cursus,
       b32  structum);

/* mus videtur dum lapis luditur aut charta patet */
vacuum
ambulator_cursorem_ponere (
    Cursus* cursus,
       b32  videtur);

/* in unda, in machina volante, in muro: nec emit nec mercem spectat */
b32
ambulator_vehitur (
    constans Cursus* cursus);

/* VERUM si scaena nunc nivalis est (-nix coacta, scaena praevia
 * nivalis, aut hiems in terra) */
b32
ambulator_nix_adest (
    constans Cursus* cursus);

f64
ambulator_secundae_ludi (
    Cursus* cursus);

/* corpus personae; NIHIL si non posita est aut intus est */
constans MundusCorpus*
ambulator_corpus_foris (
    constans Cursus* cursus);

/* index personae quae NUNC ambulat, etiam cum volumen ipsum eam dedit
 * (sine certamine) */
i32
ambulator_index_personae (
    constans Cursus* cursus);

/* statua e PERSONAE_COLLECTIONE; quae deest NIHIL est */
StatuaFructus
ambulator_statuam_legere (
                Cursus* cursus,
    constans character* titulus);

/* quod optio dicit; pictura simplex id minuit, in telephono
 * media quoque */
i32
ambulator_radium_tuberis (
    constans Cursus* cursus,
                i32  radius,
                i32  tuberis);

/* inter gradus parationis: eventa fenestrae leguntur (ne systema
 * fenestram "non respondentem" habeat) et limen iterum monstratur */
vacuum
ambulator_limen_spirare (
    Cursus* cursus);

/* pars indicis hic finit */
vacuum
ambulator_partem_finire (
         Cursus* cursus,
    ParsIndicis  pars);

#endif /* AMBULATOR_CURSUS_H */
