/* aves.c - vide aves.h */

#include "aves.h"
#include "mathematica.h"
#include <math.h>
#include <string.h>

#define PI                3.14159265f
#define DT_MAXIMUM        0.1f
#define NOX_AB            20.6f
#define NOX_AD            4.6f
#define MANE_AD           7.5f      /* chorus matutinus */
#define VESPER_AB         17.5f
#define TEMPTATIONES      X
#define NASCENDI_MORA     0.6f
#define DIMISSIO          1.7f      /* pars radii */
#define PROPE_TURDI       0.30f     /* partes radii: ubi nascuntur */
#define PROCUL_TURDI      0.65f
#define PROPE_GARRULI     0.32f
#define PROCUL_GARRULI    0.75f
#define CURSUS_PERSONAE   6.0f      /* celeritas pleni metus */
#define PRATUM            0.5f      /* bonitas quam turdus poscit */
#define SOLUM_ULLUM       0.1f      /* quam garrulus */
#define TYMPANI_MORA      1.4f
#define LARI_LONGE        1.8f      /* litus longinquum quaerunt */
#define GRAMEN_LEVE       0.25f     /* hic avis satis videtur */
#define DESCENSUS_GRADUS  X         /* per litus ad aquam */
#define DESCENSUS_PASSUS  1.5f
#define LITORIS           (-0.5f)   /* bonitas negativa: litus */
#define MARIS_ALTUM       6.0f      /* larus labens supra litus */
#define GREGIS_RADIUS     11.0f
#define CANTUS_MORA       2.3f
#define SPATIUM_TERRAE    0.8f      /* volans supra terram */

/* quid quoque genus ab aliis distinguat */
nomen structura {
    f32 volatus;        /* unitates per secundam */
    f32 ictus;          /* alarum, per secundam */
    f32 cursus;         /* in humo aut trunco */
    f32 metus;          /* pars metus turdi */
    f32 longe;          /* pars radii in quo vivit */
    f32 unda;           /* altitudo volatus undantis */
    f32 undae_via;
    f32 labitur_ab;     /* quam diu alis extentis: ZEPHYRUM numquam */
    f32 labitur_ad;
} Natura;

hic_manens constans Natura NATURAE[AVIUM_GENERA] = {
    { 9.5f, 6.5f, 3.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f },
    { 8.0f, 4.2f, 2.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.35f, 0.7f },
    { 8.5f, 6.0f, 2.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f },
    { 9.0f, 8.0f, 1.4f, 1.0f, 1.0f, 1.0f, 8.5f, 0.0f, 0.0f },
    { 7.5f, 8.5f, 1.4f, 0.55f, 1.0f, 0.25f, 5.0f, 0.0f, 0.0f },
    { 8.0f, 1.7f, 1.1f, 1.2f, 1.05f, 0.0f, 1.0f, 1.8f, 4.5f },
    { 8.5f, 3.4f, 0.8f, 1.1f, 1.0f, 0.7f, 11.0f, 0.0f, 0.0f }
};

AvesMores
aves_mores_ordinarii (vacuum)
{
    AvesMores m;

    m.turdi          = VI;
    m.garruli        = IV;
    m.radius         = 34.0f;
    m.metus_turdi    = 6.0f;
    m.metus_garruli  = 8.0f;
    m.cardinales     = II;
    m.cardueles      = V;
    m.pari           = V;
    m.lari           = VI;
    m.pici           = I;
    redde m;
}

interior f32
_inter (
    Aves* a,
     f32  ab,
     f32  ad)
{
    redde ab + (ad - ab) * sors_f32(&a->sors);
}

interior b32
_accidit (
    Aves* a,
     f32  pars)
{
    redde sors_f32(&a->sors) < pars;
}

interior f32
_cogere (
    f32 v,
    f32 imum,
    f32 summum)
{
    redde v < imum ? imum : v > summum ? summum : v;
}

interior f32
_planum (
    f32 d_x,
    f32 d_z)
{
    redde (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
}

interior b32
_nox (
    f32 hora)
{
    redde hora >= 0.0f && (hora > NOX_AB || hora < NOX_AD);
}

interior b32
_chorus (
    f32 hora)
{
    redde (hora >= NOX_AD && hora < MANE_AD)
        || (hora > VESPER_AB && hora <= NOX_AB);
}

i32
aves_petitae (
    constans AvesMores* mores,
             AvisGenus  genus,
                   i32  tempus_anni,
                   f32  hora)
{
    /* cardueles hieme absunt */
    hic_manens constans f32 TURDORUM[IV] = { 1.0f, 1.0f, 0.7f, 0.2f };
    hic_manens constans f32 CARDUELIUM[IV] = { 1.0f, 1.0f, 0.6f, 0.0f };
                        f32 n = 0.0f;

    si (_nox(hora))
    {
        redde ZEPHYRUM;
    }
    commutatio (genus)
    {
        casus AVIS_TURDUS:
            n = (f32)mores->turdi * TURDORUM[tempus_anni % IV];
            frange;
        casus AVIS_GARRULUS:
            n = (f32)mores->garruli;
            frange;
        casus AVIS_CARDINALIS:
            n = (f32)mores->cardinales;
            frange;
        casus AVIS_CARDUELIS:
            n = (f32)mores->cardueles * CARDUELIUM[tempus_anni % IV];
            frange;
        casus AVIS_PARUS:
            n = (f32)mores->pari;
            frange;
        casus AVIS_LARUS:
            n = (f32)mores->lari;
            frange;
        casus AVIS_PICUS:
            n = (f32)mores->pici;
            frange;
        casus AVIUM_GENERA:
        ordinarius:
            frange;
    }
    redde (i32)(n + 0.5f);
}

i32
aves_numerus (
    constans Aves* a,
        AvisGenus  genus)
{
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
    {
        n += a->aves[k].vivit && a->aves[k].genus == genus
            && !a->aves[k].abit;
    }
    redde n;
}

vacuum
aves_incipere (
    Aves* a,
     i64  semen)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    sors_seminare(&a->sors, semen, 0xA7E5);
    a->greges[AVIS_GARRULUS].iter   = _inter(a, 15.0f, 35.0f);
    a->greges[AVIS_PARUS].iter      = _inter(a, 6.0f, 16.0f);
    a->greges[AVIS_CARDUELIS].iter  = _inter(a, 10.0f, 25.0f);
}

interior b32
_gregalis (
    AvisGenus genus)
{
    redde genus == AVIS_GARRULUS || genus == AVIS_PARUS
        || genus == AVIS_CARDUELIS;
}

interior f32
_metus (
    constans AvesMores* m,
             AvisGenus  genus)
{
    redde genus == AVIS_GARRULUS ? m->metus_garruli
        : m->metus_turdi * NATURAE[genus].metus;
}


/* ==================================================
 * Voces
 * ================================================== */

/* plenus: vox nova perit */
interior vacuum
_vocare (
             Aves* a,
    constans Avis* avis,
     AvisVoxGenus  genus)
{
    AvisVox* v;

    si (a->vocum == AVIUM_VOCES)
    {
        redde;
    }
    v           = &a->voces[(a->vocis_prima + a->vocum) % AVIUM_VOCES];
    v->genus    = genus;
    v->locus.x  = avis->x;
    v->locus.y  = avis->y;
    v->locus.z  = avis->z;
    a->vocum++;
}

