/* terrenum_tesserae.c - vide terrenum_tesserae.h */
#include "terrenum_tesserae.h"
#include "terrenum_statua.h"
#include "statua_copia.h"
#include "statua_textus.h"
#include "terrenum_hedera.h"
#include "terrenum_moles.h"
#include "terrenum_umor.h"
#include "schistus_petra.h"
#include "schistus_ruina.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define CELLAE  TERRENUM_TESSERAE_CELLAE
/* facies soli in latere tesserae (latus unitatis unius) */
#define FACIES  XXXII
/* labor structionis cum opere perit; tessera statuas compactas tenet
 * (statua_copia.h), ergo piscina eius parva incipit */
#define PISCINA_LABORIS   ((memoriae_index)DXII * MXXIV)
#define PISCINA_TESSERAE  ((memoriae_index)XVI * MXXIV)

#define ARBORUM_GENERA  TERRENUM_ARBORES_MAXIMAE
#define ARBORES_TESSERAE  CCLVI
/* formae arborum notae: quattuor tempora anni per genus */
#define FORMAE_NOTAE  (IV * ARBORUM_GENERA \
    * TERRENUM_TESSERAE_ARBORES_MAXIMAE)

/* formae tabularum schisti solutarum, longitudo infimae */
#define TABULARUM_FORMAE  X
#define TABULAE_LONGA     2.0f
#define RIVUS_TABULARUM   6121u

/* forma saxi (terrenum_tesserae_saxa_ponere) */
nomen structura {
       constans Statua* statua;
    StereometriaMatrix* matrices;
         StatuaSphaera* sphaerae;
                   f32  radius;     /* in plano x z, a medio */
                   b32  ventosa;    /* arbores: gyrus paene fixus */
} SaxiForma;

/* saxum positum: forma et locatio eius in mundo */
nomen structura {
                   i32 forma;
    StereometriaMatrix locatio;
} SaxumLocatum;

/* cellae rerum (TERRENUM_CELLA) in latere tesserae, cum margine */
#define SAXA_TESSERAE  CCLVI

/* lacunae fontium quae tesseram unam tangunt, vicinarum quoque */
#define LACUNAE_TESSERAE  XVI

nomen structura {
                   b32  vivit;
                   s32  tx;
                   s32  t_z;
               Piscina* piscina;
                Statua* statua;
    StereometriaMatrix* matrices;
         StatuaSphaera* sphaerae;
                    i8* genera;        /* CELLAE * CELLAE */
                   f32* altitudines;
                   f32* tegmina;       /* laminae (statua.h: tegmen), aut
                                        * NIHIL */
                   f32* fundi;         /* y fundi (humi) per cellam */
                    i8* scandibilia;   /* facies praerupta: rupes */
    /* rupes vestita (terrenum_moles.h): statua altera, NIHIL si
     * tessera rupem non habet aut nondum temptata est. In piscina SUA
     * (operarius eam struxit) */
                   b32  moles_tentata;
                Statua* moles;
    StereometriaMatrix* moles_matrices;
               Piscina* moles_piscina;   /* exitus operis: eius */
         StatuaSphaera* moles_sphaerae;
    /* lacunae fontium in mole (in moles_piscina): gramen eas vitat */
        TerrenumLacuna* lacunae;
                   i32  lacunarum;
    /* saxa posita quorum pes in tessera stat (NIHIL sine formis) */
          SaxumLocatum* saxa;
                   i32  saxorum;
                   i32  saxa_omissa;  /* tessera plena non cepit */
                   i32  arbores_omissae;
    /* arbores positae (forma = genus * ARBORES_MAXIMAE + index) */
          SaxumLocatum* arbores;
                   i32  arborum;
    /* opus molis in ordine operum (0 = nullum) */
       OpificisTessera moles_opus;
    /* gramen (gramen.h): statua tertia in piscina SUA */
                   b32 gramen_tentatum;
    /* lacuna post gramen nota facta est: iterum struendum, vetere
     * interim manente */
                   b32  gramen_renovandum;
               Piscina* gramen_piscina;
                Statua* gramen;
    StereometriaMatrix* gramen_matrices;
         StatuaSphaera* gramen_sphaerae;
                   i32  gramen_triangula;
    /* opus graminis in ordine operum (0 = nullum) */
       OpificisTessera gramen_opus;
    /* sedes cuius solum in ordine operum struitur: nondum vivit,
     * praeter tx, t_z et soli_opus vacua */
                   b32 struitur;
       OpificisTessera soli_opus;
} Tessera;

/* OPUS POSITUM (terrenum_tesserae_opera_ponere): statua hospitis in
 * loco fixo; circulus (x, z, radius) superficiem ambulandam in mundo
 * tegit */
nomen structura {
                constans Statua* pictura;
                constans Statua* gressus;
             StereometriaMatrix  locatio;
    constans StereometriaMatrix* matrices;
         constans StatuaSphaera* sphaerae;
                            f32  x;
                            f32  z;
                            f32  radius;
} OpusPositum;

/* MORES STRUCTIONIS: quidquid opus soli legit. COPIA TOTA in ingressu
 * operis transit (opifices.h R1). Indices in ea - statuae formarum
 * saxorum, imagines rupis - data monstrant quae vocans vivere et non
 * mutari promittit; functiones quae ea mutant opera pendentia prius
 * exspectant (_opera_exspectare) */
nomen structura {
           TerrenumRegio regio;
    TerrenumRupesMateria rupes;
                     b32 rupes_valet;
    /* colores medii soli praerupti: rupes, schistus, tofus */
                     f32 medii[III][III];
    /* schistus (terrenum_petra.h): superficies per genus
     * (TERRENUM_MOLES_*; index 0 vacat) */
          TerrenumPetrae petrae;
                     b32 petrae_valent;
    TerrenumRupesMateria schistus[III];
    /* tofus (terrenum_tofus.h): dura, mollis, solum nudum */
           TerrenumTofus tofus;
                     b32 tofus_valet;
    TerrenumRupesMateria tofi[III];
    /* saxa, deinde tabulae schisti: hae in schisto pro saxis
     * iacent, si saxa ulla posita sunt */
               SaxiForma formae[TERRENUM_TESSERAE_SAXA_MAXIMA
                   + TABULARUM_FORMAE];
                     i32 formarum;
                     i32 tabularum;
    /* formae arborum per genus (radius = truncus ad pedem) */
               SaxiForma arbores[ARBORUM_GENERA]
                   [TERRENUM_TESSERAE_ARBORES_MAXIMAE];
                     i32 arborum[ARBORUM_GENERA];
    /* gradus aperturae per genus (I: aetas sola formam eligit) */
                     i32 arborum_gradus[ARBORUM_GENERA];
    /* opera posita hospitis (muri castelli) */
             OpusPositum opera[TERRENUM_TESSERAE_OPERA_MAXIMA];
                     i32 operum;
    /* primi ex his: FIXI (opera_ponere); ceteri mobiles
     * (opera_mutare). Neutra pars alteram tollit */
                     i32 operum_fixorum;
} SoliMores;

structura TerrenumTesserae {
                   SoliMores mores;
    /* formae arborum iam visae (per statuam): matrices et sphaerae
     * SEMEL allocantur, ne mutatio temporis anni piscinam augeat */
                   SaxiForma  formae_notae[FORMAE_NOTAE];
                         i32  formarum_notarum;
                         i32  radius_picturae;
                         i32  radius_gressus;
                     Piscina* piscina;
    TerrenumTesseraeDimissio  dimissio;
                      vacuum* dimissionis_ctx;
                     Tessera  tesserae[TERRENUM_TESSERAE_MAXIMAE];
      TerrenumTesseraeNumeri  numeri;
    /* fenestra gressus */
                 MundusSolum  solum;
                         f32* tegmina;  /* tabula fenestrae; solum eam
                                        * monstrat si lamina adest */
                         b32  fenestra_valet;
                         s32  fenestra_tx;
                         s32  fenestra_t_z;
                      Statua* vacuus;
                         b32  vestita;
    /* viae ostiorum quas moles vacuas servant */
            TerrenumApertura aperturae[
                TERRENUM_TESSERAE_APERTURAE_MAXIMAE];
                         i32 aperturarum;
    /* moles in tessera fenestrae structa: fenestra rescribenda */
                         b32 fenestra_vetus;
    /* ordo operum molium (NIHIL: in vocatu ipso) et quot simul */
                    Opifices* opifices;
                         i32  operum_limes;
                         i32  molium_limes; /* 0: operum_limes */
    /* gramen: radius 0 = nullum */
                 GramenMores gramen_mores;
                         s32 gramen_radius;
};

s32
terrenum_tesserae_index (
    f32 v)
{
    redde (s32)floor((f64)(v / TERRENUM_TESSERAE_LATUS));
}

interior s32
_absolutum (
    s32 v)
{
    redde v < ZEPHYRUM ? -v : v;
}

/* distantia quadrata (Chebyshev): maior ex duabus */
interior s32
_distantia (
    s32 dx,
    s32 d_z)
{
    dx   = _absolutum(dx);
    d_z  = _absolutum(d_z);
    redde dx > d_z ? dx : d_z;
}

interior constans Tessera*
_invenire (
    constans TerrenumTesserae* t,
                          s32  tx,
                          s32  t_z)
{
    i32 k;

    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
    {
        constans Tessera* q = &t->tesserae[k];

        si (q->vivit && q->tx == tx && q->t_z == t_z)
        {
            redde q;
        }
    }
    redde NIHIL;
}

/* gramen tesserae dimittere (tessera ipsa manet) */
interior vacuum
_gramen_dimittere (
    TerrenumTesserae* t,
             Tessera* q)
{
    si (q->gramen_opus)
    {
        /* opus pendens: exspectatur (solum tesserae legit) et exitus
         * eius destruitur */
         vacuum* exitus  = NIHIL;
        Piscina* labor   = NIHIL;

        (vacuum)opifices_exspectare(t->opifices, q->gramen_opus,
            ZEPHYRUM);
        (vacuum)opifices_metere(t->opifices, q->gramen_opus, &exitus,
            &labor);
        si (labor)
        {
            piscina_destruere(labor);
        }
        q->gramen_opus = ZEPHYRUM;
        t->numeri.graminis_pendentes--;
    }
    si (q->gramen)
    {
        si (t->dimissio)
        {
            t->dimissio(t->dimissionis_ctx, q->gramen);
        }
        t->numeri.herbosae--;
        t->numeri.graminis_triangula -= q->gramen_triangula;
    }
    si (q->gramen_piscina)
    {
        piscina_destruere(q->gramen_piscina);
    }
    q->gramen_tentatum    = FALSUM;
    q->gramen_renovandum  = FALSUM;
    q->gramen_piscina     = NIHIL;
    q->gramen             = NIHIL;
    q->gramen_matrices    = NIHIL;
    q->gramen_sphaerae    = NIHIL;
    q->gramen_triangula   = ZEPHYRUM;
}

interior vacuum
_dimittere (
    TerrenumTesserae* t,
             Tessera* q)
{
    si (!q->vivit)
    {
        redde;
    }
    _gramen_dimittere(t, q);
    si (t->dimissio)
    {
        t->dimissio(t->dimissionis_ctx, q->statua);
        si (q->moles)
        {
            t->dimissio(t->dimissionis_ctx, q->moles);
        }
    }
    si (q->moles)
    {
        t->numeri.vestitae--;
    }
    si (q->moles_opus)
    {
        opifices_abicere(t->opifices, q->moles_opus);
        t->numeri.pendentes--;
    }
    si (q->moles_piscina)
    {
        piscina_destruere(q->moles_piscina);
    }
    piscina_destruere(q->piscina);
    memset(q, ZEPHYRUM, magnitudo(*q));
    t->numeri.vivae--;
    t->numeri.dimissae++;
}

/* cellas intra radium circa (x, z) solidas facere */
interior vacuum
_solidum_signare (
    Tessera* q,
        f32  x0,
        f32  z0,
        f32  x,
        f32  z,
        f32  radius,
        f32  summum)
{
    f32 cella  = 1.0f / (f32)MUNDUS_CELLAE_PER_UNITATEM;
    s32 i0     = (s32)floor((f64)((x - radius - x0) / cella));
    s32 i1     = (s32)floor((f64)((x + radius - x0) / cella));
    s32 j0     = (s32)floor((f64)((z - radius - z0) / cella));
    s32 j1     = (s32)floor((f64)((z + radius - z0) / cella));
    s32 i;
    s32 j;

    per (j = j0; j <= j1; j++)
    {
        per (i = i0; i <= i1; i++)
        {
            memoriae_index c;

            si (   i < ZEPHYRUM || j < ZEPHYRUM || i >= (s32)CELLAE
                || j >= (s32)CELLAE)
            {
                perge;
            }
            c = (memoriae_index)j * CELLAE + (memoriae_index)i;
            q->genera[c] = (i8)MUNDUS_SOLUM_SOLIDUM;
            si (summum > q->altitudines[c])
            {
                q->altitudines[c] = summum;
            }
        }
    }
}

/* MOLES IN TABULAM GRESSUS: quaeque cella tesserae altitudinem
 * summam molis super centrum suum accipit (si solum suum superat) et
 * scandibilis fit - summa cellularum ambulantur, latera earum
 * scanduntur (mundus_solum_murus: cella scandibilis plus quam gradu
 * altior murus est). Triangulum in planum x z proicitur; erectum
 * aream non habet et nihil scribit. Cella SOLIDA (truncus) manet.
 * Una altitudo per cellam: sub tecto ambulari non potest. */
#define MOLIS_EMINENTIA  0.05f

/* altitudo super centrum cellae: quod operarius de mole reddit */
nomen structura {
    i32 cella;
    f32 altitudo;
} GressusPunctum;

/* PUNCTA MOLIS: ordine triangulorum. Punctum quod puncto priori
 * eiusdem cellae non superius est omittitur: _cellam_tollere id semper
 * recusaret (prius aut receptum est, aut altitudo cellae iam prope
 * superior erat), quidquid cella ante tenuit */
nomen structura {
               f32* culmina;     /* per cellam: summum adhuc */
    GressusPunctum* puncta;      /* NIHIL: numerantur solum */
               i32  numerus;
} GressusPuncta;

interior vacuum
_punctum_addere (
     GressusPuncta* p,
    memoriae_index  c,
               f32  y)
{
    si (y <= p->culmina[c])
    {
        redde;
    }
    p->culmina[c] = y;
    si (p->puncta)
    {
        p->puncta[p->numerus].cella     = (i32)c;
        p->puncta[p->numerus].altitudo  = y;
    }
    p->numerus++;
}

interior vacuum
_cellam_tollere (
           Tessera* q,
    memoriae_index  c,
               f32  y)
{
    si (   q->genera[c] == (i8)MUNDUS_SOLUM_SOLIDUM
        || y < q->altitudines[c] + MOLIS_EMINENTIA)
    {
        redde;
    }
    q->genera[c]       = (i8)MUNDUS_SOLUM_GRESSIBILE;
    q->altitudines[c]  = y;
    q->scandibilia[c]  = I;
}

/* triangulum unum (tres anguli in mundo) in cellas tesserae cuius
 * angulus (x0, z0) est: in @puncta, aut, si NIHIL, in @q ipsam;
 * @tegmen: in tegmina @q, non in solum */
