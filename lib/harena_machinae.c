/* harena_machinae.c - vide harena_machinae.h */

#include "harena_machinae.h"
#include "corpora_forma.h"
#include "corpora_iter.h"
#include "harena_dolia.h"
#include <math.h>
#include <string.h>

#define CARDO_LOCUS       1.4f      /* a medio ostii */
#define VALVAE_IMUM       0.06f
#define DENSITAS          150.0f
#define FRICTIO           0.35f
/* valva se claudit ut elastrum lentum: semel ultra medium redit */
#define CLAUSURA          16.0f     /* radiantes / s^2 per sinum */
#define CLAUSURAE_LENTOR  2.4f      /* per secundam */
#define CLAUSA_SINUS      0.02f
#define CLAUSA_CELERITAS  0.1f
#define APERITUR          0.6f      /* celeritas quae auditur */
#define ICTUS_VALVAE      9.0f      /* radiantes per secundam */
#define GLANDIS_VALVAE    6.0f
#define IACTATA_GRADUS    XVIII
#define IACTATA_CELERITAS 3.0f      /* lentior iam non ferit */
#define VALVAE_DAMNUM     I
#define VALVAE_IMPULSUS   7.0f
#define AVULSIO           0.8f      /* pars radii qua vis avellit */
#define AVULSAE_SURSUM    2.5f
#define LUCERNAE_LENTOR   0.35f     /* per secundam */
#define LUCERNAE_ICTUS    3.2f      /* metra per secundam */
#define LUCERNAE_VOLATUS  5.0f
#define LUCERNAE_SURSUM   1.6f
#define LUCERNAE_MORA     XC
#define LUCERNAE_DAMNUM   II
#define LUCERNAE_AREA     1.6f
#define LUCERNAE_IMPULSUS 6.0f
#define LUCERNAE_FRACTA   0.36f     /* altitudo medii */
#define QUIETA_CELERITAS  0.08f
#define QUIETA_VIA        0.02f
#define PROPE             2.4f      /* ab hac distantia ducitur */
#define DUCTUM_ATHLETAE   0.18f     /* radii corporibus minores: inter
                                     * corpus et murum valvae locus */
#define DUCTUM_CREATURAE  0.16f
#define DUCTI_IMUM        0.35f
#define DUCTI_SUMMUM      1.2f
#define DUCTI_CREATURAE   0.8f
#define SALTUS_DUCTI      1.0f      /* longius uno gradu: translatum */
#define RECESSUS          (-50.0f)  /* ducta vacua infra solum */
#define LAPSUM            (-4.0f)
#define GRADUS_RADIANTIS  0.01745329252f
#define COLUMNA           3.0f      /* a medio cubiculi */

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

HarenaMachinae*
harena_machinae_creare (
    Piscina* piscina)
{
    HarenaMachinae* m = (HarenaMachinae*)piscina_allocare_ordinatum(
        piscina, magnitudo(HarenaMachinae), VIII);

    si (m)
    {
        memset(m, ZEPHYRUM, magnitudo(*m));
    }
    redde m;
}

interior vacuum
_nuntiare (
                HarenaMachinae* m,
    HarenaMachinaeEventusGenus  genus,
            StereometriaVector  locus)
{
    si (m->eventuum < HARENA_MACHINAE_EVENTUS)
    {
        HarenaMachinaeEventus* e = &m->eventus[m->eventuum++];

        e->genus  = genus;
        e->x      = locus.x;
        e->y      = locus.y;
        e->z      = locus.z;
    }
}


/* ==================================================
 * Struere
 * ================================================== */

/* numerus 0 .. 99 ex solo et loco: idem solum, eaedem valvae */
interior i32
_sors (
    constans HarenaHypogeum* h,
                        i32  index)
{
    i64 n = h->semen * 2654435761u
        + (i64)h->solum.profunditas * 2246822519u
        + (i64)index * 3266489917u;

    n ^= n >> XXXIII;
    n *= 2654435761u;
    n ^= n >> XXIX;
    redde (i32)(n % C);
}

interior b32
_formam_dare (
              CorporaMundus* mundus,
           CorporaManubrium  corpus,
         StereometriaVector  dimidium)
{
     CorporaMateria materia = corpora_materia_ordinaria();
    CorporaConvexum solidum;
       CorporaForma forma;

    si (corpora_convexum_capsa(dimidium, &solidum)
        != CORPORA_CONVEXUM_BONUM)
    {
        redde FALSUM;
    }
    materia.densitas  = DENSITAS;
    materia.frictio   = FRICTIO;
    forma             = corpora_forma_convexum(&solidum);
    redde corpora_formam_addere(mundus, corpus, &forma, NIHIL,
        &materia);
}

