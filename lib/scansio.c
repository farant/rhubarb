/* scansio.c - vide scansio.h */

#include "scansio.h"
#include <math.h>
#include <string.h>

#define GENU_A_MURO        0.12f
#define VISUS_MURI         1.9f
#define ANSAE_CANDIDATAE   XLVIII
#define ANSAE_SALTUS       1024u    /* intra saltum unum */
#define MORA_MANUS         0.21f    /* secundae */
#define MORA_PEDIS         0.18f
#define LUCRUM             0.12f    /* passus brevior non fit */
#define RADIUS_ANSAE       0.55f
#define EXTENSIO           0.975f
#define CONATUS            0.11f    /* colligit ante saltum */
#define INTUS_PROCUL     12.0f
#define CORPORIS_FRONS   0.12f   /* pectus a muro in quem it */
#define CORPORIS_LATUS   0.26f   /* a pectore ad latus */
#define SALTUS_MAXIMUS     3.3f
#define SALTUS_MINIMUS     0.55f
#define SALTUS_LIBER       1.5f
#define GRAVITAS           19.0f
#define EMERSIO            1.15f
#define HAESIO             0.12f    /* via clausa: aliud temptatur */
#define MORA_QUAERENDI     0.25f    /* via non inventa: iterum */
#define PROFECTUS          0.12f    /* minus: in loco manet */
#define MORA_LAPSUS        0.45f    /* deorsum tendens labi incipit */
#define LAPSUS_CELERITAS   4.6f
#define RIGOR              13.0f    /* elateris corporis */
#define AMBULATIO          1.8f     /* in solo, per secundam */
#define VERSURA            2.6f     /* radiani per secundam */

#define ADDERE(a, b)       stereometria_addere((a), (b))
#define DEMERE(a, b)       stereometria_subtrahere((a), (b))
#define PER(a, k)          stereometria_scalare((a), (k))

nomen structura {
    StereometriaVector dextra;
    StereometriaVector sursum;
    StereometriaVector foras;
} Axes;

interior StereometriaVector
_caelum (vacuum)
{
    redde stereometria_vector(0.0f, 1.0f, 0.0f);
}

interior f32
_lenire (
    f32 u)
{
    u = u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u;
    redde u * u * (3.0f - 2.0f * u);
}

interior Axes
_axes (
    constans Scansor* s)
{
    Axes a;

    a.foras   = s->foras;
    a.sursum  = DEMERE(_caelum(), PER(s->foras, s->foras.y));
    si (stereometria_longitudo(a.sursum) < 0.05f)
    {
        a.sursum = _caelum();
    }
    a.sursum  = stereometria_normalizare(a.sursum);
    a.dextra  = stereometria_normalizare(stereometria_crux(a.sursum,
        a.foras));
    redde a;
}

interior StereometriaVector
_in_muro (
    constans Axes* a,
              f32  dextrorsum,
              f32  sursum)
{
    redde ADDERE(PER(a->dextra, dextrorsum), PER(a->sursum, sursum));
}

interior b32
_manus_est (
    i32 k)
{
    redde k <= SCANSOR_MANUS_DEXTRA;
}

interior StereometriaVector
_radix_membri (
         constans Scansor* s,
            constans Axes* a,
       StereometriaVector  pectus,
                      i32  k)
{
    redde ADDERE(pectus, ADDERE(PER(a->dextra,
        s->corpus.radices[k][ZEPHYRUM]),
        PER(s->axis, s->corpus.radices[k][I])));
}

interior f32
_longitudo_membri (
    constans Scansor* s,
                 i32  k)
{
    constans ScansorCorpus* c = &s->corpus;

    redde EXTENSIO * (_manus_est(k) ? c->bracchium + c->antebracchium
        : c->femur + c->tibia);
}

interior vacuum
_statum_mutare (
          Scansor* s,
    ScansorStatus  status)
{
    s->status = status;
    s->tempus = 0.0f;
}

vacuum
scansor_corpus_ordinarium (
    ScansorCorpus* c)
{
    hic_manens constans ScansorCorpus ORDINARIUM = {
        1.30f, 0.40f, 0.44f, 0.44f, 0.42f, 0.42f, 0.22f, 0.07f,
        { { -0.25f, 0.16f }, { 0.25f, 0.16f }, { -0.14f, -0.44f },
            { 0.14f, -0.44f } },
        { { -0.30f, 0.62f }, { 0.30f, 0.62f }, { -0.20f, -1.06f },
            { 0.20f, -1.06f } },
        { 0.40f, 0.34f }, 1.32f, 0.78f
    };

    *c = ORDINARIUM;
}

vacuum
scansor_initiare (
                   Scansor* s,
    constans ScansioFacies* facies)
{
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->facies   = facies;
    scansor_corpus_ordinarium(&s->corpus);
    s->axis     = _caelum();
    s->foras    = stereometria_vector(0.0f, 0.0f, 1.0f);
    s->status   = SCANSOR_CADIT;
    s->dimissa  = 100000.0f;
}

vacuum
scansor_ponere (
               Scansor* s,
    StereometriaVector  pectus,
    StereometriaVector  foras)
{
       constans ScansioFacies* facies = s->facies;
                ScansorCorpus  corpus = s->corpus;
                         Axes  a;
                          i32  k;

    scansor_initiare(s, facies);
    s->corpus  = corpus;
    s->pectus  = pectus;
    s->foras   = stereometria_normalizare(foras);
    a          = _axes(s);
    per (k = ZEPHYRUM; k < SCANSOR_MEMBRA; k++)
    {
        ScansorManus* m = &s->membra[k];

        m->locus = ADDERE(pectus, _in_muro(&a,
            s->corpus.quies[k][ZEPHYRUM],
            s->corpus.quies[k][I]));
        m->foras   = s->foras;
        m->pars    = 1.0f;
        m->ansa    = -I;
        m->digiti  = PER(s->foras, -1.0f);
    }
}


/* ==================================================
 * Membra
 * ================================================== */

interior vacuum
_membrum_mittere (
               Scansor* s,
                   i32  k,
    StereometriaVector  ad,
    StereometriaVector  foras,
                   s32  ansa,
                   f32  duratio)
{
    ScansorManus* m = &s->membra[k];

    m->ab        = m->locus;
    m->ad        = ad;
    m->ad_foras  = foras;
    m->ansa      = ansa;
    m->pars      = 0.0f;
    m->duratio   = duratio;
    m->tenet     = VERUM;
    s->passus++;
    si (_manus_est(k))
    {
        s->manus_ultima = (s32)k;
    }
}

interior vacuum
_membra_promovere (
    Scansor* s,
        f32  dt)
{
    i32 k;

    per (k = ZEPHYRUM; k < SCANSOR_MEMBRA; k++)
    {
        ScansorManus* m = &s->membra[k];
                 f32  u;

        si (!m->tenet || !(m->pars < 1.0f))
        {
            perge;
        }
        m->pars += dt / m->duratio;
        si (!(m->pars < 1.0f))
        {
            m->pars   = 1.0f;
            m->locus  = m->ad;
            m->foras  = m->ad_foras;
            perge;
        }
        u         = _lenire(m->pars);
        m->locus  = ADDERE(stereometria_miscere(m->ab, m->ad, u),
            PER(s->status == SCANSOR_STAT ? _caelum() : s->foras,
            0.15f * (f32)sin((f64)(u
                * STEREOMETRIA_PI))));
        m->foras  = stereometria_normalizare(stereometria_miscere(
            m->foras, m->ad_foras, u));
    }
}

/* locus quem corpus pro membro @k ponderet */
interior StereometriaVector
_locus_ponderis (
    constans ScansorManus* m)
{
    redde m->pars < 1.0f ? stereometria_miscere(m->ab, m->ad,
        _lenire(m->pars)) : m->locus;
}

/* Ansam optimam prope @petitum quaerere, quam membrum e pectore
 * @pectore attingat. @lucrum: minimum secundum @via a loco praesenti.
 * Redde: index aut -I */
interior s32
_ansam_eligere (
         constans Scansor* s,
            constans Axes* a,
                      i32  k,
       StereometriaVector  petitum,
       StereometriaVector  pectus,
       StereometriaVector  via,
                      f32  lucrum,
                      f32* pretium)
{
     constans ScansioAnsa* ansae    = scansio_ansae(s->facies, NIHIL);
    constans ScansorManus* alterum  = &s->membra[k ^ I];
       StereometriaVector  radix    = _radix_membri(s, a, pectus, k);
                      f32  latus    = (k & I) ? 1.0f : -1.0f;
                      s32  optima   = -I;
                      i32  indices[ANSAE_CANDIDATAE];
                      i32  n = scansio_ansas_quaerere(s->facies,
                          petitum, RADIUS_ANSAE, indices,
                          ANSAE_CANDIDATAE);
                      i32 q;

    per (q = ZEPHYRUM; q < n; q++)
    {
        constans ScansioAnsa* h = &ansae[indices[q]];
          StereometriaVector  motus = DEMERE(h->locus,
              s->membra[k].locus);
                         f32 p;

        si (   stereometria_longitudo(DEMERE(h->locus, radix))
               > _longitudo_membri(s, k)
            || stereometria_productum(h->foras, s->foras) < 0.1f
            || stereometria_productum(motus, via) < lucrum)
        {
            perge;
        }
        si (alterum->tenet)
        {
            StereometriaVector d = DEMERE(h->locus, _locus_ponderis(
                alterum));

            /* membra non decussantur nec locum eundem tenent */
            si (   stereometria_productum(d, a->dextra) * latus < 0.06f
                || stereometria_longitudo(d) < 0.14f)
            {
                perge;
            }
        }
        p = stereometria_longitudo(DEMERE(h->locus, petitum))
            - 0.18f * h->bonitas;
        si (optima < ZEPHYRUM || p < *pretium)
        {
            optima    = (s32)indices[q];
            *pretium  = p;
        }
    }
    redde optima;
}

/* superficies ipsa prope @petitum. @quaevis: etiam non libera (pes
 * premit) */
interior b32
_superficiem_quaerere (
     constans Scansor* s,
        constans Axes* a,
                  i32  k,
   StereometriaVector  petitum,
   StereometriaVector  pectus,
                  b32  quaevis,
        ScansioTactus* tactus)
{
    StereometriaVector origo = ADDERE(petitum, PER(s->foras, 0.9f));

    redde scansio_radium_mittere(s->facies, origo, PER(s->foras, -1.0f),
            1.9f, tactus)
        && tactus->adversa && (quaevis || tactus->libera)
        && tactus->normalis.y < 0.85f && tactus->normalis.y > -0.75f
        && stereometria_longitudo(DEMERE(tactus->locus, _radix_membri(s,
        a, pectus,
            k))) <= _longitudo_membri(s, k);
}

