/* harena_fauces.c - vide harena_fauces.h */

#include "harena_fauces.h"
#include "collisio.h"
#include "corpora_forma.h"
#include "harena_dolia.h"
#include <math.h>
#include <string.h>

#define PI                3.14159265f
#define BESTIAE_RADIUS    0.42f       /* per scalam */
#define BESTIAE_ALTITUDO  0.95f
#define DOLII_RADIUS      0.35f       /* tantum intra oram: cadit */
#define DOLII_EXTENSIO    0.75f
#define DOLII_VOLUMEN     0.7071f
#define DENSITAS          150.0f
#define IN_SOLO           0.15f
#define RADIUS_MINIMUS    0.05f
#define RES_ALTA          0.05f       /* capsa solo altior obstat */
#define RES_INFRA         (-0.5f)
#define SUMMUM            8.0f
#define SCALARUM_LATUS    1.3f        /* dimidium: tactus scalarum */
#define CUBICULI_LATUS    6.0f        /* dimidium, muris inclusis */
#define ORAE_PUNCTA       XVI
#define QUAERENDI_PASSUS  0.25f
#define QUAERENDI_ORBES   VIII
#define TITUBATIO         0.03f       /* ut crescat, a muro cedit */
#define MORA_REDEUNDI     XXX         /* gradus antequam in ora manens
                                       * reddatur */
#define A_FORAMINE        0.4f
#define MORA_ULTIMA       CCXL
#define DISTANTIA_DUORUM  (HARENA_HYPOGEUM_DISTANTIA - 0.5f)
#define TUTUM_INTERIM     0.5f
#define VISUS_MACHINAE    9.0f

/* directiones octo: sine math.h */
hic_manens constans f32 VERSUS[VIII][II] = {
    { 1.0f, 0.0f }, { 0.0f, 1.0f }, { -1.0f, 0.0f }, { 0.0f, -1.0f },
    { 0.70711f, 0.70711f }, { -0.70711f, 0.70711f },
    { -0.70711f, -0.70711f }, { 0.70711f, -0.70711f }
};
/* anguli intermedii orae */
hic_manens constans f32 MEDII[VIII][II] = {
    { 0.92388f, 0.38268f }, { 0.38268f, 0.92388f },
    { -0.38268f, 0.92388f }, { -0.92388f, 0.38268f },
    { -0.92388f, -0.38268f }, { -0.38268f, -0.92388f },
    { 0.38268f, -0.92388f }, { 0.92388f, -0.38268f }
};

HarenaFaucesMores
harena_fauces_mores_ordinarii (vacuum)
{
    HarenaFaucesMores m;

    m.tempus                   = 10.0f;
    m.radius_maximus           = 2.2f;
    m.radius_ostii             = 1.35f;
    m.contractio               = 4.0f;
    m.emergit                  = 6.0f;
    m.tutum                    = 1.5f;
    m.fauces                   = fauces_mores_ordinarii();
    m.fauces.radius_initialis  = 0.9f;
    m.fauces.incrementum       = 1.5f;
    m.fauces.celeritas         = 5.0f;
    m.fauces.profunditas       = 6.0f;
    redde m;
}

HarenaFauces*
harena_fauces_creare (
    Piscina* piscina)
{
    HarenaFauces* f = (HarenaFauces*)piscina_allocare_ordinatum(piscina,
        magnitudo(HarenaFauces), VIII);
    CorporaCapacitas c      = corpora_capacitas_ordinaria();
        CorporaMores leges  = corpora_mores_ordinarii();

    si (!f)
    {
        redde NIHIL;
    }
    memset(f, ZEPHYRUM, magnitudo(*f));
    c.corpora     = HARENA_HYPOGEUM_CAPSAE + HARENA_FAUCES_CADENTES;
    c.formae      = c.corpora;
    c.convexa     = c.corpora;
    c.tactus      = 1024u;
    c.eventus     = CXXVIII;
    leges.tempus  = PUGNA_DT;
    f->mundus     = corpora_creare(piscina, &c, &leges);
    redde f->mundus ? f : NIHIL;
}

vacuum
harena_fauces_vacare (
    HarenaFauces* f)
{
    CorporaMundus* mundus = f->mundus;

    memset(f, ZEPHYRUM, magnitudo(*f));
    f->mundus = mundus;
}