/* x corporis versus (ad_x, ad_z) spectat; ad axes solum */
interior StereometriaQuaternio
_versio (
    f32 ad_x,
    f32 ad_z)
{
    StereometriaQuaternio q = stereometria_quaternio_identitas();

    si (ad_x < -0.5f)
    {
        q.y = 1.0f;
        q.w = 0.0f;
    }
    alioquin si (ad_x < 0.5f)
    {
        q.y = ad_z > 0.0f ? -0.70710678f : 0.70710678f;
        q.w = 0.70710678f;
    }
    redde q;
}

interior CorporaSitus
_valva_clausa (
    constans HarenaValva* v)
{
    CorporaSitus s;

    s.positio = _v(v->cardo_x + v->ad_x * HARENA_VALVAE_LATITUDO * 0.5f,
        VALVAE_IMUM + HARENA_VALVAE_ALTITUDO * 0.5f,
        v->cardo_z + v->ad_z * HARENA_VALVAE_LATITUDO * 0.5f);
    s.versio = _versio(v->ad_x, v->ad_z);
    redde s;
}

interior CorporaSitus
_lucerna_pendens (
    constans HarenaLucerna* l)
{
    CorporaSitus s;

    s.positio = _v(l->uncus_x, HARENA_LUCERNAE_UNCUS
        - HARENA_LUCERNAE_CATENA, l->uncus_z);
    s.versio = stereometria_quaternio_identitas();
    redde s;
}

interior vacuum
_valvam_struere (
          HarenaMachinae* m,
           CorporaMundus* mundus,
    constans HarenaMurus* murus,
                     f32  latus)
{
              HarenaValva* v = &m->valvae[m->valvarum];
    CorporaArticulusMores  mores;

    memset(v, ZEPHYRUM, magnitudo(*v));
    v->ad_x     = murus->secundum_x ? -latus : 0.0f;
    v->ad_z     = murus->secundum_x ? 0.0f : -latus;
    v->cardo_x  = murus->x - v->ad_x * CARDO_LOCUS;
    v->cardo_z  = murus->z - v->ad_z * CARDO_LOCUS;
    v->a        = murus->a;
    v->b        = murus->b;
    v->clausa   = VERUM;
    v->situs    = _valva_clausa(v);
    v->prior    = v->situs;
    v->corpus   = corpora_addere(mundus, CORPORA_MOBILE, &v->situs);
    si (!_formam_dare(mundus, v->corpus,
        _v(HARENA_VALVAE_LATITUDO * 0.5f, HARENA_VALVAE_ALTITUDO * 0.5f,
        HARENA_VALVAE_CRASSITUDO * 0.5f)))
    {
        (vacuum)corpora_tollere(mundus, v->corpus);
        redde;
    }
    mores =
        corpora_articulus_ordinarius(CORPORA_ARTICULUS_CARDO);
    mores.b       = v->corpus;
    mores.locus   = _v(v->cardo_x, v->situs.positio.y, v->cardo_z);
    mores.axis    = _v(0.0f, 1.0f, 0.0f);
    v->articulus  = corpora_articulum_addere(mundus, &mores);
    si (v->articulus.generatio == ZEPHYRUM)
    {
        (vacuum)corpora_tollere(mundus, v->corpus);
        redde;
    }
    v->status = HARENA_MACHINA_PENDET;
    m->valvarum++;
}

interior vacuum
_lucernam_struere (
    HarenaMachinae* m,
     CorporaMundus* mundus,
               s32  cubiculum,
               f32  x,
               f32  z,
               f32  ad_x)
{
            HarenaLucerna* l = &m->lucernae[m->lucernarum];
    CorporaArticulusMores  mores;

    memset(l, ZEPHYRUM, magnitudo(*l));
    l->cubiculum  = cubiculum;
    l->ad_x       = ad_x;
    l->uncus_x    = x + ad_x * HARENA_LUCERNAE_BRACHIUM;
    l->uncus_z    = z;
    l->quieta     = VERUM;
    l->situs      = _lucerna_pendens(l);
    l->prior      = l->situs;
    l->corpus     = corpora_addere(mundus, CORPORA_MOBILE, &l->situs);
    si (!_formam_dare(mundus, l->corpus, _v(HARENA_LUCERNAE_DIMIDIUM,
        HARENA_LUCERNAE_DIMIDIUM, HARENA_LUCERNAE_DIMIDIUM)))
    {
        (vacuum)corpora_tollere(mundus, l->corpus);
        redde;
    }
    mores = corpora_articulus_ordinarius(CORPORA_ARTICULUS_GLOBUS);
    mores.b = l->corpus;
    mores.locus = _v(l->uncus_x, HARENA_LUCERNAE_UNCUS, l->uncus_z);
    l->articulus = corpora_articulum_addere(mundus, &mores);
    si (l->articulus.generatio == ZEPHYRUM)
    {
        (vacuum)corpora_tollere(mundus, l->corpus);
        redde;
    }
    l->status = HARENA_MACHINA_PENDET;
    m->lucernarum++;
}