b32
aves_vocem_haurire (
       Aves* a,
    AvisVox* vox)
{
    si (a->vocum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    *vox            = a->voces[a->vocis_prima];
    a->vocis_prima  = (a->vocis_prima + I) % AVIUM_VOCES;
    a->vocum--;
    redde VERUM;
}


/* ==================================================
 * Loca eligere
 * ================================================== */

interior f32
_altitudo (
    constans AvesLocus* l,
                   f32  x,
                   f32  z)
{
    redde l->terra.altitudo(l->terra.contextus, x, z);
}

interior f32
_bonitas (
    constans AvesLocus* l,
                   f32  x,
                   f32  z)
{
    redde l->terra.bonitas(l->terra.contextus, x, z);
}

/* @bonitas quam locus habere debet; negativa: litus quaeritur */
interior b32
_idoneus (
    constans AvesLocus* l,
                   f32  bonitas,
                   f32  x,
                   f32  z)
{
    si (bonitas < 0.0f)
    {
        redde l->terra.litus
            && l->terra.litus(l->terra.contextus, x, z) >= -bonitas;
    }
    redde _bonitas(l, x, z) >= bonitas;
}

/* a loco litoris graminoso deorsum versus aquam, donec harena nuda sit
 * aut litus desinat: fascia nuda angusta est et sorte raro tangitur */
interior vacuum
_ad_aquam_descendere (
    constans AvesLocus* l,
             AvisLocus* locus,
                   f32  tegimen)
{
    f32 x = locus->x;
    f32 z = locus->z;
    i32 k;

    per (k = ZEPHYRUM; k < DESCENSUS_GRADUS && tegimen > GRAMEN_LEVE;
        k++)
    {
        f32 d_x = _altitudo(l, x + 1.0f, z) - _altitudo(l, x - 1.0f,
            z);
        f32 d_z = _altitudo(l, x, z + 1.0f) - _altitudo(l, x, z
            - 1.0f);
        f32 r = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
        f32 hic_gramen;

        si (r < 0.001f)
        {
            redde;
        }
        x -= d_x / r * DESCENSUS_PASSUS;
        z -= d_z / r * DESCENSUS_PASSUS;
        si (!_idoneus(l, LITORIS, x, z))
        {
            redde;
        }
        hic_gramen = l->terra.gramen(l->terra.contextus, x, z);
        si (hic_gramen < tegimen)
        {
            tegimen   = hic_gramen;
            locus->x  = x;
            locus->z  = z;
        }
    }
}

/* locus in humo circa (x, z), inter @imum et @summum, in directione
 * @angulus +- @latus: primus ubi gramen leve est, aliter inter
 * temptatos minime tectus (avis in gramine alto vix videtur) */
interior b32
_humum_eligere (
                  Aves* a,
    constans AvesLocus* l,
                   f32  bonitas,
                   f32  x,
                   f32  z,
                   f32  angulus,
                   f32  latus,
                   f32  imum,
                   f32  summum,
             AvisLocus* locus)
{
    f32 optimum   = 0.0f;
    b32 inventus  = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < TEMPTATIONES; k++)
    {
        f32 tegimen  = 0.0f;
        f32 u        = angulus + _inter(a, -latus, latus);
        f32 r        = _inter(a, imum, summum);
        f32 locus_x  = x + (f32)mathematica_sinus((f64)u) * r;
        f32 locus_z  = z + (f32)mathematica_cosinus((f64)u) * r;

        si (!_idoneus(l, bonitas, locus_x, locus_z))
        {
            perge;
        }
        si (l->terra.gramen)
        {
            tegimen = l->terra.gramen(l->terra.contextus, locus_x,
                locus_z);
        }
        si (inventus && tegimen >= optimum)
        {
            perge;
        }
        inventus  = VERUM;
        optimum   = tegimen;
        locus->x  = locus_x;
        locus->z  = locus_z;
        si (tegimen <= GRAMEN_LEVE)
        {
            frange;
        }
    }
    si (inventus)
    {
        si (bonitas < 0.0f && l->terra.gramen)
        {
            _ad_aquam_descendere(l, locus, optimum);
        }
        locus->y = _altitudo(l, locus->x, locus->z);
    }
    redde inventus;
}

/* an alia avis hunc ramum iam teneat aut petat */
interior b32
_ramus_occupatus (
         constans Aves* a,
    constans AvisLocus* r)
{
    i32 k;

    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
    {
        constans Avis* b    = &a->aves[k];
                  f32  b_x  = b->sedes == AVIS_VOLAT ? b->ad.x : b->x;
                  f32  b_y  = b->sedes == AVIS_VOLAT ? b->ad.y : b->y;
                  f32  b_z  = b->sedes == AVIS_VOLAT ? b->ad.z : b->z;

        si (   b->vivit && _planum(b_x - r->x, b_z - r->z) < 0.7f
            && fabs((f64)(b_y - r->y)) < 0.8)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* ramus fortuitus inter eos quorum distantia a (x, z) in [imum,
 * summum] est et a persona saltem @tutum */
interior b32
_ramum_eligere (
                  Aves* a,
    constans AvesLocus* l,
                   f32  x,
                   f32  z,
                   f32  imum,
                   f32  summum,
                   f32  tutum,
             AvisLocus* locus)
{
    i32 inventi = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < l->ramorum; k++)
    {
        constans AvisLocus* r = &l->rami[k];
                       f32  d = _planum(r->x - x, r->z - z);

        si (   d < imum || d > summum
            || _planum(r->x - l->persona.x, r->z - l->persona.z) < tutum
            || _ramus_occupatus(a, r))
        {
            perge;
        }
        inventi++;
        si (sors_intra(&a->sors, inventi) == ZEPHYRUM)
        {
            *locus = *r;
        }
    }
    redde inventi > ZEPHYRUM;
}

/* truncus fortuitus, ut _ramum_eligere */
interior b32
_truncum_eligere (
                    Aves*  a,
      constans AvesLocus*  l,
                     f32   x,
                     f32   z,
                     f32   imum,
                     f32   summum,
                     f32   tutum,
    constans AvisTruncus** truncus)
{
    i32 inventi = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < l->truncorum; k++)
    {
        constans AvisTruncus* t = &l->trunci[k];
                         f32  d = _planum(t->x - x, t->z - z);

        si (   d < imum || d > summum
            || _planum(t->x - l->persona.x, t->z - l->persona.z)
                < tutum)
        {
            perge;
        }
        inventi++;
        si (sors_intra(&a->sors, inventi) == ZEPHYRUM)
        {
            *truncus = t;
        }
    }
    redde inventi > ZEPHYRUM;
}


/* ==================================================
 * Volatus
 * ================================================== */

interior vacuum
_evolare (
                  Aves* a,
    constans AvesLocus* l,
                  Avis* avis,
             AvisLocus  ad,
                   b32  in_ramum)
{
    f32 d_x       = ad.x - avis->x;
    f32 d_z       = ad.z - avis->z;
    f32 d         = _planum(d_x, d_z) + 0.001f;
    f32 obliquum  = _inter(a, -0.22f, 0.22f) * d;
    f32 altum     = _cogere(d * 0.14f, 0.5f, 3.5f);
    i32 k;

    avis->ab.x      = avis->x;
    avis->ab.y      = avis->y;
    avis->ab.z      = avis->z;
    avis->ad        = ad;
    avis->medium.x  = avis->x + d_x * 0.5f + d_z / d * obliquum;
    avis->medium.y  = (avis->y + ad.y) * 0.5f;
    avis->medium.z  = avis->z + d_z * 0.5f - d_x / d * obliquum;

    /* terra inter ambo: arcus supra eam surgat */
    per (k = I; k < VI; k++)
    {
        f32 u = (f32)k / 6.0f;
        f32 w = 1.0f - u;
        f32 x      = w * w * avis->ab.x + 2.0f * u * w * avis->medium.x
            + u * u * ad.x;
        f32 z      = w * w * avis->ab.z + 2.0f * u * w * avis->medium.z
            + u * u * ad.z;
        f32 linea  = avis->y + (ad.y - avis->y) * u;
        f32 opus   = (_altitudo(l, x, z) + SPATIUM_TERRAE - linea)
            / (4.0f * u * w);

        altum = opus > altum ? opus : altum;
    }
    avis->altum       = altum;
    avis->via         = d + 0.5f * (f32)fabs((f64)obliquum)
        + 0.3f * (f32)fabs((f64)(ad.y - avis->y));
    avis->emensa      = 0.0f;
    avis->in_ramum    = in_ramum;
    avis->in_truncum  = FALSUM;
    avis->sedes       = AVIS_VOLAT;
    avis->actus       = AVIS_QUIESCIT;
    avis->caput       = ZEPHYRUM;
    avis->quatit      = VERUM;
    avis->ala         = 0.0f;
    avis->pavor       = 0.0f;
    avis->iter_mora   = 0.0f;
    avis->mora        = _inter(a, 0.8f, 1.5f);
}