interior vacuum
_triangulum_proicere (
                               f32  x0,
                               f32  z0,
                           Tessera* q,
                     GressusPuncta* puncta,
       constans StereometriaVector* a,
                               b32  tegmen)
{
    f32 cella = 1.0f / (f32)MUNDUS_CELLAE_PER_UNITATEM;
    /* tegmen in ipsa sutura triangulorum foramen non habet */
    f32 sutura = tegmen ? -1.0e-4f : 0.0f;
    f32 a_x = a[ZEPHYRUM].x - x0;
    f32 a_z = a[ZEPHYRUM].z - z0;
    f32 b_x = a[I].x - x0;
    f32 b_z = a[I].z - z0;
    f32 c_x = a[II].x - x0;
    f32 c_z = a[II].z - z0;
    f32 area = (b_x - a_x) * (c_z - a_z) - (c_x - a_x) * (b_z - a_z);
    f32 minimum_x = a_x < b_x ? a_x : b_x;
    f32 maximum_x = a_x > b_x ? a_x : b_x;
    f32 minimum_z = a_z < b_z ? a_z : b_z;
    f32 maximum_z = a_z > b_z ? a_z : b_z;
    s32 i0;
    s32 i1;
    s32 j0;
    s32 j1;
    s32 i;
    s32 j;

    si (area > -1.0e-6f && area < 1.0e-6f)
    {
        redde;
    }
    minimum_x = c_x < minimum_x ? c_x : minimum_x;
    maximum_x = c_x > maximum_x ? c_x : maximum_x;
    minimum_z = c_z < minimum_z ? c_z : minimum_z;
    maximum_z = c_z > maximum_z ? c_z : maximum_z;
    si (   maximum_x < 0.0f || maximum_z < 0.0f
        || minimum_x > TERRENUM_TESSERAE_LATUS
        || minimum_z > TERRENUM_TESSERAE_LATUS)
    {
        redde;
    }
    i0 = (s32)floor((f64)(minimum_x / cella - 0.5f));
    i1 = (s32)ceil((f64)(maximum_x / cella - 0.5f));
    j0 = (s32)floor((f64)(minimum_z / cella - 0.5f));
    j1 = (s32)ceil((f64)(maximum_z / cella - 0.5f));
    i0 = i0 < ZEPHYRUM ? ZEPHYRUM : i0;
    j0 = j0 < ZEPHYRUM ? ZEPHYRUM : j0;
    i1 = i1 > (s32)CELLAE - I ? (s32)CELLAE - I : i1;
    j1 = j1 > (s32)CELLAE - I ? (s32)CELLAE - I : j1;
    per (j = j0; j <= j1; j++)
    {
        per (i = i0; i <= i1; i++)
        {
                       f32 px   = ((f32)i + 0.5f) * cella;
                       f32 p_z  = ((f32)j + 0.5f) * cella;
                       f32 u = ((b_x - px) * (c_z - p_z)
                           - (c_x - px) * (b_z - p_z)) / area;
                       f32 v = ((c_x - px) * (a_z - p_z)
                           - (a_x - px) * (c_z - p_z)) / area;
                       f32 w = 1.0f - u - v;
                       f32 y;
            memoriae_index c = (memoriae_index)j * CELLAE
                + (memoriae_index)i;

            si (u < sutura || v < sutura || w < sutura)
            {
                perge;
            }
            y = u * a[ZEPHYRUM].y + v * a[I].y + w * a[II].y;
            si (tegmen)
            {
                si (y > q->tegmina[c])
                {
                    q->tegmina[c] = y;
                }
            }
            alioquin si (puncta)
            {
                _punctum_addere(puncta, c, y);
            }
            alioquin
            {
                _cellam_tollere(q, c, y);
            }
        }
    }
}

interior vacuum
_triangulum_signare (
                        Tessera* q,
    constans StereometriaVector* a,
                            b32  tegmen)
{
    _triangulum_proicere((f32)q->tx * TERRENUM_TESSERAE_LATUS,
        (f32)q->t_z * TERRENUM_TESSERAE_LATUS, q, NIHIL, a, tegmen);
}

interior vacuum
_triangulum_in_gressum (
                        Tessera* q,
    constans StereometriaVector* a)
{
    _triangulum_signare(q, a, FALSUM);
}

/* ARBOR POSITA: forma ex aetate (formae ordine aetatis), gyrus et
 * magnitudo ex cella rerum et semine regionis. *truncus: radius
 * corporis in tabula gressus */
#define ARBORIS_SCALA_MINIMA  0.88f
#define ARBORIS_SCALA_AUCTA   0.24f
#define ARBORIS_SEPULTURA     0.08f
/* planta vento figurata: quantum gyrus variet (radii, summa) */
#define VENTOSAE_GYRUS        0.7f

/* summa formarum arborum omnium generum */
interior i32
_formae_arborum (
    constans SoliMores* t)
{
    i32 summa = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < ARBORUM_GENERA; k++)
    {
        summa += t->arborum[k];
    }
    redde summa;
}

interior vacuum
_arborem_locare (
           constans SoliMores* t,
                          s32  cx,
                          s32  c_z,
         constans TerrenumRes* res,
                 SaxumLocatum* exitus,
                          f32* truncus)
{
    StereometriaQuaternio rotatio;
                      i32 h = (i32)cx * 83492791u
                          ^ (i32)c_z * 73856093u
                          ^ t->regio.semen * 19349663u;
                      i32 gradus = t->arborum_gradus[res->arbor];
                      i32 formae;
                      s32 gradus_electus;
                      f32 gyrus;
                      f32 locus;
                      f32 scala;
                      s32 index;

    h ^= h >> XIII;
    h *= 0x5bd1e995u;
    h ^= h >> XV;
    /* formae per gradus aperturae dispositae (silva primum), in
     * quoque gradu ordine aetatis; numerus per gradum non divisus:
     * gradus unus */
    gradus = gradus < I || t->arborum[res->arbor] % gradus != ZEPHYRUM
        ? I : gradus;
    formae = t->arborum[res->arbor] / gradus;
    gradus_electus = (s32)floor((f64)(res->apertura * (f32)gradus
        + ((f32)((h >> XVI) & 0xFFu) / 255.0f - 0.5f) * 0.3f));
    gradus_electus = gradus_electus < ZEPHYRUM ? ZEPHYRUM
        : (gradus_electus > (s32)gradus - I ? (s32)gradus - I
            : gradus_electus);
    /* aetas formam eligit, sors unam vicinam admittit */
    locus = res->aetas * (f32)(formae - I)
        + ((f32)(h & 0xFFu) / 255.0f - 0.5f) * 1.6f;
    index = (s32)floor((f64)(locus + 0.5f));
    index = index < ZEPHYRUM ? ZEPHYRUM
        : (index > (s32)formae - I ? (s32)formae - I : index);
    index += gradus_electus * (s32)formae;
    exitus->forma = res->arbor * TERRENUM_TESSERAE_ARBORES_MAXIMAE
        + (i32)index;
    gyrus = (f32)((h >> VIII) & 0xFFFFu) / 65536.0f;
    gyrus = t->arbores[res->arbor][index].ventosa
        ? (gyrus - 0.5f) * VENTOSAE_GYRUS : gyrus * 6.2831853f;
    scala = ARBORIS_SCALA_MINIMA
        + ARBORIS_SCALA_AUCTA * (f32)((h >> XXIV) & 0xFFu) / 255.0f;
    rotatio.x = 0.0f;
    rotatio.y = (f32)sin((f64)(gyrus * 0.5f));
    rotatio.z = 0.0f;
    rotatio.w = (f32)cos((f64)(gyrus * 0.5f));
    exitus->locatio = stereometria_ex_trs(
        stereometria_vector(res->x,
            terrenum_altitudo(&t->regio, res->x, res->z)
                - ARBORIS_SEPULTURA, res->z),
        rotatio, stereometria_vector(scala, scala, scala));
    *truncus = t->arbores[res->arbor][index].radius * scala;
}

/* res in schisto stat (regula eadem quae rupes dividit) */
interior b32
_schistus_adest (
      constans SoliMores* t,
    constans TerrenumRes* res)
{
    redde t->petrae_valent && terrenum_petrae_confinium(&t->petrae,
        stereometria_vector(res->x, terrenum_altitudo(&t->regio,
            res->x, res->z), res->z)) > 0.0f;
}

/* rotatio quae y in normalem soli vertit */
interior StereometriaQuaternio
_in_clivum (
      constans SoliMores* t,
    constans TerrenumRes* res)
{
    StereometriaQuaternio q;
                      f32 d  = 0.6f;
                      f32 nx = terrenum_altitudo(&t->regio, res->x - d,
                          res->z) - terrenum_altitudo(&t->regio,
                          res->x + d, res->z);
                      f32 n_z = terrenum_altitudo(&t->regio, res->x,
                          res->z - d) - terrenum_altitudo(&t->regio,
                          res->x, res->z + d);
                      f32 ny  = 2.0f * d;
                      f32 longitudo = (f32)sqrt((f64)(nx * nx + ny * ny
                          + n_z * n_z));

    /* medium inter y et normalem: (0, 1, 0) x n et 1 + n.y */
    q.x = n_z / longitudo;
    q.y = 0.0f;
    q.z = -nx / longitudo;
    q.w = 1.0f + ny / longitudo;
    redde stereometria_quaternio_normalizare(q);
}

/* SAXUM POSITUM: forma, gyrus et magnitudo ex cella rerum et semine
 * regionis (eadem semper eodem loco); radius: terrenum_saxi_radius.
 * Pars radii in humum mergitur. */
#define SAXI_SEPULTURA       0.12f

interior vacuum
_saxum_locare (
           constans SoliMores* t,
                          s32  cx,
                          s32  c_z,
         constans TerrenumRes* res,
                 SaxumLocatum* exitus)
{
    StereometriaQuaternio rotatio;
                      i32 h = (i32)cx * 73856093u
                          ^ (i32)c_z * 19349663u
                          ^ t->regio.semen * 83492791u;
                      f32 gyrus;
                      f32 radius;
                      f32 scala;
                      b32 in_schisto;

    h           ^= h >> XIII;
    h           *= 0x5bd1e995u;
    h           ^= h >> XV;
    in_schisto  = t->tabularum > ZEPHYRUM && _schistus_adest(t, res);
    exitus->forma = in_schisto ? TERRENUM_TESSERAE_SAXA_MAXIMA
        + h % t->tabularum : h % t->formarum;
    gyrus      = (f32)((h >> VIII) & 0xFFFFu) / 65536.0f * 6.2831853f;
    radius     = terrenum_saxi_radius(&t->regio, cx, c_z, res->scala);
    scala      = radius / t->formae[exitus->forma].radius;
    rotatio.x  = 0.0f;
    rotatio.y  = (f32)sin((f64)(gyrus * 0.5f));
    rotatio.z  = 0.0f;
    rotatio.w  = (f32)cos((f64)(gyrus * 0.5f));
    si (in_schisto)
    {
        /* tabula plana in clivo iacet, non in libra */
        rotatio = stereometria_quaternio_multiplicare(
            _in_clivum(t, res), rotatio);
    }
    exitus->locatio = stereometria_ex_trs(
        stereometria_vector(res->x,
            terrenum_altitudo(&t->regio, res->x, res->z)
                - (in_schisto ? 0.0f : SAXI_SEPULTURA * radius),
            res->z),
        rotatio, stereometria_vector(scala, scala, scala));
}

/* superficies saxi positi in tabulam gressus tesserae */
interior vacuum
_saxum_in_gressum (
           constans SoliMores* t,
                      Tessera* q,
        constans SaxumLocatum* saxum)
{
    constans Statua* statua = t->formae[saxum->forma].statua;
                i32  j;

    per (j = ZEPHYRUM; j + II < statua->indicum; j += III)
    {
        StereometriaVector p[III];
                       i32 k;

        per (k = ZEPHYRUM; k < III; k++)
        {
            constans f32* v = &statua->positiones[
                (memoriae_index)statua->indices[j + k] * III];

            p[k] = stereometria_punctum_transformare(saxum->locatio,
                stereometria_vector(v[ZEPHYRUM], v[I], v[II]), NIHIL);
        }
        _triangulum_in_gressum(q, p);
    }
}

/* partem tabulae gressus ex generatore implere */
interior vacuum
_gressum_implere (
           constans SoliMores* t,
                      Tessera* q)
{
    constans TerrenumRegio* regio = &t->regio;
    f32 cella = 1.0f / (f32)MUNDUS_CELLAE_PER_UNITATEM;
    f32 x0 = (f32)q->tx * TERRENUM_TESSERAE_LATUS;
    f32 z0 = (f32)q->t_z * TERRENUM_TESSERAE_LATUS;
    s32 cella_x0 = (s32)floor((f64)(x0 / TERRENUM_CELLA)) - I;
    s32 cella_z0 = (s32)floor((f64)(z0 / TERRENUM_CELLA)) - I;
    s32 cellae = (s32)(TERRENUM_TESSERAE_LATUS / TERRENUM_CELLA)
        + III;
    s32 cx;
    s32 c_z;
    i32 i;
    i32 j;
    f32 anguli[(FACIES + I) * (FACIES + I)];

    /* altitudines in angulis facierum (ut statua eas habet) */
    per (j = ZEPHYRUM; j <= FACIES; j++)
    {
        per (i = ZEPHYRUM; i <= FACIES; i++)
        {
            anguli[j * (FACIES + I) + i] = terrenum_altitudo(regio,
                x0 + (f32)i, z0 + (f32)j);
        }
    }
    per (j = ZEPHYRUM; j < CELLAE; j++)
    {
        per (i = ZEPHYRUM; i < CELLAE; i++)
        {
            memoriae_index c = (memoriae_index)j * CELLAE + i;
            /* altitudo FACIEI PICTAE in medio cellae
             * (terrenum_faciei_altitudo) */
                     f32  u   = ((f32)i + 0.5f) * cella;
                     f32  v   = ((f32)j + 0.5f) * cella;
                     i32  fi  = (i32)u;
                     i32  fj  = (i32)v;
            constans f32* a   = &anguli[fj * (FACIES + I) + fi];
                     f32  h;
                     f32  g_x;
                     f32  g_z;
                     f32  libra;

            u -= (f32)fi;
            v -= (f32)fj;
            h = terrenum_faciei_altitudo(a[ZEPHYRUM], a[I],
                a[FACIES + II], a[FACIES + I], u, v, &g_x, &g_z);

            q->fundi[c] = h;
            /* facies praerupta scanditur (clivus faciei pictae:
             * facies unius unitatis sunt) */
            q->scandibilia[c] = (i8)(g_x * g_x + g_z * g_z
                >= TERRENUM_RUPIS_CLIVUS * TERRENUM_RUPIS_CLIVUS);
            /* aqua alta natatur; vadum in fundo ambulatur */
            /* libra aquae LOCI: lacus libram suam habet */
            libra = terrenum_aqua_loci(regio, x0 + (f32)fi + u,
                z0 + (f32)fj + v);
            si (h < libra - MUNDUS_VADUM)
            {
                q->genera[c]       = (i8)MUNDUS_SOLUM_AQUA;
                q->altitudines[c]  = libra;
            }
            alioquin
            {
                q->genera[c]       = (i8)MUNDUS_SOLUM_GRESSIBILE;
                q->altitudines[c]  = h;
            }
        }
    }
    /* trunci et saxa: etiam vicinarum quae marginem attingunt */
    per (c_z = cella_z0; c_z < cella_z0 + cellae; c_z++)
    {
        per (cx = cella_x0; cx < cella_x0 + cellae; cx++)
        {
            TerrenumRes res;
                    f32 h;

            si (   !terrenum_res_cellae(regio, cx, c_z, &res)
                || (   res.genus != TERRENUM_RES_ARBOR
                    && res.genus != TERRENUM_RES_SAXUM))
            {
                perge;
            }
            h = terrenum_altitudo(regio, res.x, res.z);
            /* saxa sparsa granitum sunt: in tofo nulla */
            si (   res.genus == TERRENUM_RES_SAXUM && t->tofus_valet
                && terrenum_tofus_confinium(&t->tofus,
                    stereometria_vector(res.x, h, res.z)) > 0.0f)
            {
                perge;
            }
            si (   res.genus == TERRENUM_RES_ARBOR
                && res.arbor < ARBORUM_GENERA
                && t->arborum[res.arbor] > ZEPHYRUM)
            {
                SaxumLocatum arbor;
                         f32 truncus;

                _arborem_locare(t, cx, c_z, &res, &arbor, &truncus);
                si (truncus > 0.0f)
                {
                    _solidum_signare(q, x0, z0, res.x, res.z,
                        truncus < 0.15f ? 0.15f : truncus, h + 3.0f);
                }
                si (   q->arbores
                    && res.x >= x0 && res.z >= z0
                    && res.x < x0 + TERRENUM_TESSERAE_LATUS
                    && res.z < z0 + TERRENUM_TESSERAE_LATUS)
                {
                    si (q->arborum < ARBORES_TESSERAE)
                    {
                        q->arbores[q->arborum++] = arbor;
                    }
                    alioquin
                    {
                        q->arbores_omissae++;
                    }
                }
            }
            alioquin si (res.genus == TERRENUM_RES_ARBOR)
            {
                _solidum_signare(q, x0, z0, res.x, res.z,
                    0.2f * res.scala, h + 1.3f * res.scala);
            }
            alioquin si (t->formarum > ZEPHYRUM)
            {
                SaxumLocatum saxum;

                _saxum_locare(t, cx, c_z, &res, &saxum);
                _saxum_in_gressum(t, q, &saxum);
                si (   q->saxa
                    && res.x >= x0 && res.z >= z0
                    && res.x < x0 + TERRENUM_TESSERAE_LATUS
                    && res.z < z0 + TERRENUM_TESSERAE_LATUS)
                {
                    si (q->saxorum < SAXA_TESSERAE)
                    {
                        q->saxa[q->saxorum++] = saxum;
                    }
                    alioquin
                    {
                        q->saxa_omissa++;
                    }
                }
            }
            alioquin
            {
                _solidum_signare(q, x0, z0, res.x, res.z,
                    0.6f * res.scala, h + 0.6f * res.scala);
            }
        }
    }
}

