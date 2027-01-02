/* statua_pictrix.c - vide include/statua_pictrix.h
 *
 * TRES TABULAE: inscriptiones (statua -> geometria et texturae eius),
 * geometriae (par copiarum, numerus tenentium) et texturae (numerus
 * tenentium). Geometria et textura per friationem contenti
 * agnoscuntur: duae friationes XXXII bitorum et mensurae. Tabulae
 * parvae sunt et ordine perlustrantur.
 *
 * PICTIONES: partes visae colliguntur, per clavem (facies, statua,
 * pars) ordinantur, et partes eiusdem clavis UNA pictio fiunt cum
 * instantiis - matrix rete -> oculus per instantiam in copia
 * mutabili una, semel per quadrum missa.
 *
 * NORMALIS faciei in umbratore pixelorum ex derivatis loci oculi fit:
 * semper ad oculum spectat, ut pictor programmatus tergum materiae
 * bilateralis vertit. Ergo copia verticum normales non fert.
 *
 * DUAE VIAE: plana (statua_pictrix_pingere), eadem pictura ac pictor
 * programmatus, in visum currentem; et lucis
 * (statua_pictrix_scaenam_pingere) per ordinem transituum: umbrae
 * (tabula umbrarum solis), caelum, scaena in metam lucis linearis,
 * nebula, tonus in fenestram.
 *
 * UMBRATORES HLSL hic manu scripti (gradus VI consilii linguam unam
 * afferet). */
#include "statua_pictrix.h"
#include "statua_textus.h"
#include "statua_pictrix_umbratores.h"
#include "stereometria.h"
#include "chorda.h"
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define VERTEX_OCTETI     XX      /* locus III, s t II: f32 */
#define INSTANTIA_OCTETI  LXIV    /* matrix rete -> oculus */
#define SINE_INDICE       (-1)
#define HOROLOGIUM_ORDINIS  I     /* loci I .. XIII pictricis */
/* arca lucis supra sphaeram umbrarum ad solem producta, in radiis:
 * quod altum stat et extra sphaeram est umbram in eam iacit */
#define UMBRARUM_ALTITUDO    2.0f
/* profunditas accipientis ad lucem mota, in pixelis tabulae */
#define UMBRARUM_INCLINATIO  1.0f

#define FACIES_ANTERIOR   ZEPHYRUM
#define FACIES_POSTERIOR  I
#define FACIES_AMBAE      II
#define FACIES_NUMERUS    III

/* frondes cedentes: quod sphaera sua hinc abest certe non tangitur
 * (fronde_excisum in communis.umbrator; ventus incluso) */
#define FRONDIUM_PROPE    7.5f      /* ab oculo */
#define FRONDIUM_LATUS    4.5f      /* a linea ad personam */

nomen structura {
    i32 friatio_a;
    i32 friatio_b;
    i32 mensura_a;
    i32 mensura_b;
} Clavis;

/* imago immutabilis cuius clavis iam nota est */
nomen structura {
    constans vacuum* pixela;
             Clavis  clavis;
} ImagoFida;

nomen structura {
          Clavis clavis;
    PictrixCopia vertices;
    PictrixCopia indices;       /* indices statuae, deinde iidem per
                                 * loca sola (statua_textus.h) */
             i32 umbrarum;      /* index primus partis alterius */
             i32 tenentes;      /* 0: locus liber */
             b32 mutabilis;     /* unius statuae, vertices ordine eius;
                                 * clavis vacua (nulli aequalis) */
} Geometria;

nomen structura {
            Clavis  clavis;
    PictrixTextura  textura;
               i32  tenentes;
       constans i8* fons;       /* pixela statuae inscriptae: qui eadem
                                 * monstrat, contentum non relegit.
                                 * NIHIL: ignota */
               s32 fontis_locus;  /* inscriptio cuius pixela sunt */
} TexturaParata;

nomen structura {
    constans Statua* statua;        /* NIHIL: locus liber */
                s32  geometria;     /* SINE_INDICE: nihil pingit */
                s32* texturae;      /* statua->texturarum indices */
                i32  texturarum;
                i32  capacitas;     /* indices allocati: locus iterum
                                     * usus eos servat */
      StatuaSphaera* sphaerae;      /* partium; item servantur */
                i32  sphaerarum;    /* allocatae */
                b32  sphaeratae;    /* computatae pro hac statua */
                i32  numerus;       /* paratae aut renovatae: nullus
                                     * bis datur (sigilla focorum) */
} Inscriptio;

/* trunci umbratorum: structurae GENERATAE ex lib/umbratores (quid
 * quodque membrum ferat ibi scriptum est). Via plana initium trunci
 * quadri tantum legit. */
nomen UmbratorCommunisQuadrum  TruncusQuadri;    /* b0 */
nomen UmbratorCommunisPropria  Propria;          /* b3: materia */
nomen UmbratorCaelumCaelum     PropriaCaeli;     /* b3: caelum */
nomen UmbratorNebulaNebula     PropriaNebulae;   /* b3: nebula */
nomen UmbratorUndaeAqua PropriaAquae;    /* b3: aqua,
                                                  * flumen */
nomen UmbratorTonusTonus       PropriaToni;      /* b3: tonus */
nomen UmbratorAciesAcies       PropriaAciei;     /* b3: acies */

/* pars visa ante ordinationem */
/* cubi focorum: facies per focum, focus prope, tangens dimidii campi
 * (supra I: discus lectionum ultra marginem faciei exit) */
#define FOCI_FACIERUM  VI
#define FOCI_PROPE     0.04f
#define FOCI_TANGENS   1.17f
#define FOCI_TRUNCI    (STATUA_PICTRIX_FOCI_MAXIMI * FOCI_FACIERUM)
#define FOCI_LINEAE    XVI       /* foci unius columnae atlantis: ut
                                  * foci_umbrosi.umbrator */
#define FOCI_CELLAE    256u      /* series foci_cellae */
#define FOCI_COPIA     IV        /* instantiae facierum: quoties
                                  * pictionum_maximum */
#define FOCI_MOROSAE   XII       /* facies veteres quae uno quadro
                                  * renovantur, cum foci densi sunt */

nomen structura {
    i32 sigillum;       /* omnium quae in faciem umbram iaciunt */
    b32 plena;
    b32 viva;           /* hoc quadro focum habet */
} FociFacies;

/* res quae umbram iacit, ut facies de ea iudicet */
nomen structura {
    f32 medium[III];
    f32 radius;         /* minus ZEPHYRO: ubique */
    i32 sigillum;
} FociRes;

nomen structura {
    i32 clavis;         /* facies, inscriptio, pars */
    i32 ordo;           /* ordo collectionis: matrix, sors parium */
} Visa;

/* FORMA TOTA: sphaera omnium partium statuae sub matricibus nodorum,
 * in spatio statuae. Inter locatas eiusdem quadri quae easdem matrices
 * monstrant (arbores, saxa, muri) semel computatur */
nomen structura {
    constans StereometriaMatrix* matrices;
         constans StatuaSphaera* sphaerae;
                            i32  cursus;    /* rerum_cursus cum facta
                                             * est; alius: vetus */
                            i32 partium;   /* in retibus nodorum */
                            f32 medium[III];
                            f32 radius;
                            f32 motus;     /* venti maximus */
} FormaTota;

/* LOCATA PARATA: quod de locata quaque semel per quadrum scitur,
 * antequam oculus, sol et foci eam cribrant. Series plana: pleraeque
 * locatae hic solum leguntur, statuae earum numquam */
nomen structura {
    f32 medium[III];    /* in mundo */
    f32 radius;         /* minus ZEPHYRO: ignotus, partes iudicandae */
    f32 motus;          /* quantum ventus partem ullam moveat */
    s32 inscriptio;     /* SINE_INDICE: nondum parata */
    i32 partium;
} LocataParata;

/* sphaera locatae totius: rotundatio numerorum et locorum mundi
 * procul ab origine (f32) non excludat quod pars ipsa servaret */
#define TOTIUS_CAUTIO  1.001f
#define TOTIUS_MARGO   0.05f

/* axes matricis recti habentur infra hunc quadratum cosinus */
#define AXIUM_CAUTIO  0.000001f

/* partes quarum sphaerae in acervo tenentur */
#define SPHAERULAE_MAXIMAE  CXXVIII

/* situlae inscriptionum: potentia duorum */
#define SITULAE  8192u

/* octeti verticis scintillae: f32 XI */
#define SCINTILLAE_GRESSUS  44

structura StatuaPictrix {
             Pictrix* pictrix;
           FormaTota* formae;        /* per inscriptionem */
        LocataParata* paratae;       /* ordine locatarum vocantis */
                 i32  paratarum_capacitas;
                 i32  rerum_cursus;
                 b32  sine_tabulis;  /* pictionis lucis currentis */
             Piscina* piscina;
    PictrixApparatus  plani[FACIES_NUMERUS];
    PictrixApparatus  lucidi[FACIES_NUMERUS];    /* sine lucernis */
    PictrixApparatus  lucerni[FACIES_NUMERUS];   /* cum lucernis aut
                                 * luce a parietibus reddita */
                 b32 lucernis_utendum;          /* hoc quadro */
    /* PROFUNDITAS PRAEVIA: res quae nihil excidunt primum sine colore
     * pinguntur (praevii), deinde ut lucidi (solidi); ita focis
     * densis pixela sola quae videntur illuminantur. Cum primum
     * petuntur struuntur */
    PictrixApparatus  praevii[FACIES_NUMERUS];
    PictrixApparatus  solidi[FACIES_NUMERUS];
       PictrixPictio* praeviae;
                 i32  praeviarum;
                 b32  solidi_negati;
                 b32  velum_adest;      /* item */
                 b32  frondes_adsunt;   /* item */
  StereometriaVector  frondium_scopus;  /* persona in mundo */
                 b32  parvis_cedendum;  /* item */
                 b32  solidis_utendum;
                 b32  foramen_adest;    /* huius quadri */
                 b32  herbae_tingunt;   /* item: colorant virides */
    PictrixApparatus  simplices[FACIES_NUMERUS];  /* cum primum
                                 * qualitas eos petit creantur */
     PictrixApparatus  umbrosi[FACIES_NUMERUS];
     PictrixApparatus  herbosi[FACIES_NUMERUS];
     PictrixApparatus  herbae_focorum[FACIES_NUMERUS];
                 b32  herbis_foci;      /* hoc quadro herba focos legit */
     PictrixApparatus  caelum;
     PictrixApparatus  nebula;
     PictrixApparatus  aqua;
     PictrixApparatus  flumen;
     PictrixApparatus  vapor;
     PictrixApparatus  scintilla;
     PictrixApparatus  tonus;
     PictrixApparatus  acies;
          PictrixOrdo* ordo;
StatuaPictrixQualitas  qualitas;
         PictrixCopia  truncus;
         PictrixCopia  instantiae;
         PictrixCopia  truncus_umbrarum;
         PictrixCopia  instantiae_umbrarum;
            Geometria  geometriae[STATUA_PICTRIX_STATUAE_MAXIMAE];
        TexturaParata  texturae[STATUA_PICTRIX_TEXTURAE_MAXIMAE];
            ImagoFida  fidae[STATUA_PICTRIX_FIDAE_MAXIMAE];
                  i32  fidarum;
      constans Statua* observatae[STATUA_PICTRIX_OBSERVATAE_MAXIMAE];
                  i32  observatarum;
    /* texturae ante statuas suas traditae (-_texturam_praesumere) */
                  s32 praesumptae[STATUA_PICTRIX_PRAESUMPTAE_MAXIMAE];
                  i32 praesumptarum;
           Inscriptio inscriptiones[STATUA_PICTRIX_STATUAE_MAXIMAE];
                  i32 paratarum;    /* numerus ultimus datus */
                 /* inscriptiones per statuam: caput catenae cuiusque
                  * situlae et proxima in catena (index + I; ZEPHYRUM:
                  * finis). Infra 'summas' loci usi omnes sunt */
                 i32  situlae[SITULAE];
                 i32  proximae[STATUA_PICTRIX_STATUAE_MAXIMAE];
                 i32  geometriarum_summa;
                 i32  texturarum_summa;
       PictrixPictio* pictiones;
             Propria* propria;
       PictrixPictio* pictiones_umbrarum;
             Propria* propria_umbrarum;
                Visa* visae;
                Visa* visae_alterae;    /* digestioni; permutantur */
                 f32* matrices;         /* ordine collectionis */
                 f32* matrices_ordinatae;
                 i32  pictionum_maximum;
                 /* quadrum lucis currens (transitus ea legunt) */
                 i32 pictionum;
                 i32 pictae;
                 i32 umbrantium;
        PropriaCaeli propria_caeli;
      PropriaNebulae propria_nebulae;
        PropriaAquae propria_aquae;
                 b32 aqua_adest;
      PictrixTextura aquae_librae;
        PictrixCopia fluminum_vertices;
        PictrixCopia fluminum_indices;
                 i32 fluminum_indicum;
                 b32 perforans;    /* puteus luce datus apertus est */
                 b32 fluentia;     /* aqua fluens ut flumen
                                     * pingitur, non ut statua */
        PictrixCopia  vaporum_vertices;    /* nostrae */
        PictrixCopia  vaporum_indices;
                 i32* vaporum_ordo;        /* indices, ad copiam */
                 f32* vaporum_numeri;      /* vertices quadri */
                 i32  vaporum;
        PictrixCopia  scintillarum_vertices;    /* indices vaporum
                                 * valent: quadrata */
                 f32* scintillarum_numeri;
                 i32  scintillarum;
         PropriaToni  propria_toni;
        PropriaAciei  propria_aciei;
                 /* umbrae focorum: res earum creantur cum primum
                  * focus umbrosus venit */
                 b32  foci_parati;
                 i32  foci_capaces;  /* quot foci atlas capiat */
                 i32  foci_latus;    /* faciei, pixela */
                 i32  focorum;       /* hoc quadro umbrosi */
        PictrixCopia  trunci_focorum[FOCI_TRUNCI];
        PictrixCopia  instantiae_focorum;
       PictrixPictio* pictiones_focorum;
             Propria* propria_focorum;
                 /* FACIES QUAEQUE SUA SOLUM PINGIT: instantiae et
                  * pictiones facierum continuae, et ubi quaeque
                  * facies incipiat */
             FociRes* sphaerae_focorum;    /* ut visae collectae */
                 f32* matrices_facierum;
       PictrixPictio* pictiones_facierum;
                 i32  facies_prima[FOCI_TRUNCI];
                 i32  facies_pictiones[FOCI_TRUNCI];
                 i32  foci_cursus;         /* facies proxime renovanda */
                 /* UMBRAE MANENT: locus atlantis cuique foco datus, et
                  * ex quibus rebus facies eius picta sit */
     PictrixApparatus purgator;
                  f32 foci_loci[STATUA_PICTRIX_FOCI_MAXIMI][IV];
           FociFacies foci_facies[FOCI_TRUNCI];
                  b32 foci_visi[STATUA_PICTRIX_FOCI_MAXIMI];
                                          /* quadro priore */
                  b32 foci_petiti[FOCI_TRUNCI];  /* hoc quadro */
                  i32 foci_petitorum;
       PictrixTextura resultus;
                  b32 acies_adest;   /* lux eam petit */
                  b32 acies_picta;   /* transitus hoc quadro pinxit:
                                     * tonus metam hebetem legit */
};

/* Umbratores: fontes in directorio lib/umbratores (lingua
 * umbratorum, project-specs/umbrator-spec.md); textus HLSL eorum in
 * lib/statua_pictrix_umbratores.c GENERATUR
 * (./tools/umbratores_generare.sh). */


/* ==================================================
 * Claves
 * ================================================== */

interior b32
_claves_aequales (
    constans Clavis* a,
    constans Clavis* b)
{
    redde a->friatio_a == b->friatio_a && a->friatio_b == b->friatio_b
        && a->mensura_a == b->mensura_a && a->mensura_b == b->mensura_b;
}

/* geometria: loci, coordinatae, indices */
interior Clavis
_clavis_geometriae (
    constans Statua* s)
{
    Clavis c;

    si (s->textus)
    {
        c.friatio_a = s->textus->friatio_a;
        c.friatio_b = s->textus->friatio_b;
    }
    alioquin
    {
        statua_geometriam_friare(s, &c.friatio_a, &c.friatio_b);
    }
    c.mensura_a = s->verticum;
    c.mensura_b = s->indicum;
    redde c;
}

interior Clavis
_clavis_texturae (
    constans Imago* imago)
{
    Clavis c;

    c.friatio_a = I;
    c.friatio_b = II;
    statua_verba_miscere(imago->pixela,
        imago->latitudo * imago->altitudo,
        &c.friatio_a, &c.friatio_b);
    c.mensura_a = imago->latitudo;
    c.mensura_b = imago->altitudo;
    redde c;
}

interior Clavis
_clavis_nota (
    constans StatuaPictrix* sp,
            constans Imago* imago)
{
    i32 k;

    per (k = ZEPHYRUM; k < sp->fidarum; k++)
    {
        si (   sp->fidae[k].pixela == (constans vacuum*)imago->pixela
            && sp->fidae[k].clavis.mensura_a == imago->latitudo
            && sp->fidae[k].clavis.mensura_b == imago->altitudo)
        {
            redde sp->fidae[k].clavis;
        }
    }
    redde _clavis_texturae(imago);
}

b32
statua_pictrix_imagini_fidere (
    StatuaPictrix* sp,
   constans Imago* imago)
{
    Clavis clavis;

    si (!sp || !imago || !imago->pixela)
    {
        redde FALSUM;
    }
    clavis = _clavis_nota(sp, imago);
    si (sp->fidarum >= STATUA_PICTRIX_FIDAE_MAXIMAE)
    {
        redde FALSUM;
    }
    sp->fidae[sp->fidarum].pixela = (constans vacuum*)imago->pixela;
    sp->fidae[sp->fidarum].clavis = clavis;
    sp->fidarum++;
    redde VERUM;
}

b32
statua_pictrix_observare (
      StatuaPictrix* sp,
    constans Statua* statua)
{
    si (   !sp || !statua
        || sp->observatarum >= STATUA_PICTRIX_OBSERVATAE_MAXIMAE)
    {
        redde FALSUM;
    }
    sp->observatae[sp->observatarum++] = statua;
    redde VERUM;
}

vacuum
statua_pictrix_neglegere (
      StatuaPictrix* sp,
    constans Statua* statua)
{
    i32 k;

    per (k = ZEPHYRUM; sp && k < sp->observatarum; k++)
    {
        si (sp->observatae[k] == statua)
        {
            sp->observatae[k] = sp->observatae[--sp->observatarum];
            redde;
        }
    }
}