i32
harena_fauces_residui (
    constans HarenaFauces* f,
                      s32  licita,
                      i32  lusor)
{
    redde lusor < PUGNA_ATHLETAE && licita > ZEPHYRUM
        && f->usus[lusor] < (i32)licita ? (i32)licita - f->usus[lusor]
        : ZEPHYRUM;
}

i32
harena_fauces_lusor (
    constans HarenaFauces* f)
{
    redde f->phasis == HARENA_FAUCES_NULLAE ? HARENA_FAUCES_NEMO
        : f->lusor;
}


/* ==================================================
 * Ubi liceat
 * ================================================== */

interior b32
_circulus_tangit (
    f32 x,
    f32 z,
    f32 radius,
    f32 minimum_x,
    f32 maximum_x,
    f32 minimum_z,
    f32 maximum_z)
{
    f32 d_x = x < minimum_x ? minimum_x - x : (x > maximum_x
        ? x - maximum_x : 0.0f);
    f32 d_z = z < minimum_z ? minimum_z - z : (z > maximum_z
        ? z - maximum_z : 0.0f);

    redde d_x * d_x + d_z * d_z < radius * radius;
}

interior b32
_capsa_dolii (
    constans HarenaHypogeum* h,
                        i32  capsa)
{
    i32 k;

    per (k = ZEPHYRUM; k < h->doliorum; k++)
    {
        si (h->dolia[k].capsa == capsa)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* capsa quae super solum eminet nec dolium est */
interior b32
_obstat (
    constans HarenaHypogeum* h,
                        i32  capsa)
{
    constans CollisioCapsa* c = &h->capsae[capsa];

    redde c->maximum[COLLISIO_Y] > RES_ALTA && !_capsa_dolii(h, capsa);
}

interior b32
_solum_adest (
    constans HarenaHypogeum* h,
                        f32  x,
                        f32  z)
{
    i32 k;

    per (k = ZEPHYRUM; k < h->capsarum; k++)
    {
        constans CollisioCapsa* c = &h->capsae[k];

        si (   c->maximum[COLLISIO_Y] <= RES_ALTA
            && c->maximum[COLLISIO_Y] >= -RES_ALTA
            && x                      >= c->minimum[COLLISIO_X]
            && x                      <= c->maximum[COLLISIO_X]
            && z                      >= c->minimum[COLLISIO_Z]
            && z                      <= c->maximum[COLLISIO_Z])
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
harena_fauces_licet (
    constans HarenaHypogeum* h,
                        f32  x,
                        f32  z,
                        f32  radius)
{
    f32 m_x;
    f32 m_z;
    s32 j;
    i32 k;

    per (k = ZEPHYRUM; k < h->capsarum; k++)
    {
        constans CollisioCapsa* c = &h->capsae[k];

        si (   _circulus_tangit(x, z, radius, c->minimum[COLLISIO_X],
                c->maximum[COLLISIO_X], c->minimum[COLLISIO_Z],
                c->maximum[COLLISIO_Z])
            && _obstat(h, k))
        {
            redde FALSUM;
        }
    }
    per (j = ZEPHYRUM; j < h->solum.cubiculorum; j++)
    {
        HypogeumMunus munus = h->solum.cubicula[j].munus;

        si (munus != HYPOGEUM_SACELLUM && munus != HYPOGEUM_CASTRA)
        {
            perge;
        }
        harena_hypogeum_medium(h, j, &m_x, &m_z);
        si (_circulus_tangit(x, z, radius, m_x - CUBICULI_LATUS,
            m_x + CUBICULI_LATUS, m_z - CUBICULI_LATUS,
            m_z + CUBICULI_LATUS))
        {
            redde FALSUM;
        }
    }
    harena_hypogeum_medium(h, h->solum.demersum, &m_x, &m_z);
    si (_circulus_tangit(x, z, radius, m_x - SCALARUM_LATUS,
        m_x + SCALARUM_LATUS, m_z - SCALARUM_LATUS,
        m_z + SCALARUM_LATUS))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < ORAE_PUNCTA; k++)
    {
        constans f32* v = k < VIII ? VERSUS[k] : MEDII[k - VIII];

        si (   !_solum_adest(h, x + v[ZEPHYRUM] * radius,
                z + v[I] * radius)
            || !_solum_adest(h, x + v[ZEPHYRUM] * radius * 0.5f,
                z + v[I] * radius * 0.5f))
        {
            redde FALSUM;
        }
    }
    redde _solum_adest(h, x, z);
}

/* locus proximus ubi aperiri possit */
interior b32
_locum_quaerere (
    constans HarenaHypogeum* h,
                        f32  radius,
                        f32* x,
                        f32* z)
{
    i32 j;
    i32 k;

    si (harena_fauces_licet(h, *x, *z, radius))
    {
        redde VERUM;
    }
    per (j = I; j <= QUAERENDI_ORBES; j++)
    {
        per (k = ZEPHYRUM; k < VIII; k++)
        {
            f32 q_x = *x + VERSUS[k][ZEPHYRUM] * (f32)j
                * QUAERENDI_PASSUS;
            f32 q_z = *z + VERSUS[k][I] * (f32)j * QUAERENDI_PASSUS;

            /* non trans murum aut hiatum: linea ipsa libera sit */
            si (   harena_fauces_licet(h, q_x, q_z, radius)
                && harena_hypogeum_cubiculum(h, q_x, q_z, 0.0f)
                    == harena_hypogeum_cubiculum(h, *x, *z, 0.0f)
                && harena_hypogeum_linea_patet(h, *x, *z, q_x, q_z))
            {
                *x = q_x;
                *z = q_z;
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}


/* ==================================================
 * Mundus
 * ================================================== */

interior b32
_mundum_struere (
              HarenaFauces* f,
    constans HarenaHypogeum* h)
{
    CorporaSoliMores solum    = fauces_solum(0.0f);
      CorporaMateria materia  = corpora_materia_ordinaria();
                 b32 bene;
                 i32 k;

    corpora_vacare(f->mundus);
    memset(f->capsae, ZEPHYRUM, magnitudo(f->capsae));
    bene = corpora_solum_ponere(f->mundus, &solum);
    per (k = ZEPHYRUM; bene && k < h->capsarum; k++)
    {
        constans CollisioCapsa* c = &h->capsae[k];
               CorporaConvexum  solidum;
                  CorporaForma  forma;
                  CorporaSitus  situs   = corpora_situs_identitas();
                           f32  summum  = c->maximum[COLLISIO_Y]
                               > SUMMUM ? SUMMUM
                               : c->maximum[COLLISIO_Y];

        si (!_obstat(h, k))
        {
            perge;
        }
        /* infra solum quoque: cadentia non subeunt */
        si (corpora_convexum_capsa(stereometria_vector(
            (c->maximum[COLLISIO_X] - c->minimum[COLLISIO_X]) * 0.5f,
            (summum - RES_INFRA) * 0.5f,
            (c->maximum[COLLISIO_Z] - c->minimum[COLLISIO_Z]) * 0.5f),
            &solidum) != CORPORA_CONVEXUM_BONUM)
        {
            redde FALSUM;
        }
        forma          = corpora_forma_convexum(&solidum);
        situs.positio  = stereometria_vector((c->maximum[COLLISIO_X]
            + c->minimum[COLLISIO_X]) * 0.5f,
            (summum + RES_INFRA) * 0.5f, (c->maximum[COLLISIO_Z]
            + c->minimum[COLLISIO_Z]) * 0.5f);
        f->capsae[k] = corpora_addere(f->mundus, CORPORA_FIXUM,
            &situs);
        bene = corpora_formam_addere(f->mundus, f->capsae[k], &forma,
            NIHIL, &materia);
    }
    redde bene;
}

/* porta interim aperta, rudera sublata */
interior vacuum
_capsas_sequi (
               HarenaFauces* f,
    constans HarenaHypogeum* h)
{
    i32 k;

    per (k = ZEPHYRUM; k < h->capsarum; k++)
    {
        si (   h->capsae[k].maximum[COLLISIO_Y] < RES_INFRA
            && corpora_vivit(f->mundus, f->capsae[k]))
        {
            (vacuum)corpora_tollere(f->mundus, f->capsae[k]);
        }
    }
}

/* @k: index cadentis; locus creaturarum primus, deinde doliorum */
interior HarenaFaucesCadens*
_cadentem_ponere (
    HarenaFauces* f,
             i32  k,
             f32  x,
             f32  z)
{
    HarenaFaucesCadens* c    = &f->cadentes[k];
                   f32  d_x  = x - f->fauces.x;
                   f32  d_z  = z - f->fauces.z;
                   f32  l    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));

    memset(c, ZEPHYRUM, magnitudo(*c));
    c->adest   = VERUM;
    c->dolium  = k >= PUGNA_CREATURAE;
    c->index   = c->dolium ? k - PUGNA_CREATURAE : k;
    c->ad_x    = l > 0.01f ? d_x / l : 1.0f;
    c->ad_z    = l > 0.01f ? d_z / l : 0.0f;
    redde c;
}

interior vacuum
_dolium_accipere (
      HarenaFauces* f,
    HarenaHypogeum* h,
               i32  index)
{
    constans HarenaDolium* d        = &h->dolia[index];
           CorporaMateria  materia  = corpora_materia_ordinaria();
             CorporaSitus  situs    = d->situs;
             CorporaForma  forma   = corpora_forma_convexum(
                 harena_dolia_solidum(h->corpora_doliorum));
       FaucesCibus* cibus  = &f->cibi[PUGNA_CREATURAE + index];

    materia.densitas  = DENSITAS;
    cibus->corpus     = corpora_addere(f->mundus, CORPORA_MOBILE,
        &situs);
    si (!corpora_formam_addere(f->mundus, cibus->corpus, &forma, NIHIL,
        &materia))
    {
        (vacuum)corpora_tollere(f->mundus, cibus->corpus);
        redde;
    }
    cibus->extensio   = DOLII_EXTENSIO;
    cibus->volumen    = DOLII_VOLUMEN;
    cibus->devoratus  = FALSUM;
    (vacuum)_cadentem_ponere(f, PUGNA_CREATURAE + index, d->x, d->z);
    harena_hypogeum_dolium_demittere(h, index);
}

/* quorum solum modo defuit */
interior vacuum
_accipere (
      HarenaFauces* f,
    HarenaHypogeum* h,
             Pugna* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
             PugnaCreatura* c = &p->creaturae[k];
        StereometriaVector  pedes;

        si (   f->cadentes[k].adest || !c->adest || c->aliena
            || c->motus == PUGNA_MORITUR || c->motus == PUGNA_PARTITUR
            || c->motus == PUGNA_NASCITUR || c->y > IN_SOLO
            || c->y < -IN_SOLO)
        {
            perge;
        }
        pedes = stereometria_vector(c->x, 0.0f, c->z);
        si (!fauces_solum_deest(&f->fauces, pedes, BESTIAE_RADIUS
            * c->scala))
        {
            perge;
        }
        si (fauces_personam_tradere(f->mundus, pedes,
            stereometria_vector(c->vx, 0.0f, c->vz), BESTIAE_RADIUS
            * c->scala, BESTIAE_ALTITUDO * c->scala, &f->cibi[k])
            .generatio == ZEPHYRUM)
        {
            perge;
        }
        _cadentem_ponere(f, k, c->x, c->z)->id = c->id;
    }
    per (k = ZEPHYRUM; k < h->doliorum; k++)
    {
        constans HarenaDolium* d = &h->dolia[k];
                          f32  x = d->x - f->fauces.x;
                          f32  z = d->z - f->fauces.z;
                          f32  r = f->fauces.radius - DOLII_RADIUS;

        si (   (d->status == HARENA_DOLIUM_STAT
                || d->status == HARENA_DOLIUM_ARDET)
            && r > 0.0f && x * x + z * z < r * r
            && d->situs.positio.y > 0.0f && d->situs.positio.y < 1.0f)
        {
            _dolium_accipere(f, h, k);
        }
    }
}

/* in ora: praeda extra foramen iacet. Per viam solitam moritur */
interior vacuum
_necare (
           HarenaFauces* f,
                  Pugna* p,
    constans PugnaMores* pugnae,
                    i32  k)
{
                 PugnaMores  hic     = *pugnae;
              PugnaCreatura* c       = &p->creaturae[k];
constans HarenaFaucesCadens* cadens  = &f->cadentes[k];

    hic.limax_partitur  = FALSUM;
    c->x                = f->fauces.x + cadens->ad_x * f->fauces.radius;
    c->y                = 0.0f;
    c->z                = f->fauces.z + cadens->ad_z * f->fauces.radius;
    c->vy               = 0.0f;
    (vacuum)pugna_creaturam_percutere(p, &hic, k, c->vita,
        cadens->ad_x, cadens->ad_z, 0.0f);
    /* mors in imo fuit: super solum non videtur */
    c->adest = FALSUM;
}

/* cadens abit: devoratum perit, aliter in solum redit */
interior vacuum
_dimittere (
           HarenaFauces* f,
         HarenaHypogeum* h,
                  Pugna* p,
    constans PugnaMores* pugnae,
                    i32  k)
{
    HarenaFaucesCadens* cadens  = &f->cadentes[k];
           FaucesCibus* cibus   = &f->cibi[k];
                   b32  vivit   = corpora_vivit(f->mundus,
                       cibus->corpus);
          CorporaSitus situs   = corpora_situs_identitas();
                   b32 perit;

    si (vivit)
    {
        situs = corpora_situs(f->mundus, cibus->corpus);
        (vacuum)corpora_tollere(f->mundus, cibus->corpus);
    }
    perit          = !vivit || cibus->devoratus
        || situs.positio.y < -IN_SOLO;
    cadens->adest  = FALSUM;
    si (cadens->dolium)
    {
        si (perit)
        {
            h->dolia[cadens->index].status = HARENA_DOLIUM_ABEST;
        }
        alioquin
        {
            (vacuum)harena_hypogeum_dolium_reponere(h, cadens->index,
                &situs);
        }
        redde;
    }
    si (perit)
    {
        _necare(f, p, pugnae, k);
    }
    alioquin
    {
        PugnaCreatura* c = &p->creaturae[k];

        c->x     = situs.positio.x;
        c->y     = 0.0f;
        c->z     = situs.positio.z;
        c->gelu  = 0.0f;
    }
}

/* corpora loco sua sequuntur; quae in ora manserunt redeunt */
interior vacuum
_sequi (
           HarenaFauces* f,
         HarenaHypogeum* h,
                  Pugna* p,
    constans PugnaMores* pugnae)
{
    i32 k;

    per (k = ZEPHYRUM; k < HARENA_FAUCES_CADENTES; k++)
    {
        HarenaFaucesCadens* cadens  = &f->cadentes[k];
             PugnaCreatura* c;
              CorporaSitus situs;
                       f32 x;
                       f32 z;
                       f32 r;

        si (!cadens->adest)
        {
            perge;
        }
        /* dolia post creaturas sedent: index creaturis solis valet */
        c = cadens->dolium ? NIHIL : &p->creaturae[k];
        si (   c && (!c->adest || c->id != cadens->id
            || c->motus == PUGNA_MORITUR
            || c->motus == PUGNA_PARTITUR))
        {
            /* interim aliter abiit */
            (vacuum)corpora_tollere(f->mundus, f->cibi[k].corpus);
            cadens->adest = FALSUM;
            perge;
        }
        si (!corpora_vivit(f->mundus, f->cibi[k].corpus))
        {
            _dimittere(f, h, p, pugnae, k);
            perge;
        }
        cadens->gradus++;
        situs  = corpora_situs(f->mundus, f->cibi[k].corpus);
        x      = situs.positio.x - f->fauces.x;
        z      = situs.positio.z - f->fauces.z;
        r      = f->fauces.radius + A_FORAMINE;
        si (   !f->cibi[k].devoratus && situs.positio.y > -IN_SOLO
            && ((cadens->gradus > MORA_REDEUNDI && x * x + z * z
                > r * r) || cadens->gradus > MORA_ULTIMA))
        {
            _dimittere(f, h, p, pugnae, k);
            perge;
        }
        si (!c)
        {
            h->dolia[cadens->index].situs = situs;
            perge;
        }
        c->x     = situs.positio.x;
        c->y     = situs.positio.y;
        c->z     = situs.positio.z;
        c->vx    = 0.0f;
        c->vy    = 0.0f;
        c->vz    = 0.0f;
        c->gelu  = PUGNA_DT * 2.0f;      /* nec petit nec movetur */
    }
}


/* ==================================================
 * Lusor
 * ================================================== */

interior vacuum
_athletam_tenere (
    constans HarenaFauces* f,
                    Pugna* p)
{
    PugnaAthleta* a = &p->athletae[f->lusor];

    a->alienus  = VERUM;
    a->x        = f->fauces.x;
    a->y        = 0.0f;
    a->z        = f->fauces.z;
    a->vx       = 0.0f;
    a->vy       = 0.0f;
    a->vz       = 0.0f;
    a->in_solo  = VERUM;
    a->actus    = PUGNA_LIBER;
    a->meta     = PUGNA_NEMO;
    a->gelu     = 0.0f;
    a->tutum    = TUTUM_INTERIM;
    a->series   = ZEPHYRUM;
}

interior vacuum
_nuntiare (
    constans HarenaFauces* f,
                    Pugna* p,
        PugnaEventusGenus  genus)
{
    PugnaEventus* e;

    si (p->eventuum >= PUGNA_EVENTUS)
    {
        redde;
    }
    e = &p->eventus[p->eventuum++];
    memset(e, ZEPHYRUM, magnitudo(*e));
    e->genus   = genus;
    e->index   = f->lusor;
    e->x       = f->fauces.x;
    e->z       = f->fauces.z;
    e->ante_z  = 1.0f;
}

interior vacuum
_emergere (
                HarenaFauces* f,
  constans HarenaFaucesMores* mores,
                       Pugna* p)
{
    PugnaAthleta* a = &p->athletae[f->lusor];

    f->phasis = HARENA_FAUCES_NULLAE;
    si (f->lusor >= p->athletarum)
    {
        redde;                   /* interim discessit */
    }
    _athletam_tenere(f, p);
    a->alienus  = FALSUM;
    a->in_solo  = FALSUM;
    a->vy       = mores->emergit;
    a->tutum    = mores->tutum;
    _nuntiare(f, p, PUGNA_EVENTUS_SALIT);
}

vacuum
harena_fauces_finire (
                 HarenaFauces* f,
   constans HarenaFaucesMores* mores,
               HarenaHypogeum* h,
                        Pugna* pugna,
          constans PugnaMores* pugnae)
{
    i32 k;

    si (f->phasis == HARENA_FAUCES_NULLAE)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < HARENA_FAUCES_CADENTES; k++)
    {
        si (f->cadentes[k].adest)
        {
            _dimittere(f, h, pugna, pugnae, k);
        }
    }
    _emergere(f, mores, pugna);
}

interior b32
_incipere (
                HarenaFauces* f,
  constans HarenaFaucesMores* mores,
     constans HarenaHypogeum* h,
              constans Pugna* p,
                         i32  lusor)
{
    constans PugnaAthleta* a = &p->athletae[lusor];
                      f32  x = a->x;
                      f32  z = a->z;

    si (   a->actus == PUGNA_IACET
        || a->alienus || !a->in_solo || a->y > IN_SOLO
        || a->y < -IN_SOLO
        || h->transitus || h->exspectat || !h->corpora_doliorum
        || !_locum_quaerere(h, mores->fauces.radius_initialis, &x, &z)
        || !_mundum_struere(f, h))
    {
        redde FALSUM;
    }
    fauces_incipere(&f->fauces, &mores->fauces, 0.0f, x, z);
    fauces_aperire(&f->fauces);
    memset(f->cadentes, ZEPHYRUM, magnitudo(f->cadentes));
    memset(f->cibi, ZEPHYRUM, magnitudo(f->cibi));
    f->phasis    = HARENA_FAUCES_PATENT;
    f->lusor     = lusor;
    f->tempus    = mores->tempus;
    f->volumen   = 0.0f;
    f->devorati  = ZEPHYRUM;
    f->usus[lusor]++;
    redde VERUM;
}

vacuum
harena_fauces_recusare (
    HarenaFauces* f,
             i32  athletarum)
{
    i32 k;

    f->modo     = ZEPHYRUM;
    f->negatum  = FALSUM;
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        f->negatum = f->negatum || (f->petunt[k] && !f->priora[k]
            && k < athletarum);
        f->priora[k] = f->petunt[k];
    }
}

vacuum
harena_fauces_ante (
                 HarenaFauces* f,
   constans HarenaFaucesMores* mores,
               HarenaHypogeum* h,
                        Pugna* pugna,
          constans PugnaMores* pugnae,
                          s32  licita,
                PugnaVoluntas* voluntates)
{
    i32 k;

    f->modo     = ZEPHYRUM;
    f->negatum  = FALSUM;
    si (   h->transitus || h->exspectat || (f->phasis
        != HARENA_FAUCES_NULLAE && f->lusor >= pugna->athletarum))
    {
        harena_fauces_finire(f, mores, h, pugna, pugnae);
    }
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        si (f->petunt[k] && !f->priora[k] && k < pugna->athletarum)
        {
            f->negatum = f->phasis != HARENA_FAUCES_NULLAE
                || harena_fauces_residui(f, licita, k) == ZEPHYRUM
                || !_incipere(f, mores, h, pugna, k) || f->negatum;
        }
        f->priora[k] = f->petunt[k];
    }
    si (f->phasis == HARENA_FAUCES_NULLAE)
    {
        redde;
    }
    f->voluntas_x = voluntates[f->lusor].x;
    f->voluntas_z = voluntates[f->lusor].z;
    memset(&voluntates[f->lusor], ZEPHYRUM,
        magnitudo(voluntates[f->lusor]));
    _athletam_tenere(f, pugna);
}


