/* gigas.h - GIGAS: hostis ingens unus, sine pictura et sine sono
 *
 * Super pugna.h stat: gigas sedem unam creaturarum tenet (aliena), ita
 * ut ictus athletarum eum more solito inveniant; motus, oppugnationes
 * et vita hic aguntur. Status totus in structura est: status, mores et
 * voluntates eadem eadem dant ad bitum.
 *
 * OPPUGNATIONES tres, quaeque ante ictum ostenditur:
 *   IACIT    saxum in locum signatum volat (saxa[]); a loco abi
 *   QUASSAT  pugni solum feriunt; undae (undae[]) per solum currunt;
 *            super eas sali. Deinde HAERET: occasio magna
 *   VERRIT   bracchium circum frontem; recede aut fuge. Deinde
 *            RESPIRAT: occasio brevis
 * Gradus II et III (vita minuta) celeriores sunt et plura mittunt.
 *
 * TRUX (GigasMores.genus) alias quattuor habet, omnes in solo signatas:
 *   FERIT    clava in lineam ante eum cadit; a latere tutum est. Per
 *            gradum semel amplius. Deinde HAERET: occasio
 *   SALIT    in circulum signatum; a gradu II unda sequitur, et iterum
 *            salit. Deinde HAERET
 *   ROTAT    cum clava gyrans petit; circulus cum eo it. Deinde HAERET
 *            vertigine: occasio magna
 *   CURRIT   per lineam longam; murus eum obstupefacit (TITUBAT):
 *            occasio magna. Sine muro RESPIRAT tantum
 * Dum volat laedi nequit. Plures simul: gigantes.h
 *
 * VITA. Extra occasionem ictus quisque parum nocet. gigas_quatere vis
 * aliena est (dolium displosum): nocet et occasionem facit.
 *
 * LOCUS. Regulae nec conclave nec solum planum ponunt: corpus per
 * pugna_corpus_movere it (capsae aut Pugna.terra), saxa et undae
 * altitudinem soli e terra sumunt. In conclavi proprio gigas_incipere;
 * alibi (hypogeum, colles) gigas_ponere et gigas_curare, ut infra.
 *
 * USUS:
 *   gigas_incipere(&g, &pugna, &pugnae, &mores, I, semen);
 *   quoque gradu: gigas_gradi(&g, &pugna, &pugnae, &mores, voluntates,
 *       PUGNA_DT);   (pugna_gradi ipse vocat)
 *   pugna.exitus: PUGNA_VICTA cum gigas iacet
 *
 * USUS ALIBI, ubi vocans pugnam iam habet:
 *   gigas_ponere(&g, &pugna, &pugnae, &mores, x, z, ante_x, ante_z);
 *   g.visus = 12; g.visus_finis = 40;     (ut acervus iacet)
 *   quoque gradu: pugna_gradi(...) ; gigas_curare(&g, &pugna, &pugnae,
 *       &mores, PUGNA_DT);
 *   g.cecidit: mortuus iacet; gigas_tollere cum cadaver evanuit
 */
#ifndef GIGAS_H
#define GIGAS_H

/* <aedilis corpus="lib/gigas.c"/> */

#include "latina.h"
#include "gigas_mores.h"
#include "pugna.h"

#define GIGAS_LATITUDO     20.0f       /* conclavis eius */
#define GIGAS_PROFUNDITAS  18.0f
/* ubi dormit: angulus ab oculo remotissimus (harena_pictura.h) */
#define GIGAS_SEDES_X      1.0f
#define GIGAS_SEDES_Z      (-1.0f)
#define GIGAS_SAXA         XII
#define GIGAS_UNDAE        IV
#define GIGAS_EVENTUS      XXXII
#define GIGAS_UNDAE_FINIS  26.0f       /* radius ubi evanescit */
/* pugni quassantes ante corpus, per altitudinem */
#define GIGAS_PUGNI_ANTE   0.70f
#define GIGAS_LEVATIO      1.5f        /* secundae iuxta iacentem */