interior vacuum
_ducta_struere (
    HarenaMachinae* m,
     CorporaMundus* mundus)
{
    i32 k;

    per (k = ZEPHYRUM; k < HARENA_MACHINAE_DUCTA; k++)
    {
        CorporaSitus situs = corpora_situs_identitas();
        CorporaForma forma = k < PUGNA_ATHLETAE
            ? corpora_forma_capsula(_v(0.0f, DUCTI_IMUM, 0.0f),
                _v(0.0f, DUCTI_SUMMUM, 0.0f), DUCTUM_ATHLETAE)
            : corpora_forma_capsula(_v(0.0f, DUCTI_IMUM, 0.0f),
                _v(0.0f, DUCTI_CREATURAE, 0.0f), DUCTUM_CREATURAE);

        situs.positio        = _v((f32)k * 2.0f, RECESSUS, 0.0f);
        m->ducta[k].persona  = ZEPHYRUM;
        m->ducta[k].corpus    = corpora_addere(mundus, CORPORA_DUCTUM,
            &situs);
        (vacuum)corpora_formam_addere(mundus, m->ducta[k].corpus,
            &forma, NIHIL, NIHIL);
    }
}

/* solum novum: corpora priora cum mundo abierunt */
interior vacuum
_struere (
             HarenaMachinae* m,
                        s32  partes,
    constans HarenaHypogeum* h)
{
    CorporaMundus* mundus = harena_dolia_mundus(h->corpora_doliorum);
              i32  k;

    memset(m, ZEPHYRUM, magnitudo(*m));
    m->structa  = harena_dolia_structa(h->corpora_doliorum);
    m->partes   = partes;
    si (partes <= ZEPHYRUM)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < HARENA_HYPOGEUM_MURI; k++)
    {
        HarenaMurus murus = harena_hypogeum_murus(h, k);

        si (   murus.adest && murus.ostium && !murus.porta
            && !murus.amplum && (s32)_sors(h, k) < partes
            && m->valvarum + II <= HARENA_MACHINAE_VALVAE)
        {
            _valvam_struere(m, mundus, &murus, 1.0f);
            _valvam_struere(m, mundus, &murus, -1.0f);
        }
    }
    per (k = ZEPHYRUM; k < (i32)h->solum.cubiculorum; k++)
    {
        f32 x;
        f32 z;
        f32 latus;

        si (   h->solum.cubicula[k].forma != HYPOGEUM_COLUMNATA
            || m->lucernarum + II > HARENA_MACHINAE_LUCERNAE)
        {
            perge;
        }
        /* duae ex adverso: ad columnas oppositas */
        harena_hypogeum_medium(h, (s32)k, &x, &z);
        latus = _sors(h, C + k) % II ? 1.0f : -1.0f;
        _lucernam_struere(m, mundus, (s32)k, x - COLUMNA,
            z - latus * COLUMNA, 1.0f);
        _lucernam_struere(m, mundus, (s32)k, x + COLUMNA,
            z + latus * COLUMNA, -1.0f);
    }
    _ducta_struere(m, mundus);
}

b32
harena_machinae_praesentes (
    constans HarenaMachinae* m,
    constans HarenaHypogeum* h)
{
    redde h->corpora_doliorum != NIHIL && m->structa != ZEPHYRUM
        && m->structa == harena_dolia_structa(h->corpora_doliorum);
}


/* ==================================================
 * Ante gradum: qui prope sunt
 * ================================================== */