interior b32
_observatur (
    constans StatuaPictrix* sp,
           constans Statua* statua)
{
    i32 k;

    per (k = ZEPHYRUM; k < sp->observatarum; k++)
    {
        si (sp->observatae[k] == statua)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}


/* ==================================================
 * Tabulae
 * ================================================== */

interior i32
_situla (
    constans Statua* statua)
{
    memoriae_index a = (memoriae_index)statua;

    redde (i32)(((a >> IV) ^ (a >> XVII)) & (SITULAE - I));
}

interior s32
_inscriptionem_quaerere (
    constans StatuaPictrix* sp,
           constans Statua* statua)
{
    i32 k = sp->situlae[_situla(statua)];

    dum (k > ZEPHYRUM)
    {
        si (sp->inscriptiones[k - I].statua == statua)
        {
            redde (s32)(k - I);
        }
        k = sp->proximae[k - I];
    }
    redde SINE_INDICE;
}

/* locus liber infimus */
interior s32
_inscriptionem_liberam (
    constans StatuaPictrix* sp)
{
    s32 k;

    per (k = ZEPHYRUM; k < STATUA_PICTRIX_STATUAE_MAXIMAE; k++)
    {
        si (!sp->inscriptiones[k].statua)
        {
            redde k;
        }
    }
    redde SINE_INDICE;
}

interior vacuum
_inscriptionem_nectere (
      StatuaPictrix* sp,
                s32  locus,
    constans Statua* statua)
{
    i32 s = _situla(statua);

    sp->inscriptiones[locus].statua  = statua;
    sp->proximae[locus]              = sp->situlae[s];
    sp->situlae[s]                   = (i32)locus + I;
}

interior vacuum
_inscriptionem_solvere (
    StatuaPictrix* sp,
              s32  locus)
{
    i32* k = &sp->situlae[_situla(sp->inscriptiones[locus].statua)];

    dum (*k > ZEPHYRUM && *k != (i32)locus + I)
    {
        k = &sp->proximae[*k - I];
    }
    si (*k > ZEPHYRUM)
    {
        *k = sp->proximae[locus];
    }
    sp->proximae[locus] = ZEPHYRUM;
}

interior vacuum
_texturam_dimittere (
    StatuaPictrix* sp,
              s32  index)
{
    TexturaParata* t;

    si (index < ZEPHYRUM)
    {
        redde;
    }
    t = &sp->texturae[index];
    si (t->tenentes > ZEPHYRUM && --t->tenentes == ZEPHYRUM)
    {
        pictrix_texturam_solvere(sp->pictrix, t->textura);
        memset(t, ZEPHYRUM, magnitudo(*t));
    }
}

interior vacuum
_geometriam_dimittere (
    StatuaPictrix* sp,
              s32  index)
{
    Geometria* g;

    si (index < ZEPHYRUM)
    {
        redde;
    }
    g = &sp->geometriae[index];
    si (g->tenentes > ZEPHYRUM && --g->tenentes == ZEPHYRUM)
    {
        pictrix_copiam_solvere(sp->pictrix, g->vertices);
        pictrix_copiam_solvere(sp->pictrix, g->indices);
        memset(g, ZEPHYRUM, magnitudo(*g));
    }
}

/* pixela RGBA per dimidia minuere donec latus utrumque maximum non
 * superat: medium IV pixelorum, color per alpha ponderatus (pixela
 * vacua colorem non dant). Redde: pixela nova (vocans per free
 * solvit) et mensuras novas; NIHIL si memoria deficit (mensurae tum
 * manent) */
interior i32*
_pixela_minuere (
    constans i32* pixela,
             i32* latitudo,
             i32* altitudo,
             i32  maximum)
{
              i32  l     = *latitudo;
              i32  a     = *altitudo;
     constans i32* fons  = pixela;
              i32* meta = (i32*)malloc((memoriae_index)l * a
                  * magnitudo(i32));

    si (!meta)
    {
        redde NIHIL;
    }
    dum (l > maximum || a > maximum)
    {
        i32 nova_l     = l > I ? l / II : I;
        i32 nova_a     = a > I ? a / II : I;
        i32 gressus_x  = l > I ? II : I;
        i32 gressus_y  = a > I ? II : I;
        i32 x;
        i32 y;

        /* meta numquam ultra fontem currit: in eadem serie licet */
        per (y = ZEPHYRUM; y < nova_a; y++)
        {
            per (x = ZEPHYRUM; x < nova_l; x++)
            {
                i32 summa[III];
                i32 alpha = ZEPHYRUM;
                i32 k;
                i32 c;

                memset(summa, ZEPHYRUM, magnitudo(summa));
                per (k = ZEPHYRUM; k < IV; k++)
                {
                    i32 p = fons[(y * gressus_y + (k >> I)
                        * (gressus_y - I)) * l + x * gressus_x
                        + (k & I) * (gressus_x - I)];
                    i32 q = p >> XXIV;

                    alpha += q;
                    per (c = ZEPHYRUM; c < III; c++)
                    {
                        summa[c] += ((p >> (c * VIII)) & 0xffu) * q;
                    }
                }
                meta[y * nova_l + x] = (alpha / IV) << XXIV;
                per (c = ZEPHYRUM; c < III && alpha; c++)
                {
                    meta[y * nova_l + x] |= (summa[c] / alpha)
                        << (c * VIII);
                }
            }
        }
        l     = nova_l;
        a     = nova_a;
        fons  = meta;
    }
    *latitudo = l;
    *altitudo = a;
    redde meta;
}

/* textura contenti dati: inventa aut creata; SINE_INDICE si negata */
interior s32
_texturam_tenere (
    StatuaPictrix* sp,
    constans Imago* imago,
               b32  gradus,
               s32  locus)
{
    constans i32* pixela;
             i32  latitudo = imago->latitudo;
             i32  altitudo = imago->altitudo;
          Clavis  clavis;
             s32  liber = SINE_INDICE;
             s32  k;

    si (   !imago->pixela || imago->latitudo == ZEPHYRUM
        || imago->altitudo == ZEPHYRUM)
    {
        redde SINE_INDICE;
    }
    /* statua inscripta vivit et non mutatur: pixela quae ea monstrat
     * iterum legenda non sunt */
    per (k = ZEPHYRUM; k < STATUA_PICTRIX_TEXTURAE_MAXIMAE
        && k < (s32)sp->texturarum_summa; k++)
    {
        si (   sp->texturae[k].tenentes > ZEPHYRUM
            && sp->texturae[k].fons             == imago->pixela
            && sp->texturae[k].clavis.mensura_a == latitudo
            && sp->texturae[k].clavis.mensura_b == altitudo)
        {
            sp->texturae[k].tenentes++;
            redde k;
        }
    }
    commentarius_incipere(pictrix_commentarii_linea(sp->pictrix),
        "texturae clavis");
    clavis = _clavis_nota(sp, imago);
    commentarius_finire(pictrix_commentarii_linea(sp->pictrix));
    per (k = ZEPHYRUM; k < STATUA_PICTRIX_TEXTURAE_MAXIMAE
        && k <= (s32)sp->texturarum_summa; k++)
    {
        si (sp->texturae[k].tenentes == ZEPHYRUM)
        {
            si (liber < ZEPHYRUM)
            {
                liber = k;
            }
            perge;
        }
        si (_claves_aequales(&sp->texturae[k].clavis, &clavis))
        {
            sp->texturae[k].tenentes++;
            si (!sp->texturae[k].fons)
            {
                sp->texturae[k].fons          = imago->pixela;
                sp->texturae[k].fontis_locus  = locus;
            }
            redde k;
        }
    }
    si (liber < ZEPHYRUM)
    {
        redde SINE_INDICE;
    }
    pixela = (constans i32*)(constans vacuum*)imago->pixela;
    si (   sp->qualitas.texturae_latus > ZEPHYRUM
        && (latitudo > sp->qualitas.texturae_latus
            || altitudo > sp->qualitas.texturae_latus))
    {
        i32* minuta = _pixela_minuere(pixela, &latitudo, &altitudo,
            sp->qualitas.texturae_latus);

        sp->texturae[liber].textura = pictrix_texturam_creare(
            sp->pictrix, "statua: textura minuta", latitudo, altitudo,
            PICTRIX_TEXTURA_RGBA8, gradus, minuta ? minuta : pixela);
        free(minuta);
    }
    alioquin
    {
        sp->texturae[liber].textura = pictrix_texturam_creare(
            sp->pictrix, "statua: textura", latitudo, altitudo,
            PICTRIX_TEXTURA_RGBA8, gradus, pixela);
    }
    si (sp->texturae[liber].textura.ansa == ZEPHYRUM)
    {
        redde SINE_INDICE;
    }
    sp->texturae[liber].clavis        = clavis;
    sp->texturae[liber].tenentes      = I;
    sp->texturae[liber].fons          = imago->pixela;
    sp->texturae[liber].fontis_locus  = locus;
    si ((i32)liber >= sp->texturarum_summa)
    {
        sp->texturarum_summa = (i32)liber + I;
    }
    redde liber;
}

/* geometria statuae: inventa aut creata; SINE_INDICE si negata */
interior s32
_geometriam_tenere (
      StatuaPictrix* sp,
    constans Statua* s)
{
  CommentariiLinea* linea = pictrix_commentarii_linea(sp->pictrix);
            Clavis  clavis;
    PiscinaNotatio  nota;
      StatuaTextus  textus;
               s32  liber  = SINE_INDICE;
               s32  k;
               b32  factus = VERUM;

    commentarius_incipere(linea, "geometriae clavis");
    clavis = _clavis_geometriae(s);
    commentarius_finire(linea);
    per (k = ZEPHYRUM; k < STATUA_PICTRIX_STATUAE_MAXIMAE
        && k <= (s32)sp->geometriarum_summa; k++)
    {
        si (sp->geometriae[k].tenentes == ZEPHYRUM)
        {
            si (liber < ZEPHYRUM)
            {
                liber = k;
            }
            perge;
        }
        si (_claves_aequales(&sp->geometriae[k].clavis, &clavis))
        {
            sp->geometriae[k].tenentes++;
            redde k;
        }
    }
    si (liber < ZEPHYRUM)
    {
        redde SINE_INDICE;
    }
    /* textus ab operario factus, aut hic in memoria temporaria:
     * machina eum copiat, deinde memoria redditur (aliter quaeque
     * statua parata piscinam pictricis in perpetuum auget) */
    nota = piscina_notare(sp->piscina);
    si (s->textus)
    {
        textus = *s->textus;
    }
    alioquin
    {
        commentarius_incipere(linea, "vertices coniungere");
        factus = statua_textum_struere(s, sp->piscina, &textus);
        commentarius_finire(linea);
    }
    si (!factus)
    {
        piscina_reficere(sp->piscina, nota);
        redde SINE_INDICE;
    }
    sp->geometriae[liber].vertices = pictrix_copiam_creare(sp->pictrix,
        "statua: vertices", PICTRIX_COPIA_VERTICUM, textus.vertices,
        textus.verticum * VERTEX_OCTETI, FALSUM);
    sp->geometriae[liber].indices = pictrix_copiam_creare(sp->pictrix,
        "statua: indices", PICTRIX_COPIA_INDICUM, textus.indices,
        s->indicum * II * (i32)magnitudo(i32), FALSUM);
    sp->geometriae[liber].umbrarum = s->indicum;
    piscina_reficere(sp->piscina, nota);
    si (   sp->geometriae[liber].vertices.ansa == ZEPHYRUM
        || sp->geometriae[liber].indices.ansa  == ZEPHYRUM)
    {
        pictrix_copiam_solvere(sp->pictrix,
            sp->geometriae[liber].vertices);
        pictrix_copiam_solvere(sp->pictrix,
            sp->geometriae[liber].indices);
        memset(&sp->geometriae[liber], ZEPHYRUM, magnitudo(Geometria));
        redde SINE_INDICE;
    }
    sp->geometriae[liber].clavis    = clavis;
    sp->geometriae[liber].tenentes  = I;
    si ((i32)liber >= sp->geometriarum_summa)
    {
        sp->geometriarum_summa = (i32)liber + I;
    }
    redde liber;
}


/* ==================================================
 * Transitus viae lucis
 * ================================================== */

interior vacuum
_triangulum_pingere (
    constans PictrixTransitus* t,
             PictrixApparatus  apparatus,
              constans vacuum* propria,
                          i32  mensura)
{
    PictrixPictio pictio;

    memset(&pictio, ZEPHYRUM, magnitudo(pictio));
    pictio.apparatus        = apparatus;
    pictio.numerus          = III;
    pictio.texturae[0]      = t->lectae[ZEPHYRUM];
    pictio.captores[0]      = PICTRIX_CAPTOR_PUNCTUM;
    pictio.propria          = propria;
    pictio.propria_mensura  = mensura;
    (vacuum)pictrix_pingere(t->pictrix, &pictio, I);
}

interior vacuum
_transitus_caeli (
    constans PictrixTransitus* t)
{
    StatuaPictrix* sp = (StatuaPictrix*)t->contextus;

    _triangulum_pingere(t, sp->caelum, &sp->propria_caeli,
        (i32)magnitudo(sp->propria_caeli));
}

/* ordines matricis quae radium mundi in caelum stellarum vertit:
 * gyrus INVERSUS (angulus negatus) circa axem lucis. Axis nullus:
 * identitas */
interior vacuum
_gyrum_stellarum (
                 PropriaCaeli* p,
    constans StatuaPictrixLux* l)
{
    f32 axis_x = l->stellarum_axis[0];
    f32 axis_y = l->stellarum_axis[I];
    f32 axis_z = l->stellarum_axis[II];
    f32 m = (f32)sqrt((f64)(axis_x * axis_x + axis_y * axis_y
        + axis_z * axis_z));
    f32 c = 1.0f;
    f32 s = 0.0f;

    si (m > 0.0001f)
    {
        axis_x  /= m;
        axis_y  /= m;
        axis_z  /= m;
        c       = (f32)cos((f64)l->stellarum_gyrus);
        s       = -(f32)sin((f64)l->stellarum_gyrus);
    }
    alioquin
    {
        axis_x = 0.0f;
        axis_y = 0.0f;
        axis_z = 0.0f;
    }
    p->gyrus_x[0]    = c + (1.0f - c) * axis_x * axis_x;
    p->gyrus_x[I]    = (1.0f - c) * axis_x * axis_y - s * axis_z;
    p->gyrus_x[II]   = (1.0f - c) * axis_x * axis_z + s * axis_y;
    p->gyrus_x[III]  = 0.0f;
    p->gyrus_y[0]    = (1.0f - c) * axis_y * axis_x + s * axis_z;
    p->gyrus_y[I]    = c + (1.0f - c) * axis_y * axis_y;
    p->gyrus_y[II]   = (1.0f - c) * axis_y * axis_z - s * axis_x;
    p->gyrus_y[III]  = 0.0f;
    p->gyrus_z[0]    = (1.0f - c) * axis_z * axis_x - s * axis_y;
    p->gyrus_z[I]    = (1.0f - c) * axis_z * axis_y + s * axis_x;
    p->gyrus_z[II]   = c + (1.0f - c) * axis_z * axis_z;
    p->gyrus_z[III]  = 0.0f;
}

interior vacuum
_transitus_umbrarum (
    constans PictrixTransitus* t)
{
    StatuaPictrix* sp = (StatuaPictrix*)t->contextus;

    si (sp->umbrantium > ZEPHYRUM)
    {
        (vacuum)pictrix_pingere(t->pictrix, sp->pictiones_umbrarum,
            sp->umbrantium);
    }
}

/* sex facies cubi cuiusque foci: columna facies, linea focus */
interior vacuum
_transitus_focorum (
    constans PictrixTransitus* t)
{
     StatuaPictrix* sp = (StatuaPictrix*)t->contextus;
     PictrixPictio  purgatio;
               i32  k;

    memset(&purgatio, ZEPHYRUM, magnitudo(purgatio));
    purgatio.apparatus  = sp->purgator;
    purgatio.numerus    = III;
    per (k = ZEPHYRUM; k < FOCI_TRUNCI; k++)
    {
        i32 focus = k / FOCI_FACIERUM;

        si (!sp->foci_petiti[k])
        {
            perge;
        }
        pictrix_visum_ponere(t->pictrix,
            (focus / FOCI_LINEAE * FOCI_FACIERUM + k % FOCI_FACIERUM)
                * sp->foci_latus,
            focus % FOCI_LINEAE * sp->foci_latus,
            sp->foci_latus, sp->foci_latus);
        (vacuum)pictrix_pingere(t->pictrix, &purgatio, I);
        si (sp->facies_pictiones[k] > ZEPHYRUM)
        {
            (vacuum)pictrix_pingere(t->pictrix,
                sp->pictiones_facierum + sp->facies_prima[k],
                sp->facies_pictiones[k]);
        }
    }
}

interior vacuum
_transitus_nebulae (
    constans PictrixTransitus* t)
{
    StatuaPictrix* sp = (StatuaPictrix*)t->contextus;

    si (sp->propria_nebulae.oculus[3] > 0.0f)
    {
        _triangulum_pingere(t, sp->nebula, &sp->propria_nebulae,
            (i32)magnitudo(sp->propria_nebulae));
    }
    /* scintillae post nebulam: nebula rei remotae eas non tegit */
    si (sp->scintillarum > ZEPHYRUM)
    {
        PictrixPictio pictio;

        memset(&pictio, ZEPHYRUM, magnitudo(pictio));
        pictio.apparatus        = sp->scintilla;
        pictio.vertices         = sp->scintillarum_vertices;
        pictio.indices          = sp->vaporum_indices;
        pictio.numerus          = sp->scintillarum * VI;
        pictio.texturae[0]      = t->lectae[ZEPHYRUM];
        pictio.captores[0]      = PICTRIX_CAPTOR_PUNCTUM;
        pictio.texturae[1]      = t->lectae[ZEPHYRUM];
        pictio.captores[1]      = PICTRIX_CAPTOR_PUNCTUM;
        pictio.propria          = &sp->propria_aquae;
        pictio.propria_mensura  = (i32)magnitudo(sp->propria_aquae);
        (vacuum)pictrix_pingere(t->pictrix, &pictio, I);
    }
}

interior vacuum
_transitus_aquae (
    constans PictrixTransitus* t)
{
    StatuaPictrix* sp = (StatuaPictrix*)t->contextus;
    PictrixPictio  pictio;

    si (sp->aqua_adest)
    {
        /* textura 1: tabula librarum; sine ea profunditas iterum
         * (umbrator eam tum non legit) */
        memset(&pictio, ZEPHYRUM, magnitudo(pictio));
        pictio.apparatus    = sp->aqua;
        pictio.numerus      = III;
        pictio.texturae[0]  = t->lectae[ZEPHYRUM];
        pictio.captores[0]  = PICTRIX_CAPTOR_PUNCTUM;
        pictio.texturae[1]      = sp->aquae_librae.ansa
            ? sp->aquae_librae : t->lectae[ZEPHYRUM];
        pictio.captores[1]      = PICTRIX_CAPTOR_PUNCTUM;
        pictio.propria          = &sp->propria_aquae;
        pictio.propria_mensura  = (i32)magnitudo(sp->propria_aquae);
        (vacuum)pictrix_pingere(t->pictrix, &pictio, I);
        si (sp->fluminum_indicum > ZEPHYRUM)
        {
            memset(&pictio, ZEPHYRUM, magnitudo(pictio));
            pictio.apparatus    = sp->flumen;
            pictio.vertices     = sp->fluminum_vertices;
            pictio.indices      = sp->fluminum_indices;
            pictio.numerus      = sp->fluminum_indicum;
            pictio.texturae[0]  = t->lectae[ZEPHYRUM];
            pictio.captores[0]  = PICTRIX_CAPTOR_PUNCTUM;
            pictio.texturae[1]      = sp->aquae_librae.ansa
                ? sp->aquae_librae : t->lectae[ZEPHYRUM];
            pictio.captores[1]  = PICTRIX_CAPTOR_PUNCTUM;
            pictio.propria      = &sp->propria_aquae;
            pictio.propria_mensura  = (i32)magnitudo(
                sp->propria_aquae);
            (vacuum)pictrix_pingere(t->pictrix, &pictio, I);
        }
    }
    si (sp->vaporum > ZEPHYRUM)
    {
        memset(&pictio, ZEPHYRUM, magnitudo(pictio));
        pictio.apparatus        = sp->vapor;
        pictio.vertices         = sp->vaporum_vertices;
        pictio.indices          = sp->vaporum_indices;
        pictio.numerus          = sp->vaporum * VI;
        pictio.texturae[0]      = t->lectae[ZEPHYRUM];
        pictio.captores[0]      = PICTRIX_CAPTOR_PUNCTUM;
        pictio.texturae[1]      = t->lectae[ZEPHYRUM];
        pictio.captores[1]      = PICTRIX_CAPTOR_PUNCTUM;
        pictio.propria          = &sp->propria_aquae;
        pictio.propria_mensura  = (i32)magnitudo(sp->propria_aquae);
        (vacuum)pictrix_pingere(t->pictrix, &pictio, I);
    }
}

interior vacuum
_transitus_scaenae (
    constans PictrixTransitus* t)
{
    StatuaPictrix* sp = (StatuaPictrix*)t->contextus;
              i32  k;

    /* tabula umbrarum: ansa eius ante cursum ordinis ignota est */
    per (k = ZEPHYRUM; k < sp->pictionum; k++)
    {
        sp->pictiones[k].texturae[1]   = t->lectae[ZEPHYRUM];
        sp->pictiones[k].texturae[IV]  = t->lectae[I];
        sp->pictiones[k].texturae[V]   = sp->resultus;
        sp->pictiones[k].captores[I]   = PICTRIX_CAPTOR_LINEARIS;
    }
    si (sp->praeviarum > ZEPHYRUM)
    {
        (vacuum)pictrix_pingere(t->pictrix, sp->praeviae,
            sp->praeviarum);
    }
    si (sp->pictionum > ZEPHYRUM)
    {
        sp->pictae = pictrix_pingere(t->pictrix, sp->pictiones,
            sp->pictionum);
    }
}

/* lux scaenae (lecta 0, leniter) et profunditas (lecta 1, punctum)
 * in metam hebetem */
interior vacuum
_transitus_aciei (
    constans PictrixTransitus* t)
{
    StatuaPictrix* sp = (StatuaPictrix*)t->contextus;
    PictrixPictio  pictio;

    si (!sp->acies_adest)
    {
        redde;
    }
    memset(&pictio, ZEPHYRUM, magnitudo(pictio));
    pictio.apparatus        = sp->acies;
    pictio.numerus          = III;
    pictio.texturae[0]      = t->lectae[ZEPHYRUM];
    pictio.captores[0]      = PICTRIX_CAPTOR_LINEARIS;
    pictio.texturae[1]      = t->lectae[I];
    pictio.captores[1]      = PICTRIX_CAPTOR_PUNCTUM;
    pictio.propria          = &sp->propria_aciei;
    pictio.propria_mensura  = (i32)magnitudo(sp->propria_aciei);
    (vacuum)pictrix_pingere(t->pictrix, &pictio, I);
    sp->acies_picta = VERUM;
}

/* tonus metam hebetem legit si acies hoc quadro pinxit, aliter
 * lucem ipsam: transitus aciei exstinctus aut radius ZEPHYRUS
 * picturam non mutat */
interior vacuum
_transitus_toni (
    constans PictrixTransitus* t)
{
    StatuaPictrix* sp = (StatuaPictrix*)t->contextus;
    PictrixPictio  pictio;

    memset(&pictio, ZEPHYRUM, magnitudo(pictio));
    pictio.apparatus  = sp->tonus;
    pictio.numerus    = III;
    pictio.texturae[0]      = t->lectae[sp->acies_picta ? I
        : ZEPHYRUM];
    /* pictura minuta leniter amplificatur; plena pixelum ad pixelum */
    pictio.captores[0]      = sp->qualitas.scala < 1.0f
        ? PICTRIX_CAPTOR_LINEARIS : PICTRIX_CAPTOR_PUNCTUM;
    pictio.propria          = &sp->propria_toni;
    pictio.propria_mensura  = (i32)magnitudo(sp->propria_toni);
    (vacuum)pictrix_pingere(t->pictrix, &pictio, I);
}


/* ==================================================
 * Creatio / Destructio
 * ================================================== */

interior vacuum
_apparatum_describere (
PictrixApparatusDescriptio* d,
        constans character* titulus,
        constans character* fons_hlsl,
        constans character* fons_metal,
                       i32  facies,
                       b32  sine_colore)
{
    i32 k;

    memset(d, ZEPHYRUM, magnitudo(*d));
    d->titulus              = titulus;
    d->fons_hlsl            = fons_hlsl;
    d->fons_metal           = fons_metal;
    d->attributa[0].forma   = PICTRIX_FORMA_F32_III;
    d->attributa[1].forma   = PICTRIX_FORMA_F32_II;
    d->attributa[1].offset  = XII;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        d->attributa[II + k].forma       = PICTRIX_FORMA_F32_IV;
        d->attributa[II + k].offset      = k * XVI;
        d->attributa[II + k].instantiae  = VERUM;
    }
    d->attributorum        = VI;
    d->gressus             = VERTEX_OCTETI;
    d->gressus_instantiae  = INSTANTIA_OCTETI;
    d->profunditas         = PICTRIX_PROFUNDITAS_PROBAT_SCRIBIT;
    d->facies              = facies;
    d->sine_colore         = sine_colore;
}

interior PictrixApparatus
_apparatum (
         StatuaPictrix* sp,
    constans character* titulus,
    constans character* fons_hlsl,
    constans character* fons_metal,
                   i32  facies,
                   b32  sine_colore)
{
    PictrixApparatusDescriptio d;

    _apparatum_describere(&d, titulus, fons_hlsl, fons_metal, facies,
        sine_colore);
    redde pictrix_apparatum_creare(sp->pictrix, &d);
}

/* apparatus sine verticibus: triangulum totum visum tegens */
interior PictrixApparatus
_apparatum_trianguli (
         StatuaPictrix* sp,
    constans character* titulus,
    constans character* fons_hlsl,
    constans character* fons_metal,
                   i32  mixtio)
{
    PictrixApparatusDescriptio d;

    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus     = titulus;
    d.fons_hlsl   = fons_hlsl;
    d.fons_metal  = fons_metal;
    d.mixtio      = mixtio;
    d.facies      = PICTRIX_FACIES_AMBAE;
    redde pictrix_apparatum_creare(sp->pictrix, &d);
}

interior PictrixApparatus
_purgatorem_struere (
    StatuaPictrix* sp)
{
    PictrixApparatusDescriptio d;

    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus      = "statua: purgator faciei";
    d.fons_hlsl    = UMBRATOR_PURGATOR_HLSL;
    d.fons_metal   = UMBRATOR_PURGATOR_METAL;
    d.facies       = PICTRIX_FACIES_AMBAE;
    d.profunditas  = PICTRIX_PROFUNDITAS_SCRIBIT;
    d.sine_colore  = VERUM;
    redde pictrix_apparatum_creare(sp->pictrix, &d);
}

/* reticulum in mundo aquae mixtum (taeniae fluminum, vapores): locus
 * f32 III et data f32 IV; meta profunditatis legitur, ergo non
 * probatur */
interior PictrixApparatus
_apparatum_mixtum (
         StatuaPictrix* sp,
    constans character* titulus,
    constans character* fons_hlsl,
    constans character* fons_metal)
{
    PictrixApparatusDescriptio d;

    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus              = titulus;
    d.fons_hlsl            = fons_hlsl;
    d.fons_metal           = fons_metal;
    d.attributa[0].forma   = PICTRIX_FORMA_F32_III;
    d.attributa[1].forma   = PICTRIX_FORMA_F32_IV;
    d.attributa[1].offset  = XII;
    d.attributorum         = II;
    d.gressus              = STATUA_PICTRIX_FLUMINUM_GRESSUS;
    d.mixtio               = PICTRIX_MIXTIO_ALPHA;
    d.profunditas          = PICTRIX_PROFUNDITAS_NULLA;
    d.facies               = PICTRIX_FACIES_AMBAE;
    redde pictrix_apparatum_creare(sp->pictrix, &d);
}

/* quadrata lucem addentia: locus f32 III, data f32 IV, lux f32 IV */
interior PictrixApparatus
_apparatum_scintillarum (
    StatuaPictrix* sp)
{
    PictrixApparatusDescriptio d;

    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus               = "statua lucis: scintilla";
    d.fons_hlsl             = UMBRATOR_SCINTILLA_HLSL;
    d.fons_metal            = UMBRATOR_SCINTILLA_METAL;
    d.attributa[0].forma    = PICTRIX_FORMA_F32_III;
    d.attributa[I].forma    = PICTRIX_FORMA_F32_IV;
    d.attributa[I].offset   = XII;
    d.attributa[II].forma   = PICTRIX_FORMA_F32_IV;
    d.attributa[II].offset  = XXVIII;
    d.attributorum          = III;
    d.gressus               = SCINTILLAE_GRESSUS;
    d.mixtio                = PICTRIX_MIXTIO_ADDITA;
    d.profunditas           = PICTRIX_PROFUNDITAS_NULLA;
    d.facies                = PICTRIX_FACIES_AMBAE;
    redde pictrix_apparatum_creare(sp->pictrix, &d);
}

/* copias vaporum struere: vertices quoque quadro renovantur, indices
 * semper iidem (duo triangula per globulum) */
interior b32
_vapores_struere (
    StatuaPictrix* sp)
{
    i32* indices;
    i32  k;

    si (!sp->vaporum_numeri)
    {
        /* semel: restitutio eadem memoria utitur */
        sp->vaporum_ordo = (i32*)piscina_conari_allocare(sp->piscina,
            (memoriae_index)(STATUA_PICTRIX_VAPORES_MAXIMI * VI)
                * magnitudo(i32));
        sp->vaporum_numeri = (f32*)piscina_conari_allocare(
            sp->piscina,
            (memoriae_index)STATUA_PICTRIX_VAPORES_MAXIMI * IV
                * STATUA_PICTRIX_FLUMINUM_GRESSUS);
    }
    indices = sp->vaporum_ordo;
    si (!indices || !sp->vaporum_numeri)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < STATUA_PICTRIX_VAPORES_MAXIMI; k++)
    {
        i32* q = &indices[k * VI];

        q[ZEPHYRUM]  = k * IV;
        q[I]         = k * IV + I;
        q[II]        = k * IV + II;
        q[III]       = k * IV + II;
        q[IV]        = k * IV + I;
        q[V]         = k * IV + III;
    }
    sp->vaporum_vertices = pictrix_copiam_creare(sp->pictrix,
        "statua: vapores", PICTRIX_COPIA_VERTICUM, NIHIL,
        STATUA_PICTRIX_VAPORES_MAXIMI * IV
            * STATUA_PICTRIX_FLUMINUM_GRESSUS, VERUM);
    sp->vaporum_indices = pictrix_copiam_creare(sp->pictrix,
        "statua: indices vaporum", PICTRIX_COPIA_INDICUM, indices,
        STATUA_PICTRIX_VAPORES_MAXIMI * VI * (i32)magnitudo(i32),
        FALSUM);
    si (!sp->scintillarum_numeri)
    {
        sp->scintillarum_numeri = (f32*)piscina_conari_allocare(
            sp->piscina,
            (memoriae_index)STATUA_PICTRIX_SCINTILLAE_MAXIMAE
                * IV * SCINTILLAE_GRESSUS);
    }
    sp->scintillarum_vertices = pictrix_copiam_creare(sp->pictrix,
        "statua: scintillae", PICTRIX_COPIA_VERTICUM, NIHIL,
        STATUA_PICTRIX_SCINTILLAE_MAXIMAE * IV * SCINTILLAE_GRESSUS,
        VERUM);
    redde sp->scintillarum_numeri != NIHIL
        && sp->scintillarum_vertices.ansa != ZEPHYRUM
        && sp->vaporum_vertices.ansa != ZEPHYRUM
        && sp->vaporum_indices.ansa != ZEPHYRUM;
}

/* vapores lucis in copiam: quattuor anguli per globulum */
interior vacuum
_vapores_ponere (
                  StatuaPictrix* sp,
      constans StatuaPictrixLux* l)
{
    i32 k;
    i32 j;

    sp->vaporum = !l->vapores ? ZEPHYRUM
        : (l->vaporum > STATUA_PICTRIX_VAPORES_MAXIMI
            ? STATUA_PICTRIX_VAPORES_MAXIMI : l->vaporum);
    per (k = ZEPHYRUM; k < sp->vaporum; k++)
    {
        constans StatuaVapor* v = &l->vapores[k];

        per (j = ZEPHYRUM; j < IV; j++)
        {
            f32* p = &sp->vaporum_numeri[(k * IV + j) * VII];

            p[ZEPHYRUM]  = v->x;
            p[I]         = v->y;
            p[II]        = v->z;
            p[III]       = (j & I) ? 1.0f : -1.0f;
            p[IV]        = (j & II) ? 1.0f : -1.0f;
            p[V]         = v->radius;
            p[VI]        = v->candor;
        }
    }
    si (   sp->vaporum > ZEPHYRUM
        && !pictrix_copiam_renovare(sp->pictrix, sp->vaporum_vertices,
               sp->vaporum_numeri, sp->vaporum * IV
                   * STATUA_PICTRIX_FLUMINUM_GRESSUS))
    {
        sp->vaporum = ZEPHYRUM;
    }
}