/* superficies ambulandae operum positorum in tabulam gressus tesserae,
 * ut saxa: summum ambulatur, latera scanduntur */
interior b32
_materia_tegmen (
    constans Statua* s,
                s32  materia)
{
    redde materia >= ZEPHYRUM && (i32)materia < s->materiarum
        && s->materiae[materia].tegmen;
}

/* tabula tegminum tesserae vacua, si nondum adest */
interior b32
_tegmina_parare (
    Tessera* q,
    Piscina* piscina)
{
    memoriae_index k;

    si (q->tegmina)
    {
        redde VERUM;
    }
    q->tegmina = (f32*)piscina_allocare(piscina,
        (memoriae_index)CELLAE * CELLAE * magnitudo(f32));
    si (!q->tegmina)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < (memoriae_index)CELLAE * CELLAE; k++)
    {
        q->tegmina[k] = MUNDUS_TEGMEN_NULLUM;
    }
    redde VERUM;
}

interior vacuum
_opera_in_gressum (
    constans SoliMores* t,
               Tessera* q,
               Piscina* piscina)
{
    f32 x0 = (f32)q->tx * TERRENUM_TESSERAE_LATUS;
    f32 z0 = (f32)q->t_z * TERRENUM_TESSERAE_LATUS;
    i32 i;

    per (i = ZEPHYRUM; i < t->operum; i++)
    {
        constans OpusPositum* o = &t->opera[i];
             constans Statua* s = o->gressus;
                         i32  j;
                         i32  n;

        si (   !s || o->x + o->radius < x0 || o->z + o->radius < z0
            || o->x - o->radius > x0 + TERRENUM_TESSERAE_LATUS
            || o->z - o->radius > z0 + TERRENUM_TESSERAE_LATUS)
        {
            perge;
        }
        per (n = ZEPHYRUM; n < s->partium; n++)
        {
            constans StatuaPars* pars = &s->partes[n];
                            b32  tegmen = _materia_tegmen(s,
                                pars->materia);

            si (tegmen && !_tegmina_parare(q, piscina))
            {
                perge;
            }
            per (j = pars->index_primus; j + II < pars->index_primus
                + pars->indicum; j += III)
            {
            StereometriaVector p[III];
                           i32 k;

            per (k = ZEPHYRUM; k < III; k++)
            {
                constans f32* v = &s->positiones[
                    (memoriae_index)s->indices[j + k] * III];

                p[k] = stereometria_punctum_transformare(o->locatio,
                    stereometria_vector(v[ZEPHYRUM], v[I], v[II]),
                    NIHIL);
            }
            _triangulum_proicere(x0, z0, q, NIHIL, p, tegmen);
            }
        }
    }
}

/* quod opus soli accipit (copia: opifices.h R1) */
nomen structura {
    SoliMores mores;
          s32 tx;
          s32 t_z;
} SoliIngressus;

interior vacuum
_soli_ingressum (
    constans TerrenumTesserae* t,
                          s32  tx,
                          s32  t_z,
                SoliIngressus* ingressus)
{
    /* octeti inter campos quoque definiti: copia tota transit */
    memset(ingressus, ZEPHYRUM, magnitudo(*ingressus));
    ingressus->mores  = t->mores;
    ingressus->tx     = tx;
    ingressus->t_z    = t_z;
}

/* statuam ex @labore in @piscinam compactam copiare, laborem
 * destruere. Imagines rupis omnibus communes manent: pictor texturam
 * per pixela agnoscit. @rupes NIHIL: nulla.
 * @statua NIHIL: NIHIL */
interior Statua*
_compactam_servare (
    constans TerrenumRupesMateria* rupes,
    constans TerrenumRupesMateria* schistus,
    constans TerrenumRupesMateria* tofi,
                  constans Statua* statua,
                          Piscina* labor,
                          Piscina* piscina)
{
    constans i8* communia[XVIII];
            i32  communium = ZEPHYRUM;
            i32  k;
         Statua* copia;

    si (rupes && rupes->color)
    {
        communia[communium++] = rupes->color->pixela;
    }
    si (rupes && rupes->normales)
    {
        communia[communium++] = rupes->normales->pixela;
    }
    si (rupes && rupes->physica)
    {
        communia[communium++] = rupes->physica->pixela;
    }
    per (k = TERRENUM_MOLES_LAMINA; k <= TERRENUM_MOLES_FRACTURA; k++)
    {
        constans TerrenumRupesMateria* m = &schistus[k];

        si (m->color)
        {
            communia[communium++] = m->color->pixela;
        }
        si (m->normales)
        {
            communia[communium++] = m->normales->pixela;
        }
        si (m->physica)
        {
            communia[communium++] = m->physica->pixela;
        }
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        constans TerrenumRupesMateria* m = &tofi[k];

        si (m->color)
        {
            communia[communium++] = m->color->pixela;
        }
        si (m->normales)
        {
            communia[communium++] = m->normales->pixela;
        }
        si (m->physica)
        {
            communia[communium++] = m->physica->pixela;
        }
    }
    copia = statua_copiare(statua, communia, communium, piscina);
    piscina_destruere(labor);
    redde copia;
}

#define TOFI_NUDUM  II

/* materia petrae valet (color et tegula adsunt) */
interior b32
_materia_adest (
    constans TerrenumRupesMateria* m)
{
    redde m->color && m->color->pixela && m->tegula > 0.0f;
}

/* materia soli praerupti: petra quae medio tesserae iacet */
interior constans TerrenumRupesMateria*
_rupes_tesserae (
    constans SoliMores* t,
                   s32  tx,
                   s32  t_z)
{
    si (   t->tofus_valet && _materia_adest(&t->tofi[TOFI_NUDUM])
        && terrenum_tofus_confinium(&t->tofus, stereometria_vector(
               ((f32)tx + 0.5f) * TERRENUM_TESSERAE_LATUS, 0.0f,
               ((f32)t_z + 0.5f) * TERRENUM_TESSERAE_LATUS)) > 0.0f)
    {
        redde &t->tofi[TOFI_NUDUM];
    }
    si (   t->petrae_valent
        && _materia_adest(&t->schistus[TERRENUM_MOLES_FRACTURA])
        && terrenum_petrae_confinium(&t->petrae, stereometria_vector(
               ((f32)tx + 0.5f) * TERRENUM_TESSERAE_LATUS, 0.0f,
               ((f32)t_z + 0.5f) * TERRENUM_TESSERAE_LATUS)) > 0.0f)
    {
        redde &t->schistus[TERRENUM_MOLES_FRACTURA];
    }
    redde t->rupes_valet ? &t->rupes : NIHIL;
}

/* color medius eius; NIHIL: solum non leniter transit */
interior constans f32*
_rupis_medius (
               constans SoliMores* t,
    constans TerrenumRupesMateria* m)
{
    si (!m || !t->petrae_valent || !t->petrae.rupes_lenes)
    {
        redde NIHIL;
    }
    redde t->medii[m == &t->rupes ? ZEPHYRUM
        : m == &t->tofi[TOFI_NUDUM] ? II : I];
}

/* OPUS SOLI (opifices.h): functio pura ingressus sui. Tessera TOTA -
 * statua soli, tabula gressus, saxa et arbores posita - in piscina
 * operis, quae in messe piscina tesserae fit. Vocat terrenum_statua,
 * terrenum, statua, statua_structor, stereometria (index
 * bibliothecarum in opifices.h). In filo operarii aut vocantis. */
interior vacuum*
_soli_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans SoliIngressus* p = (constans SoliIngressus*)ingressus;
        constans SoliMores* t = &p->mores;
                   Tessera* q = (Tessera*)piscina_allocare(piscina,
                       magnitudo(Tessera));
                          Piscina* labor;
                              b32  arboreta;
    constans TerrenumRupesMateria* rupes;

    (vacuum)contextus;
    si (!q)
    {
        redde NIHIL;
    }
    memset(q, ZEPHYRUM, magnitudo(*q));
    arboreta  = _formae_arborum(t) > ZEPHYRUM;
    q->tx     = p->tx;
    q->t_z    = p->t_z;
    labor     = piscina_generare_dynamicum("tessera: labor",
        PISCINA_LABORIS);
    si (!labor)
    {
        redde NIHIL;
    }
    rupes      = _rupes_tesserae(t, p->tx, p->t_z);
    q->statua  = terrenum_statuam_lenis_struere(&t->regio,
        (f32)p->tx * TERRENUM_TESSERAE_LATUS,
        (f32)p->t_z * TERRENUM_TESSERAE_LATUS, TERRENUM_TESSERAE_LATUS,
        1.0f, rupes, _rupis_medius(t, rupes), labor);
    q->statua       = _compactam_servare(t->rupes_valet ? &t->rupes
        : NIHIL, t->schistus, t->tofi, q->statua, labor, piscina);
    q->scandibilia  = (i8*)piscina_allocare(piscina,
        (memoriae_index)CELLAE * CELLAE);
    q->genera       = (i8*)piscina_allocare(piscina,
        (memoriae_index)CELLAE * CELLAE);
    q->altitudines  = (f32*)piscina_allocare(piscina,
        (memoriae_index)CELLAE * CELLAE * magnitudo(f32));
    q->fundi        = (f32*)piscina_allocare(piscina,
        (memoriae_index)CELLAE * CELLAE * magnitudo(f32));
    si (q->statua)
    {
        q->matrices  = (StereometriaMatrix*)piscina_allocare(
            piscina, ((memoriae_index)q->statua->nodorum + I)
                * magnitudo(StereometriaMatrix));
        q->sphaerae  = statua_sphaerae_partium(q->statua, piscina);
    }
    si (t->formarum > ZEPHYRUM)
    {
        q->saxa = (SaxumLocatum*)piscina_allocare(piscina,
            (memoriae_index)SAXA_TESSERAE * magnitudo(SaxumLocatum));
    }
    si (arboreta)
    {
        q->arbores = (SaxumLocatum*)piscina_allocare(piscina,
            (memoriae_index)ARBORES_TESSERAE * magnitudo(SaxumLocatum));
    }
    si (   !q->statua || !q->genera || !q->altitudines || !q->fundi
        || !q->scandibilia || !q->matrices || !q->sphaerae
        || (t->formarum > ZEPHYRUM && !q->saxa)
        || (arboreta && !q->arbores))
    {
        redde NIHIL;
    }
    statua_positura(q->statua, -I, 0.0f, q->matrices);
    (vacuum)statua_texere(q->statua, piscina);
    _gressum_implere(t, q);
    _opera_in_gressum(t, q, piscina);
    redde q;
}

/* sedes nec viva nec in structione, aut NIHIL */
interior Tessera*
_sedem_liberam (
    TerrenumTesserae* t)
{
    i32 k;

    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
    {
        si (!t->tesserae[k].vivit && !t->tesserae[k].struitur)
        {
            redde &t->tesserae[k];
        }
    }
    redde NIHIL;
}