interior vacuum
_ad_truncum_evolare (
                    Aves* a,
      constans AvesLocus* l,
                    Avis* avis,
    constans AvisTruncus* t)
{
    AvisLocus ad;

    ad.x = t->x;
    ad.y = t->y;
    ad.z = t->z;
    _evolare(a, l, avis, ad, FALSUM);
    avis->in_truncum      = VERUM;
    avis->trunci_angulus  = t->angulus;
}

/* larus secundum litus: arcus sine descensu, qui ubi prior desiit
 * eadem directione pergit. Ultimus in litus descendit. FALSUM: litus
 * nusquam prope est */
interior b32
_litus_sequi (
                  Aves* a,
    constans AvesLocus* l,
                  Avis* avis)
{
          b32 volabat     = avis->sedes == AVIS_VOLAT;
          f32 inclinatio  = avis->inclinatio;
          f32 ala         = avis->ala;
          b32 quatit      = avis->quatit;
          f32 mora        = avis->mora;
          f32 d;
          f32 crescit;
    AvisLocus ad;

    si (!_humum_eligere(a, l, LITORIS, avis->x, avis->z, avis->angulus,
            volabat ? 1.0f : PI, 14.0f, 45.0f, &ad)
        && !_humum_eligere(a, l, LITORIS, avis->x, avis->z, 0.0f, PI,
            8.0f, 60.0f, &ad))
    {
        redde FALSUM;
    }
    si (avis->transitus > ZEPHYRUM)
    {
        avis->transitus--;
        ad.y += MARIS_ALTUM + _inter(a, -1.5f, 3.0f);
    }
    alioquin
    {
        avis->transitus = ZEPHYRUM;
    }
    _evolare(a, l, avis, ad, FALSUM);
    si (!volabat)
    {
        redde VERUM;
    }
    /* flexus lenis: curva a directione praesenti incipit */
    d = _planum(ad.x - avis->x, ad.z - avis->z) * 0.45f;
    avis->medium.x = avis->x
        + (f32)mathematica_sinus((f64)avis->angulus) * d;
    avis->medium.z = avis->z
        + (f32)mathematica_cosinus((f64)avis->angulus) * d;
    crescit            = _planum(avis->medium.x - avis->x,
        avis->medium.z
        - avis->z) + _planum(ad.x - avis->medium.x, ad.z
        - avis->medium.z);
    avis->via         = 0.5f * (crescit + d / 0.45f);
    avis->altum       = 0.0f;
    avis->inclinatio  = inclinatio;
    avis->ala         = ala;
    avis->quatit      = quatit;
    avis->mora        = mora;
    /* iam celeriter volat */
    avis->ab         = avis->medium;
    avis->ab.x       = avis->x;
    avis->ab.y       = avis->y;
    avis->ab.z       = avis->z;
    avis->iter_mora  = 1.0f;
    redde VERUM;
}

/* longe abit et ibi dimittitur */
interior vacuum
_abire (
                  Aves* a,
    constans AvesLocus* l,
                  Avis* avis,
                   f32  angulus,
                   f32  longe)
{
    AvisLocus ad;

    ad.x = avis->x + (f32)mathematica_sinus((f64)angulus) * longe;
    ad.z = avis->z + (f32)mathematica_cosinus((f64)angulus) * longe;
    ad.y = _altitudo(l, ad.x, ad.z) + 7.0f;
    _evolare(a, l, avis, ad, FALSUM);
    avis->abit = VERUM;
}

interior vacuum
_considere (
    Aves* a,
    Avis* avis)
{
    avis->x           = avis->ad.x;
    avis->y           = avis->ad.y;
    avis->z           = avis->ad.z;
    avis->elatio      = 0.0f;
    avis->inclinatio  = 0.0f;
    avis->quatit      = FALSUM;
    avis->sedes       = avis->in_truncum ? AVIS_IN_TRUNCO
        : avis->in_ramum ? AVIS_IN_RAMO : AVIS_IN_HUMO;
    avis->iter_mora  = 0.0f;
    avis->actus      = AVIS_QUIESCIT;
    avis->mora       = _inter(a, 0.5f, 1.6f);
    avis->labor       = avis->genus == AVIS_TURDUS
        ? avis->in_ramum ? _inter(a, 10.0f, 28.0f)
            : _inter(a, 25.0f, 80.0f)
        : avis->in_ramum ? _inter(a, 7.0f, 25.0f) : 0.0f;
    avis->morsus = avis->genus == AVIS_GARRULUS && !avis->in_ramum
        ? III + sors_intra(&a->sors, III) : ZEPHYRUM;
    commutatio (avis->genus)
    {
        casus AVIS_CARDINALIS:
            avis->labor = avis->in_ramum ? _inter(a, 12.0f, 35.0f)
                : _inter(a, 8.0f, 20.0f);
            frange;
        casus AVIS_CARDUELIS:
            avis->labor = _inter(a, 20.0f, 50.0f);
            frange;
        casus AVIS_PARUS:
            avis->labor  = _inter(a, 2.5f, 8.0f);
            avis->mora   = _inter(a, 0.2f, 0.8f);
            frange;
        casus AVIS_LARUS:
            avis->labor = _inter(a, 12.0f, 45.0f);
            frange;
        casus AVIS_PICUS:
            avis->angulus  = avis->trunci_angulus;
            avis->labor    = _inter(a, 18.0f, 45.0f);
            avis->mora     = _inter(a, 0.8f, 2.0f);
            frange;
        casus AVIS_TURDUS:
        casus AVIS_GARRULUS:
        casus AVIUM_GENERA:
        ordinarius:
            frange;
    }
}

/* altitudo volatus undantis; in initio et fine nulla */
interior f32
_unda (
    constans Avis* avis,
              f32  emensa)
{
     constans Natura* n = &NATURAE[avis->genus];
                 f32  s;

    si (!(n->unda > 0.0f))
    {
        redde 0.0f;
    }
    s = (f32)mathematica_sinus((f64)(emensa * PI / n->undae_via));
    redde n->unda * s * s * _cogere(emensa * 0.25f, 0.0f, 1.0f)
        * _cogere((avis->via - emensa) * 0.25f, 0.0f, 1.0f);
}

