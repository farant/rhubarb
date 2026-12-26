/* sonus_loci.h - SONUS LOCI: quantum quodque stratum soni ambientis
 * sonet, ex tempore anni, hora et loco
 *
 * Bibliotheca PURA: nec instrumentum soni nec plagulas novit. Vocans
 * (ambulator) quoque quadro LOCUM dat - tempus anni, horam, factores
 * loci inter 0 et 1 (ventus, silva, frondes, aqua, saxetum) - et
 * lucra stratorum legit, quae in voces mixturae ponit.
 *
 * STRATA SUNT DATA: tabula ordinum (SonusLociStratum). Stratum novum =
 * ordo novus + fons soni, non codex. Tabula ordinaria:
 * sonus_loci_strata_ordinaria.
 *
 *   CONTINUUM   circulus sine fine (ventus, rivus, chorus avium):
 *               lucrum leniter ad metam it (SONUS_LOCI_LENITAS)
 *   VOX         sonus singulus intervallis fortuitis (avis, bubo):
 *               eventus per sonus_loci_vocem_haurire
 *
 * META STRATI = lucrum x pondus temporis anni x fenestra horarum x
 * productum clivorum factorum. Clivus factoris {a, b}: 0 in a, 1 in
 * b, linealiter inter; a > b cadit; a == b factorem neglegit.
 *
 * AULA: ex loco quoque forma reverberationis (pratum siccum, silva
 * brevis et mollis, saxa longa et clara) et missio vocum singularum.
 *
 * Structura valor in memoria vocantis (sicut Sors); nihil allocat.
 *
 * USUS:
 *   SonusLoci s;
 *   i32 n;
 *   constans SonusLociStratum* strata;
 *   strata = sonus_loci_strata_ordinaria(&n);
 *   sonus_loci_parare(&s, strata, n, semen);
 *   quoque quadro:
 *     sonus_loci_promovere(&s, &locus, secundae);
 *     per strata: lucrum = sonus_loci_lucrum(&s, k);
 *     dum (sonus_loci_vocem_haurire(&s, &vox)) sonare(&vox);
 */
/* <aedilis corpus="lib/sonus_loci.c"/> */
#ifndef SONUS_LOCI_H
#define SONUS_LOCI_H

#include "latina.h"
#include "sors.h"

#define SONUS_LOCI_STRATA_MAXIMA  XXXII
#define SONUS_LOCI_VOCES_MAXIMAE  VIII
/* constans temporis lenitionis lucrorum et aulae (secundae) */
#define SONUS_LOCI_LENITAS        2.5f
/* infra hoc pondus stratum VOX tacet */
#define SONUS_LOCI_LIMEN_VOCIS    0.05f

/* factores loci, quisque inter 0 et 1 */
nomen enumeratio {
    SONUS_LOCI_VENTUS = ZEPHYRUM,  /* vis venti */
    SONUS_LOCI_SILVA,              /* densitas arborum circa */
    SONUS_LOCI_FRONDES,            /* pars arborum latifoliarum */
    SONUS_LOCI_AQUA,               /* propinquitas aquae */
    SONUS_LOCI_SAXETUM,            /* saxa et rupes circa */
    SONUS_LOCI_PLUVIA,             /* vis pluviae cadentis */
    SONUS_LOCI_FACTORES
} SonusLociFactor;

#define SONUS_LOCI_CONTINUUM  ZEPHYRUM
#define SONUS_LOCI_VOX        I

nomen structura {
    constans character* titulus;      /* nomen strati */
    constans character* fons;         /* nomen soni (vocans resolvit) */
                   i32  genus;        /* CONTINUUM aut VOX */
                   f32  lucrum;       /* lucrum plenum */
                   f32  tempora[IV];  /* pondus per tempus anni: ver,
                                       * aestas, autumnus, hiems */
    /* fenestra horarum [prima, ultima], per mediam noctem si prima >
     * ultima; prima == ultima: semper. Extra fenestram per 'ora'
     * horas evanescit */
                   f32 hora_prima;
                   f32 hora_ultima;
                   f32 horae_ora;
                   f32 limina[SONUS_LOCI_FACTORES][II];
    /* VOX: secundae inter voces, fortuito inter haec */
                   f32 mora_minima;
                   f32 mora_maxima;
} SonusLociStratum;

