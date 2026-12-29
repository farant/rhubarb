/* harena_insidiae.h - CONCLAVE INSIDIARUM: lusor invisus catenas struit
 * (insidiae.h), deinde una percussione omnes hostes simul tollit
 *
 * INVISUS: nulla creatura eum videt; positio eum non prodit, ictus in
 * creaturam prodit. Vis eius dum latet consumitur, dum patet redit.
 *
 * POSITIO: bulla pressa unam ponit, iuxta proximam ad spatium iustum
 * adhaerentem; TENTA seriem post lusorem ducit. Funis a pressu ad
 * remissionem tenditur; brevi pressu trans viam iacet. LINEA (detonator)
 * iuxta insidiam pressa cum lusore exit; ubi remittitur cista stat, qua
 * percussa insidia illa e longinquo agit.
 *
 * PROPOSITUM: quoque gradu, quid pressus aut remissio NUNC poneret, et
 * quas id ageret. Positio ipsa ex eodem consilio fit: quod ostenditur,
 * id ponitur.
 *
 * CURIOSAE: res nova iuxta posita creaturas vicinas allicit; spectant,
 * cogitant, obliviscuntur. Ceteras neglegunt.
 *
 * CATENA: nexus quisque plus laedit. Post V nexus aut plures FINIS:
 * omnia haerent, deinde unda ab ultimo nexu quanto longior catena tanto
 * latior et gravior. Peractae in manum redeunt, intactae stant.
 *
 * USUS:
 *   harena_insidiae_incipere(&h, &pugna, &mores, semen, I);
 *   quoque gradu: harena_insidiae_gradi(&h, &pugna, &mores, &v, &iv);
 */
#ifndef HARENA_INSIDIAE_H
#define HARENA_INSIDIAE_H

/* <aedilis corpus="lib/harena_insidiae.c"/> */

#include "latina.h"
#include "harena_vorago_voces.h"
#include "insidiae.h"
#include "pugna.h"
#include "sors.h"

#define HARENA_INSIDIARUM_LATITUDO     36.0f
#define HARENA_INSIDIARUM_PROFUNDITAS  24.0f
#define HARENA_INSIDIARUM_VOCES        VI
#define HARENA_INSIDIARUM_FINIS        V    /* nexus: finis fit */

nomen structura {
    b32 ponit;               /* bulla tenta */
    b32 evanescit;           /* pressa hoc gradu; item sequentes */
    b32 proxima;             /* genus aliud in manum */
    b32 prior;
} InsidiaeVoluntas;

nomen enumeratio {
    HARENA_INSIDIAE_STRUIT = ZEPHYRUM,
    HARENA_INSIDIAE_CURRIT,          /* catena */
    HARENA_INSIDIAE_TENET,           /* omnia haerent ante undam */
    HARENA_INSIDIAE_UNDA,
    HARENA_INSIDIAE_QUIESCIT         /* antequam redeant */
} HarenaInsidiarumPhasis;

/* quid creatura quaeque cogitet */
nomen structura {
    i32 id;                          /* cuius; 0: nullius */
    b32 curiosa;
    i32 gradus;
    i32 silet;                       /* gradus ante curam novam */
    f32 x;                           /* quo eat aut spectet */
    f32 z;
    b32 percussa;                    /* ab unda */
} InsidiarumMens;

/* quid hoc gradu acciderit, praeter eventus machinae */
nomen structura {
    b32 evanuit;
    b32 apparuit;
    b32 negatum;
    b32 mutatum;                     /* genus in manu */
    i32 posita;                      /* index aut INSIDIA_NULLA */
    b32 tenuit;                      /* catena finita, unda parata */
    b32 undavit;
    b32 redierunt;
} HarenaInsidiarumEventus;

nomen structura {
        b32 adest;                   /* aliquid in manu est */
        b32 licet;                   /* poni potest */
        b32 summa;                   /* funis aut linea ad finem */
        b32 cistae_locus;            /* res.x, res.z valent */
    Insidia res;
        i32 prior;                   /* cui haeret, aut INSIDIA_NULLA */
        b32 flectit;                 /* axem prioris mutat */
        f32 prior_x;
        f32 prior_z;
        i32 meta;                    /* lineae */
        i32 quot;                    /* quas ageret, tota catena */
        b32 tactae[INSIDIAE_MAXIMAE];
        b32 proximae[INSIDIAE_MAXIMAE];     /* quas ipsa */
} HarenaInsidiaePropositum;

nomen structura {
                  Insidiae machina;
                      Sors sors;
                       i32 circuitus;              /* ab I */
                       b32 invisus;
                       f32 latebra;            /* 0 .. 1 residua */
              InsidiaGenus manu;
                       b32 tenebat;            /* bulla gradu priore */
                       i32 ultima;             /* seriei currentis */
                       i32 praecedens[INSIDIAE_MAXIMAE];
                       b32 sequitur[INSIDIAE_MAXIMAE];
                       b32 tenditur;           /* funis in manu */
                       f32 palus_x;
                       f32 palus_z;
                       i32 meta;               /* lineae in manu */
  HarenaInsidiaePropositum propositum;
                       b32 percussit;          /* hic ictus iam egit */
    HarenaInsidiarumPhasis phasis;
                       i32 gradus;             /* in phasi */
                       i32 nexus;              /* catenae ultimae */
                       i32 occisae;            /* ab ea */
                       i32 optima;             /* nexus, hac sessione */
                       f32 focus_x;            /* ubi catena nunc sit */
                       f32 focus_z;
                       f32 unda;               /* radius */
                       f32 unda_summa;
                       f32 prospectus;         /* 0 .. 1: recedit */
                       i32 examinata;          /* gradus praevisus */
                       i32 examinis_maximum;
                       i32 examinis_caput;
                       i32 praevisa;           /* nexus optimae */
                       i32 caput;              /* unde incipiat */
                       b32 nectitur[INSIDIAE_MAXIMAE];
            InsidiarumMens mentes[PUGNA_CREATURAE];
                 HarenaVox voces[HARENA_INSIDIARUM_VOCES];
                       i32 vocis_mora;
                       i32 vox_prior;
   HarenaInsidiarumEventus eventus;
                       i32 automati;           /* quo pervenerit */
} HarenaInsidiae;

/* @pugna: conclave ipsum et creaturae hic fiunt. @circuitus ab I: quo
 * altior eo plures. @h->optima manet si @circuitus supra I */
vacuum
harena_insidiae_incipere (
         HarenaInsidiae* h,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i64  semen,
                    i32  circuitus);

/* pugna_gradi intra hoc vocatur */
vacuum
harena_insidiae_gradi (
             HarenaInsidiae* h,
                      Pugna* pugna,
        constans PugnaMores* mores,
     constans PugnaVoluntas* voluntates,
  constans InsidiaeVoluntas* struens);

/* quot generis huius in manu supersint */
i32
harena_insidiae_copia (
    constans HarenaInsidiae* h,
               InsidiaGenus  genus);

/* catenam longam struit et agit */
PugnaVoluntas
harena_insidiae_automaton (
      HarenaInsidiae* h,
      constans Pugna* pugna,
    InsidiaeVoluntas* struens);

i32
harena_insidiae_signatura (
    constans HarenaInsidiae* h);

#endif /* HARENA_INSIDIAE_H */