interior vacuum
_volare (
                  Aves* a,
    constans AvesLocus* l,
                  Avis* avis,
                   f32  dt)
{
    constans Natura* natura = &NATURAE[avis->genus];
                b32  volans = avis->iter_mora > 0.0f;
    f32 restat = avis->via - avis->emensa;
    f32 pars = _cogere(0.40f + avis->emensa * 0.30f, 0.0f, 1.0f);
    f32 finis = _cogere(0.30f + restat * 0.20f, 0.0f, 1.0f);
    f32 celeritas  = natura->volatus * (volans ? 1.0f : pars < finis
        || avis->transitus > ZEPHYRUM ? pars : finis);
    f32 prior_x = avis->x;
    f32 prior_y = avis->y;
    f32 prior_z = avis->z;
    f32 angulus = avis->angulus;
    f32 u;
    f32 w;
    f32 planum;
    f32 flexus;

    avis->emensa += celeritas * dt;
    si (avis->emensa >= avis->via)
    {
        si (avis->abit)
        {
            avis->vivit = FALSUM;
            redde;
        }
        si (   avis->genus == AVIS_LARUS && avis->ad.y > _altitudo(l,
            avis->ad.x, avis->ad.z) + 1.0f)
        {
            avis->x = avis->ad.x;
            avis->y = avis->ad.y;
            avis->z = avis->ad.z;
            si (_litus_sequi(a, l, avis))
            {
                redde;
            }
            _abire(a, l, avis, avis->angulus, 60.0f);
            redde;
        }
        _considere(a, avis);
        redde;
    }
    u = avis->emensa / avis->via;
    w = 1.0f - u;
    avis->x  = w * w * avis->ab.x + 2.0f * u * w * avis->medium.x
        + u * u * avis->ad.x;
    avis->z  = w * w * avis->ab.z + 2.0f * u * w * avis->medium.z
        + u * u * avis->ad.z;
    avis->y  = avis->ab.y + (avis->ad.y - avis->ab.y) * u
        + avis->altum * 4.0f * u * w + _unda(avis, avis->emensa);
    planum = _planum(avis->x - prior_x, avis->z - prior_z);
    si (planum > 0.0001f)
    {
        avis->angulus = (f32)mathematica_arcus_tangens(
            (f64)(avis->x - prior_x), (f64)(avis->z - prior_z));
    }
    flexus = avis->angulus - angulus;
    flexus -= 2.0f * PI * (f32)floor((f64)((flexus + PI)
        / (2.0f * PI)));
    /* initio subito vertitur: flexus ille non inclinat */
    flexus = _cogere(-flexus / dt * 0.45f, -0.7f, 0.7f);
    avis->inclinatio += (flexus - avis->inclinatio)
        * _cogere(5.0f * dt, 0.0f, 1.0f);
    avis->elatio += (_cogere((f32)mathematica_arcus_tangens(
        (f64)(avis->y - prior_y), (f64)(planum + 0.0001f)) * 0.7f,
        -0.7f,
        0.8f) + (restat < 1.5f ? 0.5f : 0.0f) - avis->elatio)
        * _cogere(7.0f * dt, 0.0f, 1.0f);

    /* turdus semper quatit; garrulus interdum, larus plerumque
     * labitur; undantes in ascensu quatiunt, in descensu alas
     * claudunt */
    avis->mora -= dt;
    si (natura->unda > 0.0f)
    {
        b32 quatiebat = avis->quatit;

        avis->quatit = restat < 3.0f || avis->emensa < 2.0f
            || _unda(avis, avis->emensa + 0.1f) >= _unda(avis,
                avis->emensa);
        si (   avis->genus == AVIS_CARDUELIS && avis->quatit
            && !quatiebat && _accidit(a, 0.3f))
        {
            _vocare(a, avis, VOX_CARDUELIS_VOLATUS);
        }
    }
    alioquin si (   !(natura->labitur_ab > 0.0f)
                 || (restat < 3.0f && avis->transitus == ZEPHYRUM)
                 || (avis->emensa < 4.0f && !volans))
    {
        avis->quatit = VERUM;
    }
    alioquin si (avis->mora <= 0.0f)
    {
        avis->quatit  = !avis->quatit;
        avis->mora    = avis->quatit ? _inter(a, 0.6f, 1.3f)
            : _inter(a, natura->labitur_ab, natura->labitur_ad);
        si (avis->genus == AVIS_LARUS && _accidit(a, 0.07f))
        {
            _vocare(a, avis, VOX_LARI_CLAMOR);
        }
    }
    si (avis->quatit)
    {
        avis->ala += dt * natura->ictus
            * (avis->emensa < 3.0f || restat < 2.0f ? 1.35f : 1.0f);
        avis->ala -= (f32)floor((f64)avis->ala);
    }
}


/* ==================================================
 * Metus
 * ================================================== */

/* genera praeter turdum et garrulum */
interior vacuum
_novi_fugere (
                  Aves* a,
    constans AvesLocus* l,
                  Avis* avis,
                   f32  angulus,
                   f32  tutum)
{
    constans AvisTruncus* truncus;
                    Avis* socia;
               AvisLocus  ad;
                     i32  k;

    si (avis->genus == AVIS_LARUS)
    {
        si (_accidit(a, 0.5f))
        {
            _vocare(a, avis, VOX_LARI_CLAMOR);
        }
        avis->angulus    = angulus;
        avis->transitus  = I + sors_intra(&a->sors, III);
        si (!_litus_sequi(a, l, avis))
        {
            _abire(a, l, avis, angulus, 60.0f);
        }
        redde;
    }
    si (avis->genus == AVIS_PICUS)
    {
        _vocare(a, avis, VOX_PICI_VOCATIO);
        si (_truncum_eligere(a, l, avis->x, avis->z, 9.0f, 40.0f, tutum,
            &truncus))
        {
            _ad_truncum_evolare(a, l, avis, truncus);
            redde;
        }
    }
    si (avis->genus == AVIS_CARDUELIS)
    {
        /* grex totus simul surgit */
        _vocare(a, avis, VOX_CARDUELIS_VOLATUS);
        si (_humum_eligere(a, l, PRATUM, avis->x, avis->z, angulus,
            0.8f, 14.0f, 28.0f, &ad))
        {
            a->greges[AVIS_CARDUELIS].sedes = ad;
            per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
            {
                socia = &a->aves[k];
                si (   socia        != avis && socia->vivit
                    && socia->genus == AVIS_CARDUELIS
                    && socia->sedes == AVIS_IN_HUMO)
                {
                    socia->iter_mora = _inter(a, 0.05f, 0.5f);
                }
            }
            _evolare(a, l, avis, ad, FALSUM);
            redde;
        }
    }
    si (   (avis->genus == AVIS_PARUS || avis->genus == AVIS_CARDINALIS)
        && _ramum_eligere(a, l, avis->x, avis->z, 7.0f, 34.0f, tutum,
            &ad))
    {
        si (avis->genus == AVIS_PARUS)
        {
            _vocare(a, avis, VOX_PARI_VOCATIO);
            a->greges[AVIS_PARUS].sedes = ad;
        }
        _evolare(a, l, avis, ad, VERUM);
        redde;
    }
    _abire(a, l, avis, angulus, 45.0f);
}

interior vacuum
_fugere (
                  Aves* a,
    constans AvesLocus* l,
                  Avis* avis)
{
          f32 angulus = (f32)mathematica_arcus_tangens(
              (f64)(avis->x - l->persona.x),
              (f64)(avis->z - l->persona.z));
          f32 tutum = _planum(avis->x - l->persona.x,
              avis->z - l->persona.z) + 8.0f;
    AvisLocus ad;

    avis->glans = FALSUM;
    si (avis->genus > AVIS_GARRULUS)
    {
        _novi_fugere(a, l, avis, angulus, tutum);
        redde;
    }
    _vocare(a, avis, avis->genus == AVIS_TURDUS ? VOX_TURDI_METUS
        : VOX_GARRULI_CLAMOR);
    si (   (avis->genus == AVIS_GARRULUS || _accidit(a, 0.35f))
        && _ramum_eligere(a, l, avis->x, avis->z, 9.0f, 34.0f, tutum,
            &ad))
    {
        _evolare(a, l, avis, ad, VERUM);
        si (avis->genus == AVIS_GARRULUS)
        {
            /* grex sequitur */
            a->greges[AVIS_GARRULUS].sedes = ad;
        }
        redde;
    }
    si (   avis->genus == AVIS_TURDUS
        && _humum_eligere(a, l, PRATUM, avis->x, avis->z, angulus, 0.8f,
            13.0f, 26.0f, &ad))
    {
        _evolare(a, l, avis, ad, FALSUM);
        redde;
    }
    _abire(a, l, avis, angulus, 45.0f);
}