nomen structura {
    i32 tempus_anni;   /* 0 ver .. III hiems (modulo IV) */
    f32 hora;          /* quaelibet; ad [0, 24) reducitur */
    f32 factores[SONUS_LOCI_FACTORES];   /* ad [0, 1] coguntur */
} SonusLociLocus;

/* vox singula sonanda */
nomen structura {
    i32 stratum;    /* index in tabula */
    f32 lucrum;
    f32 positio;    /* -1 sinistra .. +1 dextra */
} SonusLociVox;

nomen structura {
    f32 aula;        /* 0..1 magnitudo (SonusReverberatioForma) */
    f32 mollities;   /* 0..1 acuta absorbentur */
    f32 missio;      /* 0..1 pars vocum singularum ad aulam */
} SonusLociAula;

nomen structura {
    constans SonusLociStratum* strata;
                          i32  numerus;
                         Sors  sors;
                          b32  motum;   /* promotum aut statim */
                          f32  lucra[SONUS_LOCI_STRATA_MAXIMA];
                          f32  morae[SONUS_LOCI_STRATA_MAXIMA];
                 SonusLociVox  voces[SONUS_LOCI_VOCES_MAXIMAE];
                          i32  vocum;
                SonusLociAula  aula;
} SonusLoci;

/* tabula ordinaria (immutabilis); numerus in *numerus si non NIHIL */
constans SonusLociStratum*
sonus_loci_strata_ordinaria (
    i32* numerus);

/* FALSUM (nihil scriptum) si s aut strata NIHIL, numerus 0 aut supra
 * SONUS_LOCI_STRATA_MAXIMA. Lucra 0; tabula a vocante servatur */
b32
sonus_loci_parare (
                    SonusLoci* s,
    constans SonusLociStratum* strata,
                          i32  numerus,
                          i64  semen);

/* PURA: meta lucri strati in loco (0 si alterutrum NIHIL) */
f32
sonus_loci_meta (
    constans SonusLociStratum* stratum,
      constans SonusLociLocus* locus);

/* PURA: aula loci */
SonusLociAula
sonus_loci_aula_loci (
    constans SonusLociLocus* locus);

/* tempus promovere: lucra et aula leniter ad metas, voces singulae
 * numerantur. secundae non positivae: nihil fit. Vocatio PRIMA post
 * parare metas statim sumit (nulla ascensio ab silentio) */
vacuum
sonus_loci_promovere (
                  SonusLoci* s,
    constans SonusLociLocus* locus,
                        f32  secundae);

/* lucra et aula STATIM ad metas (mutatio temporis anni sub velo);
 * voces exspectantes delentur */
vacuum
sonus_loci_statim (
                  SonusLoci* s,
    constans SonusLociLocus* locus);

/* lucrum praesens strati; 0 si index extra tabulam aut s NIHIL */
f32
sonus_loci_lucrum (
    constans SonusLoci* s,
                   i32  index);

/* vocem singulam proximam haurire; FALSUM si nulla */
b32
sonus_loci_vocem_haurire (
       SonusLoci* s,
    SonusLociVox* vox);


/* ==================================================
 * VOCES EX PLAGULA SECARE
 * ================================================== */

/* pars plagulae in qua vox una sonat (quadra mono) */
nomen structura {
    i32 initium;
    i32 longitudo;
} SonusLociSegmentum;

/* Plagula longa cum pluribus vocibus (bubo quinquies clamans supra
 * gryllos) in voces singulas secatur. Vis per fenestras decimae
 * secundae mensuratur; solum = vis media fenestrarum quietiorum;
 * fenestra sonat si vis eius solum SONUS_LOCI_SECTIO_LIMEN vicibus
 * superat. Fenestrae sonantes hiatu minore quam SONUS_LOCI_SECTIO_
 * HIATUS secundae iunguntur; vox brevior quam SONUS_LOCI_SECTIO_MINIMA
 * neglegitur; utrimque SONUS_LOCI_SECTIO_MARGO additur (intra fines).
 * Pura: nihil allocat, plagulam non mutat. Redde: numerus segmentorum
 * scriptorum (ad 'maxima'; ulteriora omittuntur); 0 si argumenta
 * prava aut nihil supra solum eminet. */