/* membrum @k versus @petitum mittere si locus est. @via nulla:
 * quietis */
interior b32
_membrum_petere (
               Scansor* s,
         constans Axes* a,
                   i32  k,
    StereometriaVector  petitum,
    StereometriaVector  via)
{
                   f32 mora = _manus_est(k) ? MORA_MANUS : MORA_PEDIS;
                   b32 tendit = stereometria_longitudo(via) > 0.5f;
                   f32 lucrum = tendit && s->membra[k].tenet ? LUCRUM
                       : -10.0f;
    /* corpus, dum membrum it, ipsum quoque it */
    StereometriaVector pectus   = ADDERE(s->pectus, PER(via, 0.16f));
                   f32 pretium  = 0.0f;
                   s32 ansa = _ansam_eligere(s, a, k, petitum, pectus,
                       via, lucrum, &pretium);
         ScansioTactus t;

    si (   (ansa < ZEPHYRUM || pretium > 0.32f)
        && _superficiem_quaerere(s, a, k, petitum, pectus,
               !_manus_est(k), &t)
        && stereometria_productum(DEMERE(t.locus, s->membra[k].locus),
        via)
           >= lucrum)
    {
        _membrum_mittere(s, k, t.locus, t.normalis, -I, mora);
        redde VERUM;
    }
    si (ansa >= ZEPHYRUM)
    {
        constans ScansioAnsa* h = &scansio_ansae(s->facies, NIHIL)[
            ansa];

        si (ansa == s->membra[k].ansa && s->membra[k].tenet)
        {
            redde FALSUM;
        }
        _membrum_mittere(s, k, h->locus, h->foras, ansa, mora);
        redde VERUM;
    }
    redde FALSUM;
}

/* par membrorum (manus aut pedes): quod plus restat proximum movetur.
 * Redde: FALSUM si movendum erat nec potuit */
interior b32
_par_gradi (
               Scansor* s,
         constans Axes* a,
                   i32  primum,
    StereometriaVector  via)
{
    b32 tendit = stereometria_longitudo(via) > 0.5f;
    f32 passus = s->corpus.passus[primum == ZEPHYRUM
        ? ZEPHYRUM : I];
                   f32 mora[II];
    StereometriaVector petita[II];
    StereometriaVector manus = PER(ADDERE(_locus_ponderis(
        &s->membra[ZEPHYRUM]), _locus_ponderis(&s->membra[I])), 0.5f);
    i32 electum;
    i32 k;

    si (   s->membra[primum].pars < 1.0f
        || s->membra[primum + I].pars < 1.0f)
    {
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        constans ScansorManus* m = &s->membra[primum + k];
           StereometriaVector  quies = ADDERE(s->pectus, ADDERE(
               PER(a->foras, -s->corpus.distantia), _in_muro(a,
               s->corpus.quies[primum + k][ZEPHYRUM],
               s->corpus.quies[primum + k][I])));

        petita[k] = ADDERE(quies, PER(via, passus));
        si (primum == SCANSOR_PES_SINISTER)
        {
            f32 altius = stereometria_productum(DEMERE(petita[k],
                manus), a->sursum)
                + s->corpus.pedes_infra;

            /* manibus haerentibus corpus non contrahitur */
            si (altius > 0.0f)
            {
                petita[k] = DEMERE(petita[k], PER(a->sursum, altius));
            }
        }
        si (!m->tenet)
        {
            mora[k] = 9.0f;
        }
        alioquin si (tendit)
        {
            mora[k] = stereometria_productum(DEMERE(petita[k],
                m->locus), via);
            /* pes manui adversus primus it */
            si (   primum == SCANSOR_PES_SINISTER && k
                != (i32)s->manus_ultima)
            {
                mora[k] += 0.06f;
            }
        }
        alioquin
        {
            StereometriaVector d = DEMERE(quies, m->locus);

            d        = DEMERE(d, PER(a->foras, stereometria_productum(d,
                a->foras)));
            mora[k]  = stereometria_longitudo(d) - 0.38f;
        }
    }
    electum = mora[I] > mora[ZEPHYRUM] ? I : ZEPHYRUM;
    si (mora[electum] < (tendit ? passus * 0.75f : 0.0f))
    {
        redde VERUM;
    }
    si (_membrum_petere(s, a, primum + electum, petita[electum], via))
    {
        redde VERUM;
    }
    electum ^= I;
    redde mora[electum] > LUCRUM && _membrum_petere(s, a,
        primum + electum, petita[electum], via);
}


/* ==================================================
 * Corpus
 * ================================================== */

/* normalis muri ex radiis quinque; @distantia media. FALSUM: nullus */
interior b32
_murum_sentire (
    Scansor* s,
        f32  dt,
        f32* distantia)
{
    hic_manens constans f32 LOCI[V][II] = {
        { 0.0f, 0.0f }, { 0.0f, 0.45f }, { 0.0f, -0.7f },
        { -0.35f, 0.0f }, { 0.35f, 0.0f }
    };
                  Axes a      = _axes(s);
    StereometriaVector summa  = stereometria_vector(0.0f, 0.0f, 0.0f);
                   f32 totum  = 0.0f;
                   i32 n      = ZEPHYRUM;
                   i32 k;
                   f32 u;

    per (k = ZEPHYRUM; k < V; k++)
    {
        ScansioTactus t;

        si (   scansio_radium_mittere(s->facies, ADDERE(s->pectus,
                _in_muro(&a, LOCI[k][ZEPHYRUM], LOCI[k][I])),
                PER(s->foras, -1.0f), VISUS_MURI, &t)
            && t.adversa && t.normalis.y < 0.8f)
        {
            summa = ADDERE(summa, t.normalis);
            totum += t.distantia;
            n++;
        }
    }
    si (n == ZEPHYRUM || stereometria_longitudo(summa) < 0.1f)
    {
        redde FALSUM;
    }
    u         = dt * 5.0f;
    s->foras  = stereometria_normalizare(stereometria_miscere(s->foras,
        stereometria_normalizare(summa), u > 1.0f ? 1.0f : u));
    /* corpus numquam supinum */
    si (s->foras.y > 0.55f || s->foras.y < -0.45f)
    {
        s->foras.y  = s->foras.y > 0.0f ? 0.55f : -0.45f;
        s->foras    = stereometria_normalizare(s->foras);
    }
    *distantia = totum / (f32)n;
    redde VERUM;
}

interior vacuum
_corpus_trahere (
               Scansor* s,
    StereometriaVector  scopus,
                   f32  dt)
{
    StereometriaVector vis = DEMERE(PER(DEMERE(scopus, s->pectus),
        RIGOR * RIGOR), PER(s->velocitas, 1.7f * RIGOR));

    s->velocitas  = ADDERE(s->velocitas, PER(vis, dt));
    s->pectus     = ADDERE(s->pectus, PER(s->velocitas, dt));
}

interior vacuum
_pedes_longinquos_solvere (
          Scansor* s,
    constans Axes* a)
{
    i32 k;

    per (k = SCANSOR_PES_SINISTER; k < SCANSOR_MEMBRA; k++)
    {
        si (   s->membra[k].tenet && stereometria_longitudo(DEMERE(
            s->membra[k].locus, _radix_membri(s, a, s->pectus, k)))
            > _longitudo_membri(s, k))
        {
            s->membra[k].tenet  = FALSUM;
            s->membra[k].pars   = 1.0f;
            s->membra[k].ansa   = -I;
        }
    }
}

/* membra quae tenent corpus retinent: radix intra longitudinem */
/* manus duae nimis distant: longinquior cedit, altera tenet */
interior vacuum
_manum_longinquam_solvere (
          Scansor* s,
    constans Axes* a)
{
    f32 l[II];
    i32 k;

    si (!s->membra[ZEPHYRUM].tenet || !s->membra[I].tenet)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        l[k] = s->membra[k].pars < 1.0f ? 0.0f
            : stereometria_longitudo(DEMERE(s->membra[k].locus,
            _radix_membri(s, a, s->pectus, k)));
    }
    k = l[I] > l[ZEPHYRUM] ? I : ZEPHYRUM;
    si (l[k] > _longitudo_membri(s, k) && l[I - k] > 0.0f)
    {
        s->membra[k].tenet  = FALSUM;
        s->membra[k].pars   = 1.0f;
        s->membra[k].ansa   = -I;
    }
}

interior vacuum
_corpus_retinere (
          Scansor* s,
    constans Axes* a)
{
    i32 iter;
    i32 k;
    b32 superest = FALSUM;

    per (iter = ZEPHYRUM; iter < XII; iter++)
    {
        /* pes qui manibus repugnat dimittitur */
        si (iter == V && superest)
        {
            _pedes_longinquos_solvere(s, a);
        }
        alioquin si (iter == VIII && superest)
        {
            _manum_longinquam_solvere(s, a);
        }
        superest = FALSUM;
        si (iter == XI)
        {
            frange;
        }
        per (k = ZEPHYRUM; k < SCANSOR_MEMBRA; k++)
        {
            constans ScansorManus* m = &s->membra[k];
               StereometriaVector  d;
                              f32  l;

            si (!m->tenet || m->pars < 1.0f)
            {
                perge;
            }
            d = DEMERE(m->locus, _radix_membri(s, a, s->pectus, k));
            l = stereometria_longitudo(d);
            si (l > _longitudo_membri(s, k) + 0.004f)
            {
                superest = VERUM;
            }
            si (l > _longitudo_membri(s, k))
            {
                s->pectus = ADDERE(s->pectus, PER(d, (l
                    - _longitudo_membri(s, k)) / l));
            }
        }
    }
}

interior vacuum
_spinam_curare (
          Scansor* s,
    constans Axes* a,
              f32  dt)
{
    StereometriaVector petita  = a->sursum;
                   f32 u       = dt * 7.0f;

    si (   s->membra[ZEPHYRUM].tenet && s->membra[I].tenet
        && s->membra[II].tenet && s->membra[III].tenet)
    {
        StereometriaVector d = DEMERE(ADDERE(
            _locus_ponderis(&s->membra[ZEPHYRUM]),
            _locus_ponderis(&s->membra[I])), ADDERE(
            _locus_ponderis(&s->membra[II]),
            _locus_ponderis(&s->membra[III])));
        f32 y = stereometria_productum(d, a->sursum);

        si (y > 0.2f)
        {
            f32 x = stereometria_productum(d, a->dextra) / y;

            x = x > 0.45f ? 0.45f : x < -0.45f ? -0.45f : x;
            petita = stereometria_normalizare(ADDERE(a->sursum,
                PER(a->dextra, x)));
        }
    }
    s->axis = stereometria_normalizare(stereometria_miscere(s->axis,
        petita, u > 1.0f ? 1.0f : u));
}