/* VERUM: metus consilia cetera vincit */
interior b32
_timere (
                  Aves* a,
    constans AvesMores* m,
    constans AvesLocus* l,
                  Avis* avis,
                   f32  dt)
{
    f32 d_x  = avis->x - l->persona.x;
    f32 d_y  = avis->y - l->persona.y;
    f32 d_z  = avis->z - l->persona.z;
    f32 d    = (f32)sqrt((f64)(d_x * d_x + d_y * d_y + d_z * d_z));
    f32 metus  = _metus(m, avis->genus) * (0.45f
        + 0.55f * _cogere(l->celeritas
        / CURSUS_PERSONAE, 0.0f, 2.0f));

    si (avis->sedes == AVIS_IN_RAMO)
    {
        metus *= 0.7f;
    }
    si (avis->pavor > 0.0f)
    {
        avis->pavor -= dt;
        si (avis->pavor <= 0.0f)
        {
            _fugere(a, l, avis);
        }
        redde VERUM;
    }
    si (d < metus)
    {
        /* non omnes simul */
        avis->pavor = _inter(a, 0.02f, 0.35f);
        redde VERUM;
    }
    si (   d < metus * 1.5f && avis->genus == AVIS_TURDUS
        && avis->sedes == AVIS_IN_HUMO && avis->actus != AVIS_CURRIT)
    {
        /* primum pedibus recedit */
        avis->angulus  = (f32)mathematica_arcus_tangens((f64)d_x,
            (f64)d_z) + _inter(a, -0.6f, 0.6f);
        avis->actus  = AVIS_CURRIT;
        avis->caput  = ZEPHYRUM;
        avis->mora   = _inter(a, 0.4f, 0.9f);
    }
    redde FALSUM;
}


/* ==================================================
 * In humo et in ramo
 * ================================================== */

interior vacuum
_quiescere (
    Aves* a,
    Avis* avis,
     f32  imum,
     f32  summum)
{
    avis->actus  = AVIS_QUIESCIT;
    avis->mora   = _inter(a, imum, summum);
    /* caput saepe vertit */
    avis->caput  = _accidit(a, 0.45f) ? ZEPHYRUM
        : _accidit(a, 0.5f) ? I : -I;
}

interior vacuum
_clamare (
            Aves* a,
            Avis* avis,
    AvisVoxGenus  genus,
             f32  mora)
{
    avis->actus  = AVIS_CLAMAT;
    avis->mora   = mora;
    avis->caput  = ZEPHYRUM;
    _vocare(a, avis, genus);
}

/* pauci passus; FALSUM: nihil idoneum ante eum est */
interior b32
_currere (
                  Aves* a,
    constans AvesLocus* l,
                  Avis* avis,
                   f32  bonitas,
                   f32  mora)
{
          f32 celeritas  = NATURAE[avis->genus].cursus;
          f32 longe      = mora * celeritas;
    AvisLocus ad;

    si (!_humum_eligere(a, l, bonitas, avis->x, avis->z, avis->angulus,
        1.3f, longe, longe + 0.01f, &ad))
    {
        avis->angulus += 2.2f;
        redde FALSUM;
    }
    avis->angulus  = (f32)mathematica_arcus_tangens(
        (f64)(ad.x - avis->x), (f64)(ad.z - avis->z));
    avis->actus  = AVIS_CURRIT;
    avis->mora   = mora;
    avis->caput  = ZEPHYRUM;
    redde VERUM;
}

interior vacuum
_turdus_in_humo (
                  Aves* a,
    constans AvesLocus* l,
                  Avis* avis)
{
          f32 vermes = l->tempus_anni == III ? 0.0f
              : 0.13f + 0.32f * l->umor;
    AvisLocus ad;

    si (avis->actus == AVIS_PETIT && _accidit(a, vermes))
    {
        avis->actus  = AVIS_TRAHIT;
        avis->mora   = _inter(a, 0.9f, 2.2f);
        redde;
    }
    si (   avis->actus == AVIS_CURRIT || avis->actus == AVIS_PETIT
        || avis->actus == AVIS_TRAHIT)
    {
        /* currit, tum subito stat: mos turdi */
        _quiescere(a, avis, 0.6f, 2.4f);
        redde;
    }
    si (   (avis->labor <= 0.0f || (_chorus(l->hora)
            && _accidit(a, 0.12f)))
        && _ramum_eligere(a, l, avis->x, avis->z, 4.0f, 32.0f, 6.0f,
            &ad))
    {
        _evolare(a, l, avis, ad, VERUM);
        redde;
    }
    si (_accidit(a, 0.42f))
    {
        avis->actus  = AVIS_PETIT;
        avis->mora   = _inter(a, 0.25f, 0.45f);
        avis->caput  = ZEPHYRUM;
    }
    alioquin si (   !_accidit(a, 0.8f)
                 || !_currere(a, l, avis, PRATUM * 0.6f, _inter(a, 0.3f,
                 0.95f)))
    {
        _quiescere(a, avis, 0.5f, 1.6f);
    }
}

interior vacuum
_turdus_in_ramo (
                  Aves* a,
    constans AvesLocus* l,
                  Avis* avis)
{
    hic_manens constans f32 CANTUS[IV]  = { 0.4f, 0.28f, 0.08f, 0.0f };
          b32 chorus                    = _chorus(l->hora);
          f32 pars                      = 0.0f;
    AvisLocus ad;

    si (!l->tempestas)
    {
        pars = CANTUS[l->tempus_anni % IV] * (chorus ? 2.0f : 1.0f);
    }
    si (avis->actus == AVIS_CLAMAT)
    {
        _quiescere(a, avis, 0.7f, 2.0f);
        redde;
    }
    si (   avis->labor <= 0.0f && !(chorus && _accidit(a, 0.7f))
        && _humum_eligere(a, l, PRATUM, avis->x, avis->z, 0.0f, PI,
            4.0f, 26.0f, &ad)
        && _planum(ad.x - l->persona.x, ad.z - l->persona.z) > 9.0f)
    {
        _evolare(a, l, avis, ad, FALSUM);
        redde;
    }
    si (_accidit(a, pars))
    {
        _clamare(a, avis, VOX_TURDI_CANTUS, CANTUS_MORA);
        redde;
    }
    si (_accidit(a, 0.15f))
    {
        avis->angulus += _inter(a, -1.4f, 1.4f);
    }
    _quiescere(a, avis, 0.8f, 2.5f);
}

/* salit, fodit, glandem ponit, tegit, abit */
interior vacuum
_garrulus_in_humo (
                  Aves* a,
    constans AvesLocus* l,
                  Avis* avis)
{
    AvisLocus ad;

    si (avis->morsus == ZEPHYRUM)
    {
        si (_ramum_eligere(a, l, avis->x, avis->z, 2.0f, 30.0f, 5.0f,
            &ad))
        {
            _evolare(a, l, avis, ad, VERUM);
            redde;
        }
        _abire(a, l, avis, avis->angulus, 45.0f);
        redde;
    }
    si (avis->actus == AVIS_PETIT)
    {
        avis->morsus--;
        si (avis->morsus == I)
        {
            avis->glans = FALSUM;
        }
        _quiescere(a, avis, 0.25f, 0.8f);
        redde;
    }
    si (   avis->actus == AVIS_QUIESCIT && avis->morsus > II
        && _accidit(a, 0.5f)
        && _currere(a, l, avis, SOLUM_ULLUM, _inter(a, 0.4f, 0.8f)))
    {
        redde;
    }
    avis->actus  = AVIS_PETIT;
    avis->mora   = _inter(a, 0.3f, 0.6f);
    avis->caput  = ZEPHYRUM;
}

interior vacuum
_garrulus_in_ramo (
                  Aves* a,
    constans AvesLocus* l,
                  Avis* avis)
{
    hic_manens constans f32 GLANDES[IV] = { 0.25f, 0.25f, 0.85f,
        0.45f };
    AvisLocus ad;

    si (avis->actus == AVIS_CLAMAT)
    {
        _quiescere(a, avis, 0.5f, 1.8f);
        redde;
    }
    si (   avis->labor <= 0.0f
        && _humum_eligere(a, l, SOLUM_ULLUM, avis->x, avis->z, 0.0f, PI,
            2.0f, 11.0f, &ad)
        && _planum(ad.x - l->persona.x, ad.z - l->persona.z) > 8.5f)
    {
        avis->glans = _accidit(a, GLANDES[l->tempus_anni % IV]);
        _evolare(a, l, avis, ad, FALSUM);
        redde;
    }
    si (!l->tempestas && _accidit(a, 0.13f))
    {
        _clamare(a, avis, VOX_GARRULI_CLAMOR, 0.9f);
        redde;
    }
    si (!l->tempestas && _accidit(a, 0.05f))
    {
        _clamare(a, avis, VOX_GARRULI_CAMPANA, 0.8f);
        redde;
    }
    si (_accidit(a, 0.3f))
    {
        avis->angulus += _inter(a, -1.8f, 1.8f);
    }
    _quiescere(a, avis, 0.5f, 2.2f);
}