/* scintillae lucis in copiam: quattuor anguli per punctum */
interior vacuum
_scintillas_ponere (
                  StatuaPictrix* sp,
      constans StatuaPictrixLux* l)
{
    i32 k;
    i32 j;

    sp->scintillarum = !l->scintillae ? ZEPHYRUM
        : (l->scintillarum > STATUA_PICTRIX_SCINTILLAE_MAXIMAE
            ? STATUA_PICTRIX_SCINTILLAE_MAXIMAE : l->scintillarum);
    per (k = ZEPHYRUM; k < sp->scintillarum; k++)
    {
        constans StatuaScintilla* s = &l->scintillae[k];

        per (j = ZEPHYRUM; j < IV; j++)
        {
            f32* p = &sp->scintillarum_numeri[(k * IV + j) * XI];

            p[ZEPHYRUM]  = s->x;
            p[I]         = s->y;
            p[II]        = s->z;
            p[III]       = (j & I) ? 1.0f : -1.0f;
            p[IV]        = (j & II) ? 1.0f : -1.0f;
            p[V]         = s->radius;
            p[VI]        = s->ambitus;
            p[VII]       = s->lux[ZEPHYRUM];
            p[VIII]      = s->lux[I];
            p[IX]        = s->lux[II];
            p[X]         = 1.0f;
        }
    }
    si (   sp->scintillarum > ZEPHYRUM
        && !pictrix_copiam_renovare(sp->pictrix,
               sp->scintillarum_vertices, sp->scintillarum_numeri,
               sp->scintillarum * IV * SCINTILLAE_GRESSUS))
    {
        sp->scintillarum = ZEPHYRUM;
    }
}

/* transitus qui hoc quadro nihil pingerent (hypogeum: nec aqua nec
 * nebula nec acies) */
interior b32
_foci_vacant (
    constans vacuum* contextus)
{
    redde ((constans StatuaPictrix*)contextus)->foci_petitorum
        == ZEPHYRUM;
}

interior b32
_aqua_vacat (
    constans vacuum* contextus)
{
    constans StatuaPictrix* sp = (constans StatuaPictrix*)contextus;

    redde !sp->aqua_adest && sp->vaporum == ZEPHYRUM;
}

interior b32
_nebula_vacat (
    constans vacuum* contextus)
{
    constans StatuaPictrix* sp = (constans StatuaPictrix*)contextus;

    redde !(sp->propria_nebulae.oculus[3] > 0.0f)
        && sp->scintillarum == ZEPHYRUM;
}

interior b32
_acies_vacat (
    constans vacuum* contextus)
{
    redde !((constans StatuaPictrix*)contextus)->acies_adest;
}

interior b32
_ordinem_struere (
    StatuaPictrix* sp)
{
    PictrixTransitusDescriptio d;

    si (sp->ordo)
    {
        redde pictrix_ordo_restituere(sp->ordo);
    }
    sp->ordo = pictrix_ordo_creare(sp->piscina, sp->pictrix,
        HOROLOGIUM_ORDINIS);
    si (   !sp->ordo
        || !pictrix_ordo_metam_declarare(sp->ordo,
               STATUA_PICTRIX_META_LUCIS, PICTRIX_META_RGBA16F)
        || !pictrix_ordo_metam_declarare(sp->ordo,
               STATUA_PICTRIX_META_ACIEI, PICTRIX_META_RGBA16F)
        || !pictrix_ordo_metam_declarare(sp->ordo,
               STATUA_PICTRIX_META_PROFUNDITATIS,
               PICTRIX_META_PROFUNDITAS)
        || !pictrix_ordo_metam_fixam_declarare(sp->ordo,
               STATUA_PICTRIX_META_UMBRARUM, PICTRIX_META_PROFUNDITAS,
               STATUA_PICTRIX_UMBRARUM_MENSURA,
               STATUA_PICTRIX_UMBRARUM_MENSURA)
        || !pictrix_ordo_metam_fixam_declarare(sp->ordo,
               STATUA_PICTRIX_META_FOCORUM, PICTRIX_META_PROFUNDITAS,
               I, I))
    {
        redde FALSUM;
    }
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus               = STATUA_PICTRIX_TRANSITUS_UMBRARUM;
    d.profunditas           = STATUA_PICTRIX_META_UMBRARUM;
    d.profunditatem_purgat  = VERUM;
    d.functio               = _transitus_umbrarum;
    d.contextus             = sp;
    si (!pictrix_ordo_transitum_addere(sp->ordo, &d))
    {
        redde FALSUM;
    }
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus      = STATUA_PICTRIX_TRANSITUS_FOCORUM;
    d.profunditas  = STATUA_PICTRIX_META_FOCORUM;
    d.functio      = _transitus_focorum;
    d.vacat        = _foci_vacant;
    d.contextus    = sp;
    si (!pictrix_ordo_transitum_addere(sp->ordo, &d))
    {
        redde FALSUM;
    }
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus         = STATUA_PICTRIX_TRANSITUS_CAELI;
    d.color           = STATUA_PICTRIX_META_LUCIS;
    d.colorem_purgat  = VERUM;
    d.functio         = _transitus_caeli;
    d.contextus       = sp;
    si (!pictrix_ordo_transitum_addere(sp->ordo, &d))
    {
        redde FALSUM;
    }
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus               = STATUA_PICTRIX_TRANSITUS_SCAENAE;
    d.legit[ZEPHYRUM]       = STATUA_PICTRIX_META_UMBRARUM;
    d.legit[I]              = STATUA_PICTRIX_META_FOCORUM;
    d.color                 = STATUA_PICTRIX_META_LUCIS;
    d.profunditas           = STATUA_PICTRIX_META_PROFUNDITATIS;
    d.profunditatem_purgat  = VERUM;
    d.functio               = _transitus_scaenae;
    d.contextus             = sp;
    si (!pictrix_ordo_transitum_addere(sp->ordo, &d))
    {
        redde FALSUM;
    }
    /* aqua ante nebulam: nebula super aquam quoque cadit */
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus          = STATUA_PICTRIX_TRANSITUS_AQUAE;
    d.legit[ZEPHYRUM]  = STATUA_PICTRIX_META_PROFUNDITATIS;
    d.color            = STATUA_PICTRIX_META_LUCIS;
    d.functio          = _transitus_aquae;
    d.vacat            = _aqua_vacat;
    d.contextus        = sp;
    si (!pictrix_ordo_transitum_addere(sp->ordo, &d))
    {
        redde FALSUM;
    }
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus          = STATUA_PICTRIX_TRANSITUS_NEBULAE;
    d.legit[ZEPHYRUM]  = STATUA_PICTRIX_META_PROFUNDITATIS;
    d.color            = STATUA_PICTRIX_META_LUCIS;
    d.functio          = _transitus_nebulae;
    d.vacat            = _nebula_vacat;
    d.contextus        = sp;
    si (!pictrix_ordo_transitum_addere(sp->ordo, &d))
    {
        redde FALSUM;
    }
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus          = STATUA_PICTRIX_TRANSITUS_ACIEI;
    d.legit[ZEPHYRUM]  = STATUA_PICTRIX_META_LUCIS;
    d.legit[I]         = STATUA_PICTRIX_META_PROFUNDITATIS;
    d.color            = STATUA_PICTRIX_META_ACIEI;
    d.functio          = _transitus_aciei;
    d.vacat            = _acies_vacat;
    d.contextus        = sp;
    si (!pictrix_ordo_transitum_addere(sp->ordo, &d))
    {
        redde FALSUM;
    }
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus          = STATUA_PICTRIX_TRANSITUS_TONI;
    d.legit[ZEPHYRUM]  = STATUA_PICTRIX_META_LUCIS;
    d.legit[I]         = STATUA_PICTRIX_META_ACIEI;
    d.color            = PICTRIX_ORDO_FENESTRA;
    d.functio          = _transitus_toni;
    d.contextus        = sp;
    redde pictrix_ordo_transitum_addere(sp->ordo, &d);
}

/* apparatus, copiae quadri, ordo: omnia fixa quae machina tenet */
interior b32
_res_machinae_creare (
    StatuaPictrix* sp)
{
    hic_manens constans character* constans TITULI[V][FACIES_NUMERUS]
        = {
        { "statua: anterior", "statua: posterior",
          "statua: bilateralis" },
        { "statua lucis: anterior", "statua lucis: posterior",
          "statua lucis: bilateralis" },
        { "statua umbrae: anterior", "statua umbrae: posterior",
          "statua umbrae: bilateralis" },
        { "statua graminis: anterior", "statua graminis: posterior",
          "statua graminis: bilateralis" },
        { "statua lucernarum: anterior",
          "statua lucernarum: posterior",
          "statua lucernarum: bilateralis" }
    };
    hic_manens constans i32 FACIES[FACIES_NUMERUS] = {
        PICTRIX_FACIES_ANTERIOR, PICTRIX_FACIES_POSTERIOR,
        PICTRIX_FACIES_AMBAE
    };
    Pictrix* pictrix            = sp->pictrix;
        i32  pictionum_maximum  = sp->pictionum_maximum;
        i32  k;
        b32  bene               = VERUM;

    per (k = ZEPHYRUM; k < FACIES_NUMERUS; k++)
    {
        sp->plani[k] = _apparatum(sp, TITULI[ZEPHYRUM][k],
            UMBRATOR_PLANUS_HLSL,
            UMBRATOR_PLANUS_METAL,
            FACIES[k], FALSUM);
        sp->lucidi[k] = _apparatum(sp, TITULI[I][k],
            UMBRATOR_APERTUS_HLSL,
            UMBRATOR_APERTUS_METAL,
            FACIES[k], FALSUM);
        sp->lucerni[k] = _apparatum(sp, TITULI[IV][k],
            UMBRATOR_LUCIDUS_HLSL,
            UMBRATOR_LUCIDUS_METAL,
            FACIES[k], FALSUM);
        sp->umbrosi[k] = _apparatum(sp, TITULI[II][k],
            UMBRATOR_UMBROSUS_HLSL,
            UMBRATOR_UMBROSUS_METAL,
            FACIES[k], VERUM);
        sp->herbosi[k] = _apparatum(sp, TITULI[III][k],
            UMBRATOR_HERBOSUS_HLSL,
            UMBRATOR_HERBOSUS_METAL,
            FACIES[k], FALSUM);
        bene = bene && sp->plani[k].ansa != ZEPHYRUM
            && sp->herbosi[k].ansa != ZEPHYRUM
            && sp->lucidi[k].ansa != ZEPHYRUM
            && sp->lucerni[k].ansa != ZEPHYRUM
            && sp->umbrosi[k].ansa != ZEPHYRUM;
    }
    sp->purgator  = _purgatorem_struere(sp);
    sp->caelum = _apparatum_trianguli(sp, "statua lucis: caelum",
        UMBRATOR_CAELUM_HLSL,
        UMBRATOR_CAELUM_METAL,
        PICTRIX_MIXTIO_NULLA);
    sp->nebula = _apparatum_trianguli(sp, "statua lucis: nebula",
        UMBRATOR_NEBULA_HLSL,
        UMBRATOR_NEBULA_METAL,
        PICTRIX_MIXTIO_ALPHA);
    sp->aqua = _apparatum_trianguli(sp, "statua lucis: aqua",
        UMBRATOR_AQUA_HLSL,
        UMBRATOR_AQUA_METAL,
        PICTRIX_MIXTIO_ALPHA);
    sp->flumen = _apparatum_mixtum(sp, "statua lucis: flumen",
        UMBRATOR_FLUMEN_HLSL, UMBRATOR_FLUMEN_METAL);
    sp->vapor = _apparatum_mixtum(sp, "statua lucis: vapor",
        UMBRATOR_VAPOR_HLSL, UMBRATOR_VAPOR_METAL);
    sp->scintilla = _apparatum_scintillarum(sp);
    sp->tonus = _apparatum_trianguli(sp, "statua lucis: tonus",
        UMBRATOR_TONUS_HLSL,
        UMBRATOR_TONUS_METAL,
        PICTRIX_MIXTIO_NULLA);
    sp->acies = _apparatum_trianguli(sp, "statua lucis: acies",
        UMBRATOR_ACIES_HLSL,
        UMBRATOR_ACIES_METAL,
        PICTRIX_MIXTIO_NULLA);
    sp->truncus = pictrix_copiam_creare(pictrix,
        "statua: truncus quadri", PICTRIX_COPIA_PARAMETRORUM, NIHIL,
        (i32)magnitudo(TruncusQuadri), VERUM);
    sp->instantiae = pictrix_copiam_creare(pictrix,
        "statua: instantiae", PICTRIX_COPIA_VERTICUM, NIHIL,
        pictionum_maximum * INSTANTIA_OCTETI, VERUM);
    sp->truncus_umbrarum = pictrix_copiam_creare(pictrix,
        "statua: truncus umbrarum", PICTRIX_COPIA_PARAMETRORUM, NIHIL,
        (i32)magnitudo(TruncusQuadri), VERUM);
    sp->instantiae_umbrarum = pictrix_copiam_creare(pictrix,
        "statua: instantiae umbrarum", PICTRIX_COPIA_VERTICUM, NIHIL,
        pictionum_maximum * INSTANTIA_OCTETI, VERUM);
    redde bene
        && sp->purgator.ansa != ZEPHYRUM
        && sp->nebula.ansa != ZEPHYRUM
        && sp->aqua.ansa != ZEPHYRUM
        && sp->flumen.ansa != ZEPHYRUM
        && sp->vapor.ansa != ZEPHYRUM && _vapores_struere(sp)
        && sp->scintilla.ansa != ZEPHYRUM
        && sp->truncus_umbrarum.ansa != ZEPHYRUM
        && sp->instantiae_umbrarum.ansa != ZEPHYRUM
        && sp->caelum.ansa != ZEPHYRUM && sp->tonus.ansa != ZEPHYRUM
        && sp->acies.ansa != ZEPHYRUM
        && sp->truncus.ansa != ZEPHYRUM
        && sp->instantiae.ansa != ZEPHYRUM && _ordinem_struere(sp);
}

StatuaPictrix*
statua_pictrix_creare (
    Piscina* piscina,
    Pictrix* pictrix,
        i32  pictionum_maximum)
{
     StatuaPictrix* sp;
    memoriae_index  n = (memoriae_index)pictionum_maximum;

    si (!piscina || !pictrix || pictionum_maximum == ZEPHYRUM)
    {
        redde NIHIL;
    }
    sp = (StatuaPictrix*)piscina_allocare_ordinatum(piscina,
        magnitudo(StatuaPictrix), VIII);
    si (!sp)
    {
        redde NIHIL;
    }
    memset(sp, ZEPHYRUM, magnitudo(StatuaPictrix));
    sp->pictrix            = pictrix;
    sp->piscina            = piscina;
    sp->pictionum_maximum  = pictionum_maximum;
    sp->qualitas           = statua_pictrix_qualitas_ordinaria();
    sp->pictiones = (PictrixPictio*)piscina_allocare_ordinatum(piscina,
        n * magnitudo(PictrixPictio), VIII);
    sp->praeviae = (PictrixPictio*)piscina_allocare_ordinatum(piscina,
        n * magnitudo(PictrixPictio), VIII);
    sp->propria = (Propria*)piscina_allocare_ordinatum(piscina,
        n * magnitudo(Propria), VIII);
    sp->pictiones_umbrarum = (PictrixPictio*)
        piscina_allocare_ordinatum(piscina,
            n * magnitudo(PictrixPictio), VIII);
    sp->propria_umbrarum = (Propria*)piscina_allocare_ordinatum(
        piscina, n * magnitudo(Propria), VIII);
    sp->visae = (Visa*)piscina_allocare_ordinatum(piscina,
        n * magnitudo(Visa), VIII);
    sp->visae_alterae = (Visa*)piscina_allocare_ordinatum(piscina,
        n * magnitudo(Visa), VIII);
    sp->matrices = (f32*)piscina_allocare_ordinatum(piscina,
        n * INSTANTIA_OCTETI, VIII);
    sp->formae = (FormaTota*)piscina_allocare_ordinatum(piscina,
        STATUA_PICTRIX_STATUAE_MAXIMAE * magnitudo(FormaTota), VIII);
    sp->paratae = (LocataParata*)piscina_allocare_ordinatum(piscina,
        n * magnitudo(LocataParata), VIII);
    si (!sp->formae || !sp->paratae)
    {
        redde NIHIL;
    }
    memset(sp->formae, ZEPHYRUM,
        STATUA_PICTRIX_STATUAE_MAXIMAE * magnitudo(FormaTota));
    sp->paratarum_capacitas = pictionum_maximum;
    sp->matrices_ordinatae = (f32*)piscina_allocare_ordinatum(piscina,
        n * INSTANTIA_OCTETI, VIII);
    si (   !sp->pictiones || !sp->praeviae
        || !sp->propria || !sp->visae
        || !sp->visae_alterae
        || !sp->pictiones_umbrarum || !sp->propria_umbrarum
        || !sp->matrices || !sp->matrices_ordinatae
        || !_res_machinae_creare(sp))
    {
        statua_pictrix_destruere(sp);
        redde NIHIL;
    }
    redde sp;
}

vacuum
statua_pictrix_destruere (
    StatuaPictrix* sp)
{
    i32 k;

    si (!sp || !sp->pictrix)
    {
        redde;
    }
    statua_pictrix_omnes_dimittere(sp);
    pictrix_ordo_destruere(sp->ordo);
    per (k = ZEPHYRUM; k < FACIES_NUMERUS; k++)
    {
        pictrix_apparatum_solvere(sp->pictrix, sp->plani[k]);
        pictrix_apparatum_solvere(sp->pictrix, sp->lucidi[k]);
        pictrix_apparatum_solvere(sp->pictrix, sp->lucerni[k]);
        si (sp->simplices[k].ansa != ZEPHYRUM)
        {
            pictrix_apparatum_solvere(sp->pictrix, sp->simplices[k]);
        }
        si (sp->solidi[k].ansa != ZEPHYRUM)
        {
            pictrix_apparatum_solvere(sp->pictrix, sp->solidi[k]);
        }
        si (sp->praevii[k].ansa != ZEPHYRUM)
        {
            pictrix_apparatum_solvere(sp->pictrix, sp->praevii[k]);
        }
        pictrix_apparatum_solvere(sp->pictrix, sp->umbrosi[k]);
        pictrix_apparatum_solvere(sp->pictrix, sp->herbosi[k]);
        si (sp->herbae_focorum[k].ansa != ZEPHYRUM)
        {
            pictrix_apparatum_solvere(sp->pictrix,
                sp->herbae_focorum[k]);
        }
    }
    pictrix_apparatum_solvere(sp->pictrix, sp->nebula);
    pictrix_apparatum_solvere(sp->pictrix, sp->aqua);
    pictrix_apparatum_solvere(sp->pictrix, sp->flumen);
    pictrix_apparatum_solvere(sp->pictrix, sp->vapor);
    pictrix_apparatum_solvere(sp->pictrix, sp->scintilla);
    pictrix_copiam_solvere(sp->pictrix, sp->scintillarum_vertices);
    pictrix_copiam_solvere(sp->pictrix, sp->vaporum_vertices);
    pictrix_copiam_solvere(sp->pictrix, sp->vaporum_indices);
    pictrix_copiam_solvere(sp->pictrix, sp->truncus_umbrarum);
    pictrix_copiam_solvere(sp->pictrix, sp->instantiae_umbrarum);
    pictrix_copiam_solvere(sp->pictrix, sp->instantiae_focorum);
    per (k = ZEPHYRUM; k < FOCI_TRUNCI; k++)
    {
        pictrix_copiam_solvere(sp->pictrix, sp->trunci_focorum[k]);
    }
    pictrix_apparatum_solvere(sp->pictrix, sp->caelum);
    pictrix_apparatum_solvere(sp->pictrix, sp->purgator);
    pictrix_apparatum_solvere(sp->pictrix, sp->tonus);
    pictrix_apparatum_solvere(sp->pictrix, sp->acies);
    pictrix_copiam_solvere(sp->pictrix, sp->truncus);
    pictrix_copiam_solvere(sp->pictrix, sp->instantiae);
    sp->pictrix = NIHIL;
}

StatuaPictrixQualitas
statua_pictrix_qualitas_ordinaria (
    vacuum)
{
    StatuaPictrixQualitas q;

    memset(&q, ZEPHYRUM, magnitudo(q));
    q.scala           = 1.0f;
    q.umbrarum_latus  = STATUA_PICTRIX_UMBRARUM_MENSURA;
    q.umbrarum_ratio  = 1.0f;
    q.focorum_umbrae  = STATUA_PICTRIX_FOCI_UMBRAE;
    redde q;
}

