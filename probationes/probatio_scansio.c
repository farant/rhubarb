/* probatio_scansio.c - membrum flexum, ansae ex formis, scansor
 *
 * Scaenae ex statua_structor: paries levis cum trabibus, rupes libera.
 */
#include "latina.h"
#include "credo.h"
#include "membrum_flexum.h"
#include "piscina.h"
#include "scansio.h"
#include "scansio_ansae.h"
#include "scansor_figura.h"
#include "statua.h"
#include "statua_structor.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define GRADUS  0.01f

#define VECTOR(x, y, z)  stereometria_vector((x), (y), (z))

interior f32
_distantia (
    StereometriaVector a,
    StereometriaVector b)
{
    redde stereometria_longitudo(stereometria_subtrahere(a, b));
}

/* paries x [-4, 4], frons z 0, summum @altitudo; trabes in y datis */
interior ScansioFacies*
_parietem_struere (
    CredoContextus* c,
               f32  altitudo,
               b32  libera,
      constans f32* trabes,
               i32  trabium)
{
    StatuaStructor* s = statua_structor_creare(c->piscina);
               b32  liberae[I];
               s32  m = statua_structor_materia(s, 200.0f, 200.0f,
                   200.0f, FALSUM);
               i32 k;

    liberae[ZEPHYRUM] = libera;
    statua_structor_capsa(s, m, VECTOR(0.0f, 0.0f, -2.0f), VECTOR(8.0f,
        altitudo, 4.0f));
    statua_structor_capsa(s, m, VECTOR(0.0f, -1.0f, 0.0f), VECTOR(40.0f,
        1.0f, 40.0f));
    per (k = ZEPHYRUM; k < trabium; k++)
    {
        statua_structor_capsa(s, m, VECTOR(0.0f, trabes[k] - 0.2f,
            0.0f), VECTOR(6.0f, 0.2f, 0.4f));
    }
    redde scansio_facies_struere(statua_structor_finire(s), liberae,
        c->piscina);
}

interior vacuum
_sectio_membrum (
    CredoContextus* c)
{
    MembrumFlexum m;
              i32 k;
              b32 exacta = VERUM;

    (vacuum)c;
    CREDO_GRADUS("ossa longitudinem servant, finis metam tangit");
    per (k = ZEPHYRUM; k < CC; k++)
    {
                       f32 a = (f32)k * 0.37f;
                       f32 l = 0.1f + 0.0035f * (f32)k;
        StereometriaVector meta = VECTOR(l * (f32)cos((f64)a),
            l * (f32)sin((f64)a) * 0.8f, l * (f32)sin((f64)a) * 0.6f);

        m = membrum_flectere(VECTOR(0.0f, 0.0f, 0.0f), meta, 0.5f,
            0.42f,
            VECTOR(0.3f, -1.0f, 0.2f));
        si (   fabs((f64)(_distantia(m.radix, m.medium) - 0.5f))
            > 0.0002
            || fabs((f64)(_distantia(m.medium, m.finis) - 0.42f))
               > 0.0002
            || (m.attingit && _distantia(m.finis, meta) > 0.0002f))
        {
            exacta = FALSUM;
        }
    }
    CREDO_VERUM(exacta);

    CREDO_GRADUS("meta nimis longinqua: in via ad eam, rectum fere");
    m = membrum_flectere(VECTOR(0.0f, 0.0f, 0.0f), VECTOR(0.0f, 5.0f,
        0.0f), 0.5f, 0.5f, VECTOR(1.0f, 0.0f, 0.0f));
    CREDO_FALSUM(m.attingit);
    CREDO_VERUM(m.finis.y > 0.99f && m.finis.y < 1.0f);

    CREDO_GRADUS("medium versus polum flectitur; meta nulla licet");
    m = membrum_flectere(VECTOR(0.0f, 0.0f, 0.0f), VECTOR(0.0f, 0.6f,
        0.0f), 0.5f, 0.5f, VECTOR(1.0f, 0.0f, 0.0f));
    CREDO_VERUM(m.medium.x > 0.3f);
    m = membrum_flectere(VECTOR(0.0f, 0.0f, 0.0f), VECTOR(0.0f, 0.0f,
        0.0f), 0.5f, 0.5f, VECTOR(0.0f, 1.0f, 0.0f));
    CREDO_VERUM(_distantia(m.radix, m.medium) > 0.49f);
}