/* ramum aut humum circa arborem suam tenet */
interior vacuum
_cardinalis_agere (
                  Aves* a,
    constans AvesLocus* l,
                  Avis* avis)
{
    hic_manens constans f32 CANTUS[IV] = { 0.24f, 0.15f, 0.04f, 0.04f };
                        b32 in_ramo = avis->sedes == AVIS_IN_RAMO;
                  AvisLocus ad;

    si (avis->labor <= 0.0f)
    {
        si (   in_ramo && _accidit(a, 0.45f)
            && _humum_eligere(a, l, SOLUM_ULLUM, avis->x, avis->z, 0.0f,
                PI, 2.0f, 11.0f, &ad)
            && _planum(ad.x - l->persona.x, ad.z - l->persona.z) > 8.0f)
        {
            _evolare(a, l, avis, ad, FALSUM);
            redde;
        }
        si (_ramum_eligere(a, l, avis->x, avis->z, 2.0f, 26.0f, 5.0f,
            &ad))
        {
            _evolare(a, l, avis, ad, VERUM);
            redde;
        }
        avis->labor = 5.0f;
    }
    si (!in_ramo)
    {
        si (avis->actus == AVIS_QUIESCIT && _accidit(a, 0.45f))
        {
            avis->actus  = AVIS_PETIT;
            avis->mora   = _inter(a, 0.3f, 0.6f);
            avis->caput  = ZEPHYRUM;
            redde;
        }
        si (   avis->actus == AVIS_QUIESCIT && _accidit(a, 0.5f)
            && _currere(a, l, avis, SOLUM_ULLUM, _inter(a, 0.3f, 0.7f)))
        {
            redde;
        }
        _quiescere(a, avis, 0.4f, 1.5f);
        redde;
    }
    si (   avis->actus != AVIS_CLAMAT && !l->tempestas
        && _accidit(a, CANTUS[l->tempus_anni % IV]
            * (_chorus(l->hora) ? 1.7f : 1.0f)))
    {
        _clamare(a, avis, VOX_CARDINALIS_CANTUS, 2.5f);
        redde;
    }
    si (_accidit(a, 0.2f))
    {
        avis->angulus += _inter(a, -1.6f, 1.6f);
    }
    _quiescere(a, avis, 0.7f, 2.4f);
}

/* numquam diu quietus: de ramo in ramum prope gregem */
interior vacuum
_parus_agere (
                  Aves* a,
    constans AvesLocus* l,
                  Avis* avis)
{
    AvisLocus ad;

    si (   avis->labor <= 0.0f
        && _ramum_eligere(a, l, a->greges[AVIS_PARUS].sedes.x,
            a->greges[AVIS_PARUS].sedes.z, 0.0f, 7.0f, 3.0f, &ad))
    {
        _evolare(a, l, avis, ad, VERUM);
        redde;
    }
    si (avis->actus != AVIS_CLAMAT && !l->tempestas)
    {
        si (_accidit(a, 0.045f))
        {
            _clamare(a, avis, VOX_PARI_VOCATIO, 1.0f);
            redde;
        }
        si (_accidit(a, l->tempus_anni == ZEPHYRUM ? 0.05f : 0.01f))
        {
            _clamare(a, avis, VOX_PARI_CANTUS, 1.0f);
            redde;
        }
    }
    si (_accidit(a, 0.25f))
    {
        avis->actus  = AVIS_PETIT;
        avis->mora   = _inter(a, 0.2f, 0.5f);
        avis->caput  = ZEPHYRUM;
        redde;
    }
    si (_accidit(a, 0.45f))
    {
        avis->angulus += _inter(a, -2.6f, 2.6f);
    }
    _quiescere(a, avis, 0.2f, 0.9f);
}

interior vacuum
_carduelis_agere (
                  Aves* a,
    constans AvesLocus* l,
                  Avis* avis)
{
    si (avis->actus == AVIS_QUIESCIT && _accidit(a, 0.6f))
    {
        avis->actus  = AVIS_PETIT;
        avis->mora   = _inter(a, 0.3f, 0.9f);
        avis->caput  = ZEPHYRUM;
        redde;
    }
    si (   avis->actus != AVIS_CURRIT && _accidit(a, 0.3f)
        && _currere(a, l, avis, PRATUM * 0.6f, _inter(a, 0.25f, 0.6f)))
    {
        redde;
    }
    _quiescere(a, avis, 0.3f, 1.3f);
}

interior vacuum
_larus_agere (
                  Aves* a,
    constans AvesLocus* l,
                  Avis* avis)
{
    si (avis->labor <= 0.0f)
    {
        avis->transitus = I + sors_intra(&a->sors, V);
        si (_litus_sequi(a, l, avis))
        {
            redde;
        }
        avis->transitus  = ZEPHYRUM;
        avis->labor      = 10.0f;
    }
    si (avis->actus != AVIS_CLAMAT && _accidit(a, 0.05f))
    {
        _clamare(a, avis, VOX_LARI_CLAMOR, 3.2f);
        redde;
    }
    si (avis->actus == AVIS_QUIESCIT && _accidit(a, 0.15f))
    {
        avis->actus  = AVIS_PETIT;
        avis->mora   = _inter(a, 0.4f, 0.8f);
        avis->caput  = ZEPHYRUM;
        redde;
    }
    si (   avis->actus != AVIS_CURRIT && _accidit(a, 0.35f)
        && _currere(a, l, avis, LITORIS, _inter(a, 0.8f, 2.4f)))
    {
        redde;
    }
    _quiescere(a, avis, 1.0f, 3.5f);
}

interior vacuum
_picus_agere (
                  Aves* a,
    constans AvesLocus* l,
                  Avis* avis)
{
    constans AvisTruncus* truncus;

    si (avis->labor <= 0.0f)
    {
        si (_truncum_eligere(a, l, avis->x, avis->z, 4.0f, 32.0f, 7.0f,
            &truncus))
        {
            si (_accidit(a, 0.4f))
            {
                _vocare(a, avis, VOX_PICI_VOCATIO);
            }
            _ad_truncum_evolare(a, l, avis, truncus);
            redde;
        }
        avis->labor = 8.0f;
    }
    si (avis->actus == AVIS_QUIESCIT && !l->tempestas)
    {
        si (_accidit(a, 0.13f))
        {
            avis->actus  = AVIS_TUNDIT;
            avis->mora   = TYMPANI_MORA;
            _vocare(a, avis, VOX_PICI_TYMPANUM);
            redde;
        }
        si (_accidit(a, 0.05f))
        {
            _vocare(a, avis, VOX_PICI_VOCATIO);
        }
    }
    si (avis->actus == AVIS_QUIESCIT && _accidit(a, 0.4f))
    {
        avis->actus  = AVIS_PETIT;
        avis->mora   = _inter(a, 0.6f, 1.6f);
        redde;
    }
    si (   avis->actus != AVIS_CURRIT && _accidit(a, 0.4f)
        && avis->y < avis->ad.y + 0.8f)
    {
        avis->actus  = AVIS_CURRIT;
        avis->mora   = _inter(a, 0.15f, 0.4f);
        redde;
    }
    avis->actus  = AVIS_QUIESCIT;
    avis->mora   = _inter(a, 0.6f, 2.0f);
}