/* FALSUM si machina negat (via plena tum manet) */
interior b32
_simplices_parare (
    StatuaPictrix* sp)
{
    hic_manens constans character* constans TITULI[FACIES_NUMERUS] = {
        "statua simplex: anterior", "statua simplex: posterior",
        "statua simplex: bilateralis"
    };
    hic_manens constans i32 FACIES[FACIES_NUMERUS] = {
        PICTRIX_FACIES_ANTERIOR, PICTRIX_FACIES_POSTERIOR,
        PICTRIX_FACIES_AMBAE
    };
    i32 k;

    per (k = ZEPHYRUM; k < FACIES_NUMERUS; k++)
    {
        si (sp->simplices[k].ansa == ZEPHYRUM)
        {
            sp->simplices[k] = _apparatum(sp, TITULI[k],
                UMBRATOR_SIMPLEX_HLSL, UMBRATOR_SIMPLEX_METAL,
                FACIES[k], FALSUM);
        }
        si (sp->simplices[k].ansa == ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* gramen sub focis densis, cum primum lucent. FALSUM si machina negat:
 * herba tum focos non legit */
interior b32
_herbas_focorum_parare (
    StatuaPictrix* sp)
{
    hic_manens constans character* constans TITULI[FACIES_NUMERUS] = {
        "herba focorum: anterior", "herba focorum: posterior",
        "herba focorum: bilateralis"
    };
    hic_manens constans i32 FACIES[FACIES_NUMERUS] = {
        PICTRIX_FACIES_ANTERIOR, PICTRIX_FACIES_POSTERIOR,
        PICTRIX_FACIES_AMBAE
    };
    b32 bene = VERUM;
    i32 k;

    per (k = ZEPHYRUM; k < FACIES_NUMERUS; k++)
    {
        si (sp->herbae_focorum[k].ansa == ZEPHYRUM)
        {
            sp->herbae_focorum[k] = _apparatum(sp, TITULI[k],
                UMBRATOR_HERBA_FOCORUM_HLSL,
                UMBRATOR_HERBA_FOCORUM_METAL, FACIES[k], FALSUM);
        }
        bene = bene && sp->herbae_focorum[k].ansa != ZEPHYRUM;
    }
    redde bene;
}

/* FALSUM si machina negat (lucerni tum omnia pingunt) */
interior b32
_solidos_parare (
    StatuaPictrix* sp)
{
    hic_manens constans character* constans TITULI[II][FACIES_NUMERUS]
        = {
        { "statua praevia: anterior", "statua praevia: posterior",
          "statua praevia: bilateralis" },
        { "statua solida: anterior", "statua solida: posterior",
          "statua solida: bilateralis" }
    };
    hic_manens constans i32 FACIES[FACIES_NUMERUS] = {
        PICTRIX_FACIES_ANTERIOR, PICTRIX_FACIES_POSTERIOR,
        PICTRIX_FACIES_AMBAE
    };
    PictrixApparatusDescriptio d;
                           i32 k;

    per (k = ZEPHYRUM; k < FACIES_NUMERUS && !sp->solidi_negati; k++)
    {
        si (sp->solidi[k].ansa == ZEPHYRUM)
        {
            _apparatum_describere(&d, TITULI[ZEPHYRUM][k],
                UMBRATOR_ANTRUM_HLSL, UMBRATOR_ANTRUM_METAL,
                FACIES[k], FALSUM);
            d.sola_profunditas  = VERUM;
            sp->praevii[k]      = pictrix_apparatum_creare(
                sp->pictrix, &d);
            d.titulus           = TITULI[I][k];
            d.sola_profunditas  = FALSUM;
            d.profunditas       = PICTRIX_PROFUNDITAS_PROBAT_AEQUAM;
            sp->solidi[k]       = pictrix_apparatum_creare(
                sp->pictrix, &d);
        }
        sp->solidi_negati = sp->solidi[k].ansa == ZEPHYRUM
            || sp->praevii[k].ansa == ZEPHYRUM;
    }
    redde !sp->solidi_negati;
}

/* texturae statuae inscriptae; quae defit SINE_INDICE est */
/* tabula (relevum, asperitas) leniter legitur: gradus minores accipit;
 * textura coloris pixelum proximum, nisi materiae proiectae est
 * (leniter et ea legitur) */
interior b32
_textura_lenis (
    constans Statua* statua,
                i32  index)
{
    i32 m;

    per (m = ZEPHYRUM; m < statua->materiarum; m++)
    {
        si (   statua->materiae[m].tabula_normalium == index + I
            || statua->materiae[m].tabula_physica   == index + I
            || (   (statua->materiae[m].proiecta > 0.0f
                    || statua->materiae[m].procul_lenis)
                && statua->materiae[m].textura == (s32)index))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_texturas_tenere (
      StatuaPictrix* sp,
         Inscriptio* in,
    constans Statua* statua)
{
    b32 bene = VERUM;
    i32 k;

    per (k = ZEPHYRUM; bene && k < statua->texturarum; k++)
    {
        in->texturae[k] = _texturam_tenere(sp, &statua->texturae[k],
            _textura_lenis(statua, k), (s32)(in - sp->inscriptiones));
        bene = in->texturae[k] >= ZEPHYRUM;
    }
    redde bene;
}

/* mensura texturarum mutata est: omnes solvuntur, deinde denuo fiunt
 * (primum omnes, nam statuae plures eandem tenent). Quae fieri nequit
 * dimittitur et in pictione proxima iterum paratur */
interior vacuum
_texturas_renovare (
    StatuaPictrix* sp)
{
    Inscriptio* in;
           i32  j;
           i32  k;

    per (k = ZEPHYRUM; k < STATUA_PICTRIX_STATUAE_MAXIMAE; k++)
    {
        in = &sp->inscriptiones[k];
        per (j = ZEPHYRUM; in->statua && j < in->texturarum; j++)
        {
            _texturam_dimittere(sp, in->texturae[j]);
            in->texturae[j] = SINE_INDICE;
        }
    }
    per (k = ZEPHYRUM; k < STATUA_PICTRIX_STATUAE_MAXIMAE; k++)
    {
        in = &sp->inscriptiones[k];
        si (in->statua && !_texturas_tenere(sp, in, in->statua))
        {
            statua_pictrix_dimittere(sp, in->statua);
        }
    }
}

vacuum
statua_pictrix_qualitatem_ponere (
                     StatuaPictrix* sp,
    constans StatuaPictrixQualitas* qualitas)
{
    i32 latus;
    i32 texturae_latus;

    si (!sp || !sp->ordo)
    {
        redde;
    }
    texturae_latus  = sp->qualitas.texturae_latus;
    sp->qualitas    = qualitas ? *qualitas
        : statua_pictrix_qualitas_ordinaria();
    si (sp->qualitas.texturae_latus != texturae_latus)
    {
        _texturas_renovare(sp);
    }
    si (sp->qualitas.umbrator_simplex && !_simplices_parare(sp))
    {
        sp->qualitas.umbrator_simplex = FALSUM;
    }
    /* meta quae non legitur minima fit, non abest: ordo eam poscit */
    latus = sp->qualitas.umbrarum_latus > ZEPHYRUM
        ? sp->qualitas.umbrarum_latus : I;
    pictrix_ordo_scalam_ponere(sp->ordo, sp->qualitas.scala);
    (vacuum)pictrix_ordo_metam_mensurare(sp->ordo,
        STATUA_PICTRIX_META_UMBRARUM, latus, latus);
    latus = sp->qualitas.sine_acie ? I : ZEPHYRUM;
    (vacuum)pictrix_ordo_metam_mensurare(sp->ordo,
        STATUA_PICTRIX_META_ACIEI, latus, latus);
}

PictrixOrdo*
statua_pictrix_ordo (
    StatuaPictrix* sp)
{
    redde sp && sp->pictrix ? sp->ordo : NIHIL;
}

/* statuam inscriptam LOCO SUO iterum in machinam ferre (locus idem:
 * sphaerae eius a vocantibus tenentur) */
interior b32
_inscriptam_renovare (
    StatuaPictrix* sp,
              s32  locus)
{
         Inscriptio* in      = &sp->inscriptiones[locus];
    constans Statua* statua  = in->statua;
                i32  k;

    in->geometria = SINE_INDICE;
    per (k = ZEPHYRUM; k < in->texturarum; k++)
    {
        in->texturae[k] = SINE_INDICE;
    }
    _inscriptionem_nectere(sp, locus, statua);
    si (statua->verticum > ZEPHYRUM && statua->indicum > ZEPHYRUM)
    {
        in->geometria = _geometriam_tenere(sp, statua);
        si (in->geometria < ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    redde _texturas_tenere(sp, in, statua);
}

b32
statua_pictrix_restituere (
    StatuaPictrix* sp)
{
    StatuaPictrixQualitas q;
                      s32 k;

    si (   !sp || !sp->pictrix
        || pictrix_amissa(sp->pictrix) != PICTRIX_AMISSIO_NULLA)
    {
        redde FALSUM;
    }
    /* ansae omnes irritae: obliviscimur, non solvimus */
    memset(sp->geometriae, ZEPHYRUM, magnitudo(sp->geometriae));
    memset(sp->texturae, ZEPHYRUM, magnitudo(sp->texturae));
    memset(sp->simplices, ZEPHYRUM, magnitudo(sp->simplices));
    memset(sp->praevii, ZEPHYRUM, magnitudo(sp->praevii));
    memset(sp->solidi, ZEPHYRUM, magnitudo(sp->solidi));
    memset(sp->herbae_focorum, ZEPHYRUM, magnitudo(sp->herbae_focorum));
    memset(sp->trunci_focorum, ZEPHYRUM, magnitudo(sp->trunci_focorum));
    sp->instantiae_focorum.ansa  = ZEPHYRUM;
    sp->resultus.ansa            = ZEPHYRUM;
    sp->solidi_negati            = FALSUM;
    sp->foci_parati              = FALSUM;    /* atlas vacuus: facies
                                               * omnes denuo */
    sp->praesumptarum            = ZEPHYRUM;
    sp->scintillarum             = ZEPHYRUM;
    memset(sp->situlae, ZEPHYRUM, magnitudo(sp->situlae));
    memset(sp->proximae, ZEPHYRUM, magnitudo(sp->proximae));
    sp->geometriarum_summa      = ZEPHYRUM;
    sp->texturarum_summa        = ZEPHYRUM;
    sp->aquae_librae.ansa       = ZEPHYRUM;
    sp->fluminum_vertices.ansa  = ZEPHYRUM;
    sp->fluminum_indices.ansa   = ZEPHYRUM;
    sp->fluminum_indicum        = ZEPHYRUM;
    sp->vaporum                 = ZEPHYRUM;
    si (!_res_machinae_creare(sp))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < STATUA_PICTRIX_STATUAE_MAXIMAE; k++)
    {
        si (   sp->inscriptiones[k].statua
            && !_inscriptam_renovare(sp, k))
        {
            /* in pictione proxima iterum paratur */
            statua_pictrix_dimittere(sp, sp->inscriptiones[k].statua);
        }
    }
    q = sp->qualitas;
    statua_pictrix_qualitatem_ponere(sp, &q);
    redde pictrix_amissa(sp->pictrix) == PICTRIX_AMISSIO_NULLA;
}


/* ==================================================
 * Praeparatio
 * ================================================== */

b32
statua_pictrix_parare (
     StatuaPictrix* sp,
    constans Statua* statua)
{
    Inscriptio* in;
           s32  locus;
           i32  k;

    si (!sp || !sp->pictrix || !statua)
    {
        redde FALSUM;
    }
    si (_inscriptionem_quaerere(sp, statua) >= ZEPHYRUM)
    {
        redde VERUM;
    }
    locus = _inscriptionem_liberam(sp);
    si (locus < ZEPHYRUM)
    {
        redde FALSUM;
    }
    in = &sp->inscriptiones[locus];
    {
        /* indices loci iterum usi servantur si sufficiunt */
        s32* indices    = in->texturae;
        i32  capacitas  = in->capacitas;

        in->sphaeratae = FALSUM;
        si (!indices || capacitas < statua->texturarum + I)
        {
            capacitas = statua->texturarum + I;
            capacitas = capacitas < VIII ? VIII : capacitas;
            indices   = (s32*)piscina_allocare_ordinatum(sp->piscina,
                (memoriae_index)capacitas * magnitudo(s32), VIII);
        }
        si (!indices)
        {
            redde FALSUM;
        }
        in->texturae   = indices;
        in->capacitas  = capacitas;
    }
    in->geometria   = SINE_INDICE;
    in->numerus     = ++sp->paratarum;
    in->texturarum  = statua->texturarum;
    per (k = ZEPHYRUM; k < statua->texturarum; k++)
    {
        in->texturae[k] = SINE_INDICE;
    }
    _inscriptionem_nectere(sp, locus, statua);
    si (statua->verticum > ZEPHYRUM && statua->indicum > ZEPHYRUM)
    {
        in->geometria = _geometriam_tenere(sp, statua);
        si (in->geometria < ZEPHYRUM)
        {
            statua_pictrix_dimittere(sp, statua);
            redde FALSUM;
        }
    }
    si (!_texturas_tenere(sp, in, statua))
    {
        statua_pictrix_dimittere(sp, statua);
        redde FALSUM;
    }
    redde VERUM;
}

b32
statua_pictrix_texturam_praesumere (
     StatuaPictrix* sp,
    constans Statua* statua)
{
    i32 k;

    si (!sp || !sp->pictrix || !statua)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < statua->texturarum; k++)
    {
        constans Imago* imago = &statua->texturae[k];
                   b32  adest = !imago->pixela;
                   i32  j;
                   s32  index;

        per (j = ZEPHYRUM; !adest && j < sp->texturarum_summa; j++)
        {
            adest = sp->texturae[j].tenentes > ZEPHYRUM
                && sp->texturae[j].fons == imago->pixela
                && sp->texturae[j].clavis.mensura_a == imago->latitudo
                && sp->texturae[j].clavis.mensura_b == imago->altitudo;
        }
        si (adest)
        {
            perge;
        }
        si (sp->praesumptarum >= STATUA_PICTRIX_PRAESUMPTAE_MAXIMAE)
        {
            redde FALSUM;
        }
        index = _texturam_tenere(sp, imago, _textura_lenis(statua, k),
            SINE_INDICE);
        si (index < ZEPHYRUM)
        {
            redde FALSUM;
        }
        sp->praesumptae[sp->praesumptarum++] = index;
        redde VERUM;
    }
    redde FALSUM;
}

vacuum
statua_pictrix_praesumptas_dimittere (
    StatuaPictrix* sp)
{
    i32 k;

    per (k = ZEPHYRUM; sp && k < sp->praesumptarum; k++)
    {
        s32 t = sp->praesumptae[k];

        si (sp->texturae[t].fontis_locus == SINE_INDICE)
        {
            sp->texturae[t].fons = NIHIL;    /* pixela mori possunt */
        }
        _texturam_dimittere(sp, t);
    }
    si (sp)
    {
        sp->praesumptarum = ZEPHYRUM;
    }
}

/* geometria propria statuae cuius loca mutantur: vertices ordine suo,
 * indices bis (secundi umbris, ut in _geometriam_tenere) */
interior s32
_geometriam_mutabilem (
      StatuaPictrix* sp,
    constans Statua* s)
{
    PiscinaNotatio  nota = piscina_notare(sp->piscina);
         Geometria* g;
               i32* indices;
               s32  k = ZEPHYRUM;

    dum (   k < STATUA_PICTRIX_STATUAE_MAXIMAE
         && sp->geometriae[k].tenentes > ZEPHYRUM)
    {
        k++;
    }
    indices = (i32*)piscina_allocare_ordinatum(sp->piscina,
        (memoriae_index)s->indicum * II * magnitudo(i32), VIII);
    si (k == STATUA_PICTRIX_STATUAE_MAXIMAE || !indices)
    {
        piscina_reficere(sp->piscina, nota);
        redde SINE_INDICE;
    }
    memcpy(indices, s->indices, (memoriae_index)s->indicum
        * magnitudo(i32));
    memcpy(indices + s->indicum, s->indices, (memoriae_index)s->indicum
        * magnitudo(i32));
    g = &sp->geometriae[k];
    memset(g, ZEPHYRUM, magnitudo(*g));
    g->vertices = pictrix_copiam_creare(sp->pictrix,
        "statua: vertices mutabiles", PICTRIX_COPIA_VERTICUM, NIHIL,
        s->verticum * VERTEX_OCTETI, VERUM);
    g->indices = pictrix_copiam_creare(sp->pictrix, "statua: indices",
        PICTRIX_COPIA_INDICUM, indices, s->indicum * II
        * (i32)magnitudo(i32), FALSUM);
    piscina_reficere(sp->piscina, nota);
    si (g->vertices.ansa == ZEPHYRUM || g->indices.ansa == ZEPHYRUM)
    {
        pictrix_copiam_solvere(sp->pictrix, g->vertices);
        pictrix_copiam_solvere(sp->pictrix, g->indices);
        memset(g, ZEPHYRUM, magnitudo(*g));
        redde SINE_INDICE;
    }
    g->umbrarum   = s->indicum;
    g->mutabilis  = VERUM;
    g->tenentes   = I;
    si ((i32)k >= sp->geometriarum_summa)
    {
        sp->geometriarum_summa = (i32)k + I;
    }
    redde k;
}

b32
statua_pictrix_renovare (
      StatuaPictrix* sp,
    constans Statua* statua)
{
        Inscriptio* in;
    PiscinaNotatio  nota;
               f32* vertices;
               s32  g;
               i32  k;
               b32  bene;

    si (   !statua || statua->verticum == ZEPHYRUM
        || statua->indicum == ZEPHYRUM
        || !statua_pictrix_parare(sp, statua))
    {
        redde FALSUM;
    }
    in    = &sp->inscriptiones[_inscriptionem_quaerere(sp, statua)];
    g     = in->geometria;
    nota  = piscina_notare(sp->piscina);
    vertices  = (f32*)piscina_allocare_ordinatum(sp->piscina,
        (memoriae_index)statua->verticum * VERTEX_OCTETI, VIII);
    si (!vertices)
    {
        piscina_reficere(sp->piscina, nota);
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < statua->verticum; k++)
    {
        memcpy(vertices + k * V, statua->positiones + k * III, III
            * magnitudo(f32));
        memcpy(vertices + k * V + III, statua->coordinatae + k * II, II
            * magnitudo(f32));
    }
    si (!sp->geometriae[g].mutabilis)
    {
        g = _geometriam_mutabilem(sp, statua);
    }
    bene = g >= ZEPHYRUM && pictrix_copiam_renovare(sp->pictrix,
        sp->geometriae[g].vertices, vertices, statua->verticum
        * VERTEX_OCTETI);
    piscina_reficere(sp->piscina, nota);
    si (g != in->geometria)
    {
        /* nova vacua numquam pingitur */
        _geometriam_dimittere(sp, bene ? in->geometria : g);
        in->geometria = bene ? g : in->geometria;
    }
    in->sphaeratae  = FALSUM;
    in->numerus     = ++sp->paratarum;    /* umbrae priores fallunt */
    redde bene;
}

vacuum
statua_pictrix_dimittere (
      StatuaPictrix* sp,
    constans Statua* statua)
{
    Inscriptio* in;
           s32  locus;
           i32  k;

    si (!sp || !sp->pictrix || !statua)
    {
        redde;
    }
    locus = _inscriptionem_quaerere(sp, statua);
    si (locus < ZEPHYRUM)
    {
        redde;
    }
    in = &sp->inscriptiones[locus];
    _geometriam_dimittere(sp, in->geometria);
    per (k = ZEPHYRUM; k < in->texturarum; k++)
    {
        s32 t = in->texturae[k];

        si (   t >= ZEPHYRUM && sp->texturae[t].fons
            && sp->texturae[t].fontis_locus == locus)
        {
            sp->texturae[t].fons = NIHIL;   /* pixela mori possunt */
        }
        _texturam_dimittere(sp, t);
    }
    /* quod allocatum est loco manet: paratio proxima eo utitur */
    _inscriptionem_solvere(sp, locus);
    in->statua      = NIHIL;
    in->geometria   = ZEPHYRUM;
    in->texturarum  = ZEPHYRUM;
    in->sphaeratae  = FALSUM;
}

vacuum
statua_pictrix_omnes_dimittere (
    StatuaPictrix* sp)
{
    s32 k;

    statua_pictrix_praesumptas_dimittere(sp);
    per (k = ZEPHYRUM; sp && sp->pictrix
        && k < STATUA_PICTRIX_STATUAE_MAXIMAE; k++)
    {
        si (sp->inscriptiones[k].statua)
        {
            statua_pictrix_dimittere(sp, sp->inscriptiones[k].statua);
        }
    }
}

b32
statua_pictrix_parata (
    constans StatuaPictrix* sp,
           constans Statua* statua)
{
    redde sp && sp->pictrix && statua
        && _inscriptionem_quaerere(sp, statua) >= ZEPHYRUM;
}

constans StatuaSphaera*
statua_pictrix_sphaerae (
      StatuaPictrix* sp,
    constans Statua* statua)
{
        Inscriptio* in;
               s32  locus = sp && sp->pictrix && statua
                   ? _inscriptionem_quaerere(sp, statua) : SINE_INDICE;
    PiscinaNotatio  nota;
     StatuaSphaera* computatae;

    si (locus < ZEPHYRUM || statua->partium == ZEPHYRUM)
    {
        redde NIHIL;
    }
    in = &sp->inscriptiones[locus];
    si (in->sphaeratae)
    {
        redde in->sphaerae;
    }
    si (in->sphaerarum < statua->partium)
    {
        in->sphaerae = (StatuaSphaera*)piscina_conari_allocare(
            sp->piscina, (memoriae_index)statua->partium
                * magnitudo(StatuaSphaera));
        in->sphaerarum = in->sphaerae ? statua->partium : ZEPHYRUM;
        si (!in->sphaerae)
        {
            redde NIHIL;
        }
    }
    nota        = piscina_notare(sp->piscina);
    computatae  = statua_sphaerae_partium(statua, sp->piscina);
    si (computatae)
    {
        memcpy(in->sphaerae, computatae, (memoriae_index)statua->partium
            * magnitudo(StatuaSphaera));
        in->sphaeratae = VERUM;
    }
    piscina_reficere(sp->piscina, nota);
    redde in->sphaeratae ? in->sphaerae : NIHIL;
}

i32
statua_pictrix_geometriae (
    constans StatuaPictrix* sp)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; sp && k < STATUA_PICTRIX_STATUAE_MAXIMAE; k++)
    {
        numerus += sp->geometriae[k].tenentes > ZEPHYRUM ? I : ZEPHYRUM;
    }
    redde numerus;
}

i32
statua_pictrix_texturae (
    constans StatuaPictrix* sp)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; sp && k < STATUA_PICTRIX_TEXTURAE_MAXIMAE; k++)
    {
        numerus += sp->texturae[k].tenentes > ZEPHYRUM ? I : ZEPHYRUM;
    }
    redde numerus;
}

vacuum
statua_pictrix_onus (
    constans StatuaPictrix* sp,
         StatuaPictrixOnus* onus)
{
    i32 k;

    si (!onus)
    {
        redde;
    }
    memset(onus, ZEPHYRUM, magnitudo(*onus));
    onus->statuae_maximae   = STATUA_PICTRIX_STATUAE_MAXIMAE;
    onus->texturae_maximae  = STATUA_PICTRIX_TEXTURAE_MAXIMAE;
    onus->geometriae        = statua_pictrix_geometriae(sp);
    onus->texturae          = statua_pictrix_texturae(sp);
    per (k = ZEPHYRUM; sp && k < STATUA_PICTRIX_STATUAE_MAXIMAE; k++)
    {
        si (sp->inscriptiones[k].statua)
        {
            onus->statuae++;
        }
    }
}


/* ==================================================
 * Pictura
 * ================================================== */

/* determinans partis III x III negativus: matrix ordinem verticum
 * vertit */
interior b32
_speculat (
    StereometriaMatrix m)
{
    redde stereometria_productum(
        stereometria_vector(m.e[ZEPHYRUM], m.e[I], m.e[II]),
        stereometria_crux(
            stereometria_vector(m.e[IV], m.e[V], m.e[VI]),
            stereometria_vector(m.e[VIII], m.e[IX], m.e[X]))) < 0.0f;
}

/* clavis ordinationis et pictionis: facies (II bita), inscriptio
 * statuae (CLAVIS_STATUAE_BITA), frons cedens (I bitum), pars
 * (CLAVIS_PARTIS_BITA). Partes
 * eiusdem clavis eandem geometriam, materiam et apparatum habent:
 * una pictio fiunt. Bita statuae
 * STATUA_PICTRIX_STATUAE_MAXIMAE capere debent: limes auctus sine
 * his bitis inscriptionem FALSAM legit (ruina, 2026-12-22) */
#define CLAVIS_PARTIS_BITA    XVIII     /* cum bito frondis */
#define CLAVIS_FRONS          0x20000u
#define CLAVIS_PARS_MAXIMA    0x1FFFFu
#define CLAVIS_STATUAE_BITA   XII
#define CLAVIS_STATUA_MAXIMA  0xFFFu

nomen character clavis_statuas_capit[
    STATUA_PICTRIX_STATUAE_MAXIMAE <= CLAVIS_STATUA_MAXIMA + I
        ? I : -I];

interior integer
_visas_comparare (
    constans vacuum* a,
    constans vacuum* b)
{
    constans Visa* x = (constans Visa*)a;
    constans Visa* y = (constans Visa*)b;

    si (x->clavis != y->clavis)
    {
        redde x->clavis < y->clavis ? -I : I;
    }
    si (x->ordo != y->ordo)
    {
        redde x->ordo < y->ordo ? -I : I;
    }
    redde ZEPHYRUM;
}

/* ordo idem ac comparatio (clavis, deinde ordo): partes iam per ordinem
 * colliguntur, et octeti clavis ab imo stabiliter digeruntur. Octetus
 * omnibus idem praeteritur. Paucae: per comparationem. */
interior vacuum
_visas_ordinare (
    StatuaPictrix* sp,
              i32  numerus)
{
     i32  summae[IV][CCLVI];
    Visa* a = sp->visae;
    Visa* b = sp->visae_alterae;
     i32  k;
     i32  j;

    si (numerus < LXIV)
    {
        qsort(sp->visae, (memoriae_index)numerus, magnitudo(Visa),
            _visas_comparare);
        redde;
    }
    memset(summae, ZEPHYRUM, magnitudo(summae));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        per (j = ZEPHYRUM; j < IV; j++)
        {
            summae[j][(a[k].clavis >> (j * VIII)) & 0xFFu]++;
        }
    }
    per (j = ZEPHYRUM; j < IV; j++)
    {
        Visa* c;
         i32  locus = ZEPHYRUM;

        si (summae[j][(a[ZEPHYRUM].clavis >> (j * VIII)) & 0xFFu]
            == numerus)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < CCLVI; k++)
        {
            i32 n = summae[j][k];

            summae[j][k]  = locus;
            locus         += n;
        }
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            b[summae[j][(a[k].clavis >> (j * VIII)) & 0xFFu]++] = a[k];
        }
        c = a;
        a = b;
        b = c;
    }
    sp->visae          = a;
    sp->visae_alterae  = b;
}

/* Quo partes colliguntur. Bis per quadrum lucis: semel oculo, semel
 * soli (tabula umbrarum). */
nomen structura {
                PictrixPictio* pictiones;
                      Propria* propria;
                 PictrixCopia  instantiae;
                 PictrixCopia  truncus;
    constans PictrixApparatus* apparatus;   /* per faciem */
           StereometriaMatrix  visus;       /* mundus -> spatium */
                StatuaCribrum  cribrum;     /* visus oculi; umbrantium
                                             * arca iudicat */
                          f32 arca[V];     /* medium x y, dimidium,
                                             * z minimum et maximum */
                          b32 illuminatum;
                          b32 umbrans;     /* emissiva omittitur */
                          /* umbrantium focorum: sphaerae eorum in
                           * mundo pro arca (ZEPHYRUM: arca) */
                          i32 focorum;
                          f32 foci[STATUA_PICTRIX_FOCI_MAXIMI][IV];
                          /* umbrantium sola: latera visus OCULI in
                           * spatio solis (normalis intus spectat,
                           * w distantia originis), vis venti, margo */
                          f32 latera[V][IV];
                          f32 ventus;
                          f32 margo;
                          b32 perforans;   /* puteus apertus est */
                          f32 minima;      /* radius per distantiam:
                                            * infra omittitur; 0
                                            * nihil */
           StereometriaVector oculus;      /* in spatio 'visus' */
                          b32 frondes;     /* proximae notantur */
           StereometriaVector scopus;      /* persona, item */
} Collectio;

nomen structura {
    i32 partes;
    i32 coacervatae;
    i32 praeteritae;
    i32 imparatae;
    i32 nimiae;
    i32 parvae;
    i32 indicum;
    i32 observati;      /* indices statuarum observatarum */
} Summa;

/* latus maius texturae in texellis, ut in pictrice est: qualitas
 * eam minuere potuit (_pixela_minuere) */
interior f32
_latus_texturae (
    constans StatuaPictrix* sp,
            constans Imago* imago)
{
    i32 latus = imago->latitudo > imago->altitudo ? imago->latitudo
        : imago->altitudo;
    i32 finis = sp->qualitas.texturae_latus;

    per (; finis > ZEPHYRUM && latus > finis; latus /= II)
    {
    }
    redde (f32)latus;
}

/* partes eiusdem clavis in pictionem unam */
/* puteo aperto herba et plantae molles cum solo exciduntur (focus
 * castrorum in prato); clauso solum quod vocans dixit */
interior b32
_perforatur (
        constans Collectio* c,
    constans StatuaMateria* materia)
{
    redde materia->perforabilis || (c->perforans
        && (materia->herbosa > 0.0f || materia->ventosa > 0.0f));
}