interior vacuum
_sectio_ansae (
    CredoContextus* c)
{
        hic_manens constans f32  TRABES[] = { 1.5f, 2.7f };
                  ScansioFacies* f = _parietem_struere(c, 5.0f, FALSUM,
                      TRABES, II);
      constans ScansioAnsa* ansae;
                       i32  numerus;
                       i32  k;
                       i32  trabis  = ZEPHYRUM;
                       b32  bonae   = VERUM;
                       i32  indices[VIII];
             ScansioTactus  t;

    CREDO_VERUM(f != NIHIL);
    ansae = scansio_ansae(f, &numerus);

    CREDO_GRADUS("trabis margo prior ansas dat, tergum in muro nullas");
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (   fabs((f64)(ansae[k].locus.y - 1.5f)) < 0.01
            && ansae[k].foras.z > 0.9f)
        {
            trabis++;
        }
        /* nulla ansa intra parietem */
        si (   ansae[k].locus.y < 4.9f && ansae[k].locus.y > 0.1f
            && ansae[k].locus.z < -0.01f)
        {
            bonae = FALSUM;
        }
    }
    CREDO_VERUM(trabis >= XXIX && trabis <= XXXI);
    CREDO_VERUM(bonae);

    CREDO_GRADUS("prope trabem inveniuntur, inter trabes non");
    CREDO_VERUM(scansio_ansas_quaerere(f, VECTOR(0.0f, 1.5f, 0.2f),
        0.3f, indices, VIII) > ZEPHYRUM);
    CREDO_VERUM(scansio_ansas_quaerere(f, VECTOR(0.0f, 2.1f, 0.0f),
        0.3f, indices, VIII) == ZEPHYRUM);

    CREDO_GRADUS("radius: frons adversa, ex solido tergum");
    CREDO_VERUM(scansio_radium_mittere(f, VECTOR(0.0f, 2.1f, 3.0f),
        VECTOR(0.0f, 0.0f, -1.0f), 9.0f, &t));
    CREDO_VERUM(t.adversa && fabs((f64)(t.distantia - 3.0f)) < 0.001
        && t.normalis.z > 0.99f);
    CREDO_VERUM(scansio_radium_mittere(f, VECTOR(0.0f, 2.1f, -2.0f),
        VECTOR(0.0f, 0.0f, 1.0f), 9.0f, &t));
    CREDO_FALSUM(t.adversa);
    CREDO_FALSUM(scansio_radium_mittere(f, VECTOR(0.0f, 2.1f, 3.0f),
        VECTOR(0.0f, 0.0f, -1.0f), 1.0f, &t));
}

nomen structura {
    f32 lapsus;      /* membrum tenens motum */
    f32 defectus;    /* finis membri ab ansa */
    f32 altum;
    b32 duae;        /* manus ambae simul solutae dum scandit */
    f32 digiti;      /* pessimi: quantum versus frontem; -I retro */
    f32 genua;       /* genu ante lineam coxa-talus; < 0 retro */
    f32 gradus_pedis; /* digiti uno gradu quantum volvantur */
} Mensura;

interior vacuum
_mensuram_vacare (
    Mensura* m)
{
    memset(m, ZEPHYRUM, magnitudo(*m));
    m->digiti  = 1.0f;
    m->genua   = 1.0f;
}

/* ubi planta re vera sit, ex talo picto */
interior StereometriaVector
_plantae_locus (
    constans ScansorPositura* p,
            constans Scansor* s,
                         i32  k)
{
    constans ScansorPes* pes = &p->pedes[k - SCANSOR_PES_SINISTER];

    redde stereometria_addere(p->membra[k].finis, stereometria_addere(
        stereometria_scalare(pes->via, s->corpus.pes * (1.0f - 0.7f
        * s->membra[k].planus)), stereometria_scalare(pes->sursum,
        -s->corpus.talus)));
}

/* in OMNI statu: digiti ante, genua ante */
interior vacuum
_pedes_metiri (
            constans Scansor* s,
            constans Scansor* prior,
    constans ScansorPositura* p,
                     Mensura* m)
{
    i32 k;

    per (k = SCANSOR_PES_SINISTER; k <= SCANSOR_PES_DEXTER; k++)
    {
         constans MembrumFlexum* c   = &p->membra[k];
             StereometriaVector  ab  = stereometria_subtrahere(c->finis,
                 c->radix);
             StereometriaVector ad  = stereometria_subtrahere(c->medium,
                 c->radix);
             StereometriaVector via = p->pedes[k
                 - SCANSOR_PES_SINISTER].via;
             StereometriaVector frons = stereometria_scalare(s->foras,
                 -1.0f);
                            f32 t   = stereometria_productum(ab, ad)
                                / stereometria_productum(ab, ab);
                            f32 d   = stereometria_productum(via,
                                frons);

        m->digiti = d < m->digiti ? d : m->digiti;
        d = stereometria_productum(stereometria_subtrahere(ad,
            stereometria_scalare(ab, t)), frons);
        m->genua = d < m->genua ? d : m->genua;
        d = _distantia(s->membra[k].digiti, prior->membra[k].digiti);
        m->gradus_pedis = d > m->gradus_pedis ? d : m->gradus_pedis;
    }
}