/* ==================================================
 * Gradus
 * ================================================== */

/* socium ultra fines non relinquit */
interior b32
_ire_licet (
    constans HarenaFauces* f,
  constans HarenaHypogeum* h,
           constans Pugna* p,
                      f32  x,
                      f32  z,
                      f32  radius)
{
    si (p->athletarum > I)
    {
        constans PugnaAthleta* b    = &p->athletae[I - f->lusor];
                          f32  x_i  = x - b->x;
                          f32  z_i  = z - b->z;
                          f32  x_o  = f->fauces.x - b->x;
                          f32  z_o  = f->fauces.z - b->z;
                          f32  d    = x_i * x_i + z_i * z_i;

        si (   d > DISTANTIA_DUORUM * DISTANTIA_DUORUM
            && d > x_o * x_o + z_o * z_o)
        {
            redde FALSUM;
        }
    }
    redde harena_fauces_licet(h, x, z, radius);
}

/* @r numquam locum occupat quem harena_fauces_licet neget */
interior f32
_ducere (
                HarenaFauces* f,
  constans HarenaFaucesMores* mores,
     constans HarenaHypogeum* h,
              constans Pugna* p,
                         f32  petitus,
                         f32  dt)
{
    Fauces* s        = &f->fauces;
       f32  x        = s->x;
       f32  z        = s->z;
       f32  r        = s->radius;
       f32  minimus  = mores->fauces.radius_initialis;
       f32  tenet    = r > minimus ? r : minimus;
       f32  ad_x;
       f32  ad_z;
       b32  sistitur = FALSUM;
       i32  k;

    fauces_ducere(s, f->voluntas_x, f->voluntas_z, dt);
    ad_x = s->x;
    ad_z = s->z;
    s->x = x;
    s->z = z;
    si (_ire_licet(f, h, p, ad_x, ad_z, tenet))
    {
        x = ad_x;
        z = ad_z;
    }
    alioquin
    {
        sistitur = VERUM;
        si (_ire_licet(f, h, p, ad_x, z, tenet))
        {
            x      = ad_x;
            s->vz  = 0.0f;
        }
        alioquin si (_ire_licet(f, h, p, x, ad_z, tenet))
        {
            z      = ad_z;
            s->vx  = 0.0f;
        }
        alioquin
        {
            s->vx = 0.0f;
            s->vz = 0.0f;
        }
    }
    s->x = x;
    s->z = z;
    si (sistitur && r > mores->radius_ostii)
    {
        r -= mores->contractio * dt;
        redde r > mores->radius_ostii ? r : mores->radius_ostii;
    }
    ad_x = r + (petitus - r) * (mores->fauces.radii_celeritas * dt);
    si (ad_x <= minimus || harena_fauces_licet(h, x, z, ad_x))
    {
        redde ad_x;
    }
    per (k = ZEPHYRUM; k < VIII && !sistitur; k++)
    {
        f32 q_x = x + VERSUS[k][ZEPHYRUM] * TITUBATIO;
        f32 q_z = z + VERSUS[k][I] * TITUBATIO;

        si (_ire_licet(f, h, p, q_x, q_z, ad_x))
        {
            s->x = q_x;
            s->z = q_z;
            redde ad_x;
        }
    }
    redde r;
}