interior b32
_prope (
    constans HarenaMachinae* m,
                        f32  x,
                        f32  z)
{
    i32 k;

    per (k = ZEPHYRUM; k < m->valvarum; k++)
    {
        constans HarenaValva* v = &m->valvae[k];
                         f32  a = v->situs.positio.x - x;
                         f32  c = v->situs.positio.z - z;

        si (   v->status != HARENA_MACHINA_ABEST
            && a * a + c * c < PROPE * PROPE)
        {
            redde VERUM;
        }
    }
    per (k = ZEPHYRUM; k < m->lucernarum; k++)
    {
        constans HarenaLucerna* l = &m->lucernae[k];
                           f32  a = l->situs.positio.x - x;
                           f32  c = l->situs.positio.z - z;

        si (   l->status != HARENA_MACHINA_ABEST
            && a * a + c * c < PROPE * PROPE)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_ductum_vacare (
    HarenaMachinaeDuctum* d,
           CorporaMundus* mundus,
                     i32  index)
{
    CorporaSitus situs = corpora_situs_identitas();

    si (d->persona == ZEPHYRUM)
    {
        redde;
    }
    d->persona     = ZEPHYRUM;
    situs.positio  = _v((f32)index * 2.0f, RECESSUS, 0.0f);
    (vacuum)corpora_situm_ponere(mundus, d->corpus, &situs);
    (vacuum)corpora_velocitatem_ponere(mundus, d->corpus,
        _v(0.0f, 0.0f, 0.0f), _v(0.0f, 0.0f, 0.0f));
}

/* gradu proximo ad @locum perveniet */
interior vacuum
_ducere (
    HarenaMachinaeDuctum* d,
           CorporaMundus* mundus,
                     i32  persona,
      StereometriaVector  locus)
{
          CorporaSitus situs  = corpora_situs(mundus, d->corpus);
    StereometriaVector via    = stereometria_subtrahere(locus,
        situs.positio);

    si (   d->persona != persona
        || stereometria_productum(via, via)
            > SALTUS_DUCTI * SALTUS_DUCTI)
    {
        d->persona     = persona;
        situs.positio  = locus;
        via            = _v(0.0f, 0.0f, 0.0f);
        (vacuum)corpora_situm_ponere(mundus, d->corpus, &situs);
    }
    (vacuum)corpora_velocitatem_ponere(mundus, d->corpus,
        _v(via.x / PUGNA_DT, via.y / PUGNA_DT, via.z / PUGNA_DT),
        _v(0.0f, 0.0f, 0.0f));
}

/* sedes creaturae eadem manet dum prope est */
interior i32
_sedes (
    constans HarenaMachinae* m,
                        i32  persona)
{
    i32 vacua = HARENA_MACHINAE_DUCTA;
    i32 k;

    per (k = PUGNA_ATHLETAE; k < HARENA_MACHINAE_DUCTA; k++)
    {
        si (m->ducta[k].persona == persona)
        {
            redde k;
        }
        si (   m->ducta[k].persona == ZEPHYRUM
            && vacua               == HARENA_MACHINAE_DUCTA)
        {
            vacua = k;
        }
    }
    redde vacua;
}

vacuum
harena_machinae_ante (
             HarenaMachinae* m,
                        s32  partes,
    constans HarenaHypogeum* h,
             constans Pugna* pugna)
{
    CorporaMundus* mundus;
              b32  adhuc[HARENA_MACHINAE_DUCTA];
              b32  agitur = FALSUM;
              i32  k;

    si (!h->corpora_doliorum)
    {
        m->valvarum    = ZEPHYRUM;
        m->lucernarum  = ZEPHYRUM;
        redde;
    }
    si (!harena_machinae_praesentes(m, h))
    {
        _struere(m, partes, h);
    }
    si (m->valvarum == ZEPHYRUM && m->lucernarum == ZEPHYRUM)
    {
        redde;
    }
    mundus = harena_dolia_mundus(h->corpora_doliorum);
    memset(adhuc, ZEPHYRUM, magnitudo(adhuc));
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        constans PugnaAthleta* a = &pugna->athletae[k];

        si (a->actus != PUGNA_IACET && _prope(m, a->x, a->z))
        {
            _ducere(&m->ducta[k], mundus, k + I, _v(a->x, a->y, a->z));
            adhuc[k] = VERUM;
        }
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];
                           i32  sedes;

        si (   !c->adest || c->aliena || c->motus == PUGNA_MORITUR
            || !_prope(m, c->x, c->z))
        {
            perge;
        }
        sedes = _sedes(m, PUGNA_ATHLETAE + c->id);
        si (sedes < HARENA_MACHINAE_DUCTA)
        {
            _ducere(&m->ducta[sedes], mundus, PUGNA_ATHLETAE + c->id,
                _v(c->x, c->y, c->z));
            adhuc[sedes] = VERUM;
        }
    }
    per (k = ZEPHYRUM; k < HARENA_MACHINAE_DUCTA; k++)
    {
        si (adhuc[k])
        {
            agitur = VERUM;
        }
        alioquin
        {
            _ductum_vacare(&m->ducta[k], mundus, k);
        }
    }
    si (agitur)
    {
        harena_dolia_agitare(h->corpora_doliorum);
    }
}


/* ==================================================
 * Valvae
 * ================================================== */

/* velocitas centri quae cum cardine convenit */
interior vacuum
_valvam_vertere (
    constans HarenaValva* v,
           CorporaMundus* mundus,
                     f32  celeritas)
{
    f32 x = v->situs.positio.x - v->cardo_x;
    f32 z = v->situs.positio.z - v->cardo_z;

    (vacuum)corpora_velocitatem_ponere(mundus, v->corpus,
        _v(celeritas * z, 0.0f, -celeritas * x),
        _v(0.0f, celeritas, 0.0f));
}