interior vacuum
_agere (
    Scansor* s,
    Mensura* m,
        f32  dextrorsum,
        f32  sursum,
        b32  salit,
        i32  graduum)
{
    ScansorIussa iussa;
             i32 g;
             i32 k;

    memset(&iussa, ZEPHYRUM, magnitudo(iussa));
    iussa.dextrorsum  = dextrorsum;
    iussa.sursum      = sursum;
    iussa.salit       = salit;
    per (g = ZEPHYRUM; g < graduum; g++)
    {
                Scansor prior = *s;
        ScansorPositura p;

        si (   s->status == SCANSOR_STAT && s->pectus.y > 3.0f
            && sursum > 0.0f)
        {
            iussa.sursum = 0.0f;
        }
        scansor_gradi(s, &iussa, GRADUS);
        iussa.salit = FALSUM;
        scansor_positura(s, &p);
        m->altum = s->pectus.y > m->altum ? s->pectus.y : m->altum;
        si (   s->status == SCANSOR_SCANDIT && s->tempus > 0.5f
            && s->membra[ZEPHYRUM].pars < 1.0f && s->membra[I].pars
               < 1.0f)
        {
            m->duae = VERUM;
        }
        _pedes_metiri(s, &prior, &p, m);
        per (k = ZEPHYRUM; k < SCANSOR_MEMBRA; k++)
        {
            f32 d;

            si (   !s->membra[k].tenet || s->membra[k].pars < 1.0f
                || !prior.membra[k].tenet || prior.membra[k].pars
                   < 1.0f)
            {
                perge;
            }
            d          = _distantia(s->membra[k].locus,
                prior.membra[k].locus);
            m->lapsus  = d > m->lapsus ? d : m->lapsus;
            d          = _distantia(s->membra[k].locus,
                k < SCANSOR_PES_SINISTER ? p.membra[k].finis
                : _plantae_locus(&p, s, k));
            si (s->status != SCANSOR_EMERGIT && d > m->defectus)
            {
                m->defectus = d;
            }
        }
    }
}

interior vacuum
_sectio_saxum (
    CredoContextus* c)
{
    ScansioFacies* f = _parietem_struere(c, 6.0f, VERUM, NIHIL,
        ZEPHYRUM);
          Scansor s;
          Scansor t;
          Mensura m;
          Mensura n;

    _mensuram_vacare(&m);
    _mensuram_vacare(&n);
    scansor_initiare(&s, f);
    scansor_ponere(&s, VECTOR(0.0f, 1.6f, 0.5f), VECTOR(0.0f, 0.0f,
        1.0f));

    CREDO_GRADUS("in muro libero sine ansis ad summum et super id");
    _agere(&s, &m, 0.0f, 1.0f, FALSUM, 1500u);
    CREDO_AEQUALIS_I32((i32)s.status, (i32)SCANSOR_STAT);
    CREDO_VERUM(s.pectus.y > 7.26f && s.pectus.y < 7.36f);
    CREDO_VERUM(s.pectus.z < 0.0f);

    CREDO_GRADUS("membrum tenens numquam labitur, ossa attingunt");
    CREDO_VERUM(m.lapsus == 0.0f);
    CREDO_VERUM(m.digiti > 0.3f);
    CREDO_VERUM(m.genua > -0.03f);
    CREDO_VERUM(m.gradus_pedis < 0.35f);
    CREDO_VERUM(m.defectus < 0.02f);
    CREDO_FALSUM(m.duae);

    CREDO_GRADUS("iussa eadem, cursus idem");
    scansor_initiare(&t, f);
    scansor_ponere(&t, VECTOR(0.0f, 1.6f, 0.5f), VECTOR(0.0f, 0.0f,
        1.0f));
    _agere(&t, &n, 0.0f, 1.0f, FALSUM, 1500u);
    CREDO_VERUM(memcmp(&s.pectus, &t.pectus, magnitudo(s.pectus))
        == ZEPHYRUM);
    CREDO_AEQUALIS_I32(s.passus, t.passus);

    CREDO_GRADUS("dextrorsum repit");
    scansor_ponere(&s, VECTOR(0.0f, 3.0f, 0.5f), VECTOR(0.0f, 0.0f,
        1.0f));
    _agere(&s, &m, 0.0f, 0.0f, FALSUM, 100u);
    _agere(&s, &m, 1.0f, 0.0f, FALSUM, 200u);
    CREDO_VERUM(s.pectus.x > 0.8f);
    CREDO_VERUM(fabs((f64)(s.pectus.y - 3.0f)) < 0.7);
}

interior vacuum
_sectio_domus (
    CredoContextus* c)
{
    hic_manens constans f32  TRABES[] = { 2.0f, 3.9f };
              ScansioFacies* f = _parietem_struere(c, 5.4f, FALSUM,
                  TRABES, II);
                    Scansor s;
                    Mensura m;

    _mensuram_vacare(&m);
    scansor_initiare(&s, f);
    scansor_ponere(&s, VECTOR(0.0f, 1.3f, 0.7f), VECTOR(0.0f, 0.0f,
        1.0f));
    CREDO_GRADUS("sursum tantum tendens: trabs, saltus, trabs, summum");
    _agere(&s, &m, 0.0f, 1.0f, FALSUM, 1200u);
    CREDO_VERUM(s.saltus >= II);
    CREDO_AEQUALIS_I32((i32)s.status, (i32)SCANSOR_STAT);
    CREDO_VERUM(s.pectus.y > 6.5f);
    CREDO_VERUM(m.lapsus == 0.0f);
    CREDO_VERUM(m.digiti > 0.3f);
    CREDO_VERUM(m.genua > -0.03f);
    CREDO_VERUM(m.gradus_pedis < 0.35f);
    CREDO_VERUM(m.defectus < 0.02f);

    CREDO_GRADUS("dimissus cadit, trabem praeteriens prehendit");
    scansor_ponere(&s, VECTOR(0.0f, 3.3f, 0.7f), VECTOR(0.0f, 0.0f,
        1.0f));
    _agere(&s, &m, 0.0f, 0.0f, FALSUM, 200u);
    CREDO_VERUM(s.membra[ZEPHYRUM].ansa >= ZEPHYRUM);
    {
        ScansorIussa iussa;

        memset(&iussa, ZEPHYRUM, magnitudo(iussa));
        iussa.dimittit = VERUM;
        scansor_gradi(&s, &iussa, GRADUS);
        CREDO_AEQUALIS_I32((i32)s.status, (i32)SCANSOR_CADIT);
        _agere(&s, &m, 0.0f, 0.0f, FALSUM, 200u);
        CREDO_VERUM(s.status != SCANSOR_CADIT);
    }
}