/* volumen quo fauces.h radium @r petat */
interior f32
_volumen_radii (
    constans FaucesMores* m,
                     f32  r)
{
    redde (r * r - m->radius_initialis * m->radius_initialis) * PI
        / m->incrementum;
}

vacuum
harena_fauces_post (
                 HarenaFauces* f,
   constans HarenaFaucesMores* mores,
               HarenaHypogeum* h,
                        Pugna* pugna,
          constans PugnaMores* pugnae,
                          f32  dt)
{
    Fauces* s = &f->fauces;
       f32  ante;

    si (f->phasis == HARENA_FAUCES_NULLAE)
    {
        redde;
    }
    si (f->phasis == HARENA_FAUCES_PATENT)
    {
        f32 petitus = (f32)sqrt((f64)(mores->fauces.radius_initialis
            * mores->fauces.radius_initialis + f->volumen
            * mores->fauces.incrementum / PI));
        f32 r;

        petitus = petitus > mores->radius_maximus
            ? mores->radius_maximus : petitus;
        r           = _ducere(f, mores, h, pugna, petitus, dt);
        s->radius   = r > RADIUS_MINIMUS ? r : RADIUS_MINIMUS;
        s->volumen  = _volumen_radii(&s->mores, s->radius);
        f->tempus   -= dt;
        si (f->tempus <= 0.0f)
        {
            f->phasis = HARENA_FAUCES_CLAUDUNTUR;
            fauces_claudere(s);
        }
    }
    _capsas_sequi(f, h);
    _accipere(f, h, pugna);
    (vacuum)fauces_petere(s, f->mundus, dt);
    corpora_gradi(f->mundus, NIHIL);
    ante         = s->volumen;
    f->modo      = fauces_devorare(s, f->mundus, f->cibi,
        HARENA_FAUCES_CADENTES, NIHIL);
    f->devorati  += f->modo;
    f->volumen   += s->volumen - ante;
    _sequi(f, h, pugna, pugnae);
    si (fauces_clausae(s))
    {
        harena_fauces_finire(f, mores, h, pugna, pugnae);
        redde;
    }
    _athletam_tenere(f, pugna);
}