interior vacuum
_pictionem_componere (
         StatuaPictrix* sp,
    constans Collectio* c,
                   i32  clavis,
                   i32  instantia_prima,
                   i32  instantiarum,
                   i32  locus)
{
       constans Inscriptio* in = &sp->inscriptiones[
           (clavis >> CLAVIS_PARTIS_BITA) & CLAVIS_STATUA_MAXIMA];
          constans Statua* s   = in->statua;
      constans StatuaPars* pars =
          &s->partes[clavis & CLAVIS_PARS_MAXIMA];
    constans StatuaMateria* materia = pars->materia >= ZEPHYRUM
        ? &s->materiae[pars->materia] : NIHIL;
                       i32 facies = clavis >> (CLAVIS_PARTIS_BITA
                           + CLAVIS_STATUAE_BITA);
                   Propria* propria  = &c->propria[locus];
             PictrixPictio* pictio   = &c->pictiones[locus];
                       b32  praevia  = FALSUM;
                       b32  frons    = (clavis & CLAVIS_FRONS)
                           != ZEPHYRUM;

    memset(propria, ZEPHYRUM, magnitudo(*propria));
    memset(pictio, ZEPHYRUM, magnitudo(*pictio));
    propria->color[0] = propria->color[1] = 1.0f;
    propria->color[2] = propria->color[3] = 1.0f;
    propria->varia[0] = -1.0f;
    propria->varia[1] = c->illuminatum ? 0.0f : 1.0f;
    si (materia)
    {
        memcpy(propria->color, materia->color,
            magnitudo(propria->color));
        propria->varia[0] = materia->limen_alpha;
        propria->varia[2] = materia->nitor;
        propria->tempestas[1]  = (materia->nivalis ? 1.0f : 0.0f)
            + (materia->viridis ? 2.0f : 0.0f)
            + (materia->longinqua ? 4.0f : 0.0f)
            + (materia->horizontis ? 8.0f : 0.0f)
            + (_perforatur(c, materia) && !materia->ubique ? 16.0f
                : 0.0f)
            + (materia->ubique ? 32.0f : 0.0f)
            + (materia->cedens ? 64.0f : 0.0f)
            + (materia->parva && sp->parvis_cedendum ? 128.0f : 0.0f)
            + (frons ? 256.0f : 0.0f);
        propria->tempestas[2]  = materia->ventosa;
        propria->tempestas[3]  = materia->tremula;
        propria->varia[3]      = materia->metallum;
        si (materia->emissiva)
        {
            propria->varia[1] = 1.0f;
        }
        alioquin si (materia->translucida)
        {
            propria->varia[1] = 0.25f;
        }
        propria->involutio[0] = materia->repetit_s ? 1.0f : 0.0f;
        propria->involutio[1] = materia->repetit_t ? 1.0f : 0.0f;
        propria->involutio[2] = materia->speculat_s ? 1.0f : 0.0f;
        propria->involutio[3] = materia->speculat_t ? 1.0f : 0.0f;
        si (   materia->textura               >= ZEPHYRUM
            && in->texturae[materia->textura] >= ZEPHYRUM)
        {
            pictio->texturae[0] =
                sp->texturae[in->texturae[materia->textura]].textura;
        }
        si (   !sp->sine_tabulis && materia->tabula_normalium
            && in->texturae[materia->tabula_normalium - I] >= ZEPHYRUM)
        {
            pictio->texturae[2] = sp->texturae[in->texturae[
                materia->tabula_normalium - I]].textura;
            propria->tabulae[0] = materia->vis_normalium;
        }
        si (   !sp->sine_tabulis && materia->tabula_physica
            && in->texturae[materia->tabula_physica - I] >= ZEPHYRUM)
        {
            pictio->texturae[3] = sp->texturae[in->texturae[
                materia->tabula_physica - I]].textura;
            propria->tabulae[1] = materia->obscuratio;
        }
        pictio->captores[2] = materia->repetit_s && materia->repetit_t
            ? PICTRIX_CAPTOR_LINEARIS_REPETENS
            : PICTRIX_CAPTOR_LINEARIS;
        pictio->captores[3] = pictio->captores[2];
        /* color e longinquo lenis: latus texturae in texellis
         * (mensura texturae ipsius, post minutionem) */
        si (materia->procul_lenis && materia->textura >= ZEPHYRUM)
        {
            propria->tabulae[3] = _latus_texturae(sp,
                &s->texturae[materia->textura]);
        }
        /* materia proiecta: latus tegulae; umbrator tum per locum
         * in statua legit, semper repetens */
        si (materia->proiecta > 0.0f)
        {
            propria->tabulae[2]    = materia->proiecta;
            propria->tabulae[3]    = materia->mixtio;
            propria->tempestas[0]  = materia->tempestas;
            pictio->captores[2]    = PICTRIX_CAPTOR_LINEARIS_REPETENS;
            pictio->captores[3]    = PICTRIX_CAPTOR_LINEARIS_REPETENS;
        }
    }
    pictio->apparatus        = c->apparatus[facies];
    /* gramen: umbrator herbosus (in via lucis sola; via plana
     * laminas ut ceteras pingit) */
    si (   materia && materia->herbosa > 0.0f && c->illuminatum
        && !c->umbrans)
    {
        pictio->apparatus    = sp->herbis_foci
            ? sp->herbae_focorum[facies] : sp->herbosi[facies];
        propria->tabulae[2]  = materia->herbosa;
    }
    /* res cedens dum velum adest: umbrator apertus velum non habet */
    alioquin si (   (frons || (materia
                 && (   (materia->cedens && sp->velum_adest)
                     || (materia->parva && sp->parvis_cedendum))))
                 && c->apparatus == sp->lucidi)
    {
        pictio->apparatus = sp->lucerni[facies];
    }
    /* res quae hoc quadro nihil excidit: profunditas eius praevia */
    alioquin si (   sp->solidis_utendum && c->apparatus == sp->lucerni
                 && !frons
                 && propria->varia[0] <= 0.0f
                 && propria->color[3] >= 0.0f
                 && !(sp->foramen_adest && (!materia
                 || !materia->ubique || materia->longinqua))
                 && !(materia && (materia->horizontis
                 || (materia->viridis && sp->herbae_tingunt)
                 || (materia->cedens && sp->velum_adest)
                 || (materia->parva && sp->parvis_cedendum)
                 || materia->proiecta > 0.0f
                 || (c->perforans && _perforatur(c, materia)))))
    {
        pictio->apparatus  = sp->solidi[facies];
        praevia            = VERUM;
    }
    /* umbra materiae quae per alpha non exciditur: apparatus planus
     * (gradus verticis idem) in metam profunditatis solam sine
     * umbratore pixelorum pingit; machina tum profunditatem mature
     * probat et texturam non legit. Indices tum per loca sola.
     * Puteus autem in umbratore pixelorum exciditur: materia
     * perforabilis eum retinet dum puteus apertus est. */
    pictio->primus = pars->index_primus;
    si (   c->umbrans && propria->varia[0] <= 0.0f
        && propria->color[3] >= 0.0f
        && !(c->perforans && materia && _perforatur(c, materia)))
    {
        pictio->apparatus  = sp->plani[facies];
        pictio->primus     += sp->geometriae[in->geometria].umbrarum;
    }
    pictio->captores[0]      = PICTRIX_CAPTOR_PUNCTUM;
    pictio->vertices         = sp->geometriae[in->geometria].vertices;
    pictio->indices          = sp->geometriae[in->geometria].indices;
    pictio->numerus          = pars->indicum;
    pictio->trunci[0]        = c->truncus;
    pictio->propria          = propria;
    pictio->propria_mensura  = (i32)magnitudo(*propria);
    pictio->instantiae       = c->instantiae;
    pictio->instantia_prima  = instantia_prima;
    pictio->instantiarum     = instantiarum;
    si (praevia)
    {
        PictrixPictio* q = &sp->praeviae[sp->praeviarum];

        *q = *pictio;
        memset(q->texturae, ZEPHYRUM, magnitudo(q->texturae));
        q->apparatus  = sp->praevii[facies];
        q->primus     += sp->geometriae[in->geometria].umbrarum;
        sp->praeviarum++;
    }
}