interior vacuum
_sedere (
                  Aves* a,
    constans AvesMores* m,
    constans AvesLocus* l,
                  Avis* avis,
                   f32  dt)
{
    b32 nox = _nox(l->hora);

    si (_timere(a, m, l, avis, dt))
    {
        redde;
    }
    si (avis->iter_mora > 0.0f)
    {
        AvisLocus ad;

        avis->iter_mora -= dt;
        si (avis->iter_mora <= 0.0f)
        {
            constans AvisLocus* sedes = &a->greges[avis->genus].sedes;

            avis->iter_mora = 0.0f;
            si (avis->genus == AVIS_CARDUELIS)
            {
                si (_humum_eligere(a, l, PRATUM * 0.6f, sedes->x,
                    sedes->z, 0.0f, PI, 0.5f, 5.0f, &ad))
                {
                    _evolare(a, l, avis, ad, FALSUM);
                    redde;
                }
            }
            alioquin si (_ramum_eligere(a, l, sedes->x, sedes->z, 0.0f,
                         avis->genus
                             == AVIS_PARUS ? 7.0f : GREGIS_RADIUS, 0.0f,
                         &ad))
            {
                si (_accidit(a, 0.4f))
                {
                    _vocare(a, avis, avis->genus == AVIS_PARUS
                        ? VOX_PARI_VOCATIO : VOX_GARRULI_CLAMOR);
                }
                _evolare(a, l, avis, ad, VERUM);
                redde;
            }
        }
    }
    si (avis->actus == AVIS_CURRIT && avis->sedes == AVIS_IN_TRUNCO)
    {
        avis->y += NATURAE[avis->genus].cursus * dt;
    }
    alioquin si (avis->actus == AVIS_CURRIT)
    {
        f32 passus = NATURAE[avis->genus].cursus * dt;
        f32 x = avis->x + (f32)mathematica_sinus((f64)avis->angulus)
            * passus;
        f32 z = avis->z + (f32)mathematica_cosinus((f64)avis->angulus)
            * passus;

        avis->x = x;
        avis->z = z;
        avis->y = _altitudo(l, x, z);
    }
    avis->labor  -= dt;
    avis->mora   -= dt;
    si (avis->mora > 0.0f)
    {
        redde;
    }
    si (nox)
    {
        /* dormit ubi sedet; e conspectu dimittetur */
        avis->actus  = AVIS_QUIESCIT;
        avis->caput  = ZEPHYRUM;
        avis->mora   = 4.0f;
        redde;
    }
    commutatio (avis->genus)
    {
        casus AVIS_CARDINALIS:
            _cardinalis_agere(a, l, avis);
            redde;
        casus AVIS_CARDUELIS:
            _carduelis_agere(a, l, avis);
            redde;
        casus AVIS_PARUS:
            _parus_agere(a, l, avis);
            redde;
        casus AVIS_LARUS:
            _larus_agere(a, l, avis);
            redde;
        casus AVIS_PICUS:
            _picus_agere(a, l, avis);
            redde;
        casus AVIS_TURDUS:
        casus AVIS_GARRULUS:
        casus AVIUM_GENERA:
        ordinarius:
            frange;
    }
    si (avis->genus == AVIS_TURDUS)
    {
        si (avis->sedes == AVIS_IN_HUMO)
        {
            _turdus_in_humo(a, l, avis);
            redde;
        }
        _turdus_in_ramo(a, l, avis);
        redde;
    }
    si (avis->sedes == AVIS_IN_HUMO)
    {
        _garrulus_in_humo(a, l, avis);
        redde;
    }
    _garrulus_in_ramo(a, l, avis);
}


/* ==================================================
 * Copia
 * ================================================== */

/* an persona hunc locum fere spectet */
interior b32
_in_conspectu (
    constans AvesLocus* l,
                   f32  x,
                   f32  z)
{
    f32 d_x  = x - l->persona.x;
    f32 d_z  = z - l->persona.z;
    f32 d    = _planum(d_x, d_z) + 0.001f;

    redde (d_x * l->ante_x + d_z * l->ante_z) / d > 0.45f;
}

/* socia eiusdem generis, ut greges laxi fiant, aut NIHIL */
interior constans Avis*
_socia (
         Aves* a,
    AvisGenus  genus)
{
    constans Avis* s = NIHIL;
              i32  n = ZEPHYRUM;
              i32  k;

    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
    {
        si (   a->aves[k].vivit && a->aves[k].genus == genus
            && a->aves[k].sedes == AVIS_IN_HUMO)
        {
            n++;
            si (sors_intra(&a->sors, n) == ZEPHYRUM)
            {
                s = &a->aves[k];
            }
        }
    }
    redde s;
}

/* ubi avis nova primum sedeat */
interior b32
_locum_nascendi_eligere (
                     Aves* a,
       constans AvesMores* m,
       constans AvesLocus* l,
                AvisGenus  genus,
                AvisLocus* ad,
    constans AvisTruncus** truncus)
{
    constans AvesGrex* grex   = &a->greges[genus];
        constans Avis* socia  = NIHIL;
                  f32  prope;
                  f32  procul;

    prope   = m->radius * NATURAE[genus].longe * PROPE_GARRULI;
    procul  = m->radius * NATURAE[genus].longe * PROCUL_GARRULI;
    si (genus == AVIS_PICUS)
    {
        si (!_truncum_eligere(a, l, l->persona.x, l->persona.z, prope,
            procul, 0.0f, truncus))
        {
            redde FALSUM;
        }
        ad->x = (*truncus)->x;
        ad->y = (*truncus)->y;
        ad->z = (*truncus)->z;
        redde VERUM;
    }
    si (genus == AVIS_CARDINALIS)
    {
        redde _ramum_eligere(a, l, l->persona.x, l->persona.z, prope,
            procul, 0.0f, ad);
    }
    si (genus == AVIS_PARUS)
    {
        redde grex->sedes_nota
            ? _ramum_eligere(a, l, grex->sedes.x, grex->sedes.z, 0.0f,
                7.0f, _metus(m, genus), ad)
            : _ramum_eligere(a, l, l->persona.x, l->persona.z, prope,
                procul, 0.0f, ad);
    }
    si (genus == AVIS_CARDUELIS && grex->sedes_nota)
    {
        redde _humum_eligere(a, l, PRATUM, grex->sedes.x, grex->sedes.z,
            0.0f, PI, 0.5f, 5.0f, ad);
    }
    si (genus == AVIS_LARUS && _accidit(a, 0.6f))
    {
        socia = _socia(a, genus);
    }
    si (socia)
    {
        redde _humum_eligere(a, l, LITORIS, socia->x, socia->z, 0.0f,
            PI,
            2.0f, 9.0f, ad);
    }
    si (_humum_eligere(a, l, genus == AVIS_LARUS ? LITORIS : PRATUM,
        l->persona.x, l->persona.z, 0.0f, PI, prope, procul, ad))
    {
        redde VERUM;
    }
    /* litus prope deest: longius quaeritur */
    redde genus == AVIS_LARUS && _humum_eligere(a, l, LITORIS,
        l->persona.x, l->persona.z, 0.0f, PI, procul,
        procul * LARI_LONGE,
        ad);
}