/* tessera (tx, t_z) vivit aut struitur */
interior b32
_occupata (
    constans TerrenumTesserae* t,
                          s32  tx,
                          s32  t_z)
{
    i32 k;

    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
    {
        constans Tessera* q = &t->tesserae[k];

        si ((q->vivit || q->struitur) && q->tx == tx && q->t_z == t_z)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* tessera vacua (nec viva nec in structione) proxima (cx, c_z) intra
 * @radius, et intra @limes circa (lx, l_z). Redde: FALSUM si nulla */
interior b32
_proximam_vacuam (
    constans TerrenumTesserae* t,
                          s32  cx,
                          s32  c_z,
                          s32  radius,
                          s32  lx,
                          s32  l_z,
                          s32  limes,
                          s32* exitus_x,
                          s32* exitus_z)
{
    s32 optima = -I;
    s32 dx;
    s32 d_z;

    per (d_z = -radius; d_z <= radius; d_z++)
    {
        per (dx = -radius; dx <= radius; dx++)
        {
            s32 d = dx * dx + d_z * d_z;

            si (   (optima < ZEPHYRUM || d < optima)
                && _distantia(cx + dx - lx, c_z + d_z - l_z) <= limes
                && !_occupata(t, cx + dx, c_z + d_z))
            {
                optima     = d;
                *exitus_x  = cx + dx;
                *exitus_z  = c_z + d_z;
            }
        }
    }
    redde optima >= ZEPHYRUM;
}

/* exitum operis soli in sedem RECIPERE (in filo vocantis): piscina
 * operis piscina tesserae fit, tessera vivit */
interior vacuum
_solum_recipere (
    TerrenumTesserae* t,
             Tessera* q,
    constans Tessera* exitus,
             Piscina* piscina)
{
    *q                         = *exitus;
    q->piscina                 = piscina;
    q->struitur                = FALSUM;
    q->soli_opus               = ZEPHYRUM;
    q->vivit                   = VERUM;
    t->numeri.saxa_omissa      += q->saxa_omissa;
    t->numeri.arbores_omissae  += q->arbores_omissae;
    t->numeri.vivae++;
    t->numeri.structae++;
}

/* tesseram in vocatu ipso struere (sine ordine operum) */
interior b32
_struere (
    TerrenumTesserae* t,
                 s32  tx,
                 s32  t_z)
{
    SoliIngressus  ingressus;
          Tessera* q = _sedem_liberam(t);
          Tessera* exitus;
          Piscina* piscina;

    si (!q)
    {
        redde FALSUM;
    }
    piscina = piscina_generare_dynamicum("terrenum_tessera",
        PISCINA_TESSERAE);
    si (!piscina)
    {
        redde FALSUM;
    }
    _soli_ingressum(t, tx, t_z, &ingressus);
    exitus = (Tessera*)_soli_opus(&ingressus, piscina, NIHIL);
    si (!exitus)
    {
        piscina_destruere(piscina);
        redde FALSUM;
    }
    _solum_recipere(t, q, exitus, piscina);
    redde VERUM;
}

/* opus soli mittere. Redde: I missum (sedes struitur), II in vocatu
 * ipso structum (ordo recusavit), 0 nihil factum */
interior i32
_solum_mittere (
    TerrenumTesserae* t,
                 s32  tx,
                 s32  t_z)
{
      SoliIngressus  ingressus;
            Tessera* q = _sedem_liberam(t);
    OpificisTessera  opus;

    si (!q)
    {
        redde ZEPHYRUM;
    }
    _soli_ingressum(t, tx, t_z, &ingressus);
    opus = opifices_mittere(t->opifices, _soli_opus, &ingressus,
        magnitudo(ingressus), PISCINA_TESSERAE);
    si (!opus)
    {
        redde _struere(t, tx, t_z) ? II : ZEPHYRUM;
    }
    memset(q, ZEPHYRUM, magnitudo(*q));
    q->tx         = tx;
    q->t_z        = t_z;
    q->struitur   = VERUM;
    q->soli_opus  = opus;
    t->numeri.soli_pendentes++;
    redde I;
}

/* opus soli FINITUM sedis metere: @servare et exitus bonus - tessera
 * vivit; aliter exitus destruitur et sedes vacat. Redde: vivit */
interior b32
_sedem_metere (
    TerrenumTesserae* t,
             Tessera* q,
                 b32  servare)
{
     vacuum* exitus   = NIHIL;
    Piscina* piscina  = NIHIL;
        b32  messa;

    messa = opifices_metere(t->opifices, q->soli_opus, &exitus,
        &piscina);
    memset(q, ZEPHYRUM, magnitudo(*q));
    t->numeri.soli_pendentes--;
    si (messa && exitus && piscina && servare)
    {
        _solum_recipere(t, q, (constans Tessera*)exitus, piscina);
        redde VERUM;
    }
    si (piscina)
    {
        piscina_destruere(piscina);
    }
    redde FALSUM;
}

/* opera soli finita metere, proxima (tx, t_z) primum, donec @limes
 * tesserae vivunt; quae extra radium picturae (plus una) iacent
 * destruuntur nec numerantur. Redde: quot vivere coeperunt */
interior i32
_sola_metere (
    TerrenumTesserae* t,
                 s32  tx,
                 s32  t_z,
                 i32  limes)
{
    i32 receptae = ZEPHYRUM;

    dum (receptae < limes)
    {
        Tessera* optima = NIHIL;
            s32  minima = ZEPHYRUM;
            i32  k;

        per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
        {
                   Tessera* q = &t->tesserae[k];
            OpificisStatus  status;
                       s32  dx;
                       s32  d_z;

            si (!q->struitur)
            {
                perge;
            }
            status = opifices_status(t->opifices, q->soli_opus);
            si (   status == OPIFICIS_EXSPECTAT
                || status == OPIFICIS_LABORAT)
            {
                perge;
            }
            dx   = q->tx - tx;
            d_z  = q->t_z - t_z;
            si (!optima || dx * dx + d_z * d_z < minima)
            {
                optima = q;
                minima = dx * dx + d_z * d_z;
            }
        }
        si (!optima)
        {
            frange;
        }
        si (_sedem_metere(t, optima, _distantia(optima->tx - tx,
            optima->t_z - t_z) <= (s32)t->radius_picturae + I))
        {
            receptae++;
        }
    }
    redde receptae;
}

/* rupem vestitam tesserae vivae struere: reticulum (in piscina
 * laboris) in statuam vertitur, materia rupis si data est. Tessera
 * sine rupe aut defectus: moles NIHIL manet, nec iterum temptatur */
#define PISCINA_MOLIS  ((memoriae_index)II * MXXIV * MXXIV)

/* aperturae quae unam tesseram tangunt, summum: os unum per cellam
 * antrorum, et quattuor cellae in angulo conveniunt */
#define MOLIS_APERTURAE  IV

/* rupes, schisti tres, tofi tres */
#define MOLIS_MATERIAE  VII

/* quod opus molis accipit (copia: opifices.h R1; nullus index) */
nomen structura {
       TerrenumRegio regio;
                 f32 x0;
                 f32 z0;
    TerrenumApertura aperturae[MOLIS_APERTURAE];
                 i32 aperturarum;
      TerrenumPetrae petrae;
                 b32 petrae_valent;
       TerrenumTofus tofus;
                 b32 tofus_valet;
    /* superficies: rupes, schistus, tofi. Imagines ipsae (sine
     * pixelis) hic copiantur: opus abiectum adhuc currere potest cum
     * vocans suas iam solvit. Pixela numquam leguntur */
    TerrenumRupesMateria rupes;
                     b32 rupes_valet;
    TerrenumRupesMateria schistus[III];
    TerrenumRupesMateria tofi[III];
                   Imago imagines[MOLIS_MATERIAE][III];
} MolisIngressus;

/* quod opus molis reddit: in piscina operis, quam tessera servat */
nomen structura {
                Statua* statua;     /* compacta; NIHIL: moles nulla */
    StereometriaMatrix* matrices;
         StatuaSphaera* sphaerae;
        GressusPunctum* puncta;     /* altitudines ambulandae */
                   i32  punctorum;
        TerrenumLacuna* lacunae;
                   i32  lacunarum;
} MolisExitus;

/* superficies k ingressus (k < MOLIS_MATERIAE) */
interior TerrenumRupesMateria*
_molis_materia (
    MolisIngressus* p,
               i32  k)
{
    redde k == ZEPHYRUM ? &p->rupes
        : k < IV ? &p->schistus[k - I] : &p->tofi[k - IV];
}

interior vacuum
_molis_ingressum (
    constans TerrenumTesserae* t,
             constans Tessera* q,
               MolisIngressus* ingressus)
{
    i32 k;

    /* octeti inter campos quoque definiti: copia tota transit */
    memset(ingressus, ZEPHYRUM, magnitudo(*ingressus));
    ingressus->regio          = t->mores.regio;
    ingressus->petrae         = t->mores.petrae;
    ingressus->petrae_valent  = t->mores.petrae_valent;
    ingressus->tofus          = t->mores.tofus;
    ingressus->tofus_valet    = t->mores.tofus_valet;
    ingressus->rupes          = t->mores.rupes;
    ingressus->rupes_valet    = t->mores.rupes_valet;
    memcpy(ingressus->schistus, t->mores.schistus,
        magnitudo(ingressus->schistus));
    memcpy(ingressus->tofi, t->mores.tofi,
        magnitudo(ingressus->tofi));
    per (k = ZEPHYRUM; k < MOLIS_MATERIAE; k++)
    {
        constans TerrenumRupesMateria* m
            = _molis_materia(ingressus, k);

        si (m->color)
        {
            ingressus->imagines[k][ZEPHYRUM] = *m->color;
        }
        si (m->normales)
        {
            ingressus->imagines[k][I] = *m->normales;
        }
        si (m->physica)
        {
            ingressus->imagines[k][II] = *m->physica;
        }
    }
    ingressus->x0 = (f32)q->tx * TERRENUM_TESSERAE_LATUS;
    ingressus->z0 = (f32)q->t_z * TERRENUM_TESSERAE_LATUS;
    per (k = ZEPHYRUM; k < t->aperturarum
        && ingressus->aperturarum < MOLIS_APERTURAE; k++)
    {
        si (terrenum_apertura_tangit(&t->aperturae[k], ingressus->x0,
            ingressus->z0, TERRENUM_TESSERAE_LATUS))
        {
            ingressus->aperturae[ingressus->aperturarum++]
                = t->aperturae[k];
        }
    }
}

/* SCHISTUS molis in structorem: coordinatae ex axibus petrae. Imagines
 * verae (magnae) in structorem NON transeunt - ille transcribit;
 * pixelum unum locum tenet et _molem_recipere veras ponit */
#define SCHISTI_TABULAE  III

hic_manens constans f32 COLOR_SCHISTI[III][III] = {
    { 0.0f, 0.0f, 0.0f },
    { 140.0f, 146.0f, 156.0f },
    { 100.0f, 105.0f, 114.0f }
};

/* vena granitum est et superficiem eius induit */
interior i8
_genus (
    constans TerrenumMolesReticulum* moles,
                                i32  k)
{
    redde !moles->genera || moles->genera[k] == TERRENUM_MOLES_VENA
        ? (i8)TERRENUM_MOLES_GRANITUM : moles->genera[k];
}

interior s32
_schisti_materia (
                   StatuaStructor* structor,
    constans TerrenumRupesMateria* m,
                     constans f32* color)
{
    hic_manens i8 pixelum[IV] = { CXXVII, CXXVII, CCLV, CCLV };
            Imago imago;
              s32 materia;

    si (!_materia_adest(m) || !m->normales || !m->physica)
    {
        redde statua_structor_materia(structor, color[ZEPHYRUM],
            color[I], color[II], FALSUM);
    }
    imago = *m->color;
    imago.pixela = pixelum;
    imago.latitudo = I;
    imago.altitudo = I;
    materia = statua_structor_materia_texturae(structor, &imago);
    si (   materia >= ZEPHYRUM
        && (!statua_structor_tabulam_normalium(structor, materia,
                &imago, 1.0f)
            || !statua_structor_tabulam_physicam(structor, materia,
                &imago, 1.0f)))
    {
        redde -I;
    }
    redde materia;
}

/* sRGB et nitor, per TERRENUM_UMOR_*. Madoris color petram
 * multiplicat */
hic_manens constans f32 COLOR_UMORIS[TERRENUM_UMOR_GENERA][IV] = {
    { 88.0f, 122.0f, 48.0f, 0.0f },
    { 62.0f, 96.0f, 40.0f, 0.0f },
    { 128.0f, 134.0f, 140.0f, 0.75f },
    { 118.0f, 124.0f, 130.0f, 0.75f },
    { 118.0f, 146.0f, 160.0f, 0.90f },
    { 104.0f, 146.0f, 66.0f, 0.10f },
    { 62.0f, 108.0f, 54.0f, 0.10f },
    { 46.0f, 84.0f, 46.0f, 0.10f },
    { 94.0f, 110.0f, 118.0f, 0.70f },
    { 94.0f, 110.0f, 118.0f, 0.70f },
    { 84.0f, 79.0f, 68.0f, 0.45f },
    { 112.0f, 132.0f, 142.0f, 0.95f },
    { 0.0f, 0.0f, 0.0f, 0.25f }
};

/* AQUA OBSCURA caelum reddit etiam desuper visa: plus quam vitrum
 * (f0 ex colore), corpus eius obscurum manet */
#define AQUAE_SPECULUM  0.85f

/* MUSCUS et AQUA (terrenum_umor.h) in statuam rupis. Mador materiam
 * petrae suae iterat, obscuram et politam: nullae imagines novae.
 * Gressus eis caret. @petrae: materiae schisti per TERRENUM_MOLES_* */
interior vacuum
_umorem_vestire (
    constans MolisIngressus* p,
             StatuaStructor* structor,
               constans s32* petrae,
      constans TerrenumUmor* umor)
{
    s32 materiae[TERRENUM_UMOR_GENERA];
    i32 k;

    per (k = ZEPHYRUM; k < TERRENUM_UMOR_GENERA; k++)
    {
        materiae[k] = -I;
    }
    per (k = ZEPHYRUM; k < umor->triangula; k++)
    {
                                 i8  genus  = umor->genera[k];
        constans StereometriaVector* a      = umor->anguli + k * III;
                 StereometriaVector  n = stereometria_crux(
                     stereometria_subtrahere(a[I], a[ZEPHYRUM]),
                     stereometria_subtrahere(a[II], a[ZEPHYRUM]));
                                b32 madet = genus
                                    == TERRENUM_UMOR_MADOR_LAMINAE
                                    || genus
                                    == TERRENUM_UMOR_MADOR_FRACTURAE;
                                 i8 petra = genus
                                     == TERRENUM_UMOR_MADOR_LAMINAE
                                     ? TERRENUM_MOLES_LAMINA
                                     : TERRENUM_MOLES_FRACTURA;
                                f32 coordinatae[VI];
                                i32 j;

        si (materiae[genus] < ZEPHYRUM)
        {
            constans f32* c = COLOR_UMORIS[genus];
            constans f32* d = genus == TERRENUM_UMOR_MADIDUM
                ? umor->madidum : c;

            materiae[genus] = madet
                ? statua_structor_materia_similis(structor,
                    petrae[petra], c[ZEPHYRUM], c[I], c[II])
                : statua_structor_materia(structor, d[ZEPHYRUM], d[I],
                    d[II], FALSUM);
            si (materiae[genus] < ZEPHYRUM)
            {
                perge;
            }
            (vacuum)statua_structor_materiam_polire(structor,
                materiae[genus], c[III],
                genus == TERRENUM_UMOR_AQUA_OBSCURA ? AQUAE_SPECULUM
                    : 0.0f);
        }
        si (madet)
        {
            f32 tegula = p->schistus[petra].tegula;

            terrenum_petrae_coordinatas(&p->petrae,
                (i8)(petra == TERRENUM_MOLES_LAMINA
                    ? TERRENUM_PETRAE_LAMINA
                    : TERRENUM_PETRAE_FRACTURA), a, coordinatae);
            per (j = ZEPHYRUM; j < VI; j++)
            {
                coordinatae[j] /= tegula > 0.0f ? tegula : 1.0f;
            }
        }
        statua_structor_triangulum(structor, materiae[genus],
            a[ZEPHYRUM], a[I], a[II],
            stereometria_subtrahere(a[ZEPHYRUM], n),
            madet ? coordinatae : NIHIL);
    }
}

/* TOFUS molis in structorem. Imagines ALIENAE manent (nulla copia):
 * vocentur ultimae, ut _molem_recipere imagines priorum suis locis
 * inveniat */
#define TOFI_MIXTIO     5.3f
#define TOFI_TEMPESTAS  1.0f

interior b32
_tofi_materias (
                   StatuaStructor* structor,
    constans TerrenumRupesMateria* tofi,
                              i32  color,
                              s32  materiae[TERRENUM_TOFUS_GENERA])
{
    /* aureus, deinde lacteus */
    hic_manens constans f32 COLORES[II][TERRENUM_TOFUS_GENERA][III] = {
        {
            { 226.0f, 170.0f, 104.0f }, { 248.0f, 206.0f, 142.0f },
            { 252.0f, 194.0f, 122.0f }, { 236.0f, 206.0f, 152.0f }
        },
        {
            { 234.0f, 196.0f, 160.0f }, { 246.0f, 216.0f, 176.0f },
            { 242.0f, 204.0f, 168.0f }, { 232.0f, 210.0f, 174.0f }
        }
    };
    constans f32 (*colores)[III] = COLORES[color == TOFUS_COLOR_LACTEUS
        ? I : ZEPHYRUM];
    s32 facies[II];
    i32 k;

    statua_structor_texturas_alienas(structor, VERUM);
    per (k = ZEPHYRUM; k < II; k++)
    {
        constans TerrenumRupesMateria* m = &tofi[k];

        si (!_materia_adest(m) || !m->normales || !m->physica)
        {
            facies[k] = statua_structor_materia(structor, 255.0f,
                255.0f, 255.0f, FALSUM);
            perge;
        }
        facies[k] = statua_structor_materia_texturae(structor,
            m->color);
        si (   facies[k] < ZEPHYRUM
            || !statua_structor_tabulam_normalium(structor, facies[k],
                m->normales, 1.0f)
            || !statua_structor_tabulam_physicam(structor, facies[k],
                m->physica, 1.0f)
            || !statua_structor_materiam_proicere(structor, facies[k],
                m->tegula)
            || !statua_structor_materiam_miscere(structor, facies[k],
                TOFI_MIXTIO)
            || !statua_structor_materiae_tempestatem(structor,
                facies[k], TOFI_TEMPESTAS))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < TERRENUM_TOFUS_GENERA; k++)
    {
        materiae[k] = statua_structor_materia_similis(structor,
            facies[k == TERRENUM_TOFUS_DURUS ? ZEPHYRUM : I],
            colores[k][ZEPHYRUM], colores[k][I], colores[k][II]);
        si (materiae[k] < ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* reticulum molis VESTIRE (in opere): statua in @labore, materia
 * rupis si data est. NIHIL: moles nulla */
interior Statua*
_molem_vestire (
            constans MolisIngressus* p,
    constans TerrenumMolesReticulum* moles,
              constans TerrenumUmor* umor,
                            Piscina* labor)
{
    StatuaStructor* structor;
            Statua* statua = NIHIL;
               s32  materia;
               s32  petrae[III];
               b32  habet[III];
               s32  tofi[TERRENUM_TOFUS_GENERA];
               b32  tofus     = FALSUM;
               i32  texturae  = ZEPHYRUM;
               i32  k;

    si (moles->triangula < I)
    {
        redde NIHIL;
    }
    structor = statua_structor_creare(labor);
    /* imagines numquam transcribuntur: pixela vocantis sunt */
    statua_structor_texturas_alienas(structor, VERUM);
    si (   p->rupes_valet && p->rupes.color
        && p->rupes.color->pixela
        && p->rupes.tegula > 0.0f)
    {
        materia = statua_structor_materia_texturae(structor,
            p->rupes.color);
        si (materia >= ZEPHYRUM)
        {
            si (   p->rupes.normales
                && p->rupes.normales->pixela)
            {
                (vacuum)statua_structor_tabulam_normalium(structor,
                    materia, p->rupes.normales, 1.0f);
            }
            si (   p->rupes.physica
                && p->rupes.physica->pixela)
            {
                (vacuum)statua_structor_tabulam_physicam(structor,
                    materia, p->rupes.physica, 1.0f);
            }
            (vacuum)statua_structor_materiam_proicere(structor,
                materia, p->rupes.tegula);
            si (p->rupes.mixtio > 1.0f)
            {
                (vacuum)statua_structor_materiam_miscere(structor,
                    materia, p->rupes.mixtio);
            }
        }
    }
    alioquin
    {
        materia = statua_structor_materia(structor, 128.0f, 124.0f,
            118.0f, FALSUM);
    }
    memset(habet, ZEPHYRUM, magnitudo(habet));
    per (k = ZEPHYRUM; moles->genera && k < moles->triangula; k++)
    {
        i8 genus = _genus(moles, k);

        si (genus >= TERRENUM_MOLES_TOFUS)
        {
            tofus = VERUM;
            perge;
        }
        habet[genus == TERRENUM_MOLES_CASUS ? TERRENUM_MOLES_FRACTURA
            : genus] = VERUM;
    }
    petrae[ZEPHYRUM] = materia;
    per (k = TERRENUM_MOLES_LAMINA; k <= TERRENUM_MOLES_FRACTURA; k++)
    {
        petrae[k] = habet[k] && structor ? _schisti_materia(structor,
            &p->schistus[k], COLOR_SCHISTI[k]) : materia;
        si (petrae[k] < ZEPHYRUM)
        {
            petrae[k]  = materia;
            habet[k]   = FALSUM;
        }
    }
    si (tofus && structor)
    {
        tofus = _tofi_materias(structor, p->tofi,
            p->tofus.color, tofi);
    }
    si (structor && materia >= ZEPHYRUM)
    {
        per (k = ZEPHYRUM; k < moles->triangula; k++)
        {
                                    f32 coordinatae[VI];
                                     i8 genus = _genus(moles, k);
                                     i8 vestis = genus
                                         == TERRENUM_MOLES_CASUS
                                         ? TERRENUM_MOLES_FRACTURA
                                         : genus;
            constans StereometriaVector* a = moles->anguli + k * III;
                     StereometriaVector  n = stereometria_crux(
                         stereometria_subtrahere(a[I], a[ZEPHYRUM]),
                         stereometria_subtrahere(a[II], a[ZEPHYRUM]));

            si (genus >= TERRENUM_MOLES_TOFUS)
            {
                statua_structor_triangulum(structor, tofus
                    ? tofi[genus - TERRENUM_MOLES_TOFUS] : materia,
                    a[ZEPHYRUM], a[I], a[II],
                    stereometria_subtrahere(a[ZEPHYRUM], n),
                    moles->pondera ? moles->pondera + k * VI : NIHIL);
                perge;
            }
            si (genus != TERRENUM_MOLES_GRANITUM)
            {
                f32 tegula = p->schistus[vestis].tegula;
                i32 j;

                terrenum_petrae_coordinatas(&p->petrae,
                    (i8)(genus == TERRENUM_MOLES_LAMINA
                        ? TERRENUM_PETRAE_LAMINA
                        : genus == TERRENUM_MOLES_CASUS
                            ? TERRENUM_PETRAE_DELAPSA
                            : TERRENUM_PETRAE_FRACTURA), a,
                            coordinatae);
                per (j = ZEPHYRUM; j < VI; j++)
                {
                    coordinatae[j] /= tegula > 0.0f ? tegula : 1.0f;
                }
            }
            statua_structor_triangulum(structor, petrae[vestis],
                a[ZEPHYRUM], a[I], a[II],
                stereometria_subtrahere(a[ZEPHYRUM], n),
                genus == TERRENUM_MOLES_GRANITUM ? NIHIL
                    : coordinatae);
        }
        _umorem_vestire(p, structor, petrae, umor);
        statua = statua_structor_finire(structor);
    }
    si (   statua && p->rupes_valet && p->rupes.color
        && p->rupes.color->pixela && p->rupes.tegula > 0.0f)
    {
        texturae = statua->texturarum;
    }
    si (statua && texturae > ZEPHYRUM)
    {
        /* texturae COMMUNES: structor imagines transcripsit, sed
         * pictor texturam per pixela agnoscit - omnes moles easdem
         * tres imagines rupis monstrant, ergo tres texturae in
         * machina, non tres per tesseram */
        i32 j = ZEPHYRUM;

        statua->texturae[j++] = *p->rupes.color;
        si (   j < texturae && p->rupes.normales
            && p->rupes.normales->pixela)
        {
            statua->texturae[j++] = *p->rupes.normales;
        }
        si (   j < texturae && p->rupes.physica
            && p->rupes.physica->pixela)
        {
            statua->texturae[j++] = *p->rupes.physica;
        }
        per (k = TERRENUM_MOLES_LAMINA;
            k <= TERRENUM_MOLES_FRACTURA; k++)
        {
            constans TerrenumRupesMateria* m = &p->schistus[k];

            si (   !habet[k] || !_materia_adest(m) || !m->normales
                || !m->physica || j + SCHISTI_TABULAE > texturae)
            {
                perge;
            }
            statua->texturae[j++] = *m->color;
            statua->texturae[j++] = *m->normales;
            statua->texturae[j++] = *m->physica;
        }
    }
    redde statua;
}

/* quae cellae ambulantur: in @puncta exitus */
interior vacuum
_molis_puncta (
                     MolisIngressus* p,
    constans TerrenumMolesReticulum* moles,
                        MolisExitus* exitus,
                            Piscina* labor,
                            Piscina* piscina)
{
     GressusPuncta g;
    memoriae_index cellae = (memoriae_index)CELLAE * CELLAE;
               i32 gradus;

    memset(&g, ZEPHYRUM, magnitudo(g));
    g.culmina = (f32*)piscina_allocare(labor,
        cellae * magnitudo(f32));
    si (!g.culmina)
    {
        redde;
    }
    /* numerantur, deinde scribuntur */
    per (gradus = ZEPHYRUM; gradus < II; gradus++)
    {
        memoriae_index c;
                   i32 k;

        per (c = ZEPHYRUM; c < cellae; c++)
        {
            g.culmina[c] = -1.0e30f;
        }
        g.numerus = ZEPHYRUM;
        per (k = ZEPHYRUM; k < moles->triangula; k++)
        {
            _triangulum_proicere(p->x0, p->z0, NIHIL, &g,
                moles->anguli + k * III, FALSUM);
        }
        si (g.numerus == ZEPHYRUM)
        {
            redde;
        }
        si (gradus == ZEPHYRUM)
        {
            g.puncta = (GressusPunctum*)piscina_allocare(piscina,
                (memoriae_index)g.numerus * magnitudo(GressusPunctum));
            si (!g.puncta)
            {
                redde;
            }
        }
    }
    exitus->puncta     = g.puncta;
    exitus->punctorum  = g.numerus;
}

/* OPUS MOLIS (opifices.h): functio pura ingressus sui. Reticulum et
 * statua in piscina laboris fiunt, quae hic perit; statua compacta et
 * puncta gressus in piscina operis manent, quam tessera accipit.
 * Rupes nulla: statua NIHIL. Vocat solum bibliothecas indicis in
 * opifices.h. In filo operarii aut vocantis. */
interior vacuum*
_molis_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
               MolisExitus* exitus = (MolisExitus*)piscina_allocare(
                   piscina, magnitudo(MolisExitus));
                    Piscina* labor;
             MolisIngressus* p;
         TerrenumMolesForma  forma = terrenum_moles_forma_ordinaria();
     TerrenumMolesReticulum  moles;
               TerrenumUmor  umor;
                     Statua* statua;
                        i32  k;

    (vacuum)contextus;
    si (!exitus)
    {
        redde NIHIL;
    }
    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    memset(&umor, ZEPHYRUM, magnitudo(umor));
    labor = piscina_generare_dynamicum("moles: labor", PISCINA_MOLIS);
    si (!labor)
    {
        redde exitus;
    }
    p = (MolisIngressus*)piscina_allocare(labor,
        magnitudo(MolisIngressus));
    si (!p)
    {
        piscina_destruere(labor);
        redde exitus;
    }
    memcpy(p, ingressus, magnitudo(*p));
    per (k = ZEPHYRUM; k < MOLIS_MATERIAE; k++)
    {
        TerrenumRupesMateria* m = _molis_materia(p, k);

        m->color     = m->color ? &p->imagines[k][ZEPHYRUM] : NIHIL;
        m->normales  = m->normales ? &p->imagines[k][I] : NIHIL;
        m->physica   = m->physica ? &p->imagines[k][II] : NIHIL;
    }
    forma.aperturae    = p->aperturae;
    forma.aperturarum  = p->aperturarum;
    forma.petrae       = p->petrae_valent ? &p->petrae : NIHIL;
    forma.tofus        = p->tofus_valet ? &p->tofus : NIHIL;
    si (!terrenum_molem_struere(&p->regio, p->x0, p->z0,
        TERRENUM_TESSERAE_LATUS, &forma, labor, &moles))
    {
        piscina_destruere(labor);
        redde exitus;
    }
    /* umor deficiens rupem non tollit: rupes sicca manet */
    si (forma.petrae)
    {
        (vacuum)terrenum_umorem_struere(&p->regio, forma.petrae,
            &moles, labor, &umor);
    }
    si (forma.tofus)
    {
        (vacuum)terrenum_hederam_struere(&p->regio, &moles,
            forma.aperturae, forma.aperturarum, forma.tofus->semen,
            labor, &umor);
    }
    statua = _molem_vestire(p, &moles, &umor, labor);
    si (statua)
    {
        _molis_puncta(p, &moles, exitus, labor, piscina);
    }
    si (umor.locorum > ZEPHYRUM)
    {
        exitus->lacunae = (TerrenumLacuna*)piscina_allocare(piscina,
            (memoriae_index)umor.locorum * magnitudo(TerrenumLacuna));
        si (exitus->lacunae)
        {
            memcpy(exitus->lacunae, umor.loca,
                (memoriae_index)umor.locorum
                    * magnitudo(TerrenumLacuna));
            exitus->lacunarum = umor.locorum;
        }
    }
    /* labor hic perit */
    statua = _compactam_servare(p->rupes_valet ? &p->rupes : NIHIL,
        p->schistus, p->tofi, statua, labor, piscina);
    si (!statua)
    {
        redde exitus;
    }
    exitus->matrices = (StereometriaMatrix*)piscina_allocare(piscina,
        ((memoriae_index)statua->nodorum + I)
            * magnitudo(StereometriaMatrix));
    exitus->sphaerae = statua_sphaerae_partium(statua, piscina);
    si (exitus->matrices && exitus->sphaerae)
    {
        statua_positura(statua, -I, 0.0f, exitus->matrices);
        (vacuum)statua_texere(statua, piscina);
        exitus->statua = statua;
    }
    redde exitus;
}

/* tangitne lacuna tesseram? */
interior b32
_lacuna_tangit (
    constans TerrenumLacuna* l,
           constans Tessera* q)
{
    f32 r   = terrenum_lacunae_radius(l);
    f32 x0  = (f32)q->tx * TERRENUM_TESSERAE_LATUS;
    f32 z0  = (f32)q->t_z * TERRENUM_TESSERAE_LATUS;

    redde l->x + r > x0 && l->x - r < x0 + TERRENUM_TESSERAE_LATUS
        && l->z + r > z0 && l->z - r < z0 + TERRENUM_TESSERAE_LATUS;
}

/* gramen iam structum (aut in opere) lacunas novas nescit. Ubi nihil
 * crevit, nec cum lacuna crescet */
interior vacuum
_gramen_renovare (
    TerrenumTesserae* t,
    constans Tessera* fons)
{
    i32 k;
    i32 l;

    per (k = ZEPHYRUM; fons->lacunarum > ZEPHYRUM
        && k < TERRENUM_TESSERAE_MAXIMAE; k++)
    {
        Tessera* q = &t->tesserae[k];

        per (l = ZEPHYRUM; q->vivit && (q->gramen || q->gramen_opus)
            && l < fons->lacunarum; l++)
        {
            si (_lacuna_tangit(&fons->lacunae[l], q))
            {
                q->gramen_renovandum = VERUM;
            }
        }
    }
}

/* exitum operis RECIPERE (in filo vocantis): piscina eius tesserae
 * fit; cellae gressus tolluntur. Moles nulla: piscina perit */
interior vacuum
_molem_recipere (
        TerrenumTesserae* t,
                 Tessera* q,
    constans MolisExitus* exitus,
                 Piscina* piscina)
{
    i32 k;

    si (!exitus || !exitus->statua)
    {
        si (piscina)
        {
            piscina_destruere(piscina);
        }
        redde;
    }
    per (k = ZEPHYRUM; k < exitus->punctorum; k++)
    {
        _cellam_tollere(q, exitus->puncta[k].cella,
            exitus->puncta[k].altitudo);
    }
    t->fenestra_vetus  = VERUM;
    q->moles_piscina   = piscina;
    q->moles_matrices  = exitus->matrices;
    q->moles_sphaerae  = exitus->sphaerae;
    q->moles           = exitus->statua;
    q->lacunae         = exitus->lacunae;
    q->lacunarum       = exitus->lacunarum;
    t->numeri.vestitae++;
    _gramen_renovare(t, q);
}

#define PISCINA_LABORIS_GRAMINIS  ((memoriae_index)MXXIV * MXXIV)
#define PISCINA_GRAMINIS          ((memoriae_index)IV * MXXIV)

/* quod opus graminis accipit (copia: opifices.h R1). @solum: imago
 * soli in piscina TESSERAE - tessera non dimittitur dum opus pendet
 * (_gramen_dimittere exspectat) */
nomen structura {
     TerrenumRegio  regio;
               f32  x0;
               f32  z0;
       GramenMores  mores;
    constans Imago* solum;
    TerrenumLacuna  lacunae[LACUNAE_TESSERAE];
               i32  lacunarum;
} GraminisIngressus;

/* GramenPars: lacunae ingressus */
interior f32
_graminis_pars (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans GraminisIngressus* p
        = (constans GraminisIngressus*)datum;
                           f32 pars = 1.0f;
                           i32 k;

    per (k = ZEPHYRUM; k < p->lacunarum && pars > 0.0f; k++)
    {
        pars *= terrenum_lacunae_gramen(&p->lacunae[k], x, z);
    }
    redde pars;
}

/* quod opus graminis reddit; gramen NIHIL: nullum crescit */
nomen structura {
                Statua* gramen;
    StereometriaMatrix* matrices;
         StatuaSphaera* sphaerae;
                   i32  triangula;
} GraminisExitus;

/* OPUS GRAMINIS (opifices.h): functio pura ingressus sui; statua in
 * piscina operis, quae in messe piscina graminis tesserae fit. Vocat
 * gramen, terrenum, statua, statua_structor, stereometria. */
interior vacuum*
_graminis_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans GraminisIngressus* p
        = (constans GraminisIngressus*)ingressus;
       GraminisExitus* exitus = (GraminisExitus*)piscina_allocare(
           piscina, magnitudo(GraminisExitus));
         GramenNumeri  numeri;
          GramenMores  mores = p->mores;
              Piscina* labor;
          constans i8* pixela = p->solum->pixela;

    (vacuum)contextus;
    si (!exitus)
    {
        redde NIHIL;
    }
    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    labor = piscina_generare_dynamicum("gramen: labor",
        PISCINA_LABORIS_GRAMINIS);
    si (!labor)
    {
        redde NIHIL;
    }
    si (p->lacunarum > ZEPHYRUM)
    {
        mores.pars          = _graminis_pars;
        mores.partis_datum  = p;
    }
    exitus->gramen = gramen_tesseram_struere(&p->regio, p->x0, p->z0,
        TERRENUM_TESSERAE_LATUS, 1.0f, &mores, p->solum, labor,
        &numeri);
    /* textura soli tesserae est, et pictor eam per pixela agnoscit */
    exitus->gramen = statua_copiare(exitus->gramen, &pixela, I,
        piscina);
    piscina_destruere(labor);
    si (!exitus->gramen)
    {
        redde exitus;
    }
    exitus->matrices = (StereometriaMatrix*)piscina_allocare(piscina,
        ((memoriae_index)exitus->gramen->nodorum + I)
            * magnitudo(StereometriaMatrix));
    exitus->sphaerae = statua_sphaerae_partium(exitus->gramen,
        piscina);
    si (!exitus->matrices || !exitus->sphaerae)
    {
        redde NIHIL;
    }
    statua_positura(exitus->gramen, -I, 0.0f, exitus->matrices);
    (vacuum)statua_texere(exitus->gramen, piscina);
    exitus->triangula = numeri.triangula;
    redde exitus;
}

interior vacuum
_graminis_ingressum (
    constans TerrenumTesserae* t,
             constans Tessera* q,
            GraminisIngressus* ingressus)
{
    i32 k;
    i32 l;

    memset(ingressus, ZEPHYRUM, magnitudo(*ingressus));
    ingressus->regio  = t->mores.regio;
    ingressus->x0     = (f32)q->tx * TERRENUM_TESSERAE_LATUS;
    ingressus->z0     = (f32)q->t_z * TERRENUM_TESSERAE_LATUS;
    ingressus->mores  = t->gramen_mores;
    ingressus->solum  = &q->statua->texturae[ZEPHYRUM];
    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
    {
        constans Tessera* v = &t->tesserae[k];

        per (l = ZEPHYRUM; v->vivit && l < v->lacunarum
            && ingressus->lacunarum < LACUNAE_TESSERAE; l++)
        {
            si (_lacuna_tangit(&v->lacunae[l], q))
            {
                ingressus->lacunae[ingressus->lacunarum++]
                    = v->lacunae[l];
            }
        }
    }
}

/* exitum operis graminis RECIPERE (in filo vocantis); nullum gramen
 * aut defectus: piscina destruitur */
interior vacuum
_gramen_recipere (
           TerrenumTesserae* t,
                    Tessera* q,
    constans GraminisExitus* exitus,
                    Piscina* piscina)
{
    b32 iterum = q->gramen_renovandum;

    /* gramen renovatum: vetus nunc demum cedit */
    si (q->gramen)
    {
        _gramen_dimittere(t, q);
        q->gramen_tentatum    = VERUM;
        q->gramen_renovandum  = iterum;
    }
    si (!exitus || !exitus->gramen)
    {
        si (piscina)
        {
            piscina_destruere(piscina);
        }
        redde;
    }
    q->gramen_piscina    = piscina;
    q->gramen            = exitus->gramen;
    q->gramen_matrices   = exitus->matrices;
    q->gramen_sphaerae   = exitus->sphaerae;
    q->gramen_triangula  = exitus->triangula;
    t->numeri.herbosae++;
    t->numeri.graminis_triangula += exitus->triangula;
}

/* gramen tesserae in vocatu ipso struere; nullum crescit: tentatum
 * manet */
interior vacuum
_gramen_struere (
    TerrenumTesserae* t,
             Tessera* q)
{
    GraminisIngressus  ingressus;
              Piscina* piscina;

    q->gramen_tentatum = VERUM;
    si (!q->statua || q->statua->texturarum < I)
    {
        q->gramen_renovandum = FALSUM;
        redde;
    }
    si (q->gramen_renovandum)
    {
        q->gramen_renovandum = FALSUM;
        t->numeri.graminis_renovata++;
    }
    piscina = piscina_generare_dynamicum("terrenum_tessera_gramen",
        PISCINA_GRAMINIS);
    si (!piscina)
    {
        redde;
    }
    _graminis_ingressum(t, q, &ingressus);
    _gramen_recipere(t, q, (constans GraminisExitus*)_graminis_opus(
        &ingressus, piscina, NIHIL), piscina);
}

/* opus graminis mittere; ordo recusat: in vocatu ipso */
interior vacuum
_gramen_mittere (
    TerrenumTesserae* t,
             Tessera* q)
{
    GraminisIngressus ingressus;

    si (!q->statua || q->statua->texturarum < I)
    {
        q->gramen_tentatum    = VERUM;
        q->gramen_renovandum  = FALSUM;
        redde;
    }
    _graminis_ingressum(t, q, &ingressus);
    si (q->gramen_renovandum)
    {
        q->gramen_renovandum = FALSUM;
        t->numeri.graminis_renovata++;
    }
    q->gramen_opus = opifices_mittere(t->opifices, _graminis_opus,
        &ingressus, magnitudo(ingressus), PISCINA_GRAMINIS);
    si (!q->gramen_opus)
    {
        _gramen_struere(t, q);
        redde;
    }
    q->gramen_tentatum = VERUM;
    t->numeri.graminis_pendentes++;
}

/* opus graminis FINITUM tesserae metere */
interior vacuum
_gramen_metere (
    TerrenumTesserae* t,
             Tessera* q)
{
     vacuum* exitus   = NIHIL;
    Piscina* piscina  = NIHIL;
        b32  messum   = opifices_metere(t->opifices, q->gramen_opus,
            &exitus, &piscina);

    q->gramen_opus = ZEPHYRUM;
    si (messum)
    {
        _gramen_recipere(t, q, (constans GraminisExitus*)exitus,
            piscina);
    }
    t->numeri.graminis_pendentes--;
}

/* moles tesserarum vicinarum vivarum omnes receptae: lacuna nova non
 * iam advenit. Gramen renovandum id exspectat, ut duae lacunae idem
 * gramen non bis renovent */
interior b32
_vicinae_paratae (
    constans TerrenumTesserae* t,
             constans Tessera* q)
{
    i32 k;

    per (k = ZEPHYRUM; t->vestita && k < TERRENUM_TESSERAE_MAXIMAE;
        k++)
    {
        constans Tessera* v = &t->tesserae[k];

        si (   v->vivit && (!v->moles_tentata || v->moles_opus)
            && _distantia(v->tx - q->tx, v->t_z - q->t_z) <= I)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* tessera viva intra radium graminis cuius gramen nondum temptatum
 * est aut renovandum, proxima mediae; aut NIHIL */
interior Tessera*
_gramen_eligere (
    TerrenumTesserae* t,
                 s32  tx,
                 s32  t_z)
{
    Tessera* optima   = NIHIL;
        s32  proxima  = ZEPHYRUM;
        i32  k;

    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
    {
        Tessera* q = &t->tesserae[k];
            s32  d;

        si (   !q->vivit || q->gramen_opus
            || (q->gramen_tentatum && (!q->gramen_renovandum
                || !_vicinae_paratae(t, q))))
        {
            perge;
        }
        d = _distantia(q->tx - tx, q->t_z - t_z);
        si (d <= t->gramen_radius && (!optima || d < proxima))
        {
            optima   = q;
            proxima  = d;
        }
    }
    redde optima;
}

/* gramen: remota dimittere; deinde sine ordine operum UNUM struere
 * (proximum mediae), cum ordine opera mittere (tot simul quot
 * operarii) et UNUM finitum metere */
interior vacuum
_gramen_curare (
    TerrenumTesserae* t,
                 s32  tx,
                 s32  t_z)
{
    Tessera* optima;
        i32  k;

    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
    {
        Tessera* q = &t->tesserae[k];

        /* opus pendens: dimissio differtur (ne quadrum exspectet) */
        si (   q->vivit && !q->gramen_opus
            && _distantia(q->tx - tx, q->t_z - t_z)
                > t->gramen_radius + I)
        {
            _gramen_dimittere(t, q);
        }
    }
    si (!t->opifices)
    {
        optima = _gramen_eligere(t, tx, t_z);
        si (optima)
        {
            _gramen_struere(t, optima);
        }
        redde;
    }
    dum (t->numeri.graminis_pendentes < t->operum_limes)
    {
        optima = _gramen_eligere(t, tx, t_z);
        si (!optima)
        {
            frange;
        }
        _gramen_mittere(t, optima);
    }
    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
    {
               Tessera* q = &t->tesserae[k];
        OpificisStatus  status;

        si (!q->vivit || !q->gramen_opus)
        {
            perge;
        }
        status = opifices_status(t->opifices, q->gramen_opus);
        si (status != OPIFICIS_EXSPECTAT && status != OPIFICIS_LABORAT)
        {
            _gramen_metere(t, q);
            frange;
        }
    }
}

/* OPERA SOLI ET GRAMINIS PENDENTIA EXSPECTARE et recipere (dormit
 * donec finita sint). Ante quamque mutationem eorum quae opera
 * legunt, et ante destructionem. */
interior vacuum
_opera_exspectare (
    TerrenumTesserae* t)
{
    i32 k;

    si (!t->opifices)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
    {
        Tessera* q = &t->tesserae[k];

        si (q->struitur)
        {
            (vacuum)opifices_exspectare(t->opifices, q->soli_opus,
                ZEPHYRUM);
            (vacuum)_sedem_metere(t, q, VERUM);
        }
        alioquin si (q->vivit && q->gramen_opus)
        {
            (vacuum)opifices_exspectare(t->opifices, q->gramen_opus,
                ZEPHYRUM);
            _gramen_metere(t, q);
        }
    }
}

/* molem in vocatu ipso struere (sine ordine operum) */
interior vacuum
_molem_struere (
    TerrenumTesserae* t,
             Tessera* q)
{
    MolisIngressus  ingressus;
           Piscina* piscina;

    q->moles_tentata = VERUM;
    piscina = piscina_generare_dynamicum("terrenum_tessera_moles",
        PISCINA_TESSERAE);
    si (!piscina)
    {
        redde;
    }
    _molis_ingressum(t, q, &ingressus);
    _molem_recipere(t, q, (constans MolisExitus*)
        _molis_opus(&ingressus, piscina, NIHIL), piscina);
}

/* opus molis mittere; ordo recusat: in vocatu ipso */
interior vacuum
_molem_mittere (
    TerrenumTesserae* t,
             Tessera* q)
{
    MolisIngressus ingressus;

    _molis_ingressum(t, q, &ingressus);
    q->moles_opus = opifices_mittere(t->opifices, _molis_opus,
        &ingressus, magnitudo(ingressus), PISCINA_TESSERAE);
    si (!q->moles_opus)
    {
        _molem_struere(t, q);
        redde;
    }
    q->moles_tentata = VERUM;
    t->numeri.pendentes++;
}

/* opera molium finita metere, summum @limes. Redde: numerus */
interior i32
_moles_metere (
    TerrenumTesserae* t,
                 i32  limes)
{
    i32 messa = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE && messa < limes;
        k++)
    {
               Tessera* q = &t->tesserae[k];
        OpificisStatus  status;
                vacuum* exitus   = NIHIL;
               Piscina* piscina  = NIHIL;

        si (!q->vivit || !q->moles_opus)
        {
            perge;
        }
        status = opifices_status(t->opifices, q->moles_opus);
        si (status == OPIFICIS_EXSPECTAT || status == OPIFICIS_LABORAT)
        {
            perge;
        }
        si (opifices_metere(t->opifices, q->moles_opus, &exitus,
            &piscina))
        {
            _molem_recipere(t, q, (constans MolisExitus*)exitus,
                piscina);
            messa++;
        }
        q->moles_opus = ZEPHYRUM;
        t->numeri.pendentes--;
    }
    redde messa;
}

/* tessera viva cuius moles proxima struenda est, aut NIHIL: tesserae
 * fenestrae gressus primum (distantia a persona), deinde ceterae a
 * medio picturae - hae solum si @ceterae */
interior Tessera*
_molem_eligere (
    TerrenumTesserae* t,
                 s32  tx,
                 s32  t_z,
                 s32  g_x,
                 s32  g_z,
                 b32  ceterae)
{
    Tessera* optima = NIHIL;
        s32  minima = ZEPHYRUM;
        i32  k;

    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
    {
        Tessera* q    = &t->tesserae[k];
            s32  dx   = q->tx - tx;
            s32  d_z  = q->t_z - t_z;
            s32  d;

        si (!q->vivit || q->moles_tentata)
        {
            perge;
        }
        d = dx * dx + d_z * d_z + M;
        si (_distantia(q->tx - g_x, q->t_z - g_z)
            <= (s32)t->radius_gressus)
        {
            dx   = q->tx - g_x;
            d_z  = q->t_z - g_z;
            d    = dx * dx + d_z * d_z;
        }
        si (d >= M && !ceterae)
        {
            perge;
        }
        si (!optima || d < minima)
        {
            optima = q;
            minima = d;
        }
    }
    redde optima;
}

/* fenestram gressus circa (tx, t_z) scribere si omnes tesserae eius
 * vivunt */
interior vacuum
_fenestram_curare (
    TerrenumTesserae* t,
                 s32  tx,
                 s32  t_z)
{
    s32 g      = (s32)t->radius_gressus;
    i32 latus  = (i32)(II * g + I) * CELLAE;
    s32 dx;
    s32 d_z;

    si (   t->fenestra_valet && t->fenestra_tx == tx
        && t->fenestra_t_z == t_z && !t->fenestra_vetus)
    {
        redde;
    }
    /* rupes vestitae: fenestra exspectat donec moles cuiusque
     * tesserae suae temptata sit (ne solum sub pedibus mutetur) */
    per (d_z = -g; d_z <= g; d_z++)
    {
        per (dx = -g; dx <= g; dx++)
        {
            constans Tessera* q = _invenire(t, tx + dx, t_z + d_z);

            si (   !q
                || (   t->vestita
                    && (!q->moles_tentata || q->moles_opus)))
            {
                redde;
            }
        }
    }
    t->fenestra_vetus  = FALSUM;
    t->solum.tegmina   = NIHIL;
    si (t->mores.operum > ZEPHYRUM)
    {
        memoriae_index c;

        si (!t->tegmina)
        {
            t->tegmina = (f32*)piscina_allocare(t->piscina,
                (memoriae_index)latus * latus * magnitudo(f32));
        }
        per (c = ZEPHYRUM; t->tegmina && c < (memoriae_index)latus
            * latus; c++)
        {
            t->tegmina[c] = MUNDUS_TEGMEN_NULLUM;
        }
    }
    per (d_z = -g; d_z <= g; d_z++)
    {
        per (dx = -g; dx <= g; dx++)
        {
            memoriae_index columna = (memoriae_index)(dx + g) * CELLAE;
            memoriae_index linea0 = (memoriae_index)(d_z + g) * CELLAE;
                       i32 j;

            constans Tessera* q = _invenire(t, tx + dx, t_z + d_z);

            per (j = ZEPHYRUM; j < CELLAE; j++)
            {
                memoriae_index ad = (linea0 + j) * latus + columna;
                memoriae_index ab = (memoriae_index)j * CELLAE;

                memcpy(t->solum.genera + ad, q->genera + ab, CELLAE);
                memcpy(t->solum.scandibilia + ad, q->scandibilia + ab,
                    CELLAE);
                memcpy(t->solum.altitudines + ad, q->altitudines + ab,
                    CELLAE * magnitudo(f32));
                memcpy(t->solum.fundi + ad, q->fundi + ab,
                    CELLAE * magnitudo(f32));
                si (q->tegmina && t->tegmina)
                {
                    memcpy(t->tegmina + ad, q->tegmina + ab,
                        CELLAE * magnitudo(f32));
                    t->solum.tegmina = t->tegmina;
                }
            }
        }
    }
    t->solum.origo_x   = (f32)(tx - g) * TERRENUM_TESSERAE_LATUS;
    t->solum.origo_z   = (f32)(t_z - g) * TERRENUM_TESSERAE_LATUS;
    t->solum.latitudo  = latus;
    t->solum.altitudo  = latus;
    t->fenestra_valet  = VERUM;
    t->fenestra_tx     = tx;
    t->fenestra_t_z    = t_z;
    t->numeri.fenestrae++;
}

TerrenumTesserae*
terrenum_tesserae_creare (
    constans TerrenumRegio* regio,
                       i32  radius_picturae,
                       i32  radius_gressus,
                   Piscina* piscina)
{
    TerrenumTesserae* t;
      memoriae_index  cellae;

    si (   !regio || !piscina || radius_picturae < I
        || radius_picturae > TERRENUM_TESSERAE_RADIUS_MAXIMUS
        || radius_gressus > radius_picturae)
    {
        redde NIHIL;
    }
    t = (TerrenumTesserae*)piscina_allocare(piscina, magnitudo(*t));
    si (!t)
    {
        redde NIHIL;
    }
    memset(t, ZEPHYRUM, magnitudo(*t));
    t->mores.regio = *regio;
    t->radius_picturae = radius_picturae;
    t->radius_gressus = radius_gressus;
    t->piscina = piscina;
    cellae = (memoriae_index)(II * radius_gressus + I) * CELLAE;
    t->solum.genera       = (i8*)piscina_allocare(piscina,
        cellae * cellae);
    t->solum.altitudines  = (f32*)piscina_allocare(piscina,
        cellae * cellae * magnitudo(f32));
    t->solum.fundi        = (f32*)piscina_allocare(piscina,
        cellae * cellae * magnitudo(f32));
    t->solum.scandibilia  = (i8*)piscina_allocare(piscina,
        cellae * cellae);
    t->solum.aquae_altitudo = regio->aqua;
    si (   !t->solum.genera || !t->solum.altitudines
        || !t->solum.fundi || !t->solum.scandibilia)
    {
        redde NIHIL;
    }
    redde t;
}

vacuum
terrenum_tesserae_destruere (
    TerrenumTesserae* t)
{
    i32 k;

    si (!t)
    {
        redde;
    }
    _opera_exspectare(t);
    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
    {
        _dimittere(t, &t->tesserae[k]);
    }
    t->fenestra_valet = FALSUM;
}

vacuum
terrenum_tesserae_rupem_ponere (
                 TerrenumTesserae* t,
    constans TerrenumRupesMateria* rupes)
{
    si (!t)
    {
        redde;
    }
    _opera_exspectare(t);
    t->mores.rupes_valet = rupes != NIHIL;
    si (rupes)
    {
        t->mores.rupes = *rupes;
        (vacuum)terrenum_rupis_color_medius(rupes,
            t->mores.medii[ZEPHYRUM]);
    }
}

/* forma ad ponendum: radius in plano, positura, sphaerae. FALSUM:
 * statua inutilis aut memoria */
interior b32
_formam_parare (
    TerrenumTesserae* t,
     constans Statua* s,
           SaxiForma* f)
{
    f32 maximum = 0.0f;
    i32 j;

    si (   !s || !s->positiones || !s->indices || s->indicum < III
        || s->verticum < III)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < s->verticum; j++)
    {
        constans f32* v = &s->positiones[(memoriae_index)j * III];
                 f32  d = v[ZEPHYRUM] * v[ZEPHYRUM] + v[II] * v[II];

        maximum = d > maximum ? d : maximum;
    }
    si (!(maximum > 1.0e-8f))
    {
        redde FALSUM;
    }
    f->statua = s;
    f->radius = (f32)sqrt((f64)maximum);
    f->matrices = (StereometriaMatrix*)piscina_allocare(t->piscina,
        ((memoriae_index)s->nodorum + I)
            * magnitudo(StereometriaMatrix));
    f->sphaerae = statua_sphaerae_partium(s, t->piscina);
    si (!f->matrices || !f->sphaerae)
    {
        redde FALSUM;
    }
    statua_positura(s, -I, 0.0f, f->matrices);
    redde VERUM;
}

/* TABULAE SOLUTAE schisti: formae paucae, singulae aut acervuli duarum
 * triumve. Imagines vere dantur sicut moli (_schisti_materia) */
interior vacuum
_tabulas_solutas_parare (
    TerrenumTesserae* t)
{
    i32 k;

    t->mores.tabularum = ZEPHYRUM;
    per (k = ZEPHYRUM; t->mores.petrae_valent && k < TABULARUM_FORMAE;
        k++)
    {
        StatuaStructor* structor = statua_structor_creare(t->piscina);
                Statua* statua;
        SchistusVestis  vestis;
                   i32  genus;
                   i32  j        = ZEPHYRUM;

        si (!structor)
        {
            redde;
        }
        vestis.plana = !_materia_adest(&t->mores.schistus[
            TERRENUM_MOLES_LAMINA]);
        per (genus = TERRENUM_MOLES_LAMINA;
            genus <= TERRENUM_MOLES_FRACTURA; genus++)
        {
            s32 materia = _schisti_materia(structor,
                &t->mores.schistus[genus], COLOR_SCHISTI[genus]);
            i32 tonus;

            si (materia < ZEPHYRUM)
            {
                redde;
            }
            per (tonus = ZEPHYRUM; tonus < SCHISTUS_PETRAE_TONI;
                tonus++)
            {
                vestis.indices[genus == TERRENUM_MOLES_LAMINA
                    ? SCHISTUS_FACIES_LAMINA
                    : SCHISTUS_FACIES_FRACTURA][tonus] = materia;
            }
        }
        (vacuum)schistus_tabulas_struere(&vestis, structor,
            RIVUS_TABULARUM + k, TABULAE_LONGA,
            k % V < III ? I : k % V - I);
        statua = statua_structor_finire(structor);
        si (!statua)
        {
            redde;
        }
        per (genus = TERRENUM_MOLES_LAMINA;
            genus <= TERRENUM_MOLES_FRACTURA; genus++)
        {
            constans TerrenumRupesMateria* m =
                &t->mores.schistus[genus];

            si (   !_materia_adest(m) || !m->normales || !m->physica
                || j + SCHISTI_TABULAE > statua->texturarum)
            {
                perge;
            }
            statua->texturae[j++] = *m->color;
            statua->texturae[j++] = *m->normales;
            statua->texturae[j++] = *m->physica;
        }
        si (!_formam_parare(t, statua, &t->mores.formae[
            TERRENUM_TESSERAE_SAXA_MAXIMA + t->mores.tabularum]))
        {
            redde;
        }
        t->mores.tabularum++;
    }
}

vacuum
terrenum_tesserae_petras_ponere (
                 TerrenumTesserae* t,
          constans TerrenumPetrae* petrae,
    constans TerrenumRupesMateria* lamina,
    constans TerrenumRupesMateria* fractura)
{
    si (!t)
    {
        redde;
    }
    _opera_exspectare(t);
    memset(t->mores.schistus, ZEPHYRUM, magnitudo(t->mores.schistus));
    t->mores.petrae_valent = petrae != NIHIL;
    si (petrae)
    {
        t->mores.petrae = *petrae;
    }
    si (lamina)
    {
        t->mores.schistus[TERRENUM_MOLES_LAMINA] = *lamina;
    }
    si (fractura)
    {
        t->mores.schistus[TERRENUM_MOLES_FRACTURA] = *fractura;
        (vacuum)terrenum_rupis_color_medius(fractura,
            t->mores.medii[I]);
    }
    _tabulas_solutas_parare(t);
}

vacuum
terrenum_tesserae_tofum_ponere (
                 TerrenumTesserae* t,
           constans TerrenumTofus* tofus,
    constans TerrenumRupesMateria* dura,
    constans TerrenumRupesMateria* mollis,
    constans TerrenumRupesMateria* nuda)
{
    si (!t)
    {
        redde;
    }
    _opera_exspectare(t);
    memset(t->mores.tofi, ZEPHYRUM, magnitudo(t->mores.tofi));
    t->mores.tofus_valet = tofus != NIHIL;
    si (tofus)
    {
        t->mores.tofus = *tofus;
    }
    si (dura)
    {
        t->mores.tofi[ZEPHYRUM] = *dura;
    }
    si (mollis)
    {
        t->mores.tofi[I] = *mollis;
    }
    si (nuda)
    {
        t->mores.tofi[TOFI_NUDUM] = *nuda;
        (vacuum)terrenum_rupis_color_medius(nuda, t->mores.medii[II]);
    }
}

vacuum
terrenum_tesserae_vestitum_ponere (
    TerrenumTesserae* t,
                 b32  vestita)
{
    si (t)
    {
        t->vestita = vestita;
    }
}

i32
terrenum_tesserae_aperturas_mutare (
             TerrenumTesserae* t,
    constans TerrenumApertura* aperturae,
                          i32  numerus)
{
    i32 k;

    si (!t)
    {
        redde ZEPHYRUM;
    }
    numerus = !aperturae ? ZEPHYRUM
        : numerus > TERRENUM_TESSERAE_APERTURAE_MAXIMAE
            ? TERRENUM_TESSERAE_APERTURAE_MAXIMAE : numerus;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        b32 nova = VERUM;
        i32 j;

        per (j = ZEPHYRUM; j < t->aperturarum && nova; j++)
        {
            nova = memcmp(&t->aperturae[j], &aperturae[k],
                magnitudo(aperturae[k])) != ZEPHYRUM;
        }
        /* moles sine via iam structa aut in opere: tessera tota
         * denuo (tabula gressus eius molem iam continet) */
        per (j = ZEPHYRUM; nova && j < TERRENUM_TESSERAE_MAXIMAE; j++)
        {
            Tessera* q = &t->tesserae[j];

            si (   q->vivit && (q->moles || q->moles_opus)
                && terrenum_apertura_tangit(&aperturae[k],
                       (f32)q->tx * TERRENUM_TESSERAE_LATUS,
                       (f32)q->t_z * TERRENUM_TESSERAE_LATUS,
                       TERRENUM_TESSERAE_LATUS))
            {
                _dimittere(t, q);
                t->fenestra_vetus = VERUM;
            }
        }
    }
    si (numerus > ZEPHYRUM)
    {
        memmove(t->aperturae, aperturae,
            (memoriae_index)numerus * magnitudo(*aperturae));
    }
    t->aperturarum = numerus;
    redde numerus;
}

vacuum
terrenum_tesserae_opifices_ponere (
    TerrenumTesserae* t,
            Opifices* opifices)
{
    OpificesNumeri numeri;
               i32 k;

    si (!t)
    {
        redde;
    }
    _opera_exspectare(t);
    /* opera pendentia ordinis prioris: abiecta, iterum temptanda */
    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
    {
        Tessera* q = &t->tesserae[k];

        si (q->vivit && q->moles_opus)
        {
            opifices_abicere(t->opifices, q->moles_opus);
            q->moles_opus     = ZEPHYRUM;
            q->moles_tentata  = FALSUM;
            t->numeri.pendentes--;
        }
    }
    t->opifices      = opifices;
    t->operum_limes  = I;
    si (opifices)
    {
        opifices_opus_nominare(opifices, _soli_opus, "solum struere");
        opifices_opus_nominare(opifices, _molis_opus, "rupem struere");
        opifices_opus_nominare(opifices, _graminis_opus,
            "gramen struere");
        opifices_numeri(opifices, &numeri);
        t->operum_limes = numeri.operarii > I ? numeri.operarii : I;
    }
}

vacuum
terrenum_tesserae_molium_limitem_ponere (
    TerrenumTesserae* t,
                 i32  limes)
{
    si (t)
    {
        t->molium_limes = limes;
    }
}

i32
terrenum_tesserae_saxa_ponere (
             TerrenumTesserae* t,
    constans Statua* constans* saxa,
                          i32  numerus)
{
    i32 k;

    si (!t)
    {
        redde ZEPHYRUM;
    }
    _opera_exspectare(t);
    t->mores.formarum          = ZEPHYRUM;
    t->mores.regio.sine_saxis  = FALSUM;
    per (k = ZEPHYRUM; saxa && k < numerus
        && t->mores.formarum < TERRENUM_TESSERAE_SAXA_MAXIMA; k++)
    {
        si (_formam_parare(t, saxa[k],
            &t->mores.formae[t->mores.formarum]))
        {
            t->mores.formarum++;
        }
    }
    t->mores.regio.sine_saxis = t->mores.formarum > ZEPHYRUM;
    redde t->mores.formarum;
}

i32
terrenum_tesserae_opera_ponere (
                     TerrenumTesserae* t,
        constans TerrenumTesseraeOpus* opera,
                                  i32  numerus)
{
    OpusPositum mobilia[TERRENUM_TESSERAE_OPERA_MAXIMA];
            i32 mobilium;
            i32 k;

    si (!t)
    {
        redde ZEPHYRUM;
    }
    _opera_exspectare(t);
    /* pars mobilis post fixam novam redit */
    mobilium = t->mores.operum - t->mores.operum_fixorum;
    memcpy(mobilia, t->mores.opera + t->mores.operum_fixorum,
        mobilium * magnitudo(OpusPositum));
    t->mores.operum = ZEPHYRUM;
    per (k = ZEPHYRUM; opera && k < numerus
        && t->mores.operum < TERRENUM_TESSERAE_OPERA_MAXIMA; k++)
    {
             OpusPositum* o = &t->mores.opera[t->mores.operum];
         constans Statua* p = opera[k].pictura;
         constans Statua* g = opera[k].gressus;

        si (!p && !g)
        {
            perge;
        }
        memset(o, ZEPHYRUM, magnitudo(*o));
        o->pictura = p;
        o->gressus = g;
        o->locatio = opera[k].locatio;
        si (p)
        {
            StereometriaMatrix* matrices
                = (StereometriaMatrix*)piscina_allocare(t->piscina,
                    ((memoriae_index)p->nodorum + I)
                        * magnitudo(StereometriaMatrix));

            o->sphaerae = statua_sphaerae_partium(p, t->piscina);
            si (!matrices || !o->sphaerae)
            {
                perge;
            }
            statua_positura(p, -I, 0.0f, matrices);
            o->matrices = matrices;
        }
        si (g)
        {
            /* circulus superficiei ambulandae in mundo */
            StereometriaVector c = stereometria_punctum_transformare(
                o->locatio, g->centrum, NIHIL);

            o->x       = c.x;
            o->z       = c.z;
            o->radius  = g->radius;
        }
        t->mores.operum++;
    }
    t->mores.operum_fixorum = t->mores.operum;
    per (k = ZEPHYRUM; k < mobilium
        && t->mores.operum < TERRENUM_TESSERAE_OPERA_MAXIMA; k++)
    {
        t->mores.opera[t->mores.operum++] = mobilia[k];
    }
    redde t->mores.operum_fixorum;
}

i32
terrenum_tesserae_opera_mutare (
             TerrenumTesserae* t,
        constans StatuaLocata* picturae,
    constans Statua* constans* gressus,
                          i32  numerus)
{
    i32 k;

    si (!t)
    {
        redde ZEPHYRUM;
    }
    t->mores.operum = t->mores.operum_fixorum;
    per (k = ZEPHYRUM; picturae && k < numerus
        && t->mores.operum < TERRENUM_TESSERAE_OPERA_MAXIMA; k++)
    {
             OpusPositum* o = &t->mores.opera[t->mores.operum];
         constans Statua* p = picturae[k].statua;
         constans Statua* g = gressus ? gressus[k] : NIHIL;

        si ((!p && !g) || (p && !picturae[k].matrices))
        {
            perge;
        }
        memset(o, ZEPHYRUM, magnitudo(*o));
        o->pictura   = p;
        o->gressus   = g;
        o->locatio   = picturae[k].locatio;
        o->matrices  = picturae[k].matrices;
        o->sphaerae  = picturae[k].sphaerae;
        si (g)
        {
            StereometriaVector c = stereometria_punctum_transformare(
                o->locatio, g->centrum, NIHIL);

            o->x       = c.x;
            o->z       = c.z;
            o->radius  = g->radius;
        }
        t->mores.operum++;
    }
    redde t->mores.operum - t->mores.operum_fixorum;
}

i32
terrenum_tesserae_opera_locatas (
    constans TerrenumTesserae* t,
                 StatuaLocata* locatae,
                          i32  capacitas)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    si (!t || !locatae)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < t->mores.operum && numerus < capacitas; k++)
    {
        constans OpusPositum* o = &t->mores.opera[k];

        si (!o->pictura)
        {
            perge;
        }
        locatae[numerus].statua    = o->pictura;
        locatae[numerus].matrices  = o->matrices;
        locatae[numerus].locatio   = o->locatio;
        locatae[numerus].sphaerae  = o->sphaerae;
        numerus++;
    }
    redde numerus;
}