interior b32
_argumenta_valent (
     constans StatuaPictrix* sp,
      constans StatuaLocata* locatae,
                        i32  numerus,
      constans StatuaOculus* oculus,
                        i32  latitudo,
                        i32  altitudo)
{
    i32 k;

    si (   !sp || !sp->pictrix || !oculus || (numerus && !locatae)
        || latitudo == ZEPHYRUM || altitudo == ZEPHYRUM
        || !(oculus->prope > 0.0f)
        || !(oculus->campus >= STATUA_OCULI_CAMPUS_MINIMUS)
        || !(oculus->campus <= STATUA_OCULI_CAMPUS_MAXIMUS))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (   !locatae[k].statua
            || (locatae[k].statua->nodorum && !locatae[k].matrices))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* materia quae umbram iacit: neque lucens, neque longinqua, neque
 * aqua fluens, neque gramen */
interior b32
_umbram_iacit (
    constans StatuaMateria* materia)
{
    redde !materia || !(materia->emissiva || materia->longinqua
        || materia->horizontis || materia->sine_umbra || materia->fluens
        || materia->herbosa > 0.0f);
}

/* quantum ventus partem ad summum moveat (vertices.umbrator: fines
 * functionum sinus). @sphaera: in statua */
interior f32
_venti_motus (
                       f32  ventus,
    constans StatuaSphaera* sphaera,
    constans StatuaMateria* materia)
{
    f32 alta = (sphaera->y + sphaera->radius) * 0.1f;

    alta = alta > 0.0f ? alta : 0.0f;
    redde ventus * ((f32)fabs((f64)materia->ventosa) * 1.6f
        * alta * alta + (f32)fabs((f64)materia->tremula) * 0.6f);
}

/* num pars ventosa frondibus cedentibus notanda sit: sphaera eius
 * (NIHIL: ignota) oculum aut lineam ad personam prope tangit. Ceterae
 * umbratorem celeriorem servant */
interior b32
_frons_cedit (
         constans Collectio* c,
     constans StatuaMateria* materia,
     constans StatuaSphaera* sphaera,
         StereometriaVector  p,
                        f32  r)
{
    f32 longitudo;
    f32 pars;

    si (   !c->frondes || !materia || !(materia->ventosa > 0.0f)
        || materia->herbosa > 0.0f)
    {
        redde FALSUM;
    }
    si (   !sphaera
        || stereometria_productum(p, p) < (r + FRONDIUM_PROPE)
            * (r + FRONDIUM_PROPE))
    {
        redde VERUM;
    }
    longitudo = stereometria_productum(c->scopus, c->scopus);
    pars = longitudo > 0.0f ? stereometria_productum(p, c->scopus)
        / longitudo : 0.0f;
    pars  = pars < 0.0f ? 0.0f : pars > 1.0f ? 1.0f : pars;
    p.x   -= c->scopus.x * pars;
    p.y   -= c->scopus.y * pars;
    p.z   -= c->scopus.z * pars;
    redde stereometria_productum(p, p) < (r + FRONDIUM_LATUS)
        * (r + FRONDIUM_LATUS);
}

/* sphaera partis tota extra arcam lucis iacet */
interior b32
_extra_arcam (
    constans Collectio* c,
    StereometriaVector  p,
                   f32  r)
{
    si (c->focorum > ZEPHYRUM)
    {
        i32 k;

        per (k = ZEPHYRUM; k < c->focorum; k++)
        {
            f32 x = p.x - c->foci[k][ZEPHYRUM];
            f32 y = p.y - c->foci[k][I];
            f32 z = p.z - c->foci[k][II];
            f32 s = r + c->foci[k][III];

            si (x * x + y * y + z * z < s * s)
            {
                redde FALSUM;
            }
        }
        redde VERUM;
    }
    redde p.x + r < c->arca[0] - c->arca[2]
        || p.x - r > c->arca[0] + c->arca[2]
        || p.y + r < c->arca[1] - c->arca[2]
        || p.y - r > c->arca[1] + c->arca[2]
        || p.z + r < c->arca[3] || p.z - r > c->arca[4];
}

/* UMBRA INUTILIS: sphaera a sole usque ad fundum tabulae tracta tota
 * extra latus aliquod visus oculi iacet: nullum pixelum visum umbram
 * eius accipit. Ventus rem movet (vertices.umbrator: summa motus ibi,
 * fines functionum sinus), lectio tabulae pixela vicina legit
 * ('margo'). */
interior b32
_umbra_inutilis (
    constans Collectio* c,
    StereometriaVector  p,         /* centrum in spatio solis */
                   f32  radius,    /* ibidem */
                   f32  motus)     /* venti */
{
    f32 r = radius + c->margo + motus;
    f32 via;
    f32 d;
    i32 k;

    via = p.z + r - c->arca[3];
    per (k = ZEPHYRUM; k < V; k++)
    {
        constans f32* l = c->latera[k];

        d = l[0] * p.x + l[I] * p.y + l[II] * p.z + l[III] + r;
        si (l[II] < 0.0f)
        {
            d -= l[II] * via;
        }
        si (d < 0.0f)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* latera visus oculi in spatium solis: dexter, sinister, summum,
 * imum, proximum */
interior vacuum
_latera_visus_ponere (
                Collectio* c,
    constans StatuaOculus* oculus,
                      f32  ratio,          /* latitudo / altitudo */
       StereometriaMatrix  oculi_ad_solem)
{
                   f32 t = (f32)tan((f64)(oculus->campus
                       * STEREOMETRIA_PI / 360.0f));
    StereometriaVector n[V];
                   i32 k;

    n[ZEPHYRUM]  = stereometria_vector(-1.0f, 0.0f, -t * ratio);
    n[I]         = stereometria_vector(1.0f, 0.0f, -t * ratio);
    n[II]        = stereometria_vector(0.0f, -1.0f, -t);
    n[III]       = stereometria_vector(0.0f, 1.0f, -t);
    n[IV]        = stereometria_vector(0.0f, 0.0f, -1.0f);
    per (k = ZEPHYRUM; k < V; k++)
    {
        StereometriaVector v = stereometria_normalizare(
            stereometria_directionem_transformare(oculi_ad_solem,
                n[k]));

        c->latera[k][0]   = v.x;
        c->latera[k][I]   = v.y;
        c->latera[k][II]  = v.z;
        c->latera[k][III]  = -(v.x * oculi_ad_solem.e[XII]
            + v.y * oculi_ad_solem.e[XIII]
            + v.z * oculi_ad_solem.e[XIV]);
    }
    c->latera[IV][III] -= oculus->prope;
}

/* pars dimidiae altitudinis picturae -> radius per distantiam: oculus
 * artus (campus parvus) res longinquas magnas videt */
interior f32
_limen_parvarum (
    constans StatuaOculus* oculus,
                      f32  minima)
{
    redde minima * (f32)tan((f64)(oculus->campus * STEREOMETRIA_PI
        / 360.0f));
}

/* statua TOTA minor videtur quam qualitas pingi iubet. De parte sola
 * numquam iudicatur: paries frustis careret, persona membris. Quod
 * cyclos habet (persona, bestia) semper pingitur, ne hostis lateat */
interior b32
_nimis_parva (
        constans Collectio* c,
     constans StatuaLocata* locata,
        StereometriaMatrix  basis)
{
        constans Statua* s = locata->statua;
     StereometriaVector  medium;
                    f32  ambitus = 0.0f;
                    f32  x;
                    f32  y;
                    f32  z;
                    b32  inventa = FALSUM;
                    i32  nodus;
                    i32  j;

    si (   c->minima <= 0.0f || !locata->sphaerae
        || s->cyclorum > ZEPHYRUM)
    {
        redde FALSUM;
    }
    medium = stereometria_vector(0.0f, 0.0f, 0.0f);
    per (nodus = ZEPHYRUM; nodus < s->nodorum; nodus++)
    {
        constans StatuaRete* rete;
         StereometriaMatrix  m;
                        f32  amplificatio;

        si (s->nodi[nodus].rete < ZEPHYRUM)
        {
            perge;
        }
        rete          = &s->retia[s->nodi[nodus].rete];
        m             = stereometria_multiplicare(basis,
            locata->matrices[nodus]);
        amplificatio  = statua_amplificatio(m);
        per (j = ZEPHYRUM; j < rete->partium; j++)
        {
            constans StatuaSphaera* sphaera
                = &locata->sphaerae[rete->pars_prima + j];
                StereometriaVector centrum;
                               f32 extensio;

            centrum = stereometria_punctum_transformare(m,
                stereometria_vector(sphaera->x, sphaera->y,
                    sphaera->z), NIHIL);
            si (!inventa)
            {
                medium   = centrum;
                inventa  = VERUM;
            }
            x = centrum.x - medium.x;
            y = centrum.y - medium.y;
            z = centrum.z - medium.z;
            extensio  = (f32)sqrt((f64)(x * x + y * y + z * z))
                + sphaera->radius * amplificatio;
            si (extensio > ambitus)
            {
                ambitus = extensio;
            }
        }
    }
    si (!inventa)
    {
        redde FALSUM;
    }
    x = medium.x - c->oculus.x;
    y = medium.y - c->oculus.y;
    z = medium.z - c->oculus.z;
    redde ambitus * ambitus
        < c->minima * c->minima * (x * x + y * y + z * z);
}

/* ut stereometria_punctum_transformare, sine exemplari matricis: haec
 * et sequens milies per quadrum vocantur */
interior vacuum
_punctum_ferre (
    constans StereometriaMatrix* m,
                            f32  x,
                            f32  y,
                            f32  z,
                            f32* exitus)    /* III */
{
    constans f32* e = m->e;

    exitus[ZEPHYRUM]  = e[ZEPHYRUM] * x + e[IV] * y + e[VIII] * z
        + e[XII];
    exitus[I]   = e[I] * x + e[V] * y + e[IX] * z + e[XIII];
    exitus[II]  = e[II] * x + e[VI] * y + e[X] * z + e[XIV];
}

/* quantum matrix longitudinem ullam summum augeat: ratio eadem quae
 * statua_amplificatio (axes recti: maximus; aliter summa quadratorum),
 * radice una */
interior f32
_amplificatio_celer (
    constans StereometriaMatrix* m)
{
    constans f32* e  = m->e;
             f32  aa = e[ZEPHYRUM] * e[ZEPHYRUM] + e[I] * e[I]
                 + e[II] * e[II];
             f32 bb = e[IV] * e[IV] + e[V] * e[V] + e[VI] * e[VI];
             f32 dd = e[VIII] * e[VIII] + e[IX] * e[IX] + e[X] * e[X];
             f32 ab = e[ZEPHYRUM] * e[IV] + e[I] * e[V]
                 + e[II] * e[VI];
             f32 ad = e[ZEPHYRUM] * e[VIII] + e[I] * e[IX]
                 + e[II] * e[X];
             f32 bd = e[IV] * e[VIII] + e[V] * e[IX] + e[VI] * e[X];
             f32 maximum = aa > bb ? aa : bb;

    maximum = dd > maximum ? dd : maximum;
    si (   ab * ab <= AXIUM_CAUTIO * aa * bb
        && ad * ad <= AXIUM_CAUTIO * aa * dd
        && bd * bd <= AXIUM_CAUTIO * bb * dd)
    {
        redde (f32)sqrt((f64)maximum) * 1.001f;
    }
    redde (f32)sqrt((f64)(aa + bb + dd));
}

/* sphaera omnium partium: medium capsae sphaerarum, radius distantia
 * maxima. Amplificatio numquam infra veram est, ergo nec radius.
 * Partes ultra SPHAERULAE_MAXIMAE: dimidia diagonalis capsae */
interior vacuum
_formam_totam_facere (
                       FormaTota* f,
                 constans Statua* s,
     constans StereometriaMatrix* matrices,
          constans StatuaSphaera* sphaerae,
                             f32  ventus)
{
    f32 sphaerulae[SPHAERULAE_MAXIMAE][IV];
    f32 minima[III];
    f32 maxima[III];
    f32 summa;
    i32 nodus;
    i32 i;
    i32 j;

    f->partium  = ZEPHYRUM;
    f->radius   = 0.0f;
    f->motus    = 0.0f;
    per (i = ZEPHYRUM; i < III; i++)
    {
        minima[i] = 0.0f;
        maxima[i] = 0.0f;
    }
    per (nodus = ZEPHYRUM; nodus < s->nodorum; nodus++)
    {
        constans StatuaRete* rete;
                        f32  amplificatio;

        si (s->nodi[nodus].rete < ZEPHYRUM)
        {
            perge;
        }
        rete          = &s->retia[s->nodi[nodus].rete];
        amplificatio  = _amplificatio_celer(&matrices[nodus]);
        per (j = ZEPHYRUM; j < rete->partium; j++)
        {
                               i32  index    = rete->pars_prima + j;
            constans StatuaSphaera* q        = &sphaerae[index];
                               s32  materia  = s->partes[index].materia;
                               f32  v[IV];

            _punctum_ferre(&matrices[nodus], q->x, q->y, q->z, v);
            v[III] = q->radius * amplificatio;
            per (i = ZEPHYRUM; i < III; i++)
            {
                f32 ab_imo     = v[i] - v[III];
                f32 ad_summum  = v[i] + v[III];

                si (f->partium == ZEPHYRUM || ab_imo < minima[i])
                {
                    minima[i] = ab_imo;
                }
                si (f->partium == ZEPHYRUM || ad_summum > maxima[i])
                {
                    maxima[i] = ad_summum;
                }
            }
            si (f->partium < SPHAERULAE_MAXIMAE)
            {
                memcpy(sphaerulae[f->partium], v, magnitudo(v));
            }
            f->partium++;
            si (ventus > 0.0f && materia >= ZEPHYRUM)
            {
                f32 motus = _venti_motus(ventus, q,
                    &s->materiae[materia]);

                f->motus = motus > f->motus ? motus : f->motus;
            }
        }
    }
    summa = 0.0f;
    per (i = ZEPHYRUM; i < III; i++)
    {
        f32 semi = (maxima[i] - minima[i]) * 0.5f;

        f->medium[i]  = (minima[i] + maxima[i]) * 0.5f;
        summa         += semi * semi;
    }
    si (f->partium > SPHAERULAE_MAXIMAE)
    {
        f->radius = (f32)sqrt((f64)summa);
        redde;
    }
    per (j = ZEPHYRUM; j < f->partium; j++)
    {
        f32 radius;

        summa = 0.0f;
        per (i = ZEPHYRUM; i < III; i++)
        {
            f32 d = sphaerulae[j][i] - f->medium[i];

            summa += d * d;
        }
        radius     = (f32)sqrt((f64)summa) + sphaerulae[j][III];
        f->radius  = radius > f->radius ? radius : f->radius;
    }
}

/* LOCATAS PARARE: semel per quadrum, ante cribra. @foci: lucernae
 * umbras petunt, ergo et personis (sine sphaeris suis) sphaerae
 * quaeruntur. Redde: FALSUM si memoria deficit */
interior b32
_locatas_parare (
            StatuaPictrix* sp,
    constans StatuaLocata* locatae,
                      i32  numerus,
                      f32  ventus,
                      b32  foci)
{
    i32 k;

    si (numerus > sp->paratarum_capacitas)
    {
                 i32  capacitas = numerus + numerus / II;
        LocataParata* series = (LocataParata*)piscina_conari_allocare(
            sp->piscina,
            (memoriae_index)capacitas * magnitudo(LocataParata));

        si (!series)
        {
            redde FALSUM;
        }
        sp->paratae              = series;
        sp->paratarum_capacitas  = capacitas;
    }
    sp->rerum_cursus++;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
         constans StatuaLocata* l         = &locatae[k];
        constans StatuaSphaera* sphaerae  = l->sphaerae;
                  LocataParata* q         = &sp->paratae[k];
                     FormaTota* f;

        q->radius   = -1.0f;
        q->motus    = 0.0f;
        q->partium  = ZEPHYRUM;
        /* eadem saepe continua veniunt (arbores tesserae) */
        q->inscriptio = k > ZEPHYRUM
            && locatae[k - I].statua == l->statua
            ? sp->paratae[k - I].inscriptio
            : _inscriptionem_quaerere(sp, l->statua);
        si (   q->inscriptio < ZEPHYRUM
            || sp->inscriptiones[q->inscriptio].geometria < ZEPHYRUM)
        {
            perge;
        }
        si (!sphaerae && foci)
        {
            sphaerae = statua_pictrix_sphaerae(sp, l->statua);
        }
        si (!sphaerae)
        {
            perge;
        }
        f = &sp->formae[q->inscriptio];
        si (   f->cursus   != sp->rerum_cursus
            || f->matrices != l->matrices || f->sphaerae != sphaerae)
        {
            _formam_totam_facere(f, l->statua, l->matrices, sphaerae,
                ventus);
            f->matrices  = l->matrices;
            f->sphaerae  = sphaerae;
            f->cursus    = sp->rerum_cursus;
        }
        _punctum_ferre(&l->locatio, f->medium[ZEPHYRUM], f->medium[I],
            f->medium[II], q->medium);
        q->radius = f->radius * _amplificatio_celer(&l->locatio)
            * TOTIUS_CAUTIO + TOTIUS_MARGO;
        q->motus    = f->motus;
        q->partium  = f->partium;
    }
    redde VERUM;
}

/* locata TOTA extra collectionem iacet: partes eius non iudicantur */
interior b32
_tota_extra (
       constans Collectio* c,
    constans LocataParata* q,
                      f32  amplificatio)    /* visus */
{
    StereometriaVector p;
                   f32 r = q->radius * amplificatio;
                   f32 v[III];

    si (q->radius < 0.0f)
    {
        redde FALSUM;
    }
    _punctum_ferre(&c->visus, q->medium[ZEPHYRUM], q->medium[I],
        q->medium[II], v);
    p = stereometria_vector(v[ZEPHYRUM], v[I], v[II]);
    si (!c->umbrans)
    {
        redde statua_cribrum_excludit(&c->cribrum, p, r);
    }
    redde _extra_arcam(c, p, r) || (c->focorum == ZEPHYRUM
        && _umbra_inutilis(c, p, r, q->motus));
}

/* partes intra visum collectionis colligere, ordinare, in pictiones
 * coacervare et matrices instantiarum mittere. Locatae antea paratae
 * sint (_locatas_parare) */
interior b32
_colligere (
            StatuaPictrix* sp,
    constans StatuaLocata* locatae,
                      i32  numerus,
       constans Collectio* c,
                    Summa* summa)
{
       constans StatuaLocata* locata;
      constans StatuaSphaera* sphaerae;
             constans Statua* s;
         constans StatuaRete* rete;
      constans StatuaMateria* materia;
          StereometriaMatrix  basis;
          StereometriaMatrix  m;
                         s32  inscriptio;
                         i32  k;
                         i32  nodus;
                         i32  j;
                         i32  cursus;
                         b32  observata;
                         f32  visus_amplificatio
                             = statua_amplificatio(c->visus);

    memset(summa, ZEPHYRUM, magnitudo(*summa));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        locata      = &locatae[k];
        s           = locata->statua;
        inscriptio  = sp->paratae[k].inscriptio;
        si (inscriptio < ZEPHYRUM)
        {
            summa->imparatae++;
            perge;
        }
        si (   (locata->sphaerae || c->focorum > ZEPHYRUM)
            && _tota_extra(c, &sp->paratae[k], visus_amplificatio))
        {
            summa->praeteritae += sp->paratae[k].partium;
            perge;
        }
        si (sp->inscriptiones[inscriptio].geometria < ZEPHYRUM)
        {
            perge;
        }
        observata  = _observatur(sp, s);
        sphaerae   = locata->sphaerae;
        si (!sphaerae && c->focorum > ZEPHYRUM)
        {
            sphaerae = statua_pictrix_sphaerae(sp, s);
        }
        basis = stereometria_multiplicare(c->visus, locata->locatio);
        si (_nimis_parva(c, locata, basis))
        {
            summa->parvae++;
            perge;
        }
        per (nodus = ZEPHYRUM; nodus < s->nodorum; nodus++)
        {
            b32 speculum;
            f32 amplificatio;

            si (s->nodi[nodus].rete < ZEPHYRUM)
            {
                perge;
            }
            rete      = &s->retia[s->nodi[nodus].rete];
            m         = stereometria_multiplicare(basis,
                locata->matrices[nodus]);
            speculum      = _speculat(m);
            amplificatio  = statua_amplificatio(m);
            per (j = ZEPHYRUM; j < rete->partium; j++)
            {
                                i32  index  = rete->pars_prima + j;
                constans StatuaPars* pars   = &s->partes[index];
                                i32  facies = speculum
                                    ? FACIES_POSTERIOR
                                    : FACIES_ANTERIOR;
                constans StatuaSphaera* sphaera  = NIHIL;
                    StereometriaVector  centrum;
                                   f32  radius   = 0.0f;

                centrum = stereometria_vector(0.0f, 0.0f, 0.0f);
                si (sphaerae)
                {
                    sphaera = &sphaerae[index];
                    centrum = stereometria_punctum_transformare(m,
                        stereometria_vector(sphaera->x, sphaera->y,
                            sphaera->z), NIHIL);
                    radius = sphaera->radius * amplificatio;
                    si (c->umbrans ? _extra_arcam(c, centrum, radius)
                        : statua_cribrum_excludit(&c->cribrum, centrum,
                              radius))
                    {
                        summa->praeteritae++;
                        perge;
                    }
                }
                si (pars->indicum == ZEPHYRUM)
                {
                    perge;
                }
                materia = pars->materia >= ZEPHYRUM
                    ? &s->materiae[pars->materia] : NIHIL;
                si (c->umbrans && !_umbram_iacit(materia))
                {
                    perge;
                }
                /* cortex qui umbram solam iacit non videtur */
                si (!c->umbrans && materia && materia->umbra_sola)
                {
                    perge;
                }
                /* aqua fluens ut flumen pingitur */
                si (materia && materia->fluens && sp->fluentia)
                {
                    perge;
                }
                si (   c->umbrans && sphaera && c->focorum == ZEPHYRUM
                    && _umbra_inutilis(c, centrum, radius,
                           materia && c->ventus > 0.0f
                               ? _venti_motus(c->ventus, sphaera,
                                     materia) : 0.0f))
                {
                    summa->praeteritae++;
                    perge;
                }
                si (   summa->partes >= sp->pictionum_maximum
                    || index > CLAVIS_PARS_MAXIMA)
                {
                    summa->nimiae++;
                    perge;
                }
                si (materia && materia->bilateralis)
                {
                    facies = FACIES_AMBAE;
                }
                sp->visae[summa->partes].clavis =
                      (facies << (CLAVIS_PARTIS_BITA
                          + CLAVIS_STATUAE_BITA))
                    | ((i32)inscriptio << CLAVIS_PARTIS_BITA) | index
                    | (_frons_cedit(c, materia, sphaera, centrum,
                        radius) ? CLAVIS_FRONS : ZEPHYRUM);
                sp->visae[summa->partes].ordo = summa->partes;
                si (c->focorum > ZEPHYRUM)
                {
                    FociRes* r = &sp->sphaerae_focorum[summa->partes];

                    r->medium[ZEPHYRUM]  = centrum.x;
                    r->medium[I]         = centrum.y;
                    r->medium[II]        = centrum.z;
                    r->radius            = sphaera ? radius : -1.0f;
                    si (sphaera && materia && c->ventus > 0.0f)
                    {
                        r->radius += _venti_motus(c->ventus, sphaera,
                            materia);
                    }
                }
                memcpy(sp->matrices + summa->partes * XVI, m.e,
                    INSTANTIA_OCTETI);
                summa->indicum += pars->indicum;
                si (observata)
                {
                    summa->observati += pars->indicum;
                }
                summa->partes++;
            }
        }
    }
    si (summa->partes == ZEPHYRUM)
    {
        redde VERUM;
    }
    _visas_ordinare(sp, summa->partes);
    cursus = ZEPHYRUM;
    per (k = ZEPHYRUM; k < summa->partes; k++)
    {
        memcpy(sp->matrices_ordinatae + k * XVI,
            sp->matrices + sp->visae[k].ordo * XVI, INSTANTIA_OCTETI);
        si (   k + I                   == summa->partes
            || sp->visae[k + I].clavis != sp->visae[cursus].clavis)
        {
            _pictionem_componere(sp, c, sp->visae[cursus].clavis,
                cursus, k + I - cursus, summa->coacervatae);
            summa->coacervatae++;
            cursus = k + I;
        }
    }
    /* facies focorum instantias suas ipsae mittunt */
    redde c->focorum > ZEPHYRUM
        || pictrix_copiam_renovare(sp->pictrix, c->instantiae,
        sp->matrices_ordinatae, summa->partes * INSTANTIA_OCTETI);
}

/* partes oculo visas parare. Truncus quadri (proiectio, lux)
 * impletur sed NON mittitur: vocans reliqua addit. */
interior b32
_pictiones_parare (
            StatuaPictrix* sp,
    constans StatuaLocata* locatae,
                      i32  numerus,
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo,
                      b32  lucida,
            TruncusQuadri* truncus,
      StatuaPictrixNumeri* n)
{
             Collectio c;
                 Summa summa;
    StereometriaMatrix proiectio;
    StereometriaVector lux;

    sp->pictionum   = ZEPHYRUM;
    sp->praeviarum  = ZEPHYRUM;
    sp->pictae      = ZEPHYRUM;
    sp->umbrantium  = ZEPHYRUM;
    sp->fluentia    = lucida && sp->fluentia;
    memset(truncus, ZEPHYRUM, magnitudo(*truncus));
    memset(&c, ZEPHYRUM, magnitudo(c));
    c.pictiones   = sp->pictiones;
    c.propria     = sp->propria;
    c.instantiae  = sp->instantiae;
    c.truncus     = sp->truncus;
    c.apparatus    = !lucida ? sp->plani
        : sp->qualitas.umbrator_simplex ? sp->simplices
        : sp->lucernis_utendum ? sp->lucerni : sp->lucidi;
    c.minima       = lucida ? _limen_parvarum(oculus,
        sp->qualitas.res_minima) : 0.0f;
    c.perforans    = lucida && sp->perforans;
    c.visus        = statua_oculi_matrix(oculus);
    c.cribrum      = statua_cribrum(oculus, latitudo, altitudo);
    c.illuminatum  = oculus->illuminatum;
    c.frondes      = lucida && sp->frondes_adsunt;
    si (c.frondes)
    {
        c.scopus = stereometria_punctum_transformare(c.visus,
            sp->frondium_scopus, NIHIL);
    }
    proiectio = stereometria_perspectiva_inversa(
        oculus->campus * STEREOMETRIA_PI / 180.0f,
        (f32)latitudo / (f32)altitudo, oculus->prope);
    lux = statua_oculi_lux(oculus);
    memcpy(truncus->proiectio, proiectio.e, magnitudo(proiectio.e));
    truncus->lux[0] = lux.x;
    truncus->lux[1] = lux.y;
    truncus->lux[2] = lux.z;
    truncus->lux[3] = STATUA_LUX_FUNDI;
    /* sursum mundi in spatio oculi: columna secunda visus */
    truncus->sursum[0] = c.visus.e[IV];
    truncus->sursum[1] = c.visus.e[V];
    truncus->sursum[2] = c.visus.e[VI];
    si (!_colligere(sp, locatae, numerus, &c, &summa))
    {
        redde FALSUM;
    }
    n->pictiones            = summa.partes;
    n->coacervatae          = summa.coacervatae;
    n->praeteritae          = summa.praeteritae;
    n->imparatae            = summa.imparatae;
    n->nimiae               = summa.nimiae;
    n->trianguli            = summa.indicum / III;
    n->parvae               = summa.parvae;
    n->trianguli_observati  = summa.observati / III;
    sp->pictionum           = summa.coacervatae;
    redde VERUM;
}

b32
statua_pictrix_pingere (
            StatuaPictrix* sp,
    constans StatuaLocata* locatae,
                      i32  numerus,
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo,
      StatuaPictrixNumeri* numeri)
{
    StatuaPictrixNumeri n;
          TruncusQuadri truncus;

    memset(&n, ZEPHYRUM, magnitudo(n));
    si (numeri)
    {
        *numeri = n;
    }
    si (   !_argumenta_valent(sp, locatae, numerus, oculus, latitudo,
               altitudo)
        || !_locatas_parare(sp, locatae, numerus, 0.0f, FALSUM)
        || !_pictiones_parare(sp, locatae, numerus, oculus, latitudo,
               altitudo, FALSUM, &truncus, &n)
        || !pictrix_copiam_renovare(sp->pictrix, sp->truncus, &truncus,
               (i32)magnitudo(truncus)))
    {
        redde FALSUM;
    }
    si (sp->pictionum > ZEPHYRUM)
    {
        pictrix_horologium_incipere(sp->pictrix,
            STATUA_PICTRIX_HOROLOGIUM);
        n.pictae = pictrix_pingere(sp->pictrix, sp->pictiones,
            sp->pictionum);
        pictrix_horologium_finire(sp->pictrix,
            STATUA_PICTRIX_HOROLOGIUM);
    }
    si (numeri)
    {
        *numeri = n;
    }
    redde VERUM;
}

/* UMBRAE NUBIUM in truncum: locus campi nubium loci mundi est locus
 * ipse, motus strati, et via radii solis a terra ad stratum (altitudo
 * et divisor idem ac in caelo picto: umbra sub nube visa iacet). Vis
 * evanescit caelo fere toto tecto (lux solis iam aequaliter minuta) et
 * sole humili (via in infinitum it) */
interior vacuum
_umbras_nubium_ponere (
                     TruncusQuadri* truncus,
         constans StatuaPictrixLux* l,
                StereometriaVector  sol)
{
    f32 tegumen = l->nubes > 0.0f ? (l->nubes < 1.0f ? l->nubes : 1.0f)
        : 0.0f;
    f32 vis = l->nubium_umbrae > 0.0f
        ? (l->nubium_umbrae < 1.0f ? l->nubium_umbrae : 1.0f) : 0.0f;
    f32 tectum  = (0.92f - tegumen) * 2.5f;
    f32 altus   = (sol.y - 0.05f) * 6.0f;
    f32 via;

    tectum  = tectum > 0.0f ? (tectum < 1.0f ? tectum : 1.0f) : 0.0f;
    altus   = altus > 0.0f ? (altus < 1.0f ? altus : 1.0f) : 0.0f;
    vis     *= tectum * altus;
    si (tegumen <= 0.0f || vis <= 0.0f)
    {
        /* truncus iam ZEPHYRUM: nullae umbrae */
        redde;
    }
    via                         = 420.0f / (sol.y + 0.10f);
    truncus->nubium_umbra[0]    = l->nubium_locus[0] + sol.x * via;
    truncus->nubium_umbra[I]    = l->nubium_locus[I] + sol.z * via;
    truncus->nubium_umbra[II]   = l->nubium_phasis;
    truncus->nubium_umbra[III]  = 0.80f + (0.22f - 0.80f) * tegumen;
    truncus->nubium_vis[0]      = vis;
}

/* VENTUS in truncum quadri: vector in spatio oculi (longitudo vis),
 * phasis flatuum in cyclis (ad M cyclos involuta, ne sinus
 * praecisionem perdat: multiplicatores umbratoris 1.7 et 9 cyclos
 * integros servant), directio in mundo et cycli per unitatem. Ventus
 * nullus haec ZEPHYRUM relinquit; ordines mundi_x et mundi_z semper
 * ponuntur */
interior vacuum
_ventum_ponere (
                 TruncusQuadri* truncus,
     constans StatuaPictrixLux* l,
            StereometriaMatrix  visus,      /* mundus -> spatium */
            StereometriaMatrix  inversa)    /* spatium -> mundus */
{
    f32 vis  = (f32)sqrt((f64)(l->ventus[0] * l->ventus[0]
        + l->ventus[1] * l->ventus[1]));
    f32 unda = l->venti_unda > 0.0f ? l->venti_unda : 14.0f;
    f32 celeritas
        = l->venti_celeritas > 0.0f ? l->venti_celeritas : 5.0f;
    StereometriaVector v;

    /* ordines mundi SEMPER: foramen terrae longinquae iis utitur
     * etiam sine vento */
    truncus->mundi_x[0] = inversa.e[ZEPHYRUM];
    truncus->mundi_x[1] = inversa.e[IV];
    truncus->mundi_x[2] = inversa.e[VIII];
    truncus->mundi_x[3] = inversa.e[XII];
    truncus->mundi_y[0] = inversa.e[I];
    truncus->mundi_y[1] = inversa.e[V];
    truncus->mundi_y[2] = inversa.e[IX];
    truncus->mundi_y[3] = inversa.e[XIII];
    truncus->mundi_z[0] = inversa.e[II];
    truncus->mundi_z[1] = inversa.e[VI];
    truncus->mundi_z[2] = inversa.e[X];
    truncus->mundi_z[3] = inversa.e[XIV];
    /* ora foraminis item sine vento */
    truncus->venti_unda[3] = l->foraminis_ora > 0.0f
        ? l->foraminis_ora : 0.0f;
    si (!(vis > 0.0f))
    {
        redde;
    }
    v = stereometria_directionem_transformare(visus,
        stereometria_vector(l->ventus[0], 0.0f, l->ventus[1]));
    truncus->ventus[0] = v.x;
    truncus->ventus[1] = v.y;
    truncus->ventus[2] = v.z;
    truncus->ventus[3]      = (f32)fmod(
        (f64)l->tempus * (f64)celeritas / (f64)unda, 1000.0);
    truncus->venti_unda[0] = l->ventus[0] / vis;
    truncus->venti_unda[1] = l->ventus[1] / vis;
    truncus->venti_unda[2] = 1.0f / unda;
}

StatuaPictrixLux
statua_pictrix_lux_ordinaria (vacuum)
{
    hic_manens constans StatuaPictrixLux ORDINARIA = {
        { 2.60f, 2.45f, 2.15f },    /* sol */
        { 0.30f, 0.40f, 0.60f },    /* caelum */
        { 0.16f, 0.14f, 0.10f },    /* humus */
        { 0.12f, 0.28f, 0.70f },    /* zenith */
        { 0.55f, 0.70f, 0.90f },    /* horizon */
        0.45f,                      /* expositio */
        2.00f,                      /* emissio */
        72.0f,                      /* umbrarum distantia */
        { 0.55f, 0.70f, 0.90f },    /* nebula */
        0.005f,                     /* nebulae densitas */
        0.10f,                      /* nebulae casus */
        0.0f,                       /* nebulae altitudo */
        { 0.0f, 0.0f, 0.0f },       /* astrum: directio lucis */
        { 0.0f, 0.0f, 0.0f },       /* discus */
        0.0f,                       /* stellae */
        { 0.0f, 0.0f, 0.0f },       /* stellarum axis: nullus */
        0.0f,                       /* stellarum gyrus */
        0.0f,                       /* aqua: nulla */
        0.0f,                       /* aquae altitudo */
        { 0.08f, 0.50f, 0.52f },    /* aqua vadosa */
        { 0.02f, 0.14f, 0.26f },    /* aqua alta */
        0.0f,                       /* tempus */
        1.0f,                       /* nitor */
        FALSUM,                     /* sine_tabulis */
        0.0f,                       /* nix */
        0.0f,                       /* acies: radius, nulla */
        0.0f,                       /* acies: distantia */
        0.0f,                       /* acies: zona */
        0.0f,                       /* acies: transitus */
        0.0f,                       /* acies: fascia */
        0.5f,                       /* fasciae centrum */
        0.12f,                      /* fasciae latitudo */
        0.25f,                      /* fasciae transitus */
        0.0f,                       /* marginum umbra: nulla */
        { 0.0f, 0.0f },             /* ventus: nullus */
        0.0f,                       /* venti unda: ordinaria */
        0.0f,                        /* venti celeritas: ordinaria */
        { 1.0f, 1.0f, 1.0f },       /* herbae: color */
        0.0f,                       /* herbae vis: nulla */
        0.0f,                       /* via lactea: nulla */
        { 0.0f, 0.0f, 0.0f, 0.0f }, /* foramen: nullum */
        0.0f,                       /* foraminis ora: nulla */
        0.0f,                       /* umor: nullus */
        0.0f,                       /* nubes: nullae */
        { 0.0f, 0.0f },             /* nubium locus */
        0.0f,                       /* nubium phasis */
        0.0f,                       /* nubium obscuritas */
        0.0f,                       /* nubium umbrae: nullae */
        { 0.0f, 0.0f, 0.0f, 0.0f }, /* foramen horizontis: nullum */
        0.0f,                       /* ora eius: dura */
        0.0f,                       /* caligo horizontis: nulla */
        { ZEPHYRUM },               /* tabula librarum: nulla */
        { 0.0f, 0.0f, 0.0f, 0.0f }, /* tabulae locus */
        { ZEPHYRUM },               /* taeniae fluminum: nullae */
        { ZEPHYRUM },
        ZEPHYRUM,
        NIHIL,                      /* vapores: nulli */
        ZEPHYRUM,
        { 0.0f, 0.0f, 0.0f },       /* puteus: nullus */
        { 0.0f, 0.0f, 0.0f, 0.0f }, /* velum: nullum */
        { 0.0f, 0.0f, 0.0f, 0.0f }, /* frondes: nullae */
        { { { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f }, 0.0f } }, /* cedentes: nullae */
        FALSUM,                     /* parvis non ceditur */
        { { { 0.0f, 0.0f, 0.0f }, 0.0f, { 0.0f, 0.0f, 0.0f }, 0.0f } },
        ZEPHYRUM,                   /* foci: nulli */
        FALSUM,                     /* foci densi */
        0.0f,                       /* foci: prope ordinarium */
        { ZEPHYRUM },               /* resultus: nullus */
        { 0.0f, 0.0f, 0.0f },
        0.0f,
        { ZEPHYRUM, ZEPHYRUM, ZEPHYRUM },
        0.0f,
        NIHIL,                      /* scintillae: nullae */
        ZEPHYRUM
    };

    redde ORDINARIA;
}

/* PUTEUS in truncum quadri: idem in scaena et in tabula umbrarum */
interior vacuum
_puteum_ponere (
                 TruncusQuadri* truncus,
     constans StatuaPictrixLux* l)
{
    truncus->puteus[ZEPHYRUM]  = l->puteus[ZEPHYRUM];
    truncus->puteus[I]         = l->puteus[II] > 0.0f
        ? l->puteus[II] : 0.0f;
    truncus->puteus[II]        = l->puteus[I];
}

/* FOCI DENSI per cellas soli: pixelum quodque eos solos quaerit qui
 * cellam eius attingunt (foci_umbrosi.umbrator) */
interior vacuum
_focos_cellare (
                  TruncusQuadri* truncus,
    constans StatuaPictrixFocus* foci,
                            i32  numerus)
{
    f32 minima[II];
    f32 maxima[II];
    f32 latus;
    i32 columnae;
    i32 k;
    i32 j;

    per (j = ZEPHYRUM; j < II; j++)
    {
        minima[j] = foci[ZEPHYRUM].locus[j * II];
        maxima[j] = minima[j];
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            f32 a = foci[k].locus[j * II] - foci[k].radius;
            f32 b = foci[k].locus[j * II] + foci[k].radius;

            minima[j] = a < minima[j] ? a : minima[j];
            maxima[j] = b > maxima[j] ? b : maxima[j];
        }
    }
    /* cellae quadratae: latus minimum quo area in CCLVI cadit */
    latus = (f32)sqrt((f64)((maxima[ZEPHYRUM] - minima[ZEPHYRUM])
        * (maxima[I] - minima[I]) / (f32)FOCI_CELLAE)) + 0.001f;
    dum (ceil((f64)((maxima[ZEPHYRUM] - minima[ZEPHYRUM]) / latus))
        * ceil((f64)((maxima[I] - minima[I]) / latus))
        > (f64)FOCI_CELLAE)
    {
        latus *= 1.02f;
    }
    columnae = (i32)ceil((f64)((maxima[ZEPHYRUM] - minima[ZEPHYRUM])
        / latus));
    truncus->foci_reticulum[ZEPHYRUM]  = minima[ZEPHYRUM];
    truncus->foci_reticulum[I]         = minima[I];
    truncus->foci_reticulum[II]        = 1.0f / latus;
    truncus->foci_reticulum[III]       = (f32)columnae;
    per (k = ZEPHYRUM; k < FOCI_CELLAE; k++)
    {
        f32 x = minima[ZEPHYRUM] + (f32)(k % columnae) * latus;
        f32 z = minima[I] + (f32)(k / columnae) * latus;

        per (j = ZEPHYRUM; j < numerus; j++)
        {
            f32 u = foci[j].locus[ZEPHYRUM];
            f32 v = foci[j].locus[II];

            u = u < x ? x - u : u > x + latus ? u - x - latus : 0.0f;
            v = v < z ? z - v : v > z + latus ? v - z - latus : 0.0f;
            si (u * u + v * v >= foci[j].radius * foci[j].radius)
            {
                perge;
            }
            truncus->foci_cellae[k][j / VIII] += (f32)(I << (j % VIII));
        }
    }
}

/* domus cedens in truncum: plana ab altitudine scopi numerantur */
interior vacuum
_cedentem_ponere (
      constans StatuaPictrixLux* l,
                            i32  k,
                            f32* prima,
                            f32* altera,
                            f32* planum)
{
    i32 n;

    per (n = ZEPHYRUM; n < IV; n++)
    {
        prima[n]   = l->cedentes[k].anguli[n];
        altera[n]  = l->cedentes[k].anguli[n + IV];
    }
    planum[ZEPHYRUM]  = l->cedentes[k].planum[ZEPHYRUM];
    planum[I]         = l->cedentes[k].planum[I];
    planum[II]        = l->cedentes[k].planum[II] - l->velum[I];
    planum[III]       = l->cedentes[k].vis < 1.0f
        ? l->cedentes[k].vis : 1.0f;
}

/* VELUM in truncum quadri: scopus in spatium oculi */
interior vacuum
_velum_ponere (
                  TruncusQuadri* truncus,
      constans StatuaPictrixLux* l,
             StereometriaMatrix  visus)
{
    StereometriaVector p;
                   f32 w = 1.0f;

    si (l->frondes[III] > 0.0f)
    {
        p = stereometria_punctum_transformare(visus,
            stereometria_vector(l->frondes[ZEPHYRUM], l->frondes[I],
                l->frondes[II]), &w);
        truncus->frondes[ZEPHYRUM]  = p.x;
        truncus->frondes[I]         = p.y;
        truncus->frondes[II]        = p.z;
        truncus->frondes[III]       = l->frondes[III] < 1.0f
            ? l->frondes[III] : 1.0f;
    }
    si (   !(l->velum[III] > 0.0f) && !(l->cedentes[ZEPHYRUM].vis
               > 0.0f)
        && !(l->cedentes[I].vis > 0.0f) && !(l->cedentes[II].vis
               > 0.0f))
    {
        redde;
    }
    _cedentem_ponere(l, ZEPHYRUM, truncus->cedens_a_i,
        truncus->cedens_a_ii, truncus->cedens_a_planum);
    _cedentem_ponere(l, I, truncus->cedens_b_i, truncus->cedens_b_ii,
        truncus->cedens_b_planum);
    _cedentem_ponere(l, II, truncus->cedens_c_i, truncus->cedens_c_ii,
        truncus->cedens_c_planum);
    p = stereometria_punctum_transformare(visus, stereometria_vector(
        l->velum[ZEPHYRUM], l->velum[I], l->velum[II]), &w);
    truncus->velum[ZEPHYRUM]  = p.x;
    truncus->velum[I]         = p.y;
    truncus->velum[II]        = p.z;
    truncus->velum[III]       = l->velum[III] < 1.0f ? l->velum[III]
        : 1.0f;
}

/* FOCI in truncum quadri: loci mundi in spatium oculi eunt */
interior vacuum
_focos_ponere (
                  TruncusQuadri* truncus,
      constans StatuaPictrixLux* l,
             StereometriaMatrix  visus)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM;
         k < l->foci_numerus && k < STATUA_PICTRIX_FOCI_MAXIMI; k++)
    {
        constans StatuaPictrixFocus* focus = &l->foci[k];
                 StereometriaVector  locus;

        locus = stereometria_punctum_transformare(visus,
            stereometria_vector(focus->locus[ZEPHYRUM],
                focus->locus[I], focus->locus[II]), NIHIL);
        truncus->foci[k][ZEPHYRUM]  = locus.x;
        truncus->foci[k][I]         = locus.y;
        truncus->foci[k][II]        = locus.z;
        truncus->foci[k][III]       = focus->radius;
        per (j = ZEPHYRUM; j < III; j++)
        {
            truncus->foci_lux[k][j] = focus->lux[j];
        }
    }
    truncus->foci_modus[ZEPHYRUM] = (f32)k;
    si (l->foci_densi && k > ZEPHYRUM)
    {
        _focos_cellare(truncus, l->foci, k);
    }
}