interior b32
_nasci (
                  Aves* a,
    constans AvesMores* m,
    constans AvesLocus* l,
             AvisGenus  genus)
{
    constans AvisTruncus* truncus  = NIHIL;
                AvesGrex* grex     = &a->greges[genus];
                    Avis* avis     = NIHIL;
               AvisLocus  ad;
                     b32  inventus;
                     f32  d;
                     i32  k;

    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE && !avis; k++)
    {
        avis = a->aves[k].vivit ? NIHIL : &a->aves[k];
    }
    si (!avis)
    {
        redde FALSUM;
    }
    si (genus == AVIS_TURDUS)
    {
        constans Avis* socia = _accidit(a, 0.55f) ? _socia(a, genus)
            : NIHIL;

        inventus = socia
            ? _humum_eligere(a, l, PRATUM, socia->x, socia->z, 0.0f, PI,
                3.0f, 9.0f, &ad)
            : _humum_eligere(a, l, PRATUM, l->persona.x, l->persona.z,
                0.0f, PI, m->radius * PROPE_TURDI,
                m->radius * PROCUL_TURDI, &ad);
    }
    alioquin si (genus != AVIS_GARRULUS)
    {
        inventus = _locum_nascendi_eligere(a, m, l, genus, &ad,
            &truncus);
    }
    alioquin
    {
        inventus = grex->sedes_nota
            ? _ramum_eligere(a, l, grex->sedes.x, grex->sedes.z, 0.0f,
                GREGIS_RADIUS, m->metus_garruli, &ad)
            : _ramum_eligere(a, l, l->persona.x, l->persona.z,
                m->radius * PROPE_GARRULI, m->radius * PROCUL_GARRULI,
                0.0f, &ad);
    }
    si (!inventus)
    {
        /* grex in locum sine ramis venit: alibi iterum incipiat */
        grex->sedes_nota = FALSUM;
        redde FALSUM;
    }
    d = _planum(ad.x - l->persona.x, ad.z - l->persona.z);
    si (d < m->metus_turdi * 1.6f)
    {
        redde FALSUM;
    }
    memset(avis, ZEPHYRUM, magnitudo(*avis));
    avis->vivit    = VERUM;
    avis->genus    = genus;
    avis->angulus  = _inter(a, -PI, PI);
    avis->aetas    = _inter(a, 0.0f, 10.0f);
    si (_gregalis(genus))
    {
        grex->sedes_nota  = VERUM;
        grex->sedes       = aves_numerus(a, genus) == I ? ad
            : grex->sedes;
    }
    si (a->inceptae && _in_conspectu(l, ad.x, ad.z))
    {
        /* extra conspectum surgit et advolat */
        /* grex ab eodem latere venit */
        f32 latus = _gregalis(genus)
            ? ((i32)(grex->sedes.x + 65536.0f) % II ? 1.0f : -1.0f)
            : _accidit(a, 0.5f) ? 1.0f : -1.0f;
        f32 longe = m->radius * 1.5f;

        avis->x = l->persona.x + l->ante_z * latus * longe;
        avis->z = l->persona.z - l->ante_x * latus * longe;
        avis->y = _altitudo(l, avis->x, avis->z) + 6.0f;
        si (truncus)
        {
            _ad_truncum_evolare(a, l, avis, truncus);
            redde VERUM;
        }
        _evolare(a, l, avis, ad, genus == AVIS_GARRULUS
            || genus == AVIS_CARDINALIS || genus == AVIS_PARUS);
        redde VERUM;
    }
    avis->ad        = ad;
    avis->in_ramum  = genus == AVIS_GARRULUS || genus == AVIS_CARDINALIS
        || genus == AVIS_PARUS;
    si (truncus)
    {
        avis->in_truncum      = VERUM;
        avis->trunci_angulus  = truncus->angulus;
    }
    _considere(a, avis);
    /* labores non simul finiantur */
    avis->labor *= _inter(a, 0.3f, 1.0f);
    redde VERUM;
}

/* grex alio transit, unus post alium; cardueles fere simul */
interior vacuum
_gregem_movere (
                  Aves* a,
    constans AvesMores* m,
    constans AvesLocus* l,
             AvisGenus  genus,
                   f32  dt)
{
     AvesGrex* grex   = &a->greges[genus];
          f32  metus  = _metus(m, genus);
          f32  mora   = 0.05f;
          b32  inventus;
    AvisLocus  ad;
          i32  k;

    grex->iter -= dt;
    si (grex->iter > 0.0f || !grex->sedes_nota)
    {
        redde;
    }
    grex->iter = genus == AVIS_PARUS ? _inter(a, 9.0f, 22.0f)
        : _inter(a, 18.0f, 45.0f);
    si (aves_numerus(a, genus) == ZEPHYRUM)
    {
        redde;
    }
    inventus = genus == AVIS_CARDUELIS
        ? _humum_eligere(a, l, PRATUM, l->persona.x, l->persona.z, 0.0f,
            PI, metus * 1.5f, m->radius * PROCUL_GARRULI, &ad)
        : _ramum_eligere(a, l, l->persona.x, l->persona.z, metus * 1.2f,
            m->radius * PROCUL_GARRULI, metus, &ad);
    si (!inventus || _planum(ad.x - grex->sedes.x, ad.z - grex->sedes.z)
        < GREGIS_RADIUS)
    {
        redde;
    }
    grex->sedes = ad;
    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
    {
        Avis* avis = &a->aves[k];

        si (   avis->vivit && avis->genus == genus
            && avis->sedes == (genus == AVIS_CARDUELIS ? AVIS_IN_HUMO
                : AVIS_IN_RAMO))
        {
            avis->iter_mora  = mora;
            mora             += genus == AVIS_CARDUELIS ? _inter(a,
                0.05f, 0.35f) : _inter(a, 0.7f, 2.2f);
        }
    }
}

interior vacuum
_copiam_curare (
                  Aves* a,
    constans AvesMores* m,
    constans AvesLocus* l,
                   f32  dt)
{
    i32 genus;
    i32 k;

    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
    {
        Avis* avis = &a->aves[k];

        si (   avis->vivit && _planum(avis->x - l->persona.x,
            avis->z - l->persona.z) > m->radius * DIMISSIO
                * NATURAE[avis->genus].longe)
        {
            avis->vivit = FALSUM;
        }
    }
    a->nasci_mora -= dt;
    si (a->nasci_mora > 0.0f)
    {
        redde;
    }
    a->nasci_mora = NASCENDI_MORA;
    per (genus = ZEPHYRUM; genus < (i32)AVIUM_GENERA; genus++)
    {
        i32 petitae  = aves_petitae(m, (AvisGenus)genus, l->tempus_anni,
            l->hora);
        i32 adsunt   = aves_numerus(a, (AvisGenus)genus);

        si (adsunt == ZEPHYRUM)
        {
            a->greges[genus].sedes_nota = FALSUM;
        }
        si (adsunt < petitae)
        {
            /* initio omnes simul, postea singulae */
            i32 vices = a->inceptae ? I : (petitae - adsunt) * II;

            per (k = ZEPHYRUM; k < vices
                && aves_numerus(a, (AvisGenus)genus) < petitae; k++)
            {
                (vacuum)_nasci(a, m, l, (AvisGenus)genus);
            }
        }
        per (k = ZEPHYRUM; adsunt > petitae && k < AVIUM_MAXIMAE; k++)
        {
            /* superflua: sine teste dimittitur, una per vicem */
            Avis* avis = &a->aves[k];

            si (   avis->vivit && (i32)avis->genus == genus
                && avis->sedes != AVIS_VOLAT
                && !_in_conspectu(l, avis->x, avis->z))
            {
                avis->vivit = FALSUM;
                frange;
            }
        }
    }
    a->inceptae = VERUM;
}

vacuum
aves_gradi (
                  Aves* a,
    constans AvesMores* mores,
    constans AvesLocus* locus,
                   f32  dt)
{
    i32 k;

    si (!(dt > 0.0f))
    {
        redde;
    }
    dt = dt > DT_MAXIMUM ? DT_MAXIMUM : dt;
    _copiam_curare(a, mores, locus, dt);
    _gregem_movere(a, mores, locus, AVIS_GARRULUS, dt);
    _gregem_movere(a, mores, locus, AVIS_PARUS, dt);
    _gregem_movere(a, mores, locus, AVIS_CARDUELIS, dt);
    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
    {
        Avis* avis = &a->aves[k];

        si (!avis->vivit)
        {
            perge;
        }
        avis->aetas += dt;
        si (avis->sedes == AVIS_VOLAT)
        {
            _volare(a, locus, avis, dt);
        }
        alioquin
        {
            _sedere(a, mores, locus, avis, dt);
        }
    }
}