/* elastrum gradus: articuli ipsi elastra nondum habent */
interior vacuum
_valvam_claudere (
    HarenaMachinae* m,
       HarenaValva* v,
     CorporaMundus* mundus)
{
    StereometriaVector d = stereometria_quaternio_vertere(
        v->situs.versio, _v(1.0f, 0.0f, 0.0f));
                   f32 celeritas = corpora_velocitas_angularis(mundus,
                       v->corpus).y;
                   f32 sinus    = v->ad_z * d.x - v->ad_x * d.z;
                   f32 cosinus  = v->ad_x * d.x + v->ad_z * d.z;

    si (   cosinus > 0.0f && fabs((f64)sinus) < (f64)CLAUSA_SINUS
        && fabs((f64)celeritas) < (f64)CLAUSA_CELERITAS)
    {
        si (!v->clausa)
        {
            v->clausa  = VERUM;
            v->situs   = _valva_clausa(v);
            (vacuum)corpora_situm_ponere(mundus, v->corpus, &v->situs);
            (vacuum)corpora_velocitatem_ponere(mundus, v->corpus,
                _v(0.0f, 0.0f, 0.0f), _v(0.0f, 0.0f, 0.0f));
        }
        redde;
    }
    si (v->clausa && fabs((f64)celeritas) > (f64)APERITUR)
    {
        _nuntiare(m, HARENA_MACHINAE_VALVA_APERITUR, v->situs.positio);
    }
    v->clausa  = FALSUM;
    sinus      = cosinus > 0.0f ? sinus : (sinus < 0.0f ? -1.0f : 1.0f);
    celeritas += -(CLAUSURA * sinus + CLAUSURAE_LENTOR * celeritas)
        * PUGNA_DT;
    _valvam_vertere(v, mundus, celeritas);
}

/* valva a loco @x, @z in directionem pellitur */
interior vacuum
_valvam_iactare (
    HarenaMachinae* m,
       HarenaValva* v,
     CorporaMundus* mundus,
               f32  ad_x,
               f32  ad_z,
               f32  celeritas)
{
    f32 x = v->situs.positio.x - v->cardo_x;
    f32 z = v->situs.positio.z - v->cardo_z;

    si (v->status == HARENA_MACHINA_PENDET)
    {
        v->clausa   = FALSUM;
        v->iactata  = IACTATA_GRADUS;
        _valvam_vertere(v, mundus, z * ad_x - x * ad_z > 0.0f
            ? celeritas : -celeritas);
    }
    alioquin
    {
        StereometriaVector nunc = corpora_velocitas(mundus, v->corpus);

        nunc.x += ad_x * celeritas * 0.4f;
        nunc.z += ad_z * celeritas * 0.4f;
        nunc.y += AVULSAE_SURSUM * 0.5f;
        (vacuum)corpora_velocitatem_ponere(mundus, v->corpus, nunc,
            _v(ad_z * 2.0f, 1.0f, -ad_x * 2.0f));
    }
    _nuntiare(m, HARENA_MACHINAE_VALVA_ICITUR, v->situs.positio);
}

/* punctum valvae proximum, in plano */
interior vacuum
_valvae_punctum (
    constans HarenaValva* v,
                     f32  x,
                     f32  z,
                     f32* p_x,
                     f32* p_z)
{
    StereometriaVector d = stereometria_quaternio_vertere(
        v->situs.versio, _v(1.0f, 0.0f, 0.0f));
                   f32 l = d.x * d.x + d.z * d.z;
                   f32 t = (x - v->situs.positio.x) * d.x
                       + (z - v->situs.positio.z) * d.z;

    t     = l > 0.01f ? t / l : 0.0f;
    t     = t > HARENA_VALVAE_LATITUDO * 0.5f
        ? HARENA_VALVAE_LATITUDO * 0.5f : t;
    t     = t < -HARENA_VALVAE_LATITUDO * 0.5f
        ? -HARENA_VALVAE_LATITUDO * 0.5f : t;
    *p_x = v->situs.positio.x + d.x * t;
    *p_z = v->situs.positio.z + d.z * t;
}

/* iactata creaturas quas tangit semel ferit */
interior vacuum
_valva_ferire (
         HarenaMachinae* m,
            HarenaValva* v,
          CorporaMundus* mundus,
                  Pugna* pugna,
    constans PugnaMores* mores)
{
    f32 celeritas  = corpora_velocitas_angularis(mundus, v->corpus).y;
    b32 tetigit    = FALSUM;
    i32 k;

    v->iactata--;
    si (fabs((f64)celeritas) < (f64)IACTATA_CELERITAS)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];
                           f32  p_x;
                           f32  p_z;
                           f32  x;
                           f32  z;
                           f32  l;
                           f32  tactus = c->scala * 0.5f + 0.25f;

        si (   !c->adest || c->aliena || c->motus == PUGNA_MORITUR
            || c->y > HARENA_VALVAE_ALTITUDO)
        {
            perge;
        }
        _valvae_punctum(v, c->x, c->z, &p_x, &p_z);
        x = c->x - p_x;
        z = c->z - p_z;
        l = (f32)sqrt((f64)(x * x + z * z));
        si (l >= tactus)
        {
            perge;
        }
        /* solum quae ante valvam est */
        si (celeritas * ((p_z - v->cardo_z) * x
            - (p_x - v->cardo_x) * z) < 0.0f)
        {
            perge;
        }
        pugna_creaturam_percutere(pugna, mores, k, VALVAE_DAMNUM,
            l > 0.001f ? x / l : 0.0f, l > 0.001f ? z / l : 1.0f,
            VALVAE_IMPULSUS);
        tetigit = VERUM;
    }
    si (tetigit)
    {
        v->iactata = ZEPHYRUM;
        _nuntiare(m, HARENA_MACHINAE_VALVA_FERIT, v->situs.positio);
    }
}