/* domus duae, angiportus II.VI latus; trabes domus PERFODIUNT ut in
 * domibus generatis */
interior ScansioFacies*
_angiportum_struere (
    CredoContextus* c)
{
     hic_manens constans f32  ALTAE[] = { 2.0f, 3.5f, 5.0f };
              StatuaStructor* s = statua_structor_creare(c->piscina);
                         s32  m = statua_structor_materia(s, 200.0f,
                             200.0f, 200.0f, FALSUM);
                         i32 d;
                         i32 k;

    statua_structor_capsa(s, m, VECTOR(0.0f, -1.0f, 0.0f), VECTOR(60.0f,
        1.0f, 60.0f));
    per (d = ZEPHYRUM; d < II; d++)
    {
        f32 x = d ? 6.6f : 0.0f;

        statua_structor_capsa(s, m, VECTOR(x, 0.0f, -2.0f), VECTOR(4.0f,
            6.0f, 4.0f));
        per (k = ZEPHYRUM; k < III; k++)
        {
            statua_structor_capsa(s, m, VECTOR(x, ALTAE[k] - 0.2f,
                -2.0f), VECTOR(4.4f, 0.2f, 4.4f));
        }
    }
    redde scansio_facies_struere(statua_structor_finire(s), NIHIL,
        c->piscina);
}

interior vacuum
_sectio_cursus (
    CredoContextus* c)
{
    ScansioFacies* f = _angiportum_struere(c);
          Scansor  s;
          Mensura  m;
     ScansorIussa  iussa;
              i32  k;
              b32  volat = FALSUM;

    _mensuram_vacare(&m);
    memset(&iussa, ZEPHYRUM, magnitudo(iussa));
    scansor_initiare(&s, f);
    scansor_ponere(&s, VECTOR(0.6f, 2.9f, 0.7f), VECTOR(0.0f, 0.0f,
        1.0f));
    _agere(&s, &m, 0.0f, 0.0f, FALSUM, 100u);

    CREDO_GRADUS("dextrorsum tendens angulum ipse circumit");
    per (k = ZEPHYRUM; k < 800u && s.foras.x < 0.95f; k++)
    {
        _agere(&s, &m, 1.0f, 0.0f, FALSUM, I);
    }
    CREDO_VERUM(s.foras.x >= 0.95f);
    _agere(&s, &m, 1.0f, 0.0f, FALSUM, 150u);
    CREDO_VERUM(s.pectus.x > 2.0f && s.pectus.z < -0.3f);
    CREDO_VERUM(s.membra[ZEPHYRUM].tenet || s.membra[I].tenet);

    CREDO_GRADUS("resiliens trans angiportum prehendit");
    _agere(&s, &m, 0.0f, 0.0f, FALSUM, 60u);
    iussa.resilit = VERUM;
    scansor_gradi(&s, &iussa, GRADUS);
    volat = s.status == SCANSOR_SALIT;
    CREDO_VERUM(volat);
    _agere(&s, &m, 0.0f, 0.0f, FALSUM, 200u);
    CREDO_VERUM(s.foras.x < -0.95f);
    CREDO_VERUM(s.pectus.x > 3.7f && s.pectus.x < 4.6f);

    CREDO_GRADUS("sursum tendens in tecto stat, numquam intra murum");
    _agere(&s, &m, 0.0f, 1.0f, FALSUM, 1200u);
    CREDO_AEQUALIS_I32((i32)s.status, (i32)SCANSOR_STAT);
    CREDO_VERUM(s.pectus.y > 7.26f && s.pectus.y < 7.36f);
    CREDO_VERUM(m.lapsus == 0.0f);
    CREDO_VERUM(m.digiti > 0.3f);
    CREDO_VERUM(m.genua > -0.03f);
    CREDO_VERUM(m.gradus_pedis < 0.35f);
    CREDO_VERUM(m.defectus < 0.02f);
}