nomen enumeratio {
    GIGAS_DORMIT = ZEPHYRUM,           /* acervus saxorum */
    GIGAS_SURGIT,
    GIGAS_AMBULAT,
    GIGAS_IACIT,
    GIGAS_QUASSAT,
    GIGAS_HAERET,                      /* occasio */
    GIGAS_EXTRAHIT,                    /* pugnos e solo */
    GIGAS_VERRIT,
    GIGAS_RESPIRAT,                    /* occasio brevis */
    GIGAS_RUGIT,                       /* gradus novus; laedi nequit */
    GIGAS_TITUBAT,                     /* vi aliena quassus: occasio */
    GIGAS_MORITUR,
    GIGAS_FERIT,                       /* trux: clava in lineam */
    GIGAS_SALIT,
    GIGAS_ROTAT,
    GIGAS_CURRIT
} GigasActus;

nomen structura {
    b32 adest;
    b32 cadit;                         /* desuper, non iactum */
    f32 ab_x;
    f32 ab_y;
    f32 ab_z;
    f32 ad_x;                          /* locus signatus */
    f32 ad_y;                          /* solum ibi */
    f32 ad_z;
    f32 tempus;                        /* negativum: nondum */
    f32 volatus;
    f32 radius;
} GigasSaxum;

nomen structura {
    b32 adest;
    f32 x;
    f32 y;                             /* solum unde venit */
    f32 z;
    f32 tempus;                        /* negativum: nondum */
    f32 radius;
    b32 laesit[PUGNA_ATHLETAE];
} GigasUnda;

nomen enumeratio {
    GIGAS_EVENTUS_SURGIT = I,
    GIGAS_EVENTUS_RUGIT,
    GIGAS_EVENTUS_PASSUS,              /* pes solum tangit */
    GIGAS_EVENTUS_ADMONET,             /* oppugnatio coepit */
    GIGAS_EVENTUS_IACIT,
    GIGAS_EVENTUS_FRANGITUR,           /* saxum in solo */
    GIGAS_EVENTUS_QUATIT,
    GIGAS_EVENTUS_UNDA,
    GIGAS_EVENTUS_VERRIT,
    GIGAS_EVENTUS_RESISTIT,            /* ictus extra occasionem */
    GIGAS_EVENTUS_DOLET,               /* ictus in occasione */
    GIGAS_EVENTUS_TITUBAT,
    GIGAS_EVENTUS_GENUA,               /* moriens in genua */
    GIGAS_EVENTUS_CADIT
} GigasEventusGenus;

nomen structura {
    GigasEventusGenus genus;
                  f32 x;
                  f32 y;
                  f32 z;
                  f32 vis;
} GigasEventus;

nomen structura {
             b32 adest;
             b32 cecidit;              /* mortuus iam iacet */
             f32 visus;                /* dormiens hinc excitatur; 0:
                                        * sua sponte */
             f32 visus_finis;          /* ultra: redormit; 0: numquam */
             b32 finitus;              /* aula muros habet: */
             f32 minimum_x;
             f32 maximum_x;
             f32 minimum_z;
             f32 maximum_z;
             i32 index;                /* in pugna->creaturae */
      GigasActus actus;
             f32 tempus;               /* in actu */
             f32 admonitio;            /* huius oppugnationis, tota */
             f32 mora;                 /* usque ad oppugnationem */
             b32 ictum;                /* hac oppugnatione iam */
             i32 iterationes;          /* post hanc adhuc */
             b32 sinistrorsum;         /* bracchium verrens */
             b32 laesit[PUGNA_ATHLETAE];
             i32 petitus;              /* athleta */
             f32 meta_x;               /* saxi, dum iactus paratur */
             f32 meta_z;
      GigasActus prior;                /* oppugnatio */
             i32 continuae;
             i32 gradus;               /* I .. III */
             s32 vita;
             s32 vita_summa;
             f32 iter;                 /* ambulatum: positurae */
             i32 passuum;
             f32 levatio;
      GigasSaxum saxa[GIGAS_SAXA];
       GigasUnda undae[GIGAS_UNDAE];
    GigasEventus eventus[GIGAS_EVENTUS];
             i32 eventuum;
      GigasGenus genus;
             f32 ab_x;                 /* unde salit aut currit */
             f32 ab_z;
             f32 longitudo;            /* lineae currendae */
             b32 murus;                /* linea ad murum finitur */
             f32 altum;                /* pedes supra solum */
             b32 cedit;                /* vocans vetat: alius nunc
                                        * oppugnat */
             b32 ducitur;              /* vocans quoque gradu ponit: ad
                                        * (dux_x, dux_z) it, neminem
                                        * petit */
             f32 dux_x;
             f32 dux_z;
} Gigas;