#define SONUS_LOCI_SECTIO_LIMEN   2.5f
#define SONUS_LOCI_SECTIO_HIATUS  1.0f
#define SONUS_LOCI_SECTIO_MINIMA  0.8f
#define SONUS_LOCI_SECTIO_MARGO   0.3f

i32
sonus_loci_voces_secare (
          constans f32* exempla,
                   i32  quadra,
                   i32  frequentia,
    SonusLociSegmentum* segmenta,
                   i32  maxima);

/*
 * AEQUATIO PLAGULARUM. Plagulae diversae vi valde diversa veniunt, et
 * vis media plana fallit: murmur grave multum valet, parum auditur.
 *
 * sonus_loci_vis - vis media plagulae mono UT AURIS EAM PENSAT: per
 * fasciam inter SONUS_LOCI_VIS_GRAVIS et SONUS_LOCI_VIS_ACUTA Hz
 * (filtra singulorum polorum). Pura. Redde: 0 si argumenta prava.
 */
#define SONUS_LOCI_VIS_GRAVIS    500.0f
#define SONUS_LOCI_VIS_ACUTA  6000.0f

f32
sonus_loci_vis (
    constans f32* exempla,
             i32  quadra,
             i32  frequentia);

/*
 * sonus_loci_aequare - plagulam in loco ad vim 'meta' (ut
 * sonus_loci_vis) ducere
 *
 * Factor tribus finibus cohibetur:
 *   - SONUS_LOCI_AEQUARE_LUCRUM: plagula fere tacens tacens manet
 *     (sibilus instrumenti non fit sonus);
 *   - vis plana post factorem non supra SONUS_LOCI_AEQUARE_VIS
 *     (murmur grave mixturam non implet);
 *   - apex non supra SONUS_LOCI_AEQUARE_SUPRA vices
 *     SONUS_LOCI_AEQUARE_APEX.
 * Deinde apices supra SONUS_LOCI_AEQUARE_MOLLE molliter rotundantur,
 * numquam supra SONUS_LOCI_AEQUARE_APEX: crepitus rari plagulam totam
 * non iam deprimunt.
 *
 * Redde: factor adhibitus; 0 (plagula intacta) si argumenta prava aut
 * plagula tacet
 */
#define SONUS_LOCI_AEQUARE_LUCRUM  100.0f
#define SONUS_LOCI_AEQUARE_VIS     0.2f
#define SONUS_LOCI_AEQUARE_APEX    0.9f
#define SONUS_LOCI_AEQUARE_MOLLE   0.5f
#define SONUS_LOCI_AEQUARE_SUPRA   4.0f

f32
sonus_loci_aequare (
    f32* exempla,
    i32  quadra,
    i32  frequentia,
    f32  meta);

/*
 * sonus_loci_fontem_locare - fons soni in mundo (ovis balans): lucrum
 * et positio ex loco eius
 *
 * @dx, @d_z:         fons minus auditor, in plano
 * @ante_x, @ante_z: quo auditor spectat (longitudo quaelibet; nulla:
 *                   positio 0). Dextrum est (-ante_z, ante_x).
 * @prope:           intra hanc distantiam lucrum I
 * @procul:          ab hac distantia lucrum 0
 *
 * Lucrum ultra 'prope' ut prope / distantia cadit, et per quartam
 * ultimam ante 'procul' ad 0 evanescit. Positio: -1 sinistra .. +1
 * dextra, per SONUS_LOCI_FONTIS_LATITUDO contracta; fons intra
 * 'prope' ad medium trahitur. Pura; exitus NIHIL esse possunt;
 * argumenta prava: utrumque 0.
 */
#define SONUS_LOCI_FONTIS_LATITUDO  0.8f

vacuum
sonus_loci_fontem_locare (
    f32  dx,
    f32  d_z,
    f32  ante_x,
    f32  ante_z,
    f32  prope,
    f32  procul,
    f32* lucrum,
    f32* positio);

#endif /* SONUS_LOCI_H */