/* LUX RESULTANS in truncum quadri */
interior vacuum
_resultum_ponere (
                 StatuaPictrix* sp,
                 TruncusQuadri* truncus,
     constans StatuaPictrixLux* l)
{
    i32 k;

    sp->resultus = l->resultus;
    si (   !l->resultus.ansa || !(l->resultus_vis > 0.0f)
        || !(l->resultus_spatium > 0.0f)
        || l->resultus_numeri[ZEPHYRUM] < II
        || l->resultus_numeri[I] < II || l->resultus_numeri[II] < II)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        truncus->resultus_origo[k]   = l->resultus_origo[k];
        truncus->resultus_numeri[k]  = (f32)l->resultus_numeri[k];
    }
    truncus->resultus_origo[III]   = l->resultus_spatium;
    truncus->resultus_numeri[III]  = l->resultus_vis;
}

interior vacuum
_tria_ponere (
             f32* scopus,
    constans f32* fons,
             f32  quartum)
{
    scopus[0] = fons[0];
    scopus[1] = fons[I];
    scopus[2] = fons[II];
    scopus[3] = quartum;
}

/* inversa matricis RIGIDAE (rotatio et translatio) */
interior StereometriaMatrix
_rigidam_invertere (
    StereometriaMatrix m)
{
    StereometriaMatrix r = stereometria_identitas();
                   i32 i;
                   i32 j;

    per (i = ZEPHYRUM; i < III; i++)
    {
        per (j = ZEPHYRUM; j < III; j++)
        {
            r.e[j * IV + i] = m.e[i * IV + j];
        }
    }
    per (i = ZEPHYRUM; i < III; i++)
    {
        r.e[XII + i] = -(r.e[i] * m.e[XII] + r.e[IV + i] * m.e[XIII]
            + r.e[VIII + i] * m.e[XIV]);
    }
    redde r;
}

/* Tabula umbrarum: sol scaenam recte (sine perspectiva) videt, in
 * quadrato lateris II * radii circa punctum ante oculum. Medium ad
 * pixela tabulae integra ponitur, ne umbrae oculo moto tremant.
 * Partes quae in arcam cadunt colliguntur (non eae quas oculus
 * videt: quod extra visum stat umbram intra visum iacit). */
interior b32
_umbras_parare (
                StatuaPictrix* sp,
        constans StatuaLocata* locatae,
                          i32  numerus,
        constans StatuaOculus* oculus,
                          f32  ratio,      /* latitudo / altitudo */
           StereometriaMatrix  inversa,    /* oculus -> mundus */
           StereometriaVector  sol,        /* ad solem, in mundo */
                          f32  radius,
    constans StatuaPictrixLux* lux,
                TruncusQuadri* truncus,
          StatuaPictrixNumeri* n)
{
             Collectio c;
                 Summa summa;
         TruncusQuadri truncus_solis;
    StereometriaMatrix visus      = stereometria_identitas();
    StereometriaMatrix proiectio  = stereometria_identitas();
    StereometriaMatrix m;
    StereometriaVector dexter;
    StereometriaVector sursum;
    StereometriaVector medium;
                   f32 pixelum = radius * 2.0f
                       / (f32)sp->qualitas.umbrarum_latus;
                   f32 prope;
                   f32 procul;

    sursum = fabs((f64)sol.y) > 0.99
        ? stereometria_vector(0.0f, 0.0f, 1.0f)
        : stereometria_vector(0.0f, 1.0f, 0.0f);
    dexter = stereometria_normalizare(stereometria_crux(sursum, sol));
    sursum = stereometria_crux(sol, dexter);
    /* lineae: dexter, sursum, ad solem (sol secundum -z spectat) */
    visus.e[ZEPHYRUM]  = dexter.x;
    visus.e[IV]        = dexter.y;
    visus.e[VIII]      = dexter.z;
    visus.e[I]         = sursum.x;
    visus.e[V]         = sursum.y;
    visus.e[IX]        = sursum.z;
    visus.e[II]        = sol.x;
    visus.e[VI]        = sol.y;
    visus.e[X]         = sol.z;
    /* medium: dimidio radii ante oculum */
    medium = stereometria_punctum_transformare(visus,
        stereometria_vector(
            inversa.e[XII] - inversa.e[VIII] * radius * 0.5f,
            inversa.e[XIII] - inversa.e[IX] * radius * 0.5f,
            inversa.e[XIV] - inversa.e[X] * radius * 0.5f), NIHIL);
    medium.x  = (f32)floor((f64)(medium.x / pixelum) + 0.5) * pixelum;
    medium.y  = (f32)floor((f64)(medium.y / pixelum) + 0.5) * pixelum;
    procul    = medium.z - radius;
    prope     = medium.z + radius + radius * UMBRARUM_ALTITUDO;
    /* profunditas inversa: prope I, procul ZEPHYRUM */
    proiectio.e[ZEPHYRUM]  = 1.0f / radius;
    proiectio.e[V]         = 1.0f / radius;
    proiectio.e[X]         = 1.0f / (prope - procul);
    proiectio.e[XII]       = -medium.x / radius;
    proiectio.e[XIII]      = -medium.y / radius;
    proiectio.e[XIV]       = -procul / (prope - procul);

    memset(&c, ZEPHYRUM, magnitudo(c));
    c.pictiones    = sp->pictiones_umbrarum;
    c.propria      = sp->propria_umbrarum;
    c.instantiae   = sp->instantiae_umbrarum;
    c.truncus      = sp->truncus_umbrarum;
    c.apparatus    = sp->umbrosi;
    c.visus        = visus;
    c.arca[0]      = medium.x;
    c.arca[1]      = medium.y;
    c.arca[2]      = radius;
    c.arca[3]      = procul;
    c.arca[4]      = prope;
    c.illuminatum  = VERUM;
    c.umbrans      = VERUM;
    c.perforans    = lux->puteus[II] > 0.0f;
    c.ventus       = (f32)sqrt((f64)(lux->ventus[0] * lux->ventus[0]
        + lux->ventus[I] * lux->ventus[I]));
    c.margo        = pixelum * 8.0f;
    c.minima       = _limen_parvarum(oculus,
        sp->qualitas.umbra_minima);
    c.oculus       = stereometria_punctum_transformare(visus,
        stereometria_vector(inversa.e[XII], inversa.e[XIII],
            inversa.e[XIV]), NIHIL);
    _latera_visus_ponere(&c, oculus, ratio,
        stereometria_multiplicare(visus, inversa));
    memset(&truncus_solis, ZEPHYRUM, magnitudo(truncus_solis));
    memcpy(truncus_solis.proiectio, proiectio.e,
        magnitudo(proiectio.e));
    /* ventus in spatio SOLIS: umbra arboris cum arbore movetur */
    truncus_solis.sursum[0] = visus.e[IV];
    truncus_solis.sursum[1] = visus.e[V];
    truncus_solis.sursum[2] = visus.e[VI];
    _ventum_ponere(&truncus_solis, lux, visus,
        _rigidam_invertere(visus));
    _puteum_ponere(&truncus_solis, lux);
    si (   !_colligere(sp, locatae, numerus, &c, &summa)
        || !pictrix_copiam_renovare(sp->pictrix, sp->truncus_umbrarum,
               &truncus_solis, (i32)magnitudo(truncus_solis)))
    {
        redde FALSUM;
    }
    sp->umbrantium         = summa.coacervatae;
    n->umbrantes           = summa.partes;
    n->nimiae              += summa.nimiae;
    n->trianguli_umbrarum  = summa.indicum / III;
    n->parvae              += summa.parvae;
    m = stereometria_multiplicare(proiectio,
        stereometria_multiplicare(visus, inversa));
    memcpy(truncus->umbrae_matrix, m.e, magnitudo(m.e));
    truncus->umbrae_modus[0] = 1.0f;
    truncus->umbrae_modus[1] = pixelum;
    truncus->umbrae_modus[2] = pixelum * UMBRARUM_INCLINATIO
        / (prope - procul);
    truncus->umbrae_modus[3] = (f32)sp->qualitas.umbrarum_latus;
    redde VERUM;
}

/* copiae et series umbrarum focorum, semel; atlas denuo cum densi
 * veniunt aut abeunt. Redde: FALSUM si machina aut memoria negat (tum
 * foci sine umbris lucent) */