i32
terrenum_tesserae_opera_solida_locatas (
    constans TerrenumTesserae* t,
                 StatuaLocata* locatae,
                          i32  capacitas)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    si (!t || !locatae)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < t->mores.operum && numerus < capacitas; k++)
    {
        constans OpusPositum* o = &t->mores.opera[k];

        si (!o->pictura || !o->gressus)
        {
            perge;
        }
        locatae[numerus].statua    = o->pictura;
        locatae[numerus].matrices  = o->matrices;
        locatae[numerus].locatio   = o->locatio;
        locatae[numerus].sphaerae  = o->sphaerae;
        numerus++;
    }
    redde numerus;
}

vacuum
terrenum_tesserae_formas_ponere (
          TerrenumTesserae* t,
    constans TerrenumRegio* regio)
{
    si (t && regio)
    {
        /* opera pendentia copiam suam tenent: nihil exspectatur */
        memcpy(t->mores.regio.formae, regio->formae,
            magnitudo(t->mores.regio.formae));
    }
}

vacuum
terrenum_tesserae_dimissionem_ponere (
            TerrenumTesserae* t,
    TerrenumTesseraeDimissio  dimissio,
                      vacuum* ctx)
{
    si (t)
    {
        t->dimissio         = dimissio;
        t->dimissionis_ctx  = ctx;
    }
}