interior vacuum
_sectio_subgrunda (
    CredoContextus* c)
{
    StatuaStructor* structor = statua_structor_creare(c->piscina);
               s32  m = statua_structor_materia(structor, 200.0f,
                   200.0f, 200.0f, FALSUM);
    ScansioFacies* f;
          Scansor  s;
          Mensura  n;

    _mensuram_vacare(&n);
    statua_structor_capsa(structor, m, VECTOR(0.0f, 0.0f, -2.0f),
        VECTOR(8.0f, 4.8f, 4.0f));
    statua_structor_capsa(structor, m, VECTOR(0.0f, -1.0f, 0.0f),
        VECTOR(40.0f, 1.0f, 40.0f));
    statua_structor_capsa(structor, m, VECTOR(0.0f, 2.6f, 0.0f),
        VECTOR(6.0f, 0.2f, 0.3f));
    /* tectum planum I.II ante parietem prominens */
    statua_structor_capsa(structor, m, VECTOR(0.0f, 4.8f, -2.0f),
        VECTOR(8.4f, 0.25f, 6.4f));
    f = scansio_facies_struere(statua_structor_finire(structor), NIHIL,
        c->piscina);
    scansor_initiare(&s, f);
    scansor_ponere(&s, VECTOR(0.0f, 1.3f, 0.7f), VECTOR(0.0f, 0.0f,
        1.0f));

    CREDO_GRADUS("circum tectum prominens salit et super id stat");
    _agere(&s, &n, 0.0f, 1.0f, FALSUM, 1200u);
    CREDO_AEQUALIS_I32((i32)s.status, (i32)SCANSOR_STAT);
    CREDO_VERUM(s.pectus.y > 6.2f && s.pectus.y < 6.4f);
    CREDO_VERUM(n.lapsus == 0.0f);
    CREDO_VERUM(n.digiti > 0.3f);
    CREDO_VERUM(n.genua > -0.03f);
    CREDO_VERUM(n.gradus_pedis < 0.35f);
    CREDO_VERUM(n.defectus < 0.02f);
}

interior vacuum
_sectio_lapsus (
    CredoContextus* c)
{
    ScansioFacies* f = _parietem_struere(c, 9.0f, VERUM, NIHIL,
        ZEPHYRUM);
          Scansor s;
          Mensura m;
              i32 k;
              f32 ab;

    _mensuram_vacare(&m);
    scansor_initiare(&s, f);
    scansor_ponere(&s, VECTOR(0.0f, 7.0f, 0.5f), VECTOR(0.0f, 0.0f,
        1.0f));
    _agere(&s, &m, 0.0f, 0.0f, FALSUM, 100u);

    CREDO_GRADUS("diu deorsum tendens labitur");
    per (k = ZEPHYRUM; k < CC && s.status != SCANSOR_LABITUR; k++)
    {
        _agere(&s, &m, 0.0f, -1.0f, FALSUM, I);
    }
    CREDO_AEQUALIS_I32((i32)s.status, (i32)SCANSOR_LABITUR);
    ab = s.pectus.y;
    _agere(&s, &m, 0.0f, -1.0f, FALSUM, 60u);
    CREDO_VERUM(ab - s.pectus.y > 1.0f);

    CREDO_GRADUS("iussu dempto iterum prehendit et manet");
    _agere(&s, &m, 0.0f, 0.0f, FALSUM, 100u);
    CREDO_VERUM(s.status == SCANSOR_SCANDIT
        || s.status == SCANSOR_PENDET);
    ab = s.pectus.y;
    _agere(&s, &m, 0.0f, 0.0f, FALSUM, 100u);
    CREDO_VERUM(fabs((f64)(ab - s.pectus.y)) < 0.1);
    CREDO_VERUM(s.pectus.y > 1.5f);
}

/* figura brevibus membris, ossibus tantum (sine retibus), caudata:
 * mensurae ex cardinibus, eadem figura domum scandit, ossa haerent */