interior b32
_focos_struere (
    StatuaPictrix* sp,
              b32  densi)
{
    memoriae_index n        = (memoriae_index)sp->pictionum_maximum;
               i32 capaces  = densi ? STATUA_PICTRIX_FOCI_MAXIMI
                   : STATUA_PICTRIX_FOCI_UMBRAE;
               i32 latus = densi ? STATUA_PICTRIX_FOCI_FACIES_DENSAE
                   : STATUA_PICTRIX_FOCI_FACIES;
               i32 k;

    si (sp->foci_parati && sp->foci_capaces == capaces)
    {
        redde VERUM;
    }
    si (!sp->pictiones_focorum)
    {
        sp->pictiones_focorum = (PictrixPictio*)
            piscina_allocare_ordinatum(sp->piscina,
                n * magnitudo(PictrixPictio), VIII);
        sp->propria_focorum = (Propria*)piscina_allocare_ordinatum(
            sp->piscina, n * magnitudo(Propria), VIII);
        sp->sphaerae_focorum = (FociRes*)piscina_allocare_ordinatum(
            sp->piscina, n * magnitudo(FociRes), VIII);
        sp->matrices_facierum = (f32*)piscina_allocare_ordinatum(
            sp->piscina, n * FOCI_COPIA * INSTANTIA_OCTETI, VIII);
        sp->pictiones_facierum = (PictrixPictio*)
            piscina_allocare_ordinatum(sp->piscina,
                n * FOCI_COPIA * magnitudo(PictrixPictio), VIII);
    }
    si (   !sp->pictiones_focorum || !sp->propria_focorum
        || !sp->sphaerae_focorum || !sp->matrices_facierum
        || !sp->pictiones_facierum)
    {
        redde FALSUM;
    }
    si (sp->instantiae_focorum.ansa == ZEPHYRUM)
    {
        sp->instantiae_focorum = pictrix_copiam_creare(sp->pictrix,
            "statua: instantiae focorum", PICTRIX_COPIA_VERTICUM,
            NIHIL, sp->pictionum_maximum * FOCI_COPIA
                * INSTANTIA_OCTETI, VERUM);
    }
    si (sp->instantiae_focorum.ansa == ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < capaces * FOCI_FACIERUM; k++)
    {
        si (sp->trunci_focorum[k].ansa == ZEPHYRUM)
        {
            sp->trunci_focorum[k] = pictrix_copiam_creare(sp->pictrix,
                "statua: truncus foci", PICTRIX_COPIA_PARAMETRORUM,
                NIHIL, (i32)magnitudo(TruncusQuadri), VERUM);
        }
        si (sp->trunci_focorum[k].ansa == ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    sp->foci_parati = pictrix_ordo_metam_mensurare(sp->ordo,
        STATUA_PICTRIX_META_FOCORUM,
        (capaces + FOCI_LINEAE - I) / FOCI_LINEAE * FOCI_FACIERUM
            * latus,
        (capaces < FOCI_LINEAE ? capaces : FOCI_LINEAE) * latus)
        && pictrix_ordo_metam_servare(sp->ordo,
               STATUA_PICTRIX_META_FOCORUM);
    sp->foci_capaces  = capaces;
    sp->foci_latus    = latus;
    memset(sp->foci_loci, ZEPHYRUM, magnitudo(sp->foci_loci));
    memset(sp->foci_facies, ZEPHYRUM, magnitudo(sp->foci_facies));
    redde sp->foci_parati;
}

interior i32
_sigillare (
                i32  sigillum,
    constans vacuum* data,
     memoriae_index  mensura)
{
       constans i32* v = (constans i32*)data;
     memoriae_index  k;

    per (k = ZEPHYRUM; k < mensura / magnitudo(i32); k++)
    {
        sigillum = (sigillum ^ v[k]) * 16777619u;
        sigillum ^= sigillum >> XV;
    }
    redde sigillum;
}

/* res pyramidem faciei tangitne? axes ut in _visus_faciei */
interior b32
_in_facie (
    constans FociRes* r,
        constans f32* locus,
                 i32  facies)
{
    f32 margo = r->radius
        * (f32)sqrt(1.0 + (f64)(FOCI_TANGENS * FOCI_TANGENS));
    i32 axis = facies / II;
    f32 v[III];
    f32 summa = 0.0f;
    f32 ante;
    f32 s;
    i32 i;

    si (r->radius < 0.0f)
    {
        redde VERUM;
    }
    per (i = ZEPHYRUM; i < III; i++)
    {
        v[i]   = r->medium[i] - locus[i];
        summa  += v[i] * v[i];
    }
    s     = r->radius + locus[III];
    ante  = facies % II ? -v[axis] : v[axis];
    redde summa < s * s && ante > -r->radius
        && (f32)fabs((f64)v[(axis + I) % III])
            < ante * FOCI_TANGENS + margo
        && (f32)fabs((f64)v[(axis + II) % III])
            < ante * FOCI_TANGENS + margo;
}

/* res in sigilla facierum quas tangit. Summa: ordo nihil mutat */
interior vacuum
_foci_addere (
    constans FociRes* r,
                 f32  foci[STATUA_PICTRIX_FOCI_MAXIMI][IV],
                 i32  focorum,
        constans i32* loci,
                 i32* sigilla)
{
    i32 j;
    i32 i;

    per (j = ZEPHYRUM; j < focorum; j++)
    {
        f32 u = r->medium[ZEPHYRUM] - foci[j][ZEPHYRUM];
        f32 v = r->medium[II] - foci[j][II];
        f32 s = r->radius + foci[j][III];

        si (r->radius >= 0.0f && u * u + v * v >= s * s)
        {
            perge;
        }
        per (i = ZEPHYRUM; i < FOCI_FACIERUM; i++)
        {
            si (_in_facie(r, foci[j], i))
            {
                sigilla[loci[j] * FOCI_FACIERUM + i] += r->sigillum;
            }
        }
    }
}

/* quid locata ad umbras conferat: partes quae stant una res sunt;
 * quaeque pars quam ventus flectit res sua, cuius sigillum tempore
 * mutatur, ne folium unum omnes facies oppidi iterum pingi iubeat.
 * Quod umbram non iacit (flamma, vitrum lucens) nihil confert */
interior vacuum
_foci_locatam_addere (
                 StatuaPictrix* sp,
         constans StatuaLocata* l,
         constans LocataParata* q,
     constans StatuaPictrixLux* lux,
                           f32  ventus,
                           f32  foci[STATUA_PICTRIX_FOCI_MAXIMI][IV],
                           i32  focorum,
                  constans i32* loci,
                           i32* sigilla)
{
           constans Statua* s = l->statua;
    constans StatuaSphaera* sphaerae;
                   FociRes  stans;
                       f32  minima[III];
                       f32  maxima[III];
                       b32  vacua       = VERUM;
                       s32  inscriptio  = q->inscriptio;
                       b32  tangit      = q->radius < 0.0f;
                       i32  nodus;
                       i32  j;
                       i32  i;

    si (   inscriptio < ZEPHYRUM
        || sp->inscriptiones[inscriptio].geometria < ZEPHYRUM)
    {
        redde;                /* nondum parata: non pingitur */
    }
    /* plerumque a focis omnibus longe abest: nihil sigillatur */
    per (j = ZEPHYRUM; j < focorum && !tangit; j++)
    {
        f32 u = q->medium[ZEPHYRUM] - foci[j][ZEPHYRUM];
        f32 v = q->medium[II] - foci[j][II];
        f32 r = q->radius + q->motus + foci[j][III];

        tangit = u * u + v * v < r * r;
    }
    si (!tangit)
    {
        redde;
    }
    /* personae sphaeras non ferunt: sine iis omnes facies omnium
     * focorum tangerent */
    sphaerae = l->sphaerae ? l->sphaerae : statua_pictrix_sphaerae(sp,
        s);
    memset(&stans, ZEPHYRUM, magnitudo(stans));
    /* numerus, non locus memoriae: statua nova locum veteris capere
     * potest */
    stans.sigillum = _sigillare(2166136261u,
        &sp->inscriptiones[inscriptio].numerus,
        magnitudo(sp->inscriptiones[inscriptio].numerus));
    stans.sigillum = _sigillare(stans.sigillum, l->locatio.e,
        magnitudo(l->locatio.e));
    stans.sigillum = _sigillare(stans.sigillum, l->matrices,
        (memoriae_index)s->nodorum * magnitudo(StereometriaMatrix));
    per (i = ZEPHYRUM; i < III; i++)
    {
        minima[i] = 0.0f;
        maxima[i] = 0.0f;
    }
    per (nodus = ZEPHYRUM; nodus < s->nodorum; nodus++)
    {
        constans StatuaRete* rete;
         StereometriaMatrix  m;
                        f32  amplificatio;

        si (s->nodi[nodus].rete < ZEPHYRUM)
        {
            perge;
        }
        rete          = &s->retia[s->nodi[nodus].rete];
        m             = stereometria_multiplicare(l->locatio,
            l->matrices[nodus]);
        amplificatio  = statua_amplificatio(m);
        per (j = ZEPHYRUM; j < rete->partium; j++)
        {
                             i32  index  = rete->pars_prima + j;
             constans StatuaPars* pars   = &s->partes[index];
          constans StatuaMateria* materia  = pars->materia >= ZEPHYRUM
              ? &s->materiae[pars->materia] : NIHIL;
                             b32 flexa    = ventus > 0.0f && materia
                                 && materia->ventosa != 0.0f;
                         FociRes r;

            si (pars->indicum == ZEPHYRUM || !_umbram_iacit(materia))
            {
                perge;
            }
            r.radius    = -1.0f;
            r.sigillum  = stans.sigillum;
            per (i = ZEPHYRUM; i < III; i++)
            {
                r.medium[i] = 0.0f;
            }
            si (sphaerae)
            {
                constans StatuaSphaera* q = &sphaerae[index];
                    StereometriaVector  p =
                        stereometria_punctum_transformare(
                        m, stereometria_vector(q->x, q->y, q->z),
                        NIHIL);

                r.medium[ZEPHYRUM]  = p.x;
                r.medium[I]         = p.y;
                r.medium[II]        = p.z;
                r.radius            = q->radius * amplificatio
                    + (flexa ? _venti_motus(ventus, q, materia) : 0.0f);
            }
            si (flexa)
            {
                r.sigillum = _sigillare(_sigillare(r.sigillum, &index,
                    magnitudo(index)), &lux->tempus,
                    magnitudo(lux->tempus));
                _foci_addere(&r, foci, focorum, loci, sigilla);
                perge;
            }
            per (i = ZEPHYRUM; i < III && r.radius >= 0.0f; i++)
            {
                minima[i] = vacua || r.medium[i] - r.radius < minima[i]
                    ? r.medium[i] - r.radius : minima[i];
                maxima[i] = vacua || r.medium[i] + r.radius > maxima[i]
                    ? r.medium[i] + r.radius : maxima[i];
            }
            vacua = FALSUM;
        }
    }
    si (vacua)
    {
        redde;
    }
    stans.radius = sphaerae ? 0.0f : -1.0f;
    per (i = ZEPHYRUM; i < III && sphaerae; i++)
    {
        f32 semi = (maxima[i] - minima[i]) * 0.5f;

        stans.medium[i]  = (maxima[i] + minima[i]) * 0.5f;
        stans.radius     += semi * semi;
    }
    si (sphaerae)
    {
        stans.radius = (f32)sqrt((f64)stans.radius);
    }
    _foci_addere(&stans, foci, focorum, loci, sigilla);
}

/* locus atlantis: suus si focus eum iam tenet, aliter liber */
interior vacuum
_focos_locare (
    StatuaPictrix* sp,
              f32  foci[STATUA_PICTRIX_FOCI_MAXIMI][IV],
              i32  focorum,
              i32* loci)
{
    b32 captus[STATUA_PICTRIX_FOCI_MAXIMI];
    i32 k;
    i32 j;

    memset(captus, ZEPHYRUM, magnitudo(captus));
    per (k = ZEPHYRUM; k < focorum; k++)
    {
        loci[k] = sp->foci_capaces;
        per (j = ZEPHYRUM; j < sp->foci_capaces
             && loci[k] == sp->foci_capaces; j++)
        {
            si (   !captus[j] && memcmp(sp->foci_loci[j], foci[k],
                magnitudo(sp->foci_loci[j])) == ZEPHYRUM)
            {
                captus[j]  = VERUM;
                loci[k]    = j;
            }
        }
    }
    per (k = ZEPHYRUM; k < focorum; k++)
    {
        per (j = ZEPHYRUM; j < sp->foci_capaces
             && loci[k] == sp->foci_capaces; j++)
        {
            si (!captus[j])
            {
                captus[j]  = VERUM;
                loci[k]    = j;
                memcpy(sp->foci_loci[j], foci[k],
                    magnitudo(sp->foci_loci[j]));
                memset(&sp->foci_facies[j * FOCI_FACIERUM], ZEPHYRUM,
                    FOCI_FACIERUM * magnitudo(FociFacies));
            }
        }
    }
}

interior f32
_foci_prope (
    constans StatuaPictrixLux* lux)
{
    redde lux->foci_prope > 0.0f ? lux->foci_prope : FOCI_PROPE;
}

/* quae facies iterum pingendae sint. Redde: quot. Focus cuius sphaera
 * tota extra visum est nihil visibile illuminat: facies eius veteres
 * manent dum in visum redeat; tum statim, omnes simul, renovantur */
interior i32
_facies_petere (
                StatuaPictrix* sp,
        constans StatuaLocata* locatae,
                          i32  numerus,
    constans StatuaPictrixLux* lux,
                          f32  foci[STATUA_PICTRIX_FOCI_MAXIMI][IV],
                          i32  focorum,
                 constans i32* loci,
        constans StatuaOculus* oculus,
       constans StatuaCribrum* cribrum)
{
    StereometriaMatrix visus = statua_oculi_matrix(oculus);
                   f32 ventus = (f32)sqrt((f64)(lux->ventus[ZEPHYRUM]
                       * lux->ventus[ZEPHYRUM]
                           + lux->ventus[I] * lux->ventus[I]));
    b32 visi[STATUA_PICTRIX_FOCI_MAXIMI];
    i32 sigilla[FOCI_TRUNCI];
    i32 petitorum  = ZEPHYRUM;
    i32 veteres    = ZEPHYRUM;
    i32 ordo       = sp->foci_cursus;
    i32 initium   = _sigillare(_sigillare(2166136261u, lux->puteus,
        magnitudo(lux->puteus)), &lux->foci_prope,
        magnitudo(lux->foci_prope));
    i32 k;
    i32 j;
    i32 i;

    si (!pictrix_ordo_meta_integra(sp->ordo,
        STATUA_PICTRIX_META_FOCORUM))
    {
        memset(sp->foci_facies, ZEPHYRUM, magnitudo(sp->foci_facies));
    }
    per (i = ZEPHYRUM; i < FOCI_TRUNCI; i++)
    {
        sigilla[i] = initium;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        _foci_locatam_addere(sp, &locatae[k], &sp->paratae[k], lux,
            ventus, foci, focorum, loci, sigilla);
    }
    memset(visi, ZEPHYRUM, magnitudo(visi));
    per (j = ZEPHYRUM; j < focorum; j++)
    {
        b32 redit;

        visi[loci[j]]  = !statua_cribrum_excludit(cribrum,
            stereometria_punctum_transformare(visus,
                stereometria_vector(foci[j][ZEPHYRUM], foci[j][I],
                    foci[j][II]), NIHIL), foci[j][III]);
        redit          = visi[loci[j]] && !sp->foci_visi[loci[j]];
        per (i = ZEPHYRUM; i < FOCI_FACIERUM; i++)
        {
                   i32  locus  = loci[j] * FOCI_FACIERUM + i;
            FociFacies* f      = &sp->foci_facies[locus];

            si (   !f->plena
                || (   (!lux->foci_densi || redit)
                    && f->sigillum != sigilla[locus]))
            {
                f->plena                = VERUM;
                f->sigillum             = sigilla[locus];
                sp->foci_petiti[locus]  = VERUM;
                petitorum++;
            }
            f->viva = VERUM;
        }
    }
    /* foci densi: facies ubi res movetur in orbem renovantur, paucae
     * quoque quadro: umbra post quadrum unum aut alterum sequitur */
    per (k = ZEPHYRUM; k < FOCI_TRUNCI; k++)
    {
               i32  locus  = (ordo + k) % FOCI_TRUNCI;
        FociFacies* f      = &sp->foci_facies[locus];

        si (   f->viva && visi[locus / FOCI_FACIERUM]
            && f->sigillum != sigilla[locus]
            && veteres < FOCI_MOROSAE)
        {
            f->sigillum             = sigilla[locus];
            sp->foci_petiti[locus]  = VERUM;
            sp->foci_cursus         = locus + I;
            petitorum++;
            veteres++;
        }
        f->viva = FALSUM;
    }
    memcpy(sp->foci_visi, visi, magnitudo(visi));
    redde petitorum;
}

/* visus faciei: axes ut foci_umbrosi.umbrator eos habet */
interior StereometriaMatrix
_visus_faciei (
    constans f32* locus,
             i32  facies)
{
    hic_manens constans f32 AXES[FOCI_FACIERUM][III][III] = {
        /* dexter, sursum, ante */
        { { 0.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f },
          { 1.0f, 0.0f, 0.0f } },
        { { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f },
          { -1.0f, 0.0f, 0.0f } },
        { { 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f },
          { 0.0f, 1.0f, 0.0f } },
        { { -1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f },
          { 0.0f, -1.0f, 0.0f } },
        { { -1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f },
          { 0.0f, 0.0f, 1.0f } },
        { { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f },
          { 0.0f, 0.0f, -1.0f } }
    };
    StereometriaMatrix m = stereometria_identitas();
                   i32 i;
                   i32 j;

    per (i = ZEPHYRUM; i < III; i++)
    {
        f32 signum  = i == II ? -1.0f : 1.0f;
        f32 summa   = 0.0f;

        per (j = ZEPHYRUM; j < III; j++)
        {
            f32 v = AXES[facies][i][j] * signum;

            m.e[j * IV + i]  = v;
            summa            += v * locus[j];
        }
        m.e[XII + i] = -summa;
    }
    redde m;
}

b32
statua_pictrix_focos_praeparare (
    StatuaPictrix* sp)
{
    b32 herbae;
    b32 solidi;

    si (!sp)
    {
        redde FALSUM;
    }
    herbae = _herbas_focorum_parare(sp);
    solidi = _solidos_parare(sp);
    redde _focos_struere(sp, VERUM) && herbae && solidi;
}

/* facies unius: instantiae collectae quae pyramidem eius tangunt post
 * priores ponuntur. Redde: FALSUM si copia plena est (facies tum manet
 * vacua et quadro proximo iterum petitur) */
interior b32
_faciem_dividere (
    StatuaPictrix* sp,
              i32  collectae,
     constans f32* focus,
              i32  facies,
              i32  locus,
              i32* instantiarum,
              i32* pictionum,
              i32* indicum)
{
    i32 capacitas = sp->pictionum_maximum * FOCI_COPIA;
    i32 k;
    i32 j;

    sp->facies_prima[locus]      = *pictionum;
    sp->facies_pictiones[locus]  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < collectae; k++)
    {
        constans PictrixPictio* p = &sp->pictiones_focorum[k];
                 PictrixPictio* q;
                           i32  prima = *instantiarum;

        per (j = p->instantia_prima;
             j < p->instantia_prima + p->instantiarum; j++)
        {
            si (!_in_facie(&sp->sphaerae_focorum[sp->visae[j].ordo],
                focus, facies))
            {
                perge;
            }
            si (*instantiarum >= capacitas)
            {
                sp->facies_pictiones[locus]   = ZEPHYRUM;
                sp->foci_petiti[locus]        = FALSUM;
                sp->foci_facies[locus].plena  = FALSUM;
                redde FALSUM;
            }
            memcpy(sp->matrices_facierum + *instantiarum * XVI,
                sp->matrices_ordinatae + j * XVI, INSTANTIA_OCTETI);
            (*instantiarum)++;
        }
        si (*instantiarum == prima)
        {
            perge;
        }
        q                    = &sp->pictiones_facierum[*pictionum];
        *q                   = *p;
        q->trunci[ZEPHYRUM]  = sp->trunci_focorum[locus];
        q->instantiae        = sp->instantiae_focorum;
        q->instantia_prima   = prima;
        q->instantiarum      = *instantiarum - prima;
        *indicum             += q->numerus * q->instantiarum;
        sp->facies_pictiones[locus]++;
        (*pictionum)++;
    }
    redde VERUM;
}

/* UMBRAE FOCORUM: res intra sphaeras focorum semel in mundo
 * colliguntur et in facies omnes pinguntur. Foci in trunco signantur
 * (w lucis: locus + I + dimidia flamma). Sine foco umbroso nihil fit */
interior b32
_umbras_focorum_parare (
                StatuaPictrix* sp,
        constans StatuaLocata* locatae,
                          i32  numerus,
        constans StatuaOculus* oculus,
       constans StatuaCribrum* cribrum,
    constans StatuaPictrixLux* l,
                TruncusQuadri* truncus,
          StatuaPictrixNumeri* n)
{
             Collectio c;
                 Summa summa;
         TruncusQuadri faciei;
    StereometriaMatrix identitas = stereometria_identitas();
    StereometriaMatrix proiectio;
    StereometriaMatrix m;
                   i32 electi[STATUA_PICTRIX_FOCI_MAXIMI];
                   i32 loci[STATUA_PICTRIX_FOCI_MAXIMI];
                   f32 foci[STATUA_PICTRIX_FOCI_MAXIMI][IV];
                   i32 petitorum;
                   i32 maximum       = sp->qualitas.focorum_umbrae;
                   i32 focorum       = ZEPHYRUM;
                   i32 instantiarum  = ZEPHYRUM;
                   i32 pictionum     = ZEPHYRUM;
                   i32 indicum       = ZEPHYRUM;
                   i32 k;
                   i32 j;

    sp->focorum         = ZEPHYRUM;
    sp->foci_petitorum  = ZEPHYRUM;
    memset(sp->foci_petiti, ZEPHYRUM, magnitudo(sp->foci_petiti));
    maximum = maximum < STATUA_PICTRIX_FOCI_UMBRAE ? maximum
        : STATUA_PICTRIX_FOCI_UMBRAE;
    si (l->foci_densi && maximum > ZEPHYRUM)
    {
        maximum = STATUA_PICTRIX_FOCI_MAXIMI;
    }
    si (sp->qualitas.umbrator_simplex)
    {
        maximum = ZEPHYRUM;
    }
    memset(&c, ZEPHYRUM, magnitudo(c));
    per (k = ZEPHYRUM; k < l->foci_numerus
        && k < STATUA_PICTRIX_FOCI_MAXIMI
         && focorum < maximum; k++)
    {
        constans StatuaPictrixFocus* focus = &l->foci[k];

        si (focus->semidiametrum > 0.0f && focus->radius > 0.0f)
        {
            memcpy(foci[focorum], focus->locus,
                magnitudo(focus->locus));
            foci[focorum][III]  = focus->radius;
            electi[focorum]     = k;
            focorum++;
        }
    }
    si (focorum == ZEPHYRUM || !_focos_struere(sp, l->foci_densi))
    {
        redde VERUM;
    }
    _focos_locare(sp, foci, focorum, loci);
    petitorum = _facies_petere(sp, locatae, numerus, l, foci, focorum,
        loci, oculus, cribrum);
    per (k = ZEPHYRUM; k < focorum; k++)
    {
        f32 flamma = l->foci[electi[k]].semidiametrum;

        truncus->foci_lux[electi[k]][III] = (f32)(loci[k] + I)
            + (flamma < 0.99f ? flamma : 0.99f);
    }
    truncus->foci_modus[I]    = (f32)sp->foci_latus;
    truncus->foci_modus[II]   = FOCI_TANGENS;
    truncus->foci_modus[III]  = _foci_prope(l);
    sp->focorum               = focorum;
    n->focorum                = focorum;
    si (petitorum == ZEPHYRUM)
    {
        redde VERUM;
    }
    /* res solum circa focos quorum facies aliqua petitur */
    per (k = ZEPHYRUM; k < focorum; k++)
    {
        per (j = ZEPHYRUM; j < FOCI_FACIERUM; j++)
        {
            si (sp->foci_petiti[loci[k] * FOCI_FACIERUM + j])
            {
                memcpy(c.foci[c.focorum], foci[k], magnitudo(foci[k]));
                c.focorum++;
                frange;
            }
        }
    }
    c.pictiones    = sp->pictiones_focorum;
    c.propria      = sp->propria_focorum;
    c.instantiae   = sp->instantiae_focorum;
    c.truncus      = sp->trunci_focorum[ZEPHYRUM];
    c.apparatus    = sp->umbrosi;
    c.visus        = identitas;
    c.illuminatum  = VERUM;
    c.umbrans      = VERUM;
    c.perforans    = l->puteus[II] > 0.0f;
    c.ventus       = (f32)sqrt((f64)(l->ventus[ZEPHYRUM]
        * l->ventus[ZEPHYRUM] + l->ventus[I] * l->ventus[I]));
    si (!_colligere(sp, locatae, numerus, &c, &summa))
    {
        memset(sp->foci_facies, ZEPHYRUM, magnitudo(sp->foci_facies));
        redde FALSUM;
    }
    n->nimiae += summa.nimiae;
    proiectio = stereometria_perspectiva_inversa(
        2.0f * (f32)atan((f64)FOCI_TANGENS), 1.0f, _foci_prope(l));
    memset(&faciei, ZEPHYRUM, magnitudo(faciei));
    /* visus identitas: spatium oculi mundus ipse est */
    faciei.sursum[I] = 1.0f;
    _ventum_ponere(&faciei, l, identitas, identitas);
    _puteum_ponere(&faciei, l);
    per (k = ZEPHYRUM; k < focorum; k++)
    {
        per (j = ZEPHYRUM; j < FOCI_FACIERUM; j++)
        {
            si (!sp->foci_petiti[loci[k] * FOCI_FACIERUM + j])
            {
                perge;
            }
            m = stereometria_multiplicare(proiectio,
                _visus_faciei(foci[k], j));
            memcpy(faciei.proiectio, m.e, magnitudo(m.e));
            si (!pictrix_copiam_renovare(sp->pictrix,
                sp->trunci_focorum[loci[k] * FOCI_FACIERUM + j],
                &faciei, (i32)offsetof(TruncusQuadri, foci_reticulum)))
            {
                memset(sp->foci_facies, ZEPHYRUM,
                    magnitudo(sp->foci_facies));
                redde FALSUM;
            }
            si (!_faciem_dividere(sp, summa.coacervatae, foci[k], j,
                loci[k] * FOCI_FACIERUM + j, &instantiarum, &pictionum,
                &indicum))
            {
                petitorum--;
            }
        }
    }
    si (instantiarum > ZEPHYRUM && !pictrix_copiam_renovare(sp->pictrix,
        sp->instantiae_focorum, sp->matrices_facierum,
        instantiarum * INSTANTIA_OCTETI))
    {
        memset(sp->foci_facies, ZEPHYRUM, magnitudo(sp->foci_facies));
        redde FALSUM;
    }
    sp->foci_petitorum    = petitorum;
    n->facies_focorum     = petitorum;
    n->trianguli_focorum  = indicum / III;
    redde VERUM;
}

b32
statua_pictrix_scaenam_pingere (
                StatuaPictrix* sp,
        constans StatuaLocata* locatae,
                          i32  numerus,
        constans StatuaOculus* oculus,
                          i32  x,
                          i32  y,
                          i32  latitudo,
                          i32  altitudo,
    constans StatuaPictrixLux* lux,
          StatuaPictrixNumeri* numeri)
{
    StatuaPictrixNumeri n;
          TruncusQuadri truncus;
       StatuaPictrixLux l;
          StatuaCribrum cribrum;
     StereometriaMatrix visus;
     StereometriaMatrix inversa;
     StereometriaVector sol;
                    f32 tangens;
                    i32 tabulae_latitudo;
                    i32 tabulae_altitudo;
                    i32 k;

    memset(&n, ZEPHYRUM, magnitudo(n));
    si (numeri)
    {
        *numeri = n;
    }
    si (sp)
    {
        sp->sine_tabulis = (lux && lux->sine_tabulis)
            || sp->qualitas.sine_tabulis;
        sp->fluentia      = lux && lux->aqua > 0.0f
            && lux->fluminum_indicum > ZEPHYRUM;
        sp->perforans     = lux && lux->puteus[II] > 0.0f;
        sp->lucernis_utendum = lux && (lux->foci_numerus > ZEPHYRUM
            || lux->resultus_vis > 0.0f);
        sp->frondes_adsunt = lux && lux->frondes[III] > 0.0f;
        si (sp->frondes_adsunt)
        {
            sp->frondium_scopus = stereometria_vector(
                lux->frondes[ZEPHYRUM], lux->frondes[I],
                lux->frondes[II]);
        }
        sp->parvis_cedendum = lux && lux->parvis_cedendum;
        sp->velum_adest = lux && (lux->velum[III] > 0.0f
            || lux->cedentes[ZEPHYRUM].vis > 0.0f
            || lux->cedentes[I].vis > 0.0f
            || lux->cedentes[II].vis > 0.0f);
        sp->herbis_foci = lux && lux->foci_densi
            && lux->foci_numerus > ZEPHYRUM && sp->pictrix
            && _herbas_focorum_parare(sp);
        sp->foramen_adest    = lux
            && lux->foramen[II] > lux->foramen[ZEPHYRUM];
        sp->herbae_tingunt   = lux && lux->herbae_vis > 0.0f;
        sp->solidis_utendum  = lux && lux->foci_densi
            && lux->foci_numerus > ZEPHYRUM
            /* umbrator antri partes terrae et caeli non habet:
             * foramen et color herbae per materiam iudicantur
             * (_pictionem_componere), nix et umor omnia tangunt */
            && lux->nix <= 0.0f && lux->umor <= 0.0f
            && sp->pictrix && _solidos_parare(sp);
    }
    l = lux ? *lux : statua_pictrix_lux_ordinaria();
    si (   !_argumenta_valent(sp, locatae, numerus, oculus, latitudo,
               altitudo)
        || !_locatas_parare(sp, locatae, numerus,
               (f32)sqrt((f64)(l.ventus[ZEPHYRUM] * l.ventus[ZEPHYRUM]
                   + l.ventus[I] * l.ventus[I])),
               l.foci_numerus > ZEPHYRUM)
        || !_pictiones_parare(sp, locatae, numerus, oculus, latitudo,
               altitudo, VERUM, &truncus, &n))
    {
        redde FALSUM;
    }
    l.umbrarum_distantia = sp->qualitas.umbrarum_latus > ZEPHYRUM
        ? l.umbrarum_distantia * sp->qualitas.umbrarum_ratio : 0.0f;
    si (sp->qualitas.sine_acie)
    {
        l.acies_radius = 0.0f;
    }
    /* pictura ante amplificationem: ratio laterum ex fenestra manet */
    tabulae_latitudo = pictrix_ordo_ad_scalam(sp->ordo, latitudo);
    tabulae_altitudo = pictrix_ordo_ad_scalam(sp->ordo, altitudo);
    _tria_ponere(truncus.sol, l.sol, l.nitor > 0.0f ? l.nitor : 0.0f);
    _tria_ponere(truncus.caelum, l.caelum,
        l.nix > 0.0f ? (l.nix < 1.0f ? l.nix : 1.0f) : 0.0f);
    _tria_ponere(truncus.humus, l.humus,
        l.umor > 0.0f ? (l.umor < 1.0f ? l.umor : 1.0f) : 0.0f);
    _tria_ponere(truncus.herbae, l.herbae,
        l.herbae_vis > 0.0f
            ? (l.herbae_vis < 1.0f ? l.herbae_vis : 1.0f) : 0.0f);
    memcpy(truncus.foramen, l.foramen, magnitudo(truncus.foramen));
    memcpy(truncus.foramen_latum, l.foramen_horizontis,
        magnitudo(truncus.foramen_latum));
    truncus.foraminis_lati_ora[ZEPHYRUM] = l.foraminis_horizontis_ora;
    _tria_ponere(truncus.horizontis_caligo, l.horizon,
        l.horizontis_caligo > 0.0f ? 1.0f / l.horizontis_caligo : 0.0f);
    truncus.tabula[ZEPHYRUM]  = (f32)tabulae_latitudo;
    truncus.tabula[I]         = (f32)tabulae_altitudo;
    truncus.sursum[3]         = l.emissio;
    /* axes oculi in mundo sunt columnae inversae visus; directio ad
     * solem ex spatio oculi in mundum redit */
    visus    = statua_oculi_matrix(oculus);
    inversa  = _rigidam_invertere(visus);
    sol      = stereometria_normalizare(
        stereometria_directionem_transformare(inversa,
            stereometria_vector(truncus.lux[0], truncus.lux[1],
                truncus.lux[2])));
    _umbras_nubium_ponere(&truncus, &l, sol);
    _ventum_ponere(&truncus, &l, visus, inversa);
    _puteum_ponere(&truncus, &l);
    _velum_ponere(&truncus, &l, visus);
    _focos_ponere(&truncus, &l, visus);
    _resultum_ponere(sp, &truncus, &l);
    cribrum = statua_cribrum(oculus, latitudo, altitudo);
    si (!_umbras_focorum_parare(sp, locatae, numerus, oculus, &cribrum,
        &l, &truncus, &n))
    {
        redde FALSUM;
    }
    si (   l.umbrarum_distantia > 0.0f && oculus->illuminatum
        && !_umbras_parare(sp, locatae, numerus, oculus,
               (f32)latitudo / (f32)altitudo, inversa, sol,
               l.umbrarum_distantia, &l, &truncus, &n))
    {
        redde FALSUM;
    }
    si (!pictrix_copiam_renovare(sp->pictrix, sp->truncus, &truncus,
        (i32)magnitudo(truncus)))
    {
        redde FALSUM;
    }
    tangens  = (f32)tan((f64)(oculus->campus * STEREOMETRIA_PI
        / 360.0f));
    memset(&sp->propria_caeli, ZEPHYRUM, magnitudo(sp->propria_caeli));
    memset(&sp->propria_nebulae, ZEPHYRUM,
        magnitudo(sp->propria_nebulae));
    per (k = ZEPHYRUM; k < III; k++)
    {
        sp->propria_caeli.dexter[k]    = inversa.e[k];
        sp->propria_caeli.sursum[k]    = inversa.e[IV + k];
        sp->propria_caeli.ante[k]      = -inversa.e[VIII + k];
        sp->propria_nebulae.oculus[k]  = inversa.e[XII + k];
    }
    sp->propria_caeli.dexter[3] = tangens * (f32)latitudo
        / (f32)altitudo;
    sp->propria_caeli.sursum[3]  = tangens;
    sp->propria_caeli.sol[0]     = sol.x;
    sp->propria_caeli.sol[1]     = sol.y;
    sp->propria_caeli.sol[2]     = sol.z;
    _tria_ponere(sp->propria_caeli.lux_solis, l.sol, 0.0f);
    si (   l.astrum[0]  != 0.0f || l.astrum[I] != 0.0f
        || l.astrum[II] != 0.0f)
    {
        /* discus caeli alibi quam lux stat (sol humilis, luna) */
        sol = stereometria_normalizare(stereometria_vector(
            l.astrum[0], l.astrum[I], l.astrum[II]));
        sp->propria_caeli.sol[0] = sol.x;
        sp->propria_caeli.sol[1] = sol.y;
        sp->propria_caeli.sol[2] = sol.z;
        _tria_ponere(sp->propria_caeli.lux_solis, l.discus, 0.0f);
    }
    sp->propria_caeli.nox[0] = l.stellae;
    sp->propria_caeli.nox[1] = l.via_lactea
        > 0.0f ? l.via_lactea : 0.0f;
    _gyrum_stellarum(&sp->propria_caeli, &l);
    sp->propria_caeli.nubes[0] = l.nubes > 0.0f
        ? (l.nubes < 1.0f ? l.nubes : 1.0f) : 0.0f;
    sp->propria_caeli.nubes[I] = l.nubium_obscuritas > 0.0f
        ? (l.nubium_obscuritas < 1.0f ? l.nubium_obscuritas : 1.0f)
        : 0.0f;
    sp->propria_caeli.nubes[II] = l.nubium_phasis;
    /* locus oculi in mundo (x z) cum motu strati: nubes mundo
     * affixae sunt, non oculo */
    sp->propria_caeli.nubium_locus[0] = inversa.e[XII]
        + l.nubium_locus[0];
    sp->propria_caeli.nubium_locus[I] = inversa.e[XIV]
        + l.nubium_locus[I];
    _tria_ponere(sp->propria_caeli.lux_nubium, l.sol, 0.0f);
    _tria_ponere(sp->propria_caeli.lux_caeli, l.caelum, 0.0f);
    _tria_ponere(sp->propria_caeli.zenith, l.zenith, 0.0f);
    _tria_ponere(sp->propria_caeli.horizon, l.horizon, 0.0f);
    memcpy(sp->propria_nebulae.dexter, sp->propria_caeli.dexter,
        magnitudo(sp->propria_nebulae.dexter));
    memcpy(sp->propria_nebulae.sursum, sp->propria_caeli.sursum,
        magnitudo(sp->propria_nebulae.sursum));
    memcpy(sp->propria_nebulae.ante, sp->propria_caeli.ante,
        magnitudo(sp->propria_nebulae.ante));
    sp->propria_nebulae.ante[3]    = oculus->prope;
    sp->propria_nebulae.oculus[3]  = l.nebulae_densitas;
    _tria_ponere(sp->propria_nebulae.color, l.nebula, l.nebulae_casus);
    sp->propria_nebulae.varia[0]   = l.nebulae_altitudo;
    memset(&sp->propria_aquae, ZEPHYRUM, magnitudo(sp->propria_aquae));
    sp->aqua_adest = l.aqua > 0.0f;
    memcpy(sp->propria_aquae.dexter, sp->propria_nebulae.dexter,
        magnitudo(sp->propria_aquae.dexter));
    memcpy(sp->propria_aquae.sursum, sp->propria_nebulae.sursum,
        magnitudo(sp->propria_aquae.sursum));
    memcpy(sp->propria_aquae.ante, sp->propria_nebulae.ante,
        magnitudo(sp->propria_aquae.ante));
    per (k = ZEPHYRUM; k < III; k++)
    {
        sp->propria_aquae.oculus[k]  = inversa.e[XII + k];
        sp->propria_aquae.sol[k]     = sp->propria_caeli.sol[k];
        sp->propria_aquae.discus[k]  = sp->propria_caeli.lux_solis[k];
    }
    {
        StereometriaMatrix m;

        memcpy(m.e, truncus.proiectio, magnitudo(m.e));
        m = stereometria_multiplicare(m, visus);
        memcpy(sp->propria_aquae.mundi_proiectio, m.e,
            magnitudo(m.e));
    }
    sp->fluminum_vertices  = l.fluminum_vertices;
    sp->fluminum_indices   = l.fluminum_indices;
    sp->fluminum_indicum   = l.fluminum_vertices.ansa
        && l.fluminum_indices.ansa ? l.fluminum_indicum : ZEPHYRUM;
    _vapores_ponere(sp, &l);
    _scintillas_ponere(sp, &l);
    sp->propria_aquae.oculus[3]  = l.aquae_altitudo;
    sp->aquae_librae             = l.aquae_librae;
    si (l.aquae_librae.ansa && l.aquae_tabula[II] > 0.0f)
    {
        sp->propria_aquae.tabula[0] = l.aquae_tabula[0];
        sp->propria_aquae.tabula[1] = l.aquae_tabula[I];
        sp->propria_aquae.tabula[2] = 1.0f / l.aquae_tabula[II];
        sp->propria_aquae.tabula[3] = l.aquae_tabula[III];
    }
    alioquin
    {
        sp->aquae_librae.ansa = ZEPHYRUM;
    }
    sp->propria_aquae.sol[3]     = l.tempus;
    _tria_ponere(sp->propria_aquae.lumen, l.sol, 0.0f);
    _tria_ponere(sp->propria_aquae.caelum, l.caelum, 0.0f);
    _tria_ponere(sp->propria_aquae.zenith, l.zenith, 0.0f);
    _tria_ponere(sp->propria_aquae.horizon, l.horizon, 0.0f);
    _tria_ponere(sp->propria_aquae.vadum, l.aquae_vadum, 0.0f);
    _tria_ponere(sp->propria_aquae.altum, l.aquae_altum, 0.0f);
    memset(&sp->propria_toni, ZEPHYRUM, magnitudo(sp->propria_toni));
    sp->propria_toni.expositio[0] = l.expositio;
    sp->propria_toni.expositio[1]
        = l.marginum_umbra < 0.0f ? 0.0f
        : l.marginum_umbra > 1.0f ? 1.0f : l.marginum_umbra;
    memset(&sp->propria_aciei, ZEPHYRUM, magnitudo(sp->propria_aciei));
    sp->acies_adest = l.acies_radius > 0.0f;
    sp->acies_picta = FALSUM;
    si (sp->acies_adest)
    {
        PropriaAciei* a = &sp->propria_aciei;

        a->focus[0] = l.acies_distantia;
        a->focus[1] = l.acies_zona > 0.0f ? l.acies_zona : 0.0f;
        a->focus[2]   = l.acies_transitus > 0.0f ? l.acies_transitus
            : 1.0f;
        /* radius ad XX partem altitudinis cogitur: ultra, XL puncta
         * disci rarescunt et granum apparet */
        a->focus[3]   = l.acies_radius < 0.05f ? l.acies_radius
            : 0.05f;
        a->fascia[0]  = l.acies_fascia < 0.0f ? 0.0f
            : l.acies_fascia > 1.0f ? 1.0f : l.acies_fascia;
        a->fascia[1]  = l.acies_fasciae_centrum;
        a->fascia[2]  = l.acies_fasciae_latitudo > 0.0f
            ? l.acies_fasciae_latitudo : 0.0f;
        a->fascia[3]  = l.acies_fasciae_transitus > 0.0f
            ? l.acies_fasciae_transitus : 0.25f;
        a->visus[0] = oculus->prope;
        a->visus[1] = (f32)altitudo / (f32)latitudo;
        a->visus[2] = 1.0f / (f32)tabulae_altitudo;
    }
    si (!pictrix_ordo_currere(sp->ordo, x, y, latitudo, altitudo,
        NIHIL))
    {
        redde FALSUM;
    }
    n.pictae = sp->pictae;
    si (numeri)
    {
        *numeri = n;
    }
    redde VERUM;
}

i32
statua_pictrix_libram_scribere (
    f32 libra,
    b32 quieta)
{
    f32 v = (libra + 64.0f) * 64.0f;
    i32 n = v <= 0.0f ? ZEPHYRUM : v >= 65535.0f ? 65535U
        : (i32)(v + 0.5f);

    /* pixelum RGBA: r octetus superior, g inferior */
    redde (n >> VIII) | ((n & 0xffU) << VIII)
        | (quieta ? 0xff0000U : ZEPHYRUM) | 0xff000000U;
}