i32
terrenum_tesserae_curare (
    TerrenumTesserae* t,
                 f32  x,
                 f32  z,
                 i32  struendae)
{
    redde terrenum_tesserae_curare_circa(t, x, z, x, z, struendae);
}

i32
terrenum_tesserae_curare_circa (
    TerrenumTesserae* t,
                 f32  x,
                 f32  z,
                 f32  gressus_x,
                 f32  gressus_z,
                 i32  struendae)
{
    CommentariiLinea* linea;
                 s32  tx;
                 s32  t_z;
                 s32  r;
                 s32  optima_x = ZEPHYRUM;
                 s32  optima_z = ZEPHYRUM;
                 i32  structae = ZEPHYRUM;
                 i32  k;

    si (!t)
    {
        redde ZEPHYRUM;
    }
    linea  = opifices_linea_domini(t->opifices);
    tx     = terrenum_tesserae_index(x);
    t_z    = terrenum_tesserae_index(z);
    r      = (s32)t->radius_picturae;
    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
    {
        Tessera* q = &t->tesserae[k];

        /* opus graminis pendens: dimissio differtur */
        si (   q->vivit && !q->gramen_opus
            && _distantia(q->tx - tx, q->t_z - t_z) > r + I)
        {
            _dimittere(t, q);
        }
    }
    si (t->opifices)
    {
        s32 g_x = terrenum_tesserae_index(gressus_x);
        s32 g_z = terrenum_tesserae_index(gressus_z);

        /* finita vivere incipiunt (quaeque statuam novam fert) */
        commentarius_incipere(linea, "sola metere");
        structae += _sola_metere(t, tx, t_z, struendae);
        commentarius_finire(linea);
        /* tesserae FENESTRAE GRESSUS in vocatu ipso: persona sine
         * eis ambulare non potest (initium, saltus longus) */
        commentarius_incipere(linea, "solum sub pedibus struere");
        dum (   structae < struendae
             && _proximam_vacuam(t, g_x, g_z, (s32)t->radius_gressus,
                tx, t_z, r, &optima_x, &optima_z)
             && _struere(t, optima_x, optima_z))
        {
            structae++;
        }
        commentarius_finire(linea);
        /* ceterae per ordinem operum, proxima mediae primum */
        dum (t->numeri.soli_pendentes < t->operum_limes)
        {
            i32 modus;

            si (!_proximam_vacuam(t, tx, t_z, r, tx, t_z, r,
                &optima_x, &optima_z))
            {
                frange;
            }
            modus = _solum_mittere(t, optima_x, optima_z);
            si (modus == ZEPHYRUM)
            {
                frange;
            }
            si (modus == II)
            {
                structae++;
            }
        }
    }
    alioquin
    {
        dum (   structae < struendae
             && _proximam_vacuam(t, tx, t_z, r, tx, t_z, r,
                &optima_x, &optima_z)
             && _struere(t, optima_x, optima_z))
        {
            structae++;
        }
    }
    /* rupes vestita: una per vocatum. Tessera FENESTRAE GRESSUS
     * semper (persona sine ea ambulare non potest); ceterae solum cum
     * nulla tessera soli hoc vocatu structa est (solum prius) */
    si (t->vestita && t->opifices)
    {
        /* per ordinem operum: tot simul quot operarii; finita
         * metuntur (summum duo: quaeque statuam novam fert) */
        s32 g_x = terrenum_tesserae_index(gressus_x);
        s32 g_z = terrenum_tesserae_index(gressus_z);
        i32 limes = t->molium_limes > ZEPHYRUM
            && t->molium_limes < t->operum_limes ? t->molium_limes
            : t->operum_limes;

        dum (t->numeri.pendentes < limes)
        {
            Tessera* optima = _molem_eligere(t, tx, t_z, g_x, g_z,
                VERUM);

            si (!optima)
            {
                frange;
            }
            _molem_mittere(t, optima);
        }
        commentarius_incipere(linea, "rupes metere");
        (vacuum)_moles_metere(t, II);
        commentarius_finire(linea);
    }
    alioquin si (t->vestita)
    {
        Tessera* optima = _molem_eligere(t, tx, t_z,
            terrenum_tesserae_index(gressus_x),
            terrenum_tesserae_index(gressus_z),
            structae == ZEPHYRUM);

        si (optima)
        {
            _molem_struere(t, optima);
        }
    }
    si (t->gramen_radius > ZEPHYRUM)
    {
        commentarius_incipere(linea, "gramen curare");
        _gramen_curare(t, tx, t_z);
        commentarius_finire(linea);
    }
    commentarius_incipere(linea, "fenestra gressus");
    _fenestram_curare(t, terrenum_tesserae_index(gressus_x),
        terrenum_tesserae_index(gressus_z));
    commentarius_finire(linea);
    redde structae;
}