interior vacuum
_sectio_figura (
    CredoContextus* c)
{
    nomen structura {
        constans character* titulus;
                       s32  parens;
        StereometriaVector  cardo;
    } Os;
    hic_manens constans Os OSSA[] = {
        { "corpus", -1, { 0.0f, 0.7f, 0.0f } },
        { "caput", 0, { 0.0f, 1.4f, 0.0f } },
        { "bracchium_sin", 0, { 0.23f, 1.3f, 0.0f } },
        { "bracchium_dex", 0, { -0.23f, 1.3f, 0.0f } },
        { "antebracchium_sin", 2, { 0.23f, 1.05f, 0.0f } },
        { "antebracchium_dex", 3, { -0.23f, 1.05f, 0.0f } },
        { "manus_sin", 4, { 0.23f, 0.79f, 0.0f } },
        { "manus_dex", 5, { -0.23f, 0.79f, 0.0f } },
        { "crus_sin", 0, { 0.12f, 0.66f, 0.0f } },
        { "crus_dex", 0, { -0.12f, 0.66f, 0.0f } },
        { "tibia_sin", 8, { 0.12f, 0.38f, 0.0f } },
        { "tibia_dex", 9, { -0.12f, 0.38f, 0.0f } },
        { "pes_sin", 10, { 0.12f, 0.10f, 0.0f } },
        { "pes_dex", 11, { -0.12f, 0.10f, 0.0f } },
        { "cauda", 0, { 0.0f, 0.9f, -0.2f } }
    };
    hic_manens constans f32  TRABES[] = { 2.0f, 3.9f };
                        i32  n = (i32)(magnitudo(OSSA) / magnitudo(Os));
                     Statua* statua = (Statua*)piscina_allocare(
                         c->piscina, magnitudo(Statua));
                    chorda tituli[XVI];
        StereometriaMatrix matrices[XVI];
             ScansorFigura figura;
           ScansorPositura p;
                   Scansor s;
                   Mensura m;
                       i32 k;

    memset(statua, ZEPHYRUM, magnitudo(*statua));
    statua->nodi = (StatuaNodus*)piscina_allocare(c->piscina, n
        * magnitudo(StatuaNodus));
    statua->nodorum = n;
    per (k = ZEPHYRUM; k < n; k++)
    {
        StatuaNodus* nodus = &statua->nodi[k];

        memset(nodus, ZEPHYRUM, magnitudo(*nodus));
        nodus->parens   = OSSA[k].parens;
        nodus->rete     = -I;
        nodus->rotatio  = stereometria_quaternio_identitas();
        nodus->scala    = VECTOR(1.0f, 1.0f, 1.0f);
        nodus->translatio   = OSSA[k].parens < ZEPHYRUM ? OSSA[k].cardo
            : stereometria_subtrahere(OSSA[k].cardo,
            OSSA[OSSA[k].parens].cardo);
        tituli[k] = chorda_ex_literis(OSSA[k].titulus, c->piscina);
    }
    CREDO_VERUM(statua_finire(statua, c->piscina));

    CREDO_GRADUS("mensurae ex ossibus; sine genu recusatur");
    CREDO_VERUM(scansor_figuram_legere(&figura, statua, tituli,
        c->piscina));
    CREDO_VERUM(fabs((f64)(figura.corpus.bracchium - 0.25f)) < 0.001);
    CREDO_VERUM(fabs((f64)(figura.corpus.tibia - 0.28f)) < 0.001);
    CREDO_VERUM(fabs((f64)(figura.corpus.radices[I][ZEPHYRUM] - 0.23f))
        < 0.001);
    CREDO_VERUM(figura.corpus.statura < 1.3f);
    {
        ScansorFigura alia;
               chorda genu = tituli[X];

        tituli[X] = tituli[ZEPHYRUM];
        CREDO_FALSUM(scansor_figuram_legere(&alia, statua, tituli,
            c->piscina));
        tituli[X] = genu;
    }

    CREDO_GRADUS("bracchiis brevibus eandem domum scandit");
    _mensuram_vacare(&m);
    scansor_initiare(&s, _parietem_struere(c, 5.4f, FALSUM, TRABES,
        II));
    s.corpus = figura.corpus;
    scansor_ponere(&s, VECTOR(0.0f, 1.3f, 0.7f), VECTOR(0.0f, 0.0f,
        1.0f));
    CREDO_VERUM(s.corpus.bracchium < 0.3f);
    per (k = ZEPHYRUM; k < 1200u; k++)
    {
        StereometriaVector o = VECTOR(0.0f, 0.0f, 0.0f);

        _agere(&s, &m, 0.0f, 1.0f, FALSUM, I);
        si (k % XL != ZEPHYRUM)
        {
            perge;
        }
        scansor_positura(&s, &p);
        scansor_figuram_ponere(&figura, &p, matrices);
        /* cardines nodorum in cardinibus positurae */
        si (   _distantia(stereometria_punctum_transformare(
                   matrices[XII], o, NIHIL), p.membra[II].finis)
               > 0.001f
            || _distantia(stereometria_punctum_transformare(
                   matrices[V], o, NIHIL), p.membra[I].medium)
               > 0.001f
            || stereometria_productum(
                   stereometria_directionem_transformare(matrices[XII],
                   VECTOR(0.0f, 0.0f, 1.0f)), p.pedes[ZEPHYRUM].via)
               < 0.999f)
        {
            frange;
        }
    }
    CREDO_AEQUALIS_I32(k, 1200u);
    CREDO_AEQUALIS_I32((i32)s.status, (i32)SCANSOR_STAT);
    CREDO_VERUM(s.pectus.y > 6.3f);
    CREDO_VERUM(m.lapsus == 0.0f);
    CREDO_VERUM(m.defectus < 0.02f);
    CREDO_VERUM(m.digiti > 0.3f);
    CREDO_VERUM(m.genua > -0.03f);
}

/* in tecto ambulat, vertitur, retro marginem prehendit */
interior vacuum
_sectio_solum (
    CredoContextus* c)
{
    hic_manens constans f32 TRABES[] = { 2.0f, 3.9f };
                    Scansor s;
                    Mensura m;
                        f32 z;

    _mensuram_vacare(&m);
    scansor_initiare(&s, _parietem_struere(c, 5.4f, FALSUM, TRABES,
        II));
    scansor_ponere(&s, VECTOR(0.0f, 1.3f, 0.7f), VECTOR(0.0f, 0.0f,
        1.0f));
    _agere(&s, &m, 0.0f, 1.0f, FALSUM, 1200u);
    CREDO_AEQUALIS_I32((i32)s.status, (i32)SCANSOR_STAT);
    z = s.pectus.z;

    CREDO_GRADUS("retro ultra marginem cadit et murum prehendit");
    _agere(&s, &m, 0.0f, -1.0f, FALSUM, 100u);
    CREDO_VERUM(s.pectus.z > z);
    _agere(&s, &m, 0.0f, 0.0f, FALSUM, 100u);
    CREDO_VERUM(s.membra[ZEPHYRUM].tenet && s.pectus.y > 3.0f);
    CREDO_VERUM(s.status == SCANSOR_SCANDIT || s.status
        == SCANSOR_PENDET);

    CREDO_GRADUS("in humo vertitur et a muro abit, pedibus haerentibus");
    _mensuram_vacare(&m);
    scansor_ponere(&s, VECTOR(0.0f, 1.31f, 2.5f), VECTOR(0.0f, 0.0f,
        1.0f));
    _agere(&s, &m, 0.0f, 0.0f, FALSUM, 40u);
    CREDO_AEQUALIS_I32((i32)s.status, (i32)SCANSOR_STAT);
    _agere(&s, &m, 1.0f, 0.0f, FALSUM, 121u);
    CREDO_VERUM(s.foras.z < -0.9f);
    z = s.pectus.z;
    _agere(&s, &m, 0.0f, 1.0f, FALSUM, 100u);
    CREDO_VERUM(s.pectus.z > z + 1.5f);
    CREDO_VERUM(m.lapsus == 0.0f);
    CREDO_VERUM(m.genua > -0.03f);
    CREDO_VERUM(m.defectus < 0.06f);
}