/* ==================================================
 * Lucernae
 * ================================================== */

interior vacuum
_lucernam_lenire (
    HarenaLucerna* l,
    CorporaMundus* mundus)
{
    StereometriaVector w = corpora_velocitas_angularis(mundus,
        l->corpus);
    StereometriaVector r = _v(l->situs.positio.x - l->uncus_x,
        l->situs.positio.y - HARENA_LUCERNAE_UNCUS,
        l->situs.positio.z - l->uncus_z);
                   f32 pars = 1.0f - LUCERNAE_LENTOR * PUGNA_DT;

    si (   stereometria_productum(w, w) < QUIETA_CELERITAS
            * QUIETA_CELERITAS
        && r.x * r.x + r.z * r.z < QUIETA_VIA * QUIETA_VIA)
    {
        si (!l->quieta)
        {
            l->quieta           = VERUM;
            l->situs.positio.x  = l->uncus_x;
            l->situs.positio.z  = l->uncus_z;
            l->situs.positio.y = HARENA_LUCERNAE_UNCUS
                - HARENA_LUCERNAE_CATENA;
            (vacuum)corpora_velocitatem_ponere(mundus, l->corpus,
                _v(0.0f, 0.0f, 0.0f), _v(0.0f, 0.0f, 0.0f));
        }
        redde;
    }
    l->quieta  = FALSUM;
    w.x        *= pars;
    /* circa catenam: citius */
    w.y *= 1.0f - 4.0f * LUCERNAE_LENTOR * PUGNA_DT;
    w.z *= pars;
    (vacuum)corpora_velocitatem_ponere(mundus, l->corpus,
        _v(w.y * r.z - w.z * r.y, w.z * r.x - w.x * r.z,
        w.x * r.y - w.y * r.x), w);
}

interior vacuum
_lucernam_icere (
    HarenaMachinae* m,
     HarenaLucerna* l,
     CorporaMundus* mundus,
               f32  ad_x,
               f32  ad_z,
               b32  graviter)
{
    si (l->status != HARENA_MACHINA_PENDET)
    {
        redde;
    }
    l->ictuum++;
    l->quieta = FALSUM;
    si (graviter || l->ictuum >= II)
    {
        (vacuum)corpora_articulum_tollere(mundus, l->articulus);
        l->status  = HARENA_MACHINA_SOLUTA;
        l->mora    = ZEPHYRUM;
        (vacuum)corpora_velocitatem_ponere(mundus, l->corpus,
            _v(ad_x * LUCERNAE_VOLATUS, LUCERNAE_SURSUM,
            ad_z * LUCERNAE_VOLATUS), _v(ad_z * 4.0f, 0.0f,
            -ad_x * 4.0f));
        _nuntiare(m, HARENA_MACHINAE_LUCERNA_SOLVITUR,
            l->situs.positio);
        redde;
    }
    /* w = r x v / |r|^2, r deorsum */
    (vacuum)corpora_velocitatem_ponere(mundus, l->corpus,
        _v(ad_x * LUCERNAE_ICTUS, 0.0f, ad_z * LUCERNAE_ICTUS),
        _v(-ad_z * LUCERNAE_ICTUS / HARENA_LUCERNAE_CATENA, 0.0f,
        ad_x * LUCERNAE_ICTUS / HARENA_LUCERNAE_CATENA));
    _nuntiare(m, HARENA_MACHINAE_LUCERNA_ICITUR, l->situs.positio);
}

interior vacuum
_lucernam_frangere (
            HarenaMachinae* m,
             HarenaLucerna* l,
             CorporaMundus* mundus,
            HarenaHypogeum* h,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans HypogeumMores* incolarum,
             PugnaElementa* elementa)
{
    StereometriaVector locus = l->situs.positio;
                   f32 solum = 0.0f;
                   i32 k;

    l->status = HARENA_MACHINA_ABEST;
    (vacuum)corpora_tollere(mundus, l->corpus);
    si (   pugna->terra && !pugna->terra->solum(pugna->terra->contextus,
        locus.x, locus.z, &solum))
    {
        redde;                    /* in hiatum */
    }
    _nuntiare(m, HARENA_MACHINAE_LUCERNA_FRANGITUR, locus);
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c   = &pugna->creaturae[k];
                           f32  x   = c->x - locus.x;
                           f32  z   = c->z - locus.z;
                           f32  l2  = (f32)sqrt((f64)(x * x + z * z));

        si (   c->adest && c->motus != PUGNA_MORITUR
            && l2 < LUCERNAE_AREA + c->scala * 0.5f)
        {
            pugna_creaturam_percutere(pugna, mores, k, LUCERNAE_DAMNUM,
                l2 > 0.001f ? x / l2 : 0.0f, l2 > 0.001f ? z
                    / l2 : 1.0f,
                LUCERNAE_IMPULSUS);
        }
    }
    harena_hypogeum_dolia_accendere(h, pugna, incolarum, locus.x,
        locus.z, LUCERNAE_AREA);
    si (elementa)
    {
        pugna_elementa_maculam_ponere(elementa, pugna,
            PUGNA_ELEMENTUM_IGNIS, locus.x, solum, locus.z,
            LUCERNAE_AREA);
    }
}