b32
terrenum_tesserae_vivit (
    constans TerrenumTesserae* t,
                          s32  tx,
                          s32  t_z)
{
    redde t && _invenire(t, tx, t_z) != NIHIL;
}

b32
terrenum_tesserae_quadratum_vivum (
    constans TerrenumTesserae* t,
                          f32  x,
                          f32  z,
                          f32* x0,
                          f32* z0,
                          f32* x1,
                          f32* z1)
{
    s32 tx;
    s32 t_z;
    s32 r;
    s32 maximus;
    s32 dx;
    s32 d_z;

    si (!t || !x0 || !z0 || !x1 || !z1)
    {
        redde FALSUM;
    }
    tx       = terrenum_tesserae_index(x);
    t_z      = terrenum_tesserae_index(z);
    r        = (s32)t->radius_picturae;
    maximus  = r;
    si (!terrenum_tesserae_vivit(t, tx, t_z))
    {
        redde FALSUM;
    }
    /* quaeque tessera absens radium infra distantiam suam cogit */
    per (d_z = -maximus; d_z <= maximus; d_z++)
    {
        per (dx = -maximus; dx <= maximus; dx++)
        {
            s32 d = _distantia(dx, d_z);

            si (   d <= r && !terrenum_tesserae_vivit(t, tx + dx,
                t_z + d_z))
            {
                r = d - I;
            }
        }
    }
    *x0 = (f32)(tx - r) * TERRENUM_TESSERAE_LATUS;
    *z0 = (f32)(t_z - r) * TERRENUM_TESSERAE_LATUS;
    *x1 = (f32)(tx + r + I) * TERRENUM_TESSERAE_LATUS;
    *z1 = (f32)(t_z + r + I) * TERRENUM_TESSERAE_LATUS;
    redde VERUM;
}