/* quae ludus vocat: prehensio ex aere, facies nova, facies ex capsa */
/* angulus interior: trabes parietis in domum vicinam intrant; manus
 * eas ultra angulum tenere possent, corpus intrare non debet */
interior vacuum
_sectio_vicinus (
    CredoContextus* c)
{
     hic_manens constans f32  ALTAE[] = { 2.0f, 3.5f, 5.0f, 6.5f };
              StatuaStructor* structor = statua_structor_creare(
                  c->piscina);
                         s32 m = statua_structor_materia(structor,
                             200.0f, 200.0f, 200.0f, FALSUM);
                ScansioFacies* f;
                      Scansor  s;
                 ScansorIussa  iussa;
                          f32  intimum  = 9.0f;
                          f32  altum    = 0.0f;
                          i32  k;

    statua_structor_capsa(structor, m, VECTOR(0.0f, -1.0f, 0.0f),
        VECTOR(40.0f, 1.0f, 40.0f));
    statua_structor_capsa(structor, m, VECTOR(0.0f, 0.0f, -2.0f),
        VECTOR(12.0f, 14.0f, 4.0f));
    statua_structor_capsa(structor, m, VECTOR(2.5f, 0.0f, 2.0f),
        VECTOR(3.0f, 14.0f, 6.0f));
    per (k = ZEPHYRUM; k < IV; k++)
    {
        statua_structor_capsa(structor, m, VECTOR(0.0f, ALTAE[k] - 0.2f,
            0.0f), VECTOR(8.0f, 0.2f, 0.4f));
    }
    f = scansio_facies_struere(statua_structor_finire(structor), NIHIL,
        c->piscina);
    CREDO_NECESSE(f != NIHIL);
    CREDO_GRADUS("dextrorsum sursum in angulum tendens foris manet");
    scansor_initiare(&s, f);
    CREDO_NECESSE(scansor_prehendere(&s, VECTOR(0.0f, 1.55f, 0.75f),
        VECTOR(0.0f, 0.0f, 0.0f), VECTOR(0.0f, 0.0f, -1.0f)));
    memset(&iussa, ZEPHYRUM, magnitudo(iussa));
    per (k = ZEPHYRUM; k < 2400u; k++)
    {
        iussa.dextrorsum  = 0.8f;
        iussa.sursum      = k % 400u < 200u ? 0.0f : 0.7f;
        scansor_gradi(&s, &iussa, GRADUS);
        intimum  = 1.0f - s.pectus.x < intimum ? 1.0f - s.pectus.x
            : intimum;
        altum    = s.pectus.y > altum ? s.pectus.y : altum;
    }
    imprimere("  vicinus: intimum %.3f, altum %.2f\n", (f64)intimum,
        (f64)altum);
    CREDO_VERUM(intimum > 0.05f);
    CREDO_VERUM(altum > 4.0f);
}