/* inter @ab et @ad nihil stat (paulo ante murum mensum) */
interior b32
_via_patet (
     constans Scansor* s,
   StereometriaVector  ab,
   StereometriaVector  ad)
{
    StereometriaVector d          = DEMERE(ad, ab);
                   f32 longitudo  = stereometria_longitudo(d);
         ScansioTactus t;

    redde longitudo < 0.05f || !scansio_radium_mittere(s->facies, ab,
        PER(d, 1.0f / longitudo), longitudo - 0.02f, &t);
}

/* pectus sub ansa pendens */
interior StereometriaVector
_sub_ansa (
      constans Scansor* s,
    StereometriaVector ansa,
    StereometriaVector foras)
{
    StereometriaVector p = ADDERE(ansa, PER(stereometria_normalizare(
        stereometria_vector(foras.x, 0.0f, foras.z)),
        s->corpus.distantia));

    p.y -= s->corpus.pendens - 0.04f;
    redde p;
}

/* corpus in @p stare potest: non intra solidum (facies prima @foras
 * a tergo offenditur) */
interior b32
_corpus_patet (
     constans Scansor* s,
   StereometriaVector  p,
   StereometriaVector  foras)
{
    ScansioTactus t;

    redde !scansio_radium_mittere(s->facies, p,
        stereometria_normalizare(
        stereometria_vector(foras.x, 0.0f, foras.z)), INTUS_PROCUL, &t)
        || t.adversa;
}

/* @p a muris lateralibus (domus vicina, angulus interior) latitudine
 * corporis removetur; in rima angusta medium tenet */
interior StereometriaVector
_latera_vacare (
     constans Scansor* s,
   StereometriaVector  p,
   StereometriaVector  dextra,
   StereometriaVector  sursum)
{
    f32 spatia[II];
    i32 k;

    spatia[ZEPHYRUM]  = CORPORIS_LATUS;
    spatia[I]         = CORPORIS_LATUS;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        StereometriaVector via = PER(dextra, (k & I) ? 1.0f : -1.0f);
        StereometriaVector ab  = k < II ? p : ADDERE(p, PER(sursum,
            -0.5f));
             ScansioTactus t;

        si (   scansio_radium_mittere(s->facies, ab, via,
                   CORPORIS_LATUS, &t)
            && t.adversa && stereometria_productum(t.normalis, via)
               < -0.5f
            && t.distantia < spatia[k & I])
        {
            spatia[k & I] = t.distantia;
        }
    }
    redde ADDERE(p, PER(dextra, spatia[I] - spatia[ZEPHYRUM]));
}

/* murus alter (domus vicina, angulus interior): corpus latera habet,
 * et per murum numquam transit */
interior vacuum
_corpus_excludere (
               Scansor* s,
    StereometriaVector  prius)
{
                  Axes a = _axes(s);
    StereometriaVector d = DEMERE(s->pectus, prius);
                   f32 l = stereometria_longitudo(d);
         ScansioTactus t;

    si (   l > 0.0001f
        && scansio_radium_mittere(s->facies, prius, PER(d, 1.0f / l),
               l + CORPORIS_FRONS, &t)
        && t.adversa && t.distantia < l + CORPORIS_FRONS)
    {
        /* secundum murum labi licet, intrare non */
        f32 intro = -stereometria_productum(d, t.normalis);
        f32 licet = t.distantia > CORPORIS_FRONS
            ? (t.distantia - CORPORIS_FRONS) / l * intro : 0.0f;

        si (intro > licet)
        {
            s->pectus = ADDERE(s->pectus, PER(t.normalis, intro
                - licet));
            s->velocitas = ADDERE(s->velocitas, PER(t.normalis,
                -stereometria_productum(s->velocitas, t.normalis)));
        }
    }
    s->pectus = _latera_vacare(s, s->pectus, a.dextra, a.sursum);
}


/* ==================================================
 * Emersio
 * ================================================== */