b32
terrenum_tesserae_descensus (
    constans TerrenumTesserae* t,
                          f32  x,
                          f32  z,
                          f32* y)
{
    s32 cella_x;
    s32 cella_z;
    s32 cx;
    s32 c_z;
    f32 h;

    si (!t || !y)
    {
        redde FALSUM;
    }
    h = terrenum_altitudo(&t->mores.regio, x, z);
    *y = h < t->mores.regio.aqua
        - MUNDUS_VADUM ? t->mores.regio.aqua : h;
    cella_x = (s32)floor((f64)(x / TERRENUM_CELLA));
    cella_z = (s32)floor((f64)(z / TERRENUM_CELLA));
    per (c_z = cella_z - I; c_z <= cella_z + I; c_z++)
    {
        per (cx = cella_x - I; cx <= cella_x + I; cx++)
        {
            TerrenumRes res;
                    f32 radius;
                    f32 dx;
                    f32 d_z;

            si (   !terrenum_res_cellae(&t->mores.regio, cx, c_z, &res)
                || (   res.genus != TERRENUM_RES_ARBOR
                    && res.genus != TERRENUM_RES_SAXUM))
            {
                perge;
            }
            radius  = (res.genus == TERRENUM_RES_ARBOR ? 0.2f : 0.6f)
                * res.scala + TERRENUM_TESSERAE_DESCENSUS_SPATIUM;
            dx   = res.x - x;
            d_z  = res.z - z;
            si (dx * dx + d_z * d_z < radius * radius)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

MundusSolum*
terrenum_tesserae_solum (
    TerrenumTesserae* t)
{
    redde t && t->fenestra_valet ? &t->solum : NIHIL;
}

i32
terrenum_tesserae_locatas (
    constans TerrenumTesserae* t,
                 StatuaLocata* locatae,
                          i32  capacitas)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    si (!t || !locatae)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE
        && numerus < capacitas; k++)
    {
        constans Tessera* q = &t->tesserae[k];

        si (!q->vivit)
        {
            perge;
        }
        locatae[numerus].statua    = q->statua;
        locatae[numerus].matrices  = q->matrices;
        locatae[numerus].locatio   = stereometria_identitas();
        locatae[numerus].sphaerae  = q->sphaerae;
        numerus++;
    }
    redde numerus;
}

b32
terrenum_tesserae_gramen_ponere (
         TerrenumTesserae* t,
     constans GramenMores* mores,
                      i32  radius)
{
    i32 k;

    si (!t)
    {
        redde FALSUM;
    }
    si (   mores && radius > ZEPHYRUM
        && (   !(mores->densitas >= GRAMEN_DENSITAS_MINIMA)
            || !(mores->densitas <= GRAMEN_DENSITAS_MAXIMA)
            || mores->laminae < I
            || mores->laminae > GRAMEN_LAMINAE_MAXIMAE
            || !(mores->altitudo > 0.0f)
            || !(mores->latitudo > 0.0f)))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
    {
        si (t->tesserae[k].vivit)
        {
            _gramen_dimittere(t, &t->tesserae[k]);
        }
    }
    si (!mores || radius == ZEPHYRUM)
    {
        t->gramen_radius = ZEPHYRUM;
        redde VERUM;
    }
    si (radius > t->radius_picturae)
    {
        radius = t->radius_picturae;
    }
    t->gramen_mores   = *mores;
    t->gramen_radius  = (s32)radius;
    redde VERUM;
}

b32
terrenum_tesserae_radium_ponere (
    TerrenumTesserae* t,
                 i32  radius_picturae)
{
    si (   !t || radius_picturae < I
        || radius_picturae > TERRENUM_TESSERAE_RADIUS_MAXIMUS
        || radius_picturae < t->radius_gressus)
    {
        redde FALSUM;
    }
    t->radius_picturae = radius_picturae;
    si (t->gramen_radius > (s32)radius_picturae)
    {
        t->gramen_radius = (s32)radius_picturae;
    }
    redde VERUM;
}

i32
terrenum_tesserae_gramen_locatas (
    constans TerrenumTesserae* t,
                 StatuaLocata* locatae,
                          i32  capacitas)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    si (!t || !locatae)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE
        && numerus < capacitas; k++)
    {
        constans Tessera* q = &t->tesserae[k];

        si (!q->vivit || !q->gramen)
        {
            perge;
        }
        locatae[numerus].statua    = q->gramen;
        locatae[numerus].matrices  = q->gramen_matrices;
        locatae[numerus].locatio   = stereometria_identitas();
        locatae[numerus].sphaerae  = q->gramen_sphaerae;
        numerus++;
    }
    redde numerus;
}

i32
terrenum_tesserae_moles_locatas (
    constans TerrenumTesserae* t,
                 StatuaLocata* locatae,
                          i32  capacitas)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    si (!t || !locatae)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE
        && numerus < capacitas; k++)
    {
        constans Tessera* q = &t->tesserae[k];

        si (!q->vivit || !q->moles)
        {
            perge;
        }
        locatae[numerus].statua    = q->moles;
        locatae[numerus].matrices  = q->moles_matrices;
        locatae[numerus].locatio   = stereometria_identitas();
        locatae[numerus].sphaerae  = q->moles_sphaerae;
        numerus++;
    }
    redde numerus;
}

i32
terrenum_tesserae_arbores_ponere (
                 TerrenumTesserae* t,
                              i32  genus,
    constans TerrenumArborisForma* formae,
                              i32  numerus)
{
    i32 accepta = ZEPHYRUM;
    i32 k;

    si (!t || genus >= t->mores.regio.specierum)
    {
        redde ZEPHYRUM;
    }
    _opera_exspectare(t);
    /* bitum generis tollere (ponere, deinde invertere) */
    t->mores.regio.arbores_omissae |= (i32)I << genus;
    t->mores.regio.arbores_omissae ^= (i32)I << genus;
    per (k = ZEPHYRUM; formae && k < numerus
        && accepta < TERRENUM_TESSERAE_ARBORES_MAXIMAE; k++)
    {
              SaxiForma* f = &t->mores.arbores[genus][accepta];
        constans Statua* s = formae[k].statua;
                    i32  nota;

        si (   !s || !s->positiones || !s->indices || s->indicum < III
            || s->verticum < III || !(formae[k].truncus >= 0.0f))
        {
            perge;
        }
        per (nota = ZEPHYRUM; nota < t->formarum_notarum; nota++)
        {
            si (t->formae_notae[nota].statua == s)
            {
                frange;
            }
        }
        f->statua   = s;
        f->radius   = formae[k].truncus;
        f->ventosa  = formae[k].ventosa;
        si (nota < t->formarum_notarum)
        {
            f->matrices = t->formae_notae[nota].matrices;
            f->sphaerae = t->formae_notae[nota].sphaerae;
            accepta++;
            perge;
        }
        f->matrices  = (StereometriaMatrix*)piscina_allocare(
            t->piscina, ((memoriae_index)s->nodorum + I)
                * magnitudo(StereometriaMatrix));
        f->sphaerae  = statua_sphaerae_partium(s, t->piscina);
        si (!f->matrices || !f->sphaerae)
        {
            perge;
        }
        statua_positura(s, -I, 0.0f, f->matrices);
        si (t->formarum_notarum < FORMAE_NOTAE)
        {
            t->formae_notae[t->formarum_notarum++] = *f;
        }
        accepta++;
    }
    t->mores.arborum[genus]         = accepta;
    t->mores.arborum_gradus[genus]  = I;
    si (accepta > ZEPHYRUM)
    {
        t->mores.regio.arbores_omissae |= (i32)I << genus;
    }
    redde accepta;
}

b32
terrenum_tesserae_arborum_gradus_ponere (
    TerrenumTesserae* t,
                 i32  genus,
                 i32  gradus)
{
    si (   !t || genus >= t->mores.regio.specierum || gradus < I
        || t->mores.arborum[genus]          == ZEPHYRUM
        || t->mores.arborum[genus] % gradus != ZEPHYRUM)
    {
        redde FALSUM;
    }
    _opera_exspectare(t);
    t->mores.arborum_gradus[genus] = gradus;
    redde VERUM;
}

i32
terrenum_tesserae_arbores_locatas (
    constans TerrenumTesserae* t,
                 StatuaLocata* locatae,
                          i32  capacitas)
{
    i32 numerus = ZEPHYRUM;
    i32 k;
    i32 j;

    si (!t || !locatae)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
    {
        constans Tessera* q = &t->tesserae[k];

        si (!q->vivit || !q->arbores)
        {
            perge;
        }
        per (j = ZEPHYRUM; j < q->arborum && numerus < capacitas; j++)
        {
            i32 forma = q->arbores[j].forma;

            constans SaxiForma* f = &t->mores.arbores
                [forma / TERRENUM_TESSERAE_ARBORES_MAXIMAE]
                [forma % TERRENUM_TESSERAE_ARBORES_MAXIMAE];

            locatae[numerus].statua    = f->statua;
            locatae[numerus].matrices  = f->matrices;
            locatae[numerus].locatio   = q->arbores[j].locatio;
            locatae[numerus].sphaerae  = f->sphaerae;
            numerus++;
        }
    }
    redde numerus;
}

i32
terrenum_tesserae_saxa_locatas (
    constans TerrenumTesserae* t,
                 StatuaLocata* locatae,
                          i32  capacitas)
{
    i32 numerus = ZEPHYRUM;
    i32 k;
    i32 j;

    si (!t || !locatae)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
    {
        constans Tessera* q = &t->tesserae[k];

        si (!q->vivit || !q->saxa)
        {
            perge;
        }
        per (j = ZEPHYRUM; j < q->saxorum && numerus < capacitas; j++)
        {
            constans SaxiForma* f = &t->mores.formae[q->saxa[j].forma];

            locatae[numerus].statua    = f->statua;
            locatae[numerus].matrices  = f->matrices;
            locatae[numerus].locatio   = q->saxa[j].locatio;
            locatae[numerus].sphaerae  = f->sphaerae;
            numerus++;
        }
    }
    redde numerus;
}

Statua*
terrenum_tesserae_locus_vacuus (
    TerrenumTesserae* t)
{
         Statua* s;
    StatuaNodus* nodus;

    si (!t)
    {
        redde NIHIL;
    }
    si (t->vacuus)
    {
        redde t->vacuus;
    }
    s     = (Statua*)piscina_allocare(t->piscina, magnitudo(Statua));
    nodus = (StatuaNodus*)piscina_allocare(t->piscina,
        magnitudo(StatuaNodus));
    si (!s || !nodus)
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    memset(nodus, ZEPHYRUM, magnitudo(*nodus));
    nodus->parens      = -I;
    nodus->rete        = -I;
    nodus->rotatio.w   = 1.0f;
    nodus->scala.x     = 1.0f;
    nodus->scala.y     = 1.0f;
    nodus->scala.z     = 1.0f;
    s->nodi            = nodus;
    s->nodorum         = I;
    s->unitates_mundi  = VERUM;
    si (!statua_finire(s, t->piscina))
    {
        redde NIHIL;
    }
    t->vacuus = s;
    redde s;
}

vacuum
terrenum_tesserae_numeri (
    constans TerrenumTesserae* t,
       TerrenumTesseraeNumeri* numeri)
{
    i32 k;

    si (t && numeri)
    {
        *numeri = t->numeri;
        si (t->opifices)
        {
            OpificesNumeri operum;

            opifices_numeri(t->opifices, &operum);
            numeri->relicta = operum.relicta;
        }
        per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_MAXIMAE; k++)
        {
            si (t->tesserae[k].vivit)
            {
                numeri->arborum += t->tesserae[k].arborum;
                numeri->saxorum += t->tesserae[k].saxorum;
                numeri->lacunae += t->tesserae[k].lacunarum;
            }
        }
    }
}