/* solum aut creaturam tetigit, aut nimis diu volat */
interior b32
_lucerna_cecidit (
    constans HarenaLucerna* l,
            constans Pugna* pugna)
{
    i32 k;

    si (l->situs.positio.y < LUCERNAE_FRACTA || l->mora > LUCERNAE_MORA)
    {
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];
                           f32  x = c->x - l->situs.positio.x;
                           f32  z = c->z - l->situs.positio.z;
                           f32  r = c->scala * 0.5f
                               + HARENA_LUCERNAE_DIMIDIUM;

        si (   c->adest && c->motus != PUGNA_MORITUR
            && x * x + z * z < r * r
            && l->situs.positio.y < c->y + c->scala
                + HARENA_LUCERNAE_DIMIDIUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}


/* ==================================================
 * Ictus
 * ================================================== */

interior b32
_nuper_percussit (
    constans PugnaAthleta* a,
    constans PugnaAthleta* prior)
{
    redde a->actus == PUGNA_FERIT && a->percussit
        && !(prior->actus == PUGNA_FERIT && prior->percussit
            && prior->ictus == a->ictus);
}

interior b32
_in_arcu (
    constans PugnaAthleta* a,
      constans PugnaMores* mores,
                      f32  x,
                      f32  z)
{
    constans PugnaMosIctus* i = &mores->ictus[a->ictus];
                       f32  l;

    x -= a->x;
    z -= a->z;
    l = (f32)sqrt((f64)(x * x + z * z));
    redde a->y > -1.0f && a->y < HARENA_VALVAE_ALTITUDO
        && l < i->distantia + a->portata
        && (l < 0.4f || x * a->ante_x + z * a->ante_z
            >= l * (f32)cos((f64)(i->angulus * GRADUS_RADIANTIS)));
}

/* vis circularis: @avellit dolii, aliter glandis vel impressionis */
interior vacuum
_vim_ferre (
    HarenaMachinae* m,
     CorporaMundus* mundus,
               f32  x,
               f32  y,
               f32  z,
               f32  radius,
               b32  avellit)
{
    StereometriaVector fons = _v(x, y < 0.5f ? 0.5f : y, z);
                   i32 k;

    per (k = ZEPHYRUM; k < m->valvarum; k++)
    {
        HarenaValva* v = &m->valvae[k];
                f32  a = v->situs.positio.x - x;
                f32  c = v->situs.positio.z - z;
                f32  l = (f32)sqrt((f64)(a * a + c * c));
                f32  r = avellit ? radius * AVULSIO
                    : radius + HARENA_VALVAE_LATITUDO * 0.5f;

        si (   v->status == HARENA_MACHINA_ABEST || l >= r
            || !corpora_linea_patet(mundus, fons, v->situs.positio))
        {
            perge;
        }
        a = l > 0.001f ? a / l : 0.0f;
        c = l > 0.001f ? c / l : 1.0f;
        si (!avellit)
        {
            _valvam_iactare(m, v, mundus, a, c, GLANDIS_VALVAE);
        }
        alioquin si (v->status == HARENA_MACHINA_PENDET)
        {
            StereometriaVector nunc;

            /* mundus eam iam pepulit: cardo solus tollitur */
            (vacuum)corpora_articulum_tollere(mundus, v->articulus);
            v->status  = HARENA_MACHINA_SOLUTA;
            v->clausa  = FALSUM;
            nunc       = corpora_velocitas(mundus, v->corpus);
            nunc.y     += AVULSAE_SURSUM;
            (vacuum)corpora_velocitatem_ponere(mundus, v->corpus, nunc,
                _v(c * 5.0f, k % II ? 2.0f : -2.0f, -a * 5.0f));
            _nuntiare(m, HARENA_MACHINAE_VALVA_AVELLITUR,
                v->situs.positio);
        }
    }
    per (k = ZEPHYRUM; k < m->lucernarum; k++)
    {
        HarenaLucerna* l = &m->lucernae[k];
                  f32  a = l->situs.positio.x - x;
                  f32  c = l->situs.positio.z - z;
                  f32  d = (f32)sqrt((f64)(a * a + c * c));

        si (   l->status == HARENA_MACHINA_PENDET && d < radius + 0.2f
            && corpora_linea_patet(mundus, fons, l->situs.positio))
        {
            _lucernam_icere(m, l, mundus, d > 0.001f ? a / d : 0.0f,
                d > 0.001f ? c / d : 1.0f, VERUM);
        }
    }
}

interior vacuum
_ictus_curare (
           HarenaMachinae* m,
            CorporaMundus* mundus,
           constans Pugna* pugna,
      constans PugnaMores* mores,
    constans PugnaAthleta* priores,
        constans Missilia* missilia)
{
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < pugna->athletarum; j++)
    {
        constans PugnaAthleta* a = &pugna->athletae[j];

        si (!_nuper_percussit(a, &priores[j]))
        {
            perge;
        }
        per (k = ZEPHYRUM; k < m->valvarum; k++)
        {
            f32 x;
            f32 z;

            si (m->valvae[k].status == HARENA_MACHINA_ABEST)
            {
                perge;
            }
            _valvae_punctum(&m->valvae[k], a->x, a->z, &x, &z);
            si (_in_arcu(a, mores, x, z))
            {
                _valvam_iactare(m, &m->valvae[k], mundus, a->ante_x,
                    a->ante_z, ICTUS_VALVAE);
            }
        }
        per (k = ZEPHYRUM; k < m->lucernarum; k++)
        {
            HarenaLucerna* l = &m->lucernae[k];

            si (_in_arcu(a, mores, l->situs.positio.x,
                l->situs.positio.z))
            {
                _lucernam_icere(m, l, mundus, a->ante_x, a->ante_z,
                    a->ictus + I == PUGNA_ICTUUM);
            }
        }
    }
    per (k = ZEPHYRUM; k < pugna->eventuum; k++)
    {
        constans PugnaEventus* e = &pugna->eventus[k];

        si (e->genus == PUGNA_EVENTUS_EXPLODIT)
        {
            _vim_ferre(m, mundus, e->x, e->y, e->z, e->vis, VERUM);
        }
        alioquin si (e->genus == PUGNA_EVENTUS_IMPRIMIT)
        {
            _vim_ferre(m, mundus, e->x, e->y, e->z,
                mores->impressio_distantia, FALSUM);
        }
    }
    per (k = ZEPHYRUM; missilia && k < missilia->eventuum; k++)
    {
        constans MissiliaEventus* e = &missilia->eventus[k];

        si (e->genus == MISSILIA_EVENTUS_RUMPITUR)
        {
            _vim_ferre(m, mundus, e->x, e->y, e->z, e->vis, FALSUM);
        }
    }
}