/* conclave novum: athletae ab una parte, gigas dormiens ab altera */
vacuum
gigas_incipere (
                  Gigas* gigas,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    i32  athletarum,
                    i64  semen);

/* gigas dormiens in pugna iam parata, aspectu (ante_x, ante_z).
 * FALSUM si pugna creaturis plena est */
b32
gigas_ponere (
                  Gigas* gigas,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    f32  x,
                    f32  z,
                    f32  ante_x,
                    f32  ante_z);

/* muri aulae ubi gigas pugnat: undae ultra eos nec feriunt nec
 * pinguntur. Sine his undae per terram apertam currunt. Post
 * gigas_ponere, quod fines tollit */
vacuum
gigas_fines_ponere (
    Gigas* gigas,
      f32  minimum_x,
      f32  maximum_x,
      f32  minimum_z,
      f32  maximum_z);

/* estne (x, z) intra fines? sine finibus semper */
b32
gigas_intra_fines (
    constans Gigas* gigas,
               f32  x,
               f32  z);

/* e pugna tollere, vivum aut mortuum */
vacuum
gigas_tollere (
    Gigas* gigas,
    Pugna* pugna);

/* gradus gigantis solius, POST pugna_gradi eiusdem gradus. Exitum
 * pugnae non scribit nec iacentes levat */
vacuum
gigas_curare (
                  Gigas* gigas,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    f32  dt);

/* athleta secundus accedit aut abit; vita gigantis pro parte mutatur */
vacuum
gigas_socium_ponere (
                  Gigas* gigas,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    b32  adest);

/* gradus unus pugnae et gigantis in conclavi eius, cum exitu */
vacuum
gigas_gradi (
                    Gigas* gigas,
                    Pugna* pugna,
      constans PugnaMores* pugnae,
      constans GigasMores* mores,
   constans PugnaVoluntas* voluntates,
                      f32  dt);

/* pars posterior gigas_gradi: socii iacentes levantur, exitus pugnae
 * scribitur. @victus: victoria */
vacuum
gigas_exitum_curare (
                  Gigas* gigas,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
                    b32  victus,
                    f32  dt);

/* VIS ALIENA: @damnum totum nocet et gigas @tempus secundas titubat
 * (0: non titubat). FALSUM si nunc laedi nequit */
b32
gigas_quatere (
    Gigas* gigas,
    Pugna* pugna,
      s32  damnum,
      f32  tempus);

/* occasio: ictus multiplicantur */
b32
gigas_apertus (
    constans Gigas* gigas);

/* ubi saxum nunc est; pars 0 .. I volatus redditur */
f32
gigas_saxi_locus (
    constans GigasSaxum* saxum,
                    f32* x,
                    f32* y,
                    f32* z);

/* momentum quo bracchium ferire incipit et desinit, ab ictu */
#define GIGAS_VERRENDI_TEMPUS   0.16f
/* actuum tempora fixa */
#define GIGAS_DORMIT_TEMPUS     1.0f
#define GIGAS_SURGIT_TEMPUS     2.4f
#define GIGAS_RUGIT_TEMPUS      1.5f
#define GIGAS_EXTRAHIT_TEMPUS   0.6f
#define GIGAS_MORITUR_TEMPUS    2.7f
#define GIGAS_IACTUS_FINIS      0.55f  /* post emissionem */

/* oppugnat aut oppugnare parat */
b32
gigas_oppugnat (
    constans Gigas* gigas);

i32
gigas_signatura (
    constans Gigas* gigas);

/* lusor machinalis: vitat, salit, in occasione ferit */
PugnaVoluntas
gigas_automaton (
         constans Gigas* gigas,
         constans Pugna* pugna,
    constans GigasMores* mores,
                    i32  athleta);

/* pars prior automati sola: VERUM si periculum huius gigantis vitandum
 * est, et @voluntas quomodo dicit */
b32
gigas_automaton_vitat (
         constans Gigas* gigas,
         constans Pugna* pugna,
    constans GigasMores* mores,
                    i32  athleta,
          PugnaVoluntas* voluntas);

#endif /* GIGAS_H */