interior b32
_emergere (
    Scansor* s)
{
    constans ScansorManus* m = &s->membra[
        s->membra[I].locus.y > s->membra[ZEPHYRUM].locus.y ? I
        : ZEPHYRUM];
    StereometriaVector intro = stereometria_normalizare(
        stereometria_vector(-s->foras.x, 0.0f, -s->foras.z));
                   f32 quanto;

    si (m->locus.y - s->pectus.y > 1.0f)
    {
        redde FALSUM;
    }
    per (quanto = 0.4f; quanto < 1.5f; quanto += 0.2f)
    {
        StereometriaVector supra = ADDERE(m->locus, ADDERE(PER(intro,
            quanto), stereometria_vector(0.0f, 0.9f, 0.0f)));
             ScansioTactus t;
             ScansioTactus tectum;

        si (   scansio_radium_mittere(s->facies, supra, PER(_caelum(),
                   -1.0f), 1.4f, &t)
            && t.adversa && t.normalis.y > 0.62f
            && !scansio_radium_mittere(s->facies, ADDERE(t.locus,
                   PER(_caelum(), 0.1f)), _caelum(), 1.9f, &tectum)
            /* locus foris aditur: summum trabis intra murum non est humus */
            && _via_patet(s, ADDERE(m->locus, ADDERE(PER(s->foras,
            0.3f),
                   PER(_caelum(), 0.9f))), ADDERE(t.locus,
                   PER(_caelum(),
                   0.9f)))
            && _via_patet(s, ADDERE(m->locus, ADDERE(PER(s->foras,
            0.3f),
                   PER(_caelum(), 0.35f))), ADDERE(t.locus,
                   PER(_caelum(),
                   0.35f))))
        {
            s->humus   = t.locus;
            s->via_ab  = s->pectus;
            s->via_ad       = ADDERE(t.locus, PER(_caelum(),
                s->corpus.statura));
            s->via_duratio  = EMERSIO;
            s->velocitas    = stereometria_vector(0.0f, 0.0f, 0.0f);
            _statum_mutare(s, SCANSOR_EMERGIT);
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* pes in solo ad latus corporis stantis */
interior vacuum
_pedem_ponere (
               Scansor* s,
                   i32  k,
    StereometriaVector  medium)
{
                  Axes a = _axes(s);
    StereometriaVector p = ADDERE(medium, PER(a.dextra,
        (k & I) ? 0.17f : -0.17f));
         ScansioTactus t;

    si (scansio_radium_mittere(s->facies, ADDERE(p, PER(_caelum(),
        0.7f)), PER(_caelum(), -1.0f), 1.4f, &t))
    {
        p = t.locus;
    }
    _membrum_mittere(s, k, p, _caelum(), -I, 0.26f);
}

interior vacuum
_emersionem_gradi (
    Scansor* s,
        f32  dt)
{
    f32 prius  = s->tempus / s->via_duratio;
    f32 pars   = (s->tempus + dt) / s->via_duratio;
    f32 sursum;
    f32 intro;

    s->tempus += dt;
    si (!(pars < 1.0f))
    {
        pars = 1.0f;
    }
    /* sursum primum; intro cum coxae marginem superant */
    sursum       = _lenire(pars / 0.75f);
    intro        = _lenire((pars - 0.3f) / 0.65f);
    s->pectus.x  = s->via_ab.x + (s->via_ad.x - s->via_ab.x) * intro;
    s->pectus.z  = s->via_ab.z + (s->via_ad.z - s->via_ab.z) * intro;
    /* in medio pronum: caput demittitur, deinde surgit */
    s->pectus.y = s->via_ab.y + (s->via_ad.y - s->via_ab.y) * sursum
        - 0.28f * (f32)sin((f64)(STEREOMETRIA_PI * intro));
    s->axis = stereometria_normalizare(ADDERE(_caelum(), PER(s->foras,
        -0.75f * (f32)sin((f64)(STEREOMETRIA_PI * _lenire(pars))))));
    si (prius < 0.36f && pars >= 0.36f)
    {
        _pedem_ponere(s, (i32)(II + (s->manus_ultima ^ I)), s->humus);
    }
    si (prius < 0.6f && pars >= 0.6f)
    {
        _pedem_ponere(s, (i32)(II + s->manus_ultima), s->humus);
    }
    si (pars >= 0.7f)
    {
        s->membra[ZEPHYRUM].tenet  = FALSUM;
        s->membra[I].tenet         = FALSUM;
    }
    si (!(pars < 1.0f))
    {
        s->foras.y  = 0.0f;
        s->foras    = stereometria_normalizare(s->foras);
        s->axis     = _caelum();
        _statum_mutare(s, SCANSOR_STAT);
    }
}

interior StereometriaVector
_foras_vertere (
    StereometriaVector ab,
    StereometriaVector ad,
                   f32 u)
{
    f32 a = (f32)atan2((f64)ab.x, (f64)ab.z);
    f32 d = (f32)atan2((f64)ad.x, (f64)ad.z) - a;

    d = d > STEREOMETRIA_PI ? d - 2.0f * STEREOMETRIA_PI : d;
    d = d < -STEREOMETRIA_PI ? d + 2.0f * STEREOMETRIA_PI : d;
    a += d * _lenire(u);
    redde stereometria_vector((f32)sin((f64)a), 0.0f, (f32)cos((f64)a));
}


/* ==================================================
 * Saltus et casus
 * ================================================== */

/* ansa procul quo saltus tendat */
/* via saltus a manibus ad ansam: recta, aut foras circum id quod
 * prominet (subgrundam, coronam) */
interior b32
_saltus_patet (
        constans Scansor* s,
           constans Axes* a,
      StereometriaVector  manus,
    constans ScansioAnsa* ansa,
                     f32* tumor)
{
    hic_manens constans f32 TUMORES[] = { 0.0f, 0.5f, 1.0f };
    StereometriaVector ab = ADDERE(manus, PER(a->foras, 0.3f));
    StereometriaVector ad = ADDERE(ansa->locus, ADDERE(PER(ansa->foras,
        0.25f), stereometria_vector(0.0f, 0.08f, 0.0f)));
    i32 k;

    si (_via_patet(s, ab, ad))
    {
        *tumor = 0.0f;
        redde VERUM;
    }
    per (k = I; k < III; k++)
    {
        StereometriaVector medium = ADDERE(PER(ADDERE(ab, ad), 0.5f),
            PER(a->foras, TUMORES[k]));

        si (_via_patet(s, ab, medium) && _via_patet(s, medium, ad))
        {
            *tumor = TUMORES[k];
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_metam_quaerere (
               Scansor* s,
         constans Axes* a,
    StereometriaVector  via,
                   f32  minimum,
                   f32  altitudo)
{
    constans ScansioAnsa* ansae;
                     i32  indices[ANSAE_SALTUS];
                     i32  numerus;
                     i32  q;
                     f32  optimum = 0.0f;
      StereometriaVector  manus = PER(ADDERE(s->membra[ZEPHYRUM].locus,
          s->membra[I].locus), 0.5f);
           ScansioTactus t;

    si (s->status == SCANSOR_STAT)
    {
        /* manus stantis pendent; ad saltum tolluntur (@altitudo
         * supra pectus) */
        manus = ADDERE(s->pectus, ADDERE(PER(a->sursum, altitudo),
            PER(a->foras, -0.2f)));
    }
    ansae    = scansio_ansae(s->facies, NIHIL);
    numerus  = scansio_ansas_quaerere(s->facies, manus, SALTUS_MAXIMUS,
        indices, ANSAE_SALTUS);
    s->meta_ansa  = -I;
    per (q = ZEPHYRUM; q < numerus; q++)
    {
                       i32 k       = indices[q];
        StereometriaVector d       = DEMERE(ansae[k].locus, manus);
                       f32 procul  = stereometria_longitudo(d);
                       f32 rectum;
                       f32 p;
                       f32 tumor;

        si (   procul > SALTUS_MAXIMUS || procul < SALTUS_MINIMUS
            || stereometria_productum(ansae[k].foras, a->foras) < 0.3f)
        {
            perge;
        }
        rectum = stereometria_productum(d, via) / procul;
        p = procul + (1.0f - rectum) * 4.0f - 0.4f * ansae[k].bonitas;
        /* radii cari: ansa quae vincere non potest non temptatur */
        si (   rectum < minimum || (s->meta_ansa >= ZEPHYRUM
            && p >= optimum) || !_saltus_patet(s, a, manus, &ansae[k],
               &tumor)
            || !_corpus_patet(s, _sub_ansa(s, ansae[k].locus,
                   ansae[k].foras), ansae[k].foras))
        {
            perge;
        }
        p += tumor + 1.5f * (1.0f - stereometria_productum(
            ansae[k].foras, a->foras));
        si (s->meta_ansa < ZEPHYRUM || p < optimum)
        {
            optimum        = p;
            s->tumor       = tumor;
            s->meta_ansa   = (s32)k;
            s->meta        = ansae[k].locus;
            s->meta_foras  = ansae[k].foras;
        }
    }
    /* in saxo libero saltus longus potior est quam ansa proxima */
    si (   scansio_radium_mittere(s->facies, ADDERE(manus, ADDERE(
               PER(via, SALTUS_LIBER), PER(a->foras, 1.0f))),
               PER(a->foras, -1.0f), 2.2f, &t)
        && t.adversa && t.libera && t.normalis.y < 0.7f)
    {
        s->tumor       = 0.0f;
        s->meta        = t.locus;
        s->meta_foras  = t.normalis;
        s->meta_ansa   = -I;
        redde VERUM;
    }
    redde s->meta_ansa >= ZEPHYRUM;
}

interior vacuum
_salire (
    Scansor* s)
{
    f32 procul;
    i32 k;

    s->via_ab = s->pectus;
    s->via_ad = _sub_ansa(s, s->meta, s->meta_foras);
    s->via_ad    = _latera_vacare(s, s->via_ad, stereometria_crux(
        _caelum(), stereometria_normalizare(stereometria_vector(
        s->meta_foras.x, 0.0f, s->meta_foras.z))), _caelum());
    s->foras_ab  = s->foras;
    procul = stereometria_longitudo(DEMERE(s->via_ad,
        s->via_ab));
    s->via_duratio = 0.26f + 0.12f * procul;
    s->saltus++;
    per (k = ZEPHYRUM; k < SCANSOR_MEMBRA; k++)
    {
        s->membra[k].tenet  = FALSUM;
        s->membra[k].pars   = 1.0f;
        s->membra[k].ansa   = -I;
    }
    _statum_mutare(s, SCANSOR_SALIT);
}

/* membra libera leniter ad positum in corpore ducuntur */
interior vacuum
_membrum_liberum (
               Scansor* s,
                   i32  k,
    StereometriaVector  petitum,
                   f32  celeritas,
                   f32  dt)
{
    f32 u = celeritas * dt;

    s->membra[k].locus  = stereometria_miscere(s->membra[k].locus,
        petitum, u > 1.0f ? 1.0f : u);
    s->membra[k].foras = stereometria_normalizare(stereometria_miscere(
        s->membra[k].foras, s->foras, u > 1.0f ? 1.0f : u));
}

interior vacuum
_membra_libera_curare (
    Scansor* s,
        f32  dt)
{
    Axes a = _axes(s);
     i32 k;

    per (k = ZEPHYRUM; k < SCANSOR_MEMBRA; k++)
    {
        StereometriaVector radix;
        StereometriaVector petitum;
                       f32 latus = (k & I) ? 1.0f : -1.0f;
                       f32 pendulum;

        si (s->membra[k].tenet)
        {
            perge;
        }
        radix     = _radix_membri(s, &a, s->pectus, k);
        pendulum  = (f32)sin((f64)(s->tempus_totum * 3.1f + latus
            * 0.5f));
        si (s->status == SCANSOR_LABITUR)
        {
            ScansioTactus t;

            /* manus sinistra et pedes saxum radunt, dextra librat */
            petitum = ADDERE(s->pectus, _in_muro(&a, latus * (
                _manus_est(k) ? 0.34f : 0.2f), _manus_est(k) ? 0.5f
                : (k & I) ? -0.92f : -1.06f));
            si (k == SCANSOR_MANUS_DEXTRA)
            {
                petitum = ADDERE(radix, ADDERE(ADDERE(PER(a.dextra,
                    0.5f), PER(s->foras, 0.35f)), PER(a.sursum, 0.3f
                    + 0.08f * pendulum)));
            }
            alioquin si (scansio_radium_mittere(s->facies, ADDERE(
                         petitum, PER(s->foras, 0.6f)), PER(s->foras,
                         -1.0f),
                         1.6f, &t))
            {
                petitum = t.locus;
            }
            _membrum_liberum(s, k, petitum, 30.0f, dt);
            perge;
        }
        si (s->status == SCANSOR_SALIT && _manus_est(k))
        {
            f32 u = _lenire((s->tempus / s->via_duratio - 0.35f)
                / 0.5f);

            petitum = stereometria_miscere(ADDERE(radix, ADDERE(
                PER(a.dextra, latus * 0.35f), PER(s->foras, 0.3f))),
                ADDERE(s->meta, PER(a.dextra, latus * 0.16f)), u);
            _membrum_liberum(s, k, petitum, 22.0f, dt);
        }
        alioquin si (   s->status == SCANSOR_STAT
                     || (s->status == SCANSOR_EMERGIT && _manus_est(k)))
        {
            petitum = ADDERE(radix, ADDERE(PER(a.dextra, latus * 0.16f),
                stereometria_vector(0.0f, _manus_est(k) ? -0.84f
                : -0.8f, 0.0f)));
            _membrum_liberum(s, k, petitum, 7.0f, dt);
        }
        alioquin si (_manus_est(k))
        {
            /* cadit: bracchia sursum patent */
            petitum = ADDERE(radix, ADDERE(PER(a.dextra, latus * 0.4f),
                stereometria_vector(0.0f, 0.5f, 0.0f)));
            _membrum_liberum(s, k, petitum, 9.0f, dt);
        }
        alioquin
        {
            /* crura pendent et trahuntur */
            petitum = ADDERE(radix, ADDERE(ADDERE(PER(a.dextra, latus
                * 0.05f + 0.07f * pendulum), PER(s->foras, 0.12f + 0.06f
                * pendulum)), stereometria_vector(0.0f, latus > 0.0f
                ? -0.74f : -0.79f, 0.0f)));
            petitum = ADDERE(petitum, PER(s->velocitas, -0.05f));
            _membrum_liberum(s, k, petitum, 9.0f, dt);
        }
    }
}

/* manus ambae @metam tenent, quaeque ad latus suum */
interior vacuum
_manus_ponere (
    Scansor* s,
        f32  mora)
{
                  Axes a = _axes(s);
                   i32 k;
    StereometriaVector nulla = stereometria_vector(0.0f, 0.0f, 0.0f);

    per (k = ZEPHYRUM; k < II; k++)
    {
                       f32 pretium = 0.0f;
        StereometriaVector petitum = ADDERE(s->meta, PER(a.dextra,
            k ? 0.19f : -0.19f));
        s32 ansa = _ansam_eligere(s, &a, k, petitum, s->pectus, nulla,
            -10.0f, &pretium);
        ScansioTactus t;

        si (s->meta_ansa < ZEPHYRUM && _superficiem_quaerere(s, &a, k,
            petitum, s->pectus, FALSUM, &t))
        {
            _membrum_mittere(s, k, t.locus, t.normalis, -I, mora);
        }
        alioquin si (ansa >= ZEPHYRUM)
        {
            constans ScansioAnsa* h = &scansio_ansae(s->facies, NIHIL)[
                ansa];

            _membrum_mittere(s, k, h->locus, h->foras, ansa, mora);
        }
        alioquin
        {
            /* limes angustus: manus iuxta manum */
            _membrum_mittere(s, k, ADDERE(s->meta, PER(a.dextra,
                k ? 0.05f : -0.05f)), s->meta_foras, s->meta_ansa,
                mora);
        }
    }
}

interior vacuum
_saltum_gradi (
    Scansor* s,
        f32  dt)
{
                   f32 u;
    StereometriaVector prius = s->pectus;

    s->tempus  += dt;
    u          = s->tempus / s->via_duratio;
    u          = u > 1.0f ? 1.0f : u;
    s->pectus  = stereometria_miscere(s->via_ab, s->via_ad, u);
    si (stereometria_productum(s->foras_ab, s->meta_foras) < 0.6f)
    {
        s->foras = _foras_vertere(s->foras_ab, s->meta_foras, u * 1.4f);
    }
    /* parabola, et a muro paulum discedit */
    s->pectus = ADDERE(s->pectus, ADDERE(PER(_caelum(),
        0.125f * GRAVITAS
        * s->via_duratio * s->via_duratio * 4.0f * u * (1.0f - u)),
        PER(s->foras_ab, (0.9f + 4.0f * s->tumor) * u * (1.0f - u))));
    s->velocitas  = PER(DEMERE(s->pectus, prius), 1.0f / dt);
    s->axis       = stereometria_normalizare(stereometria_miscere(
        s->axis, _caelum(), 0.1f));
    si (!(u < 1.0f))
    {
        s->velocitas = PER(s->velocitas, 0.55f);
        _manus_ponere(s, 0.03f);
        /* via longior sine mora continuatur */
        s->haesio = 0.5f * HAESIO;
        _statum_mutare(s, SCANSOR_PENDET);
    }
}


/* ==================================================
 * Angulus et lapsus
 * ================================================== */

/* murus ad latus: exterior (post angulum) aut interior (obstans) */
interior b32
_angulum_quaerere (
               Scansor* s,
         constans Axes* a,
                   f32  latus)
{
      constans ScansioAnsa* ansae = scansio_ansae(s->facies, NIHIL);
     constans ScansorManus* m = &s->membra[latus > 0.0f ? I
         : ZEPHYRUM];
       StereometriaVector via = PER(a->dextra, latus);
       StereometriaVector alta = ADDERE(s->pectus, PER(a->sursum,
           0.5f));
            ScansioTactus t;
                      i32 indices[ANSAE_CANDIDATAE];
                      i32 n = scansio_ansas_quaerere(s->facies,
                          ADDERE(m->locus, PER(via, 0.35f)), 1.15f,
                          indices, ANSAE_CANDIDATAE);
                      i32 q;
                      f32 optimum = 0.0f;
                      b32 inventa = FALSUM;

    per (q = ZEPHYRUM; q < n; q++)
    {
        constans ScansioAnsa* h = &ansae[indices[q]];
          StereometriaVector  d = DEMERE(h->locus, m->locus);
                         f32  versus = stereometria_productum(h->foras,
                             via);
                         f32 p;

        si (   (versus < 0.6f && versus > -0.6f)
            || fabs((f64)d.y) > 0.6
            || stereometria_productum(d, via) < -0.05f)
        {
            perge;
        }
        p = (f32)fabs((f64)(stereometria_longitudo(d) - 0.55f))
            + (f32)fabs((f64)d.y);
        si (!inventa || p < optimum)
        {
            inventa        = VERUM;
            optimum        = p;
            s->meta        = h->locus;
            s->meta_foras  = h->foras;
            s->meta_ansa   = (s32)indices[q];
        }
    }
    si (   !inventa
        && ((scansio_radium_mittere(s->facies, alta, via, 1.2f, &t)
                && t.adversa && t.libera)
            || (scansio_radium_mittere(s->facies, ADDERE(alta,
                    ADDERE(PER(via, 1.3f), PER(a->foras,
                    -s->corpus.distantia - 0.5f))), PER(via, -1.0f),
                    1.3f,
                    &t)
                && t.adversa && t.libera)))
    {
        inventa        = VERUM;
        s->meta        = t.locus;
        s->meta_foras  = t.normalis;
        s->meta_ansa   = -I;
    }
    /* caput trabis non est murus: sub ansa nova superficies adsit */
    si (inventa)
    {
        StereometriaVector plana = stereometria_normalizare(
            stereometria_vector(s->meta_foras.x, 0.0f,
            s->meta_foras.z));
        StereometriaVector corpus = _sub_ansa(s, s->meta, plana);

        inventa = _corpus_patet(s, corpus, plana)
            && scansio_radium_mittere(s->facies, corpus, PER(plana,
                -1.0f), 1.0f, &t)
            && scansio_radium_mittere(s->facies, ADDERE(corpus,
                PER(_caelum(), -0.7f)), PER(plana, -1.0f), 1.0f, &t);
    }
    redde inventa;
}

interior vacuum
_membra_solvere (
    Scansor* s,
        i32  ab)
{
    i32 k;

    per (k = ab; k < SCANSOR_MEMBRA; k++)
    {
        s->membra[k].tenet  = FALSUM;
        s->membra[k].pars   = 1.0f;
        s->membra[k].ansa   = -I;
    }
}

interior vacuum
_angulum_incipere (
    Scansor* s,
        f32  latus)
{
    StereometriaVector plana = stereometria_normalizare(
        stereometria_vector(s->meta_foras.x, 0.0f, s->meta_foras.z));
    StereometriaVector dextra = stereometria_crux(_caelum(), plana);

    s->latus       = latus;
    s->altera      = FALSUM;
    s->foras_ab    = s->foras;
    s->meta_foras  = plana;
    s->via_ab      = s->pectus;
    s->via_ad       = ADDERE(_sub_ansa(s, s->meta, plana), PER(dextra,
        -0.17f * latus));
    s->via_duratio  = 0.62f;
    _membra_solvere(s, SCANSOR_PES_SINISTER);
    _membrum_mittere(s, latus > 0.0f ? I : ZEPHYRUM, s->meta, plana,
        s->meta_ansa, 0.24f);
    _statum_mutare(s, SCANSOR_CIRCUMIT);
}

interior vacuum
_angulum_gradi (
    Scansor* s,
        f32  dt)
{
                   f32 u;
    StereometriaVector prius = s->pectus;
    StereometriaVector tumor = ADDERE(s->foras_ab, s->meta_foras);

    s->tempus  += dt;
    u          = s->tempus / s->via_duratio;
    u          = u > 1.0f ? 1.0f : u;
    s->foras   = _foras_vertere(s->foras_ab, s->meta_foras, u);
    s->pectus   = ADDERE(stereometria_miscere(s->via_ab, s->via_ad,
        _lenire(u)), PER(tumor, 0.9f * u * (1.0f - u)
        * (stereometria_productum(s->meta_foras, DEMERE(s->via_ad,
        s->via_ab)) > 0.0f ? 0.15f : 1.0f)));
    s->velocitas  = PER(DEMERE(s->pectus, prius), 1.0f / dt);
    s->axis       = stereometria_normalizare(stereometria_miscere(
        s->axis, _caelum(), 0.1f));
    si (!s->altera && u > 0.45f)
    {
                       Axes a = _axes(s);
                        i32 k = s->latus > 0.0f ? ZEPHYRUM : I;
         StereometriaVector dextra = stereometria_crux(_caelum(),
             s->meta_foras);
         StereometriaVector petitum = ADDERE(s->meta, PER(dextra, -0.34f
             * s->latus));
                        i32 index;
              ScansioTactus t;

        s->altera = VERUM;
        si (scansio_ansas_quaerere(s->facies, petitum, 0.26f, &index, I)
            > ZEPHYRUM)
        {
            constans ScansioAnsa* h = &scansio_ansae(s->facies, NIHIL)[
                index];

            _membrum_mittere(s, k, h->locus, h->foras, (s32)index,
                0.26f);
        }
        alioquin si (_superficiem_quaerere(s, &a, k, petitum, s->via_ad,
                     FALSUM, &t))
        {
            _membrum_mittere(s, k, t.locus, t.normalis, -I, 0.26f);
        }
        alioquin
        {
            _membrum_mittere(s, k, ADDERE(s->meta, PER(dextra, -0.1f
                * s->latus)), s->meta_foras, s->meta_ansa, 0.26f);
        }
    }
    si (!(u < 1.0f))
    {
        s->velocitas  = PER(s->velocitas, 0.4f);
        s->haesio     = 0.5f * HAESIO;
        _statum_mutare(s, SCANSOR_PENDET);
    }
}

/* per saxum: pectus deorsum ruit, membra superficiem trahunt */
interior vacuum
_lapsum_gradi (
               Scansor* s,
    constans ScansorIussa* iussa,
                   f32  dt)
{
                  Axes a;
                   f32 distantia = s->corpus.distantia;
                   f32 celeritas;
                   b32 murus = _murum_sentire(s, dt, &distantia);
         ScansioTactus t;

    a          = _axes(s);
    s->tempus  += dt;
    celeritas  = -stereometria_productum(s->velocitas, a.sursum);
    celeritas  = celeritas + (LAPSUS_CELERITAS - celeritas) * 3.0f * dt;
    s->velocitas  = ADDERE(PER(a.sursum, -celeritas), PER(a.dextra,
        1.6f * iussa->dextrorsum));
    s->pectus     = ADDERE(s->pectus, ADDERE(PER(s->velocitas, dt),
        PER(a.foras, (s->corpus.distantia + 0.05f - distantia) * 9.0f
        * dt)));
    s->axis       = stereometria_normalizare(stereometria_miscere(
        s->axis, a.sursum, 8.0f * dt));
    si (   scansio_radium_mittere(s->facies, s->pectus, PER(_caelum(),
            -1.0f), s->corpus.statura, &t)
        && t.adversa && t.normalis.y > 0.75f)
    {
        s->velocitas.y = -2.0f;
        _statum_mutare(s, SCANSOR_CADIT);
        redde;
    }
    si (!murus)
    {
        s->dimissa = s->pectus.y;
        _statum_mutare(s, SCANSOR_CADIT);
        redde;
    }
    si (iussa->sursum > -0.3f || iussa->salit)
    {
        s->meta = ADDERE(s->pectus, ADDERE(PER(a.foras,
            -s->corpus.distantia), PER(a.sursum, 0.6f)));
        si (_superficiem_quaerere(s, &a, ZEPHYRUM, s->meta, s->pectus,
            FALSUM, &t))
        {
            s->meta        = t.locus;
            s->meta_foras  = t.normalis;
            s->meta_ansa   = -I;
            s->velocitas   = PER(s->velocitas, 0.35f);
            _manus_ponere(s, 0.08f);
            _statum_mutare(s, SCANSOR_PENDET);
        }
    }
}

interior vacuum
_casum_gradi (
    Scansor* s,
        f32  dt)
{
    StereometriaVector ante  = s->pectus;
                  Axes a     = _axes(s);
         ScansioTactus t;
                   i32 indices[VIII];
                   i32 n;
                   f32 distantia;

    s->tempus       += dt;
    s->velocitas.x  *= 0.98f;
    s->velocitas.z  *= 0.98f;
    s->velocitas.y  -= GRAVITAS * dt;
    s->pectus       = ADDERE(s->pectus, PER(s->velocitas, dt));
    si (scansio_radium_mittere(s->facies, ante, PER(_caelum(), -1.0f),
            s->corpus.statura + ante.y - s->pectus.y, &t)
        && t.adversa && t.normalis.y > 0.6f)
    {
        s->pectus     = ADDERE(t.locus, PER(_caelum(),
            s->corpus.statura));
        s->velocitas  = stereometria_vector(0.0f, 0.0f, 0.0f);
        _pedem_ponere(s, SCANSOR_PES_SINISTER, t.locus);
        _pedem_ponere(s, SCANSOR_PES_DEXTER, t.locus);
        _statum_mutare(s, SCANSOR_STAT);
        redde;
    }
    (vacuum)_murum_sentire(s, dt, &distantia);
    /* post moram brevem manus quod praeterit prehendit */
    si (s->tempus < 0.22f)
    {
        redde;
    }
    s->meta = ADDERE(s->pectus, ADDERE(PER(a.foras,
        -s->corpus.distantia),
        PER(a.sursum, 0.6f)));
    n = scansio_ansas_quaerere(s->facies, s->meta, 0.42f, indices,
        VIII);
    dum (   n > ZEPHYRUM && scansio_ansae(s->facies, NIHIL)[
                indices[ZEPHYRUM]].locus.y > s->dimissa - 0.3f)
    {
        indices[ZEPHYRUM] = indices[--n];
    }
    si (n > ZEPHYRUM)
    {
        s->meta_ansa   = (s32)indices[ZEPHYRUM];
        s->meta        = scansio_ansae(s->facies, NIHIL)[
            indices[ZEPHYRUM]].locus;
        s->meta_foras  = scansio_ansae(s->facies, NIHIL)[
            indices[ZEPHYRUM]].foras;
    }
    alioquin si (_superficiem_quaerere(s, &a, SCANSOR_MANUS_SINISTRA,
                 s->meta, s->pectus, FALSUM, &t))
    {
        s->meta_ansa   = -I;
        s->meta        = t.locus;
        s->meta_foras  = t.normalis;
    }
    alioquin
    {
        redde;
    }
    s->velocitas = PER(s->velocitas, 0.4f);
    _manus_ponere(s, 0.05f);
    _statum_mutare(s, SCANSOR_PENDET);
}


/* ==================================================
 * Ludus: prehensio ex aere, facies nova
 * ================================================== */

b32
scansor_prehendere (
               Scansor* s,
    StereometriaVector  pectus,
    StereometriaVector  velocitas,
    StereometriaVector  directio)
{
    constans ScansioAnsa* ansae;
      StereometriaVector  frons = stereometria_vector(directio.x, 0.0f,
          directio.z);
      StereometriaVector latus;
      StereometriaVector medium;
           ScansioTactus t;
                     i32 indices[ANSAE_CANDIDATAE];
                     i32 n;
                     i32 q;
                     s32 optima   = -I;
                     f32 optimum  = 0.0f;
                     f32 modus    = s->corpus.pendens / 0.78f;
                     f32 manus;

    si (!s->facies || stereometria_longitudo(frons) < 0.0001f)
    {
        redde FALSUM;
    }
    frons = stereometria_normalizare(frons);
    latus = stereometria_crux(_caelum(), frons);
    manus = s->corpus.quies[ZEPHYRUM][I];
    medium  = ADDERE(pectus, ADDERE(PER(frons, 0.45f * modus), PER(
        _caelum(), manus)));
    ansae  = scansio_ansae(s->facies, NIHIL);
    n      = scansio_ansas_quaerere(s->facies, medium, 0.8f * modus,
        indices, ANSAE_CANDIDATAE);
    per (q = ZEPHYRUM; q < n; q++)
    {
        constans ScansioAnsa* h = &ansae[indices[q]];
          StereometriaVector  d = DEMERE(h->locus, pectus);
                         f32  ante    = stereometria_productum(d,
                             frons);
                         f32 trans    = (f32)fabs((f64)
                             stereometria_productum(d, latus));
                         f32 p;

        /* quod infra umeros est aut calcatur aut transilitur, non
         * prehenditur; quod a latere aut a tergo est non petitum */
        si (   d.y < s->corpus.radices[ZEPHYRUM][I] || d.y
               > manus + 0.35f * modus
            || ante < 0.05f || trans > 0.35f * modus
            || stereometria_productum(h->foras, frons) > -0.6f
            || !_via_patet(s, pectus, ADDERE(h->locus, ADDERE(PER(
                   h->foras, 0.15f), PER(_caelum(), 0.03f)))))
        {
            perge;
        }
        p = ante + trans + 0.5f * (f32)fabs((f64)(d.y - manus)) - 0.2f
            * h->bonitas;
        si (optima < ZEPHYRUM || p < optimum)
        {
            optima   = (s32)indices[q];
            optimum  = p;
        }
    }
    si (optima >= ZEPHYRUM)
    {
        s->meta        = ansae[optima].locus;
        s->meta_foras  = ansae[optima].foras;
    }
    alioquin si (   scansio_radium_mittere(s->facies, ADDERE(pectus,
                        PER(_caelum(), manus * 0.8f)), frons, 1.0f
                        * modus, &t)
                 && t.adversa && t.libera && t.normalis.y < 0.5f
                 && t.normalis.y > -0.5f
                 && stereometria_productum(t.normalis, frons) < -0.6f)
    {
        s->meta        = t.locus;
        s->meta_foras  = t.normalis;
    }
    alioquin
    {
        redde FALSUM;
    }
    /* corpus sub manibus locum habeat */
    medium = _sub_ansa(s, s->meta, s->meta_foras);
    si (   !_via_patet(s, pectus, medium)
        || !_corpus_patet(s, medium, s->meta_foras))
    {
        redde FALSUM;
    }
    {
        StereometriaVector meta   = s->meta;
        StereometriaVector foras  = s->meta_foras;

        scansor_ponere(s, pectus, stereometria_vector(foras.x, 0.0f,
            foras.z));
        s->meta        = meta;
        s->meta_foras  = foras;
        s->meta_ansa   = optima;
    }
    s->velocitas  = PER(velocitas, 0.35f);
    _manus_ponere(s, 0.12f);
    _statum_mutare(s, SCANSOR_PENDET);
    redde VERUM;
}

interior s32
_ansam_eandem (
    constans ScansioFacies* f,
                       s32  ansa,
        StereometriaVector  locus)
{
    i32 index;

    si (ansa < ZEPHYRUM)
    {
        redde -I;
    }
    redde scansio_ansas_quaerere(f, locus, 0.05f, &index, I)
        > ZEPHYRUM ? (s32)index : -I;
}

vacuum
scansor_faciem_mutare (
                   Scansor* s,
    constans ScansioFacies* facies)
{
    i32 k;

    per (k = ZEPHYRUM; facies && k < SCANSOR_MEMBRA; k++)
    {
        ScansorManus* m = &s->membra[k];

        m->ansa = _ansam_eandem(facies, m->ansa, m->pars < 1.0f ? m->ad
            : m->locus);
    }
    si (facies)
    {
        s->meta_ansa = _ansam_eandem(facies, s->meta_ansa, s->meta);
    }
    s->facies = facies;
}


/* ==================================================
 * Gradus
 * ================================================== */

interior vacuum
_murum_dimittere (
    Scansor* s)
{
    i32 k;

    per (k = ZEPHYRUM; k < SCANSOR_MEMBRA; k++)
    {
        s->membra[k].tenet  = FALSUM;
        s->membra[k].pars   = 1.0f;
        s->membra[k].ansa   = -I;
    }
    s->velocitas  = PER(s->foras, 0.6f);
    s->dimissa    = s->membra[ZEPHYRUM].locus.y;
    _statum_mutare(s, SCANSOR_CADIT);
}

interior StereometriaVector
_talum_ponere (
    constans ScansorCorpus* c,
     constans ScansorManus* m,
                ScansorPes* pes);

/* humus sub corpore; pes inferior corpus demittit, ne pendeat */
interior f32
_humus_corporis (
    constans Scansor* s,
                 f32  y)
{
    i32 k;

    per (k = SCANSOR_PES_SINISTER; k <= SCANSOR_PES_DEXTER; k++)
    {
        si (s->membra[k].tenet)
        {
            f32 h = _locus_ponderis(&s->membra[k]).y + 0.015f;

            y = h < y && h > y - 0.35f ? h : y;
        }
    }
    redde y;
}

/* in solo: ante, retro, versura. Pes a quiete sua longinquus passum
 * facit, dum alter stat. Retro ultra marginem: corpus muro adversum
 * cadit et marginem prehendit; ante margo sistit */
interior vacuum
_in_solo_gradi (
                  Scansor* s,
    constans ScansorIussa* iussa,
                      f32  dt)
{
                  Axes a      = _axes(s);
                   f32 gyrus  = iussa->dextrorsum * VERSURA * dt;
                   /* crura breviora: passus et breviores et crebriores */
                   f32 modus = (f32)sqrt((f64)((s->corpus.femur
                       + s->corpus.tibia) / 0.84f));
                   /* incessus paulatim oritur */
                   f32 celeritas = -stereometria_productum(
                       s->velocitas, s->foras);
                   f32 petita = fabs((f64)iussa->sursum) > 0.3
                       ? iussa->sursum * AMBULATIO * modus : 0.0f;
                   f32 gradus = petita == 0.0f ? 0.0f : (celeritas
                       + (petita - celeritas) * (1.0f - (f32)exp(
                       (f64)(-6.0f * dt)))) * dt;
                   f32 mora  = gradus != 0.0f ? 0.26f * modus : 0.17f;
                   b32 it    = FALSUM;
                   s32 n;
                   b32 tenetur = FALSUM;
    StereometriaVector via = PER(s->foras, gradus > 0.0f ? -1.0f
        : 1.0f);
    StereometriaVector petitum;
         ScansioTactus t;
                   i32 k;

    si (fabs((f64)iussa->dextrorsum) > 0.3)
    {
        s->foras = stereometria_normalizare(ADDERE(PER(s->foras,
            (f32)cos((f64)gyrus)), PER(a.dextra, -(f32)sin(
            (f64)gyrus))));
    }
    /* pes stans longe relictus corpus tenet */
    per (k = SCANSOR_PES_SINISTER; k <= SCANSOR_PES_DEXTER; k++)
    {
        constans ScansorManus* m = &s->membra[k];

        si (   m->tenet && !(m->pars < 1.0f)
            && stereometria_productum(DEMERE(s->pectus, m->locus), via)
               > 0.27f * modus * modus)
        {
            tenetur = VERUM;
        }
    }
    s->velocitas = PER(s->foras, -gradus / dt);
    /* ad marginem pes ultra non it: corpus retro sine pede it */
    si (tenetur && (gradus > 0.0f || scansio_radium_mittere(s->facies,
                    ADDERE(s->pectus, PER(via, 0.3f)), PER(_caelum(),
                    -1.0f), s->corpus.statura + 0.3f, &t)))
    {
        gradus  = 0.0f;
        it      = VERUM;
    }
    s->axis   = stereometria_normalizare(stereometria_miscere(s->axis,
        _caelum(), 1.0f - (f32)exp((f64)(-9.0f * dt))));
    petitum   = ADDERE(s->pectus, PER(via, (f32)fabs((f64)gradus)));
    si (   gradus != 0.0f
        && !scansio_radium_mittere(s->facies, s->pectus, via,
            s->corpus.distantia, &t)
        && !scansio_radium_mittere(s->facies, DEMERE(s->pectus, PER(
            _caelum(), s->corpus.statura - 0.5f)), via,
            s->corpus.distantia, &t))
    {
        si (   scansio_radium_mittere(s->facies, petitum, PER(_caelum(),
                -1.0f), s->corpus.statura + 0.5f, &t)
            && t.adversa && t.normalis.y > 0.6f)
        {
            s->pectus  = petitum;
            it         = VERUM;
            s->pectus.y  += (_humus_corporis(s, t.locus.y)
                + s->corpus.statura
                - 0.055f * modus * modus - s->pectus.y) * (1.0f
                - (f32)exp((f64)(-14.0f * dt)));
        }
        alioquin si (gradus < 0.0f)
        {
            s->pectus = petitum;
            _murum_dimittere(s);
            s->dimissa    = s->pectus.y;
            s->velocitas  = PER(s->foras, 1.3f);
            redde;
        }
    }
    si (   (!it || tenetur)
        && scansio_radium_mittere(s->facies, s->pectus, PER(
            _caelum(), -1.0f), s->corpus.statura + 0.3f, &t))
    {
        s->pectus.y += (_humus_corporis(s, t.locus.y)
                + s->corpus.statura - s->pectus.y)
            * (1.0f - (f32)exp((f64)(-10.0f * dt)));
    }
    a = _axes(s);
    /* crus nimis longum: corpus descendit; si multum deest, pes
     * solvitur (retro ultra marginem) */
    per (k = SCANSOR_PES_SINISTER; k <= SCANSOR_PES_DEXTER; k++)
    {
                ScansorPes pes;
        StereometriaVector d;
                       f32 l = _longitudo_membri(s, k);
                       f32 h;

        si (!s->membra[k].tenet || s->membra[k].pars < 1.0f)
        {
            perge;
        }
        d = DEMERE(_radix_membri(s, &a, s->pectus, k), _talum_ponere(
            &s->corpus, &s->membra[k], &pes));
        h = l * l - d.x * d.x - d.z * d.z;
        h = h > 0.0f ? (f32)sqrt((f64)h) : 0.0f;
        si (d.y > h && d.y < h + 0.14f)
        {
            s->pectus.y -= d.y - h;
        }
        alioquin si (d.y > h)
        {
            s->membra[k].tenet  = FALSUM;
            s->membra[k].pars   = 1.0f;
        }
    }
    per (k = SCANSOR_PES_SINISTER; k <= SCANSOR_PES_DEXTER; k++)
    {
        constans ScansorManus* alter = &s->membra[k ^ I];
           StereometriaVector  locus = ADDERE(s->pectus, PER(a.dextra,
               s->corpus.quies[k][ZEPHYRUM]));

        /* pes in medio sub talo premitur */
        locus = DEMERE(locus, PER(s->foras, 0.3f * s->corpus.pes));
        si (   (alter->tenet && alter->pars < 1.0f)
            || !s->membra[k].tenet || s->membra[k].pars < 1.0f)
        {
            perge;
        }
        /* passus plenus, dimidius, nullus: ante murum brevior */
        per (n = II; n >= ZEPHYRUM; n--)
        {
            f32 ante = it ? 0.75f * (f32)n * AMBULATIO * modus * mora
                : 0.0f;

            si (   (   n == ZEPHYRUM
                    || !scansio_radium_mittere(s->facies, s->pectus,
                        via, ante + s->corpus.pes, &t))
                && scansio_radium_mittere(s->facies, ADDERE(locus,
                    PER(via, ante)), PER(_caelum(), -1.0f),
                    s->corpus.statura + 0.3f, &t)
                && t.adversa)
            {
                frange;
            }
        }
        si (n < ZEPHYRUM)
        {
            perge;
        }
        locus.y  = s->membra[k].locus.y;
        locus    = DEMERE(locus, s->membra[k].locus);
        si (it ? stereometria_productum(locus, via) > 0.05f
            : stereometria_longitudo(locus) > 0.12f)
        {
            _membrum_mittere(s, k, t.locus, t.normalis, -I, mora);
        }
    }
}

/* murus adversus a tergo: ansa quam resiliens attingat */
interior b32
_retro_quaerere (
           Scansor* s,
     constans Axes* a)
{
    constans ScansioAnsa* ansae;
                     i32  indices[ANSAE_SALTUS];
                     i32  numerus;
                     i32  q;
                     f32  optimum = 0.0f;
                     b32  inventa = FALSUM;

    ansae    = scansio_ansae(s->facies, NIHIL);
    numerus  = scansio_ansas_quaerere(s->facies, ADDERE(s->pectus,
        PER(a->foras, 2.4f)), 2.8f, indices, ANSAE_SALTUS);
    per (q = ZEPHYRUM; q < numerus; q++)
    {
                       i32 k      = indices[q];
        StereometriaVector d      = DEMERE(ansae[k].locus, s->pectus);
                       f32 retro  = stereometria_productum(d, a->foras);
                       f32 p;

        si (   retro < 0.8f || retro > 4.2f || d.y > 1.5f || d.y < -1.4f
            || stereometria_productum(ansae[k].foras, a->foras) > -0.5f
            || fabs((f64)stereometria_productum(d, a->dextra)) > 1.2)
        {
            perge;
        }
        p = retro + (f32)fabs((f64)stereometria_productum(d, a->dextra))
            * 2.0f - d.y * 0.7f;
        si (   (!inventa || p < optimum) && _via_patet(s, s->pectus,
            ADDERE(ansae[k].locus, PER(ansae[k].foras, 0.25f))))
        {
            inventa        = VERUM;
            optimum        = p;
            s->meta        = ansae[k].locus;
            s->meta_foras  = ansae[k].foras;
            s->meta_ansa   = (s32)k;
        }
    }
    redde inventa;
}

/* reptando non itur: angulus, saltus, casus */
interior b32
_viam_invenire (
                  Scansor* s,
            constans Axes* a,
    constans ScansorIussa* iussa,
       StereometriaVector  via)
{
    f32 latus = iussa->dextrorsum > 0.0f ? 1.0f : -1.0f;
    b32 transversum = fabs((f64)iussa->dextrorsum)
        > fabs((f64)iussa->sursum);

    si (transversum && _angulum_quaerere(s, a, latus))
    {
        _angulum_incipere(s, latus);
        redde VERUM;
    }
    si (iussa->sursum < -0.7f)
    {
        _murum_dimittere(s);
        redde VERUM;
    }
    /* via recta; deinde ansa quaevis quae eodem fere ducat */
    si (   _metam_quaerere(s, a, via, 0.80f, 0.0f)
        || _metam_quaerere(s, a, via, 0.35f, 0.0f))
    {
        _statum_mutare(s, SCANSOR_COLLIGIT);
        redde VERUM;
    }
    redde FALSUM;
}

/* pectus quo membra id ferunt */
interior StereometriaVector
_scopus_corporis (
         constans Scansor* s,
            constans Axes* a,
       StereometriaVector  via,
                      f32  distantia)
{
    StereometriaVector manus = PER(ADDERE(_locus_ponderis(
        &s->membra[ZEPHYRUM]), _locus_ponderis(&s->membra[I])), 0.5f);
    StereometriaVector scopus;
                   f32 dextrorsum;
                   f32 sursum;

    manus       = DEMERE(manus, s->pectus);
    dextrorsum  = stereometria_productum(manus, a->dextra);
    si (s->membra[II].tenet && s->membra[III].tenet)
    {
        StereometriaVector pedes = DEMERE(PER(ADDERE(_locus_ponderis(
            &s->membra[II]), _locus_ponderis(&s->membra[III])), 0.5f),
            s->pectus);

        sursum = 0.62f * (stereometria_productum(manus, a->sursum)
            - s->corpus.quies[
            ZEPHYRUM][I]) + 0.38f * (stereometria_productum(pedes,
            a->sursum)
            - s->corpus.quies[II][I]);
        dextrorsum = 0.62f * dextrorsum
            + 0.38f * stereometria_productum(pedes,
            a->dextra);
    }
    alioquin
    {
        /* bracchia fere recta */
        sursum = stereometria_productum(manus, a->sursum)
            - s->corpus.pendens;
        dextrorsum += 0.05f * (f32)sin((f64)(s->tempus_totum * 3.1f));
    }
    si (s->status == SCANSOR_COLLIGIT)
    {
        sursum -= 0.2f;
    }
    scopus = ADDERE(s->pectus, ADDERE(_in_muro(a, dextrorsum, sursum),
        PER(via, 0.10f)));
    redde ADDERE(scopus, PER(a->foras, s->corpus.distantia
        - distantia));
}


/* ==================================================
 * Pedes
 * ================================================== */

/* digiti versus id quod premunt; pes liber digitis deorsum pendet */
interior vacuum
_digitos_curare (
    Scansor* s,
        f32  dt)
{
    StereometriaVector frons = stereometria_normalizare(
        stereometria_vector(-s->foras.x, 0.0f, -s->foras.z));
                   f32 quota = 1.0f - (f32)exp((f64)(-12.0f * dt));
                   i32 k;

    per (k = SCANSOR_PES_SINISTER; k <= SCANSOR_PES_DEXTER; k++)
    {
              ScansorManus* m      = &s->membra[k];
        StereometriaVector  foras  = m->pars < 1.0f ? m->ad_foras
            : m->foras;
        StereometriaVector via     = frons;
                       f32 planus  = 0.0f;

        si (s->status == SCANSOR_STAT || (m->tenet && foras.y > 0.7f))
        {
            planus = 1.0f;
        }
        alioquin si (m->tenet)
        {
            /* pes murum premit, numquam a fronte corporis aversus */
            via = ADDERE(PER(stereometria_vector(-foras.x, 0.0f,
                -foras.z), 0.7f), PER(frons, 0.9f));
        }
        alioquin
        {
            via = ADDERE(PER(frons, 0.75f), PER(_caelum(), -0.65f));
        }
        m->planus += (planus - m->planus) * quota;
        m->digiti = stereometria_normalizare(ADDERE(PER(m->digiti, 1.0f
            - quota), PER(stereometria_normalizare(via), quota)));
    }
}

/* talus et pes ex loco quem planta premit */
interior StereometriaVector
_talum_ponere (
    constans ScansorCorpus* c,
     constans ScansorManus* m,
                ScansorPes* pes)
{
    pes->via     = m->digiti;
    pes->sursum  = stereometria_normalizare(DEMERE(_caelum(), PER(
        pes->via, pes->via.y)));
    redde ADDERE(m->locus, ADDERE(PER(pes->via, -c->pes * (1.0f
        - 0.7f * m->planus)), PER(pes->sursum, c->talus)));
}

/* planta talum pictum sequitur, etiam si crus non attingit */
interior vacuum
_tactum_ponere (
       ScansorPositura* p,
                   i32  k,
    StereometriaVector  talus,
    StereometriaVector  locus)
{
    p->pedes[k - SCANSOR_PES_SINISTER].tactus = ADDERE(locus, DEMERE(
        p->membra[k].finis, talus));
}

/* genu ante corpus et foras a latere flectitur, sed ante murum manet:
 * quantum in frontem vertatur bisectione */
interior MembrumFlexum
_crus_flectere (
         constans Scansor* s,
            constans Axes* a,
       StereometriaVector  coxa,
       StereometriaVector  talus,
                      f32  latus)
{
    StereometriaVector ad_latus = ADDERE(PER(a->dextra, latus),
        PER(a->sursum, 0.2f));
         MembrumFlexum m;
                   f32 minus  = 0.0f;
                   f32 plus   = 1.0f;
                   i32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 w = k == ZEPHYRUM ? 1.0f : (minus + plus) * 0.5f;

        m = membrum_flectere(coxa, talus, s->corpus.femur,
            s->corpus.tibia,
            ADDERE(PER(ad_latus, 1.0f - 0.6f * w), PER(a->foras, -w)));
        si (stereometria_productum(DEMERE(m.medium, s->pectus),
            a->foras)
            > GENU_A_MURO - s->corpus.distantia)
        {
            si (k == ZEPHYRUM)
            {
                redde m;
            }
            minus = w;
        }
        alioquin
        {
            plus = w;
        }
    }
    redde membrum_flectere(coxa, talus, s->corpus.femur,
        s->corpus.tibia,
        ADDERE(PER(ad_latus, 1.0f - 0.6f * minus), PER(a->foras,
        -minus)));
}


interior vacuum
_gradum_facere (
                  Scansor* s,
    constans ScansorIussa* iussa,
                      f32  dt)
{
                  Axes a;
    StereometriaVector via = stereometria_vector(0.0f, 0.0f, 0.0f);
    StereometriaVector prius = s->pectus;
                   f32 distantia = s->corpus.distantia;
                   b32 potuit;
                   b32 tendit;
         ScansioTactus tactus;

    si (!s->facies || !(dt > 0.0f))
    {
        redde;
    }
    s->tempus_totum += dt;
    _membra_promovere(s, dt);
    commutatio (s->status)
    {
        casus SCANSOR_EMERGIT:
            _emersionem_gradi(s, dt);
            _membra_libera_curare(s, dt);
            redde;
        casus SCANSOR_SALIT:
            _saltum_gradi(s, dt);
            _membra_libera_curare(s, dt);
            redde;
        casus SCANSOR_CIRCUMIT:
            _angulum_gradi(s, dt);
            _membra_libera_curare(s, dt);
            redde;
        casus SCANSOR_LABITUR:
            _lapsum_gradi(s, iussa, dt);
            _membra_libera_curare(s, dt);
            redde;
        casus SCANSOR_CADIT:
            _casum_gradi(s, dt);
            _membra_libera_curare(s, dt);
            redde;
        casus SCANSOR_STAT:
            s->tempus += dt;
            _in_solo_gradi(s, iussa, dt);
            _membra_libera_curare(s, dt);
            si (   s->status == SCANSOR_STAT && iussa->sursum > 0.3f
                && s->tempus > 0.3f)
            {
                a             = _axes(s);
                s->meta       = ADDERE(s->pectus, ADDERE(PER(a.foras,
                    -s->corpus.distantia), PER(a.sursum, 0.55f)));
                s->meta_foras = s->foras;
                si (   _metam_quaerere(s, &a, a.sursum, 0.72f,
                       s->corpus.quies[ZEPHYRUM][I])
                    || _metam_quaerere(s, &a, a.sursum, 0.72f, -0.4f)
                    || _metam_quaerere(s, &a, a.sursum, 0.35f,
                       s->corpus.quies[ZEPHYRUM][I]))
                {
                    _statum_mutare(s, SCANSOR_COLLIGIT);
                }
                alioquin
                {
                    s->tempus = 0.3f - MORA_QUAERENDI;
                }
            }
            redde;
        ordinarius:
            frange;
    }
    s->tempus += dt;
    si (iussa->dimittit)
    {
        _murum_dimittere(s);
        redde;
    }
    (vacuum)_murum_sentire(s, dt, &distantia);
    a       = _axes(s);
    tendit  = fabs((f64)iussa->dextrorsum) + fabs((f64)iussa->sursum)
        > 0.3;
    si (tendit)
    {
        via = stereometria_normalizare(_in_muro(&a, iussa->dextrorsum,
            iussa->sursum));
    }
    s->descensus = tendit && iussa->sursum < -0.7f ? s->descensus + dt
        : 0.0f;
    si (iussa->resilit && _retro_quaerere(s, &a))
    {
        s->tumor = 0.0f;
        _salire(s);
        redde;
    }
    si (   s->descensus > MORA_LAPSUS && s->membra[ZEPHYRUM].ansa
        < ZEPHYRUM && _superficiem_quaerere(s, &a, SCANSOR_PES_SINISTER,
           ADDERE(s->pectus, _in_muro(&a, 0.0f, -0.8f)), s->pectus,
           FALSUM, &tactus))
    {
        s->descensus = 0.0f;
        _membra_solvere(s, ZEPHYRUM);
        _statum_mutare(s, SCANSOR_LABITUR);
        redde;
    }
    si (s->status == SCANSOR_COLLIGIT)
    {
        si (s->tempus >= CONATUS)
        {
            _salire(s);
            redde;
        }
    }
    alioquin
    {
        si (   iussa->salit && _metam_quaerere(s, &a, tendit ? via
            : a.sursum, 0.72f, 0.0f))
        {
            _statum_mutare(s, SCANSOR_COLLIGIT);
            redde;
        }
        potuit = _par_gradi(s, &a, SCANSOR_MANUS_SINISTRA, via);
        (vacuum)_par_gradi(s, &a, SCANSOR_PES_SINISTER, via);
        si (   !potuit && iussa->sursum > 0.3f
            && s->membra[ZEPHYRUM].pars >= 1.0f
            && s->membra[I].pars        >= 1.0f && _emergere(s))
        {
            redde;
        }
        /* membra in loco permutare non est progredi */
        si (   !tendit || stereometria_productum(DEMERE(s->pectus,
            s->notatum), via) > PROFECTUS)
        {
            s->notatum  = s->pectus;
            s->haesio   = 0.0f;
        }
        alioquin
        {
            s->haesio += potuit ? 0.2f * dt : dt;
        }
        si (s->haesio > HAESIO)
        {
            si (_viam_invenire(s, &a, iussa, via))
            {
                s->haesio = 0.0f;
                redde;
            }
            s->haesio = HAESIO - MORA_QUAERENDI;
        }
        /* pes nimis longe relictus dimittitur */
        s->status = s->membra[II].tenet || s->membra[III].tenet
            ? SCANSOR_SCANDIT : SCANSOR_PENDET;
    }
    _spinam_curare(s, &a, dt);
    _corpus_trahere(s, _scopus_corporis(s, &a, via, distantia), dt);
    _corpus_retinere(s, &a);
    _corpus_excludere(s, prius);
    _membra_libera_curare(s, dt);
}


/* ==================================================
 * Positura
 * ================================================== */

vacuum
scansor_gradi (
                  Scansor* s,
    constans ScansorIussa* iussa,
                      f32  dt)
{
    si (!s->facies || !(dt > 0.0f))
    {
        redde;
    }
    _gradum_facere(s, iussa, dt);
    _digitos_curare(s, dt);
}

vacuum
scansor_positura (
     constans Scansor* s,
      ScansorPositura* p)
{
                  Axes a = _axes(s);
    StereometriaVector medium;
                   i32 k;

    p->pectus = s->pectus;
    p->sursum = s->axis;
    p->dextra   = stereometria_normalizare(stereometria_crux(s->axis,
        s->foras));
    p->frons    = stereometria_normalizare(stereometria_crux(p->sursum,
        p->dextra));
    p->frons    = stereometria_productum(p->frons, s->foras)
        > 0.0f ? PER(p->frons,
        -1.0f) : p->frons;
    p->coxae    = ADDERE(s->pectus, PER(s->axis,
        s->corpus.radices[II][I]));
    medium      = PER(ADDERE(s->membra[ZEPHYRUM].locus,
        s->membra[I].locus), 0.5f);
    si (s->membra[ZEPHYRUM].pars < 1.0f || s->membra[I].pars < 1.0f)
    {
        medium = s->membra[s->manus_ultima].ad;
    }
    p->spectat = ADDERE(PER(p->frons, 0.8f), PER(DEMERE(medium,
        ADDERE(s->pectus, PER(s->axis, 0.45f))), 0.6f));
    si (s->status == SCANSOR_STAT || s->status == SCANSOR_EMERGIT)
    {
        p->spectat = PER(s->foras, -1.0f);
    }
    p->spectat = stereometria_normalizare(p->spectat);
    per (k = ZEPHYRUM; k < SCANSOR_MEMBRA; k++)
    {
                       f32 latus = (k & I) ? 1.0f : -1.0f;
        StereometriaVector polus;

        si (_manus_est(k))
        {
            polus = s->status == SCANSOR_STAT
                ? ADDERE(s->foras, PER(a.dextra, 0.3f * latus))
                : ADDERE(ADDERE(PER(a.dextra, 0.55f * latus),
                PER(a.sursum, -0.9f)), PER(s->foras, 0.35f));
        }
        alioquin
        {
            StereometriaVector talus = _talum_ponere(&s->corpus,
                &s->membra[k],
                &p->pedes[k - SCANSOR_PES_SINISTER]);

            p->membra[k]  = _crus_flectere(s, &a, _radix_membri(s, &a,
                s->pectus, k), talus, latus);
            _tactum_ponere(p, k, talus, s->membra[k].locus);
            p->foras[k]   = s->membra[k].foras;
            perge;
        }
        p->membra[k] = membrum_flectere(_radix_membri(s, &a, s->pectus,
            k), s->membra[k].locus, s->corpus.bracchium,
            s->corpus.antebracchium, polus);
        p->foras[k] = s->membra[k].foras;
    }
}

constans character*
scansor_status_titulus (
    ScansorStatus status)
{
    hic_manens constans character* constans TITULI[] = {
        "standing", "falling", "climbing", "hanging by the hands",
        "gathering", "leaping", "pulling up", "rounding a corner",
        "sliding"
    };

    redde status < SCANSOR_STATUUM ? TITULI[status] : "?";
}