/* ==================================================
 * Post gradum
 * ================================================== */

vacuum
harena_machinae_post (
             HarenaMachinae* m,
                        s32  partes,
             HarenaHypogeum* h,
                      Pugna* pugna,
        constans PugnaMores* mores,
     constans HypogeumMores* incolarum,
      constans PugnaAthleta* priores,
          constans Missilia* missilia,
              PugnaElementa* elementa)
{
    CorporaMundus* mundus;
              i32  k;

    m->eventuum = ZEPHYRUM;
    si (!h->corpora_doliorum)
    {
        redde;
    }
    si (!harena_machinae_praesentes(m, h))
    {
        _struere(m, partes, h);
        redde;
    }
    mundus = harena_dolia_mundus(h->corpora_doliorum);
    per (k = ZEPHYRUM; k < m->valvarum; k++)
    {
        HarenaValva* v = &m->valvae[k];

        si (v->status == HARENA_MACHINA_ABEST)
        {
            perge;
        }
        v->prior = v->situs;
        v->situs = corpora_situs(mundus, v->corpus);
        si (v->status == HARENA_MACHINA_PENDET)
        {
            _valvam_claudere(m, v, mundus);
            si (v->iactata)
            {
                _valva_ferire(m, v, mundus, pugna, mores);
            }
        }
        alioquin si (v->situs.positio.y < LAPSUM)
        {
            (vacuum)corpora_tollere(mundus, v->corpus);
            v->status = HARENA_MACHINA_ABEST;
        }
    }
    per (k = ZEPHYRUM; k < m->lucernarum; k++)
    {
        HarenaLucerna* l = &m->lucernae[k];

        si (l->status == HARENA_MACHINA_ABEST)
        {
            perge;
        }
        l->prior = l->situs;
        l->situs = corpora_situs(mundus, l->corpus);
        si (l->status == HARENA_MACHINA_PENDET)
        {
            _lucernam_lenire(l, mundus);
            perge;
        }
        l->mora++;
        si (_lucerna_cecidit(l, pugna))
        {
            _lucernam_frangere(m, l, mundus, h, pugna, mores, incolarum,
                elementa);
        }
    }
    si (m->valvarum || m->lucernarum)
    {
        i32 ante = m->eventuum;

        _ictus_curare(m, mundus, pugna, mores, priores, missilia);
        si (m->eventuum > ante)
        {
            harena_dolia_agitare(h->corpora_doliorum);
        }
    }
}