interior vacuum
_sectio_ludus (
    CredoContextus* c)
{
    hic_manens constans f32  TRABES[] = { 2.0f, 3.9f };
              ScansioFacies* f = _parietem_struere(c, 5.4f, FALSUM,
                  TRABES, II);
              ScansioFacies* g;
               StatuaLocata  l;
             StatuaStructor* structor = statua_structor_creare(
                 c->piscina);
                   Scansor s;
                   Mensura m;
        StereometriaVector ad     = VECTOR(0.0f, 0.0f, -1.0f);
        StereometriaVector nulla  = VECTOR(0.0f, 0.0f, 0.0f);
        StereometriaVector manus;
                       s32 materia;
                       s32 caeca;
                       i32 k;

    scansor_initiare(&s, f);
    CREDO_GRADUS("ansa supra umeros, ante corpus: prehenditur");
    CREDO_VERUM(scansor_prehendere(&s, VECTOR(0.0f, 1.55f, 0.75f),
        VECTOR(0.0f, -1.0f, 0.0f), ad));
    CREDO_AEQUALIS_I32((i32)s.status, (i32)SCANSOR_PENDET);
    _mensuram_vacare(&m);
    _agere(&s, &m, 0.0f, 0.0f, FALSUM, 200u);
    CREDO_VERUM(s.status == SCANSOR_PENDET || s.status
        == SCANSOR_SCANDIT);
    CREDO_VERUM(s.membra[ZEPHYRUM].tenet && s.membra[I].tenet);
    CREDO_VERUM(fabs((f64)(s.membra[ZEPHYRUM].locus.y - 2.0f)) < 0.05);
    CREDO_VERUM(m.lapsus == 0.0f);

    CREDO_GRADUS("facies eadem denuo structa: manus tenent quod "
        "tenebant");
    manus = s.membra[ZEPHYRUM].locus;
    scansor_faciem_mutare(&s, _parietem_struere(c, 5.4f, FALSUM, TRABES,
        II));
    CREDO_VERUM(s.membra[ZEPHYRUM].ansa >= ZEPHYRUM);
    _agere(&s, &m, 0.0f, 0.0f, FALSUM, 100u);
    CREDO_VERUM(_distantia(s.membra[ZEPHYRUM].locus, manus) < 0.02f);
    _agere(&s, &m, 0.0f, 1.0f, FALSUM, 1500u);
    CREDO_AEQUALIS_I32((i32)s.status, (i32)SCANSOR_STAT);

    CREDO_GRADUS("non prehenditur: infra umeros, a latere, a tergo, "
        "procul, sine ansa");
    scansor_initiare(&s, f);
    CREDO_FALSUM(scansor_prehendere(&s, VECTOR(0.0f, 2.3f, 0.75f),
        nulla, ad));
    CREDO_FALSUM(scansor_prehendere(&s, VECTOR(0.0f, 1.55f, 0.75f),
        nulla, VECTOR(1.0f, 0.0f, 0.0f)));
    CREDO_FALSUM(scansor_prehendere(&s, VECTOR(0.0f, 1.55f, 0.75f),
        nulla, VECTOR(0.0f, 0.0f, 1.0f)));
    CREDO_FALSUM(scansor_prehendere(&s, VECTOR(0.0f, 1.55f, 2.2f),
        nulla, ad));
    CREDO_FALSUM(scansor_prehendere(&s, VECTOR(0.0f, 0.8f, 0.75f),
        nulla, ad));
    CREDO_FALSUM(scansor_prehendere(&s, VECTOR(0.0f, 1.55f, 0.75f),
        nulla, nulla));

    CREDO_GRADUS("saxum liberum ubique tenetur, domus non");
    scansor_initiare(&s, _parietem_struere(c, 6.0f, VERUM, NIHIL,
        ZEPHYRUM));
    CREDO_VERUM(scansor_prehendere(&s, VECTOR(0.0f, 2.6f, 0.7f), nulla,
        ad));
    scansor_initiare(&s, _parietem_struere(c, 6.0f, FALSUM, NIHIL,
        ZEPHYRUM));
    CREDO_FALSUM(scansor_prehendere(&s, VECTOR(0.0f, 2.6f, 0.7f),
        nulla, ad));

    CREDO_GRADUS("facies ex capsa: remota et excisa omittuntur");
    materia  = statua_structor_materia(structor, 200.0f, 200.0f, 200.0f,
        FALSUM);
    per (k = ZEPHYRUM; k < X; k++)
    {
        statua_structor_capsa(structor, materia, VECTOR(10.0f * (f32)k,
            0.0f, 0.0f), VECTOR(1.0f, 1.0f, 1.0f));
    }
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua   = statua_structor_finire(structor);
    l.locatio  = stereometria_translatio(VECTOR(5.0f, 0.0f, 0.0f));
    caeca      = l.statua->nodorum > ZEPHYRUM;
    CREDO_VERUM(caeca);
    {
        StereometriaMatrix* matrices =
            (StereometriaMatrix*)piscina_allocare_ordinatum(c->piscina,
            (memoriae_index)l.statua->nodorum
                * magnitudo(StereometriaMatrix), VIII);

        per (k = ZEPHYRUM; k < l.statua->nodorum; k++)
        {
            matrices[k] = stereometria_identitas();
        }
        l.matrices = matrices;
    }
    g = scansio_facies_colligere(&l, NIHIL, I, VECTOR(23.0f, -2.0f,
        -2.0f), VECTOR(37.0f, 2.0f, 2.0f), c->piscina);
    CREDO_NON_NIHIL(g);
    CREDO_AEQUALIS_I32(scansio_triangulorum(g), XXIV);
    CREDO_VERUM(scansio_facies_perficere(g, c->piscina));
    CREDO_FALSUM(scansio_facies_perficere(g, c->piscina));
    (vacuum)scansio_ansae(g, &k);
    CREDO_VERUM(k > ZEPHYRUM);
    CREDO_NIHIL(scansio_facies_colligere(&l, NIHIL, I, VECTOR(23.0f,
        8.0f, -2.0f), VECTOR(37.0f, 9.0f, 2.0f), c->piscina));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "membrum", _sectio_membrum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ansae", _sectio_ansae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "saxum", _sectio_saxum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "domus", _sectio_domus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursus", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "subgrunda", _sectio_subgrunda, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lapsus", _sectio_lapsus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "solum", _sectio_solum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vicinus", _sectio_vicinus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ludus", _sectio_ludus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "figura", _sectio_figura, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("scansio", SECTIONES);
}