PugnaVoluntas
harena_fauces_automaton (
      constans HarenaFauces* f,
    constans HarenaHypogeum* h,
             constans Pugna* pugna)
{
    PugnaVoluntas v;
              f32 minimum  = VISUS_MACHINAE * VISUS_MACHINAE;
              f32 l;
              i32 k;

    memset(&v, ZEPHYRUM, magnitudo(v));
    per (k = ZEPHYRUM; k < HARENA_FAUCES_CADENTES; k++)
    {
        b32 dolium  = k >= PUGNA_CREATURAE;
        i32 j       = dolium ? k - PUGNA_CREATURAE : k;
        f32 x;
        f32 z;

        si (   f->cadentes[k].adest || (dolium ? j >= h->doliorum
                || h->dolia[j].status != HARENA_DOLIUM_STAT
            : !pugna->creaturae[j].adest || pugna->creaturae[j].aliena))
        {
            perge;
        }
        x = (dolium ? h->dolia[j].x : pugna->creaturae[j].x)
            - f->fauces.x;
        z = (dolium ? h->dolia[j].z : pugna->creaturae[j].z)
            - f->fauces.z;
        l = x * x + z * z;
        si (l < minimum)
        {
            minimum  = l;
            v.x      = x;
            v.z      = z;
        }
    }
    l = (f32)sqrt((f64)(v.x * v.x + v.z * v.z));
    si (l > 1.0f)
    {
        v.x /= l;
        v.z /= l;
    }
    redde v;
}
