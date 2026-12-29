/*
 * corpora.c - mundus corporum rigidorum (vide corpora.h)
 *
 * GRADUS: paria nova ex arbore; tactus omnium parium vigilantium;
 * excitatio; insulae; solutor; motus relatus; celeria ante fixum
 * retenta; quies; eventus.
 *
 * STATUS est frustum unum (caput, deinde tabulae) et arbor capsarum.
 * Memoria operis (MundusOpus) inter gradus nihil tenet et non
 * servatur.
 */

#include "corpora.h"
#include "corpora_articuli.h"
#include "corpora_articuli_tabula_interna.h"
#include "corpora_index.h"
#include "corpora_interna.h"
#include "corpora_clivus.h"
#include "corpora_solum.h"
#include "corpora_articuli_solutor_interna.h"
#include "corpora_solutor_interna.h"
#include "corpora_tactus.h"
#include "corpora_tactus_interna.h"
#include "corpora_vector_interna.h"

#include <math.h>
#include <string.h>

#define VERSIO_STATUS        II
/* status cum clivo: summa eius in octetis tribus superioribus */
#define VERSIO_CUM_CLIVO     0x82u
#define SIGNUM_STATUS        0x43525055u    /* "CRPU" */
#define CAPACITAS_MAXIMA     1000000u
#define FINITUM_MAXIMUM      1.0e12f
#define DIGESTUM_INITIUM     0x811C9DC5u
#define DIGESTUM_FACTOR      0x01000193u
/* folia arboris: quantum capsae augeantur et quot gradus motus
 * praevideantur */
#define MARGO_FOLII          0.1f
#define GRADUS_PRAEVISI      4.0f
/* pauciora paria: operarii moram solam addunt */
#define PARIA_OPERIS         XXXII
#define PARTES_MAXIMAE       (OPIFICES_OPERARII_MAXIMI + I)
/* pars crassitudinis quam corpus uno gradu sine cura transit */
#define PARS_CELERIS         0.5f
#define ITERATIONES_CELERIS  XXXII
/* caput.solum_adest */
#define SOLUM_PLANUM         I
#define SOLUM_CLIVUS         II
/* brevius: loci iidem, GLOBUS petendus est */
#define INTERVALLUM_MINIMUM  0.001f

nomen structura {
                   i32 genus;
    StereometriaVector a;
    StereometriaVector b;
                   f32 radius;
                   s32 convexum;       /* -I: nullum */
          CorporaSitus situs;          /* in corpore */
        CorporaMateria materia;
          CorporaMoles moles;          /* in corpore, iam locata */
          CorporaCapsa capsa;          /* arta, margine aucta */
                   i32 corpus;
                   s32 sequens;        /* eiusdem corporis; aut inter
                                          liberas */
                   s32 folium;
                   s32 solum;          /* tactus soli primus; -I */
                   i32 viva;
                   i32 mota;           /* paria eius quaerenda */
} FormaStatus;

nomen structura {
    CorporaConvexum solidum;
                f32 interior_radius;   /* a medio ad faciem proximam */
                i32 usus;              /* 0: locus liber */
} ConvexumStatus;

nomen structura {
             i32 signum;
             i32 versio;
             i32 octeti;
CorporaCapacitas capacitas;
    CorporaMores mores;
             i32 corpora;              /* viva */
             i32 formae;
             i32 convexa;
             i32 iunctiones;           /* in ordine */
             s32 corpus_liberum;
             s32 forma_libera;
             i32 corporum_summa;       /* loci umquam adhibiti */
             i32 formarum_summa;
             i32 iunctiones_liberae;   /* in acervo */
             i32 iunctiones_soli;      /* extra ordinem */
             i32 ictus;
             i32 sopita;
             i32 lapsa;
             i32 solum_adest;
CorporaSoliMores solum;
             f32 petitum_x;
             f32 petitum_z;
             f32 petitum_radius;
   CorporaNumeri numeri;
} Caput;

/* quod de iunctione quoque gradu percurritur: paucis octetis, quia
 * iunctiones dormientium multae sunt */
nomen structura {
    i32 corpus_a;
    i32 corpus_b;
    i32 punctorum;
} Nodus;

nomen structura {
           CorporaTactus tactus;
    CorporaTactusMemoria memoria;
} TactusExitus;

/* memoria gradus: nihil manet */
nomen structura {
             i32* signa;           /* formarum */
      CorporaPar* nova;            /* iunctionum */
      CorporaPar* nova_altera;
             i32* activae;         /* iunctionum */
             i32* tangentes;       /* iunctionum, ordine */
              i8* agunt;           /* corporum */
    TactusExitus* exitus;          /* iunctionum */
             i32* parentes;        /* corporum */
             i32* excitanda;       /* corporum */
             i32* insula;          /* corporis: numerus insulae */
             i32* sedes;           /* corporis in ordine */
             i32  tangentium;
             i32* ordo_corporum;
             i32* ordo_iunctionum;
             i32* initia_corporum;      /* insularum, + I */
             i32* initia_iunctionum;
          vacuum* solutor;
             i32* ordo_articulorum;     /* NIHIL sine tabula */
             i32* initia_articulorum;
          vacuum* solutor_articulorum;
          vacuum* solutor_exactorum;    /* NIHIL sine exactis */
             i32  capacitas_exactorum;
} MundusOpus;

structura CorporaMundus {
             Caput* caput;
     CorporaCorpus* corpora;
       FormaStatus* formae;
    ConvexumStatus* convexa;
    CorporaIunctio* iunctiones;
             Nodus* nodi;          /* iunctionum: idem locus */
               i32* ordo;          /* iunctiones, ordine formarum */
               i32* liberae;       /* acervus locorum iunctionum */
      CorporaIctus* ictus;
  CorporaManubrium* sopita;
  CorporaManubrium* lapsa;
      CorporaIndex* index;
     CorporaClivus* clivus;        /* extra statum: iterum struitur */
    CorporaMateria  materiae[CORPORA_CLIVI_MATERIAE];
               i32  materiarum;
    memoriae_index  octeti;        /* capitis et tabularum */
    memoriae_index  octeti_indicis;
        MundusOpus  opus;
   CorporaArticuli* articuli;      /* NIHIL: mundus sine articulis */
};


/* ==================================================
 * AUXILIA
 * ================================================== */

interior b32
_finitus (
    f32 x)
{
    redde x >= -FINITUM_MAXIMUM && x <= FINITUM_MAXIMUM;
}

interior b32
_vector_finitus (
    StereometriaVector v)
{
    redde _finitus(v.x) && _finitus(v.y) && _finitus(v.z);
}

interior b32
_situs_bonus (
    constans CorporaSitus* s)
{
    f32 q = s->versio.x * s->versio.x + s->versio.y * s->versio.y
        + s->versio.z * s->versio.z + s->versio.w * s->versio.w;

    redde _vector_finitus(s->positio) && q > 0.99f && q < 1.01f;
}

/* index corporis, aut -I si manubrium vetus */
interior s32
_corpus_invenire (
    constans CorporaMundus* m,
          CorporaManubrium  h)
{
    si (   !m || h.generatio == ZEPHYRUM
        || h.index >= m->caput->corporum_summa
        || m->corpora[h.index].generatio != h.generatio
        || (m->corpora[h.index].vexilla & CORPUS_VIVUM) == ZEPHYRUM)
    {
        redde -I;
    }
    redde (s32)h.index;
}

interior CorporaManubrium
_manubrium (
    constans CorporaMundus* m,
                       i32  corpus)
{
    CorporaManubrium h;

    h.index      = corpus;
    h.generatio  = m->corpora[corpus].generatio;
    redde h;
}

interior CorporaSitus
_situs_corporis (
    constans CorporaCorpus* c)
{
    CorporaSitus s;

    s.versio   = c->versio;
    s.positio  = _subtrahere(c->centrum, _vertere(c->versio,
        c->centrum_intus));
    redde s;
}

interior CorporaSitus
_situs_formae (
      constans CorporaSitus* corporis,
       constans FormaStatus* forma)
{
    redde corpora_situs_componere(corporis, &forma->situs);
}

interior CorporaForma
_forma (
    constans CorporaMundus* m,
      constans FormaStatus* s)
{
    CorporaForma f;

    f.genus   = (CorporaGenus)s->genus;
    f.a       = s->a;
    f.b       = s->b;
    f.radius  = s->radius;
    f.convexum  = s->convexum >= ZEPHYRUM
        ? &m->convexa[s->convexum].solidum : NIHIL;
    redde f;
}

interior b32
_capsae_tangunt (
    constans CorporaCapsa* p,
    constans CorporaCapsa* q)
{
    redde p->imum.x <= q->summum.x && q->imum.x <= p->summum.x
        && p->imum.y <= q->summum.y && q->imum.y <= p->summum.y
        && p->imum.z <= q->summum.z && q->imum.z <= p->summum.z;
}

/* corpus quod alia movere potest */
interior b32
_agit (
    constans CorporaCorpus* c)
{
    si (c->genus == (i32)CORPORA_MOBILE)
    {
        redde (c->vexilla & CORPUS_QUIESCENS) == ZEPHYRUM;
    }
    redde c->genus == (i32)CORPORA_DUCTUM
        && _productum(c->velocitas, c->velocitas)
        + _productum(c->angularis, c->angularis) > 0.0f;
}

interior b32
_vigilat (
    constans CorporaCorpus* c)
{
    redde c->genus == (i32)CORPORA_MOBILE
        && (c->vexilla & (CORPUS_VIVUM | CORPUS_QUIESCENS))
        == CORPUS_VIVUM;
}

interior i32
_digerere (
                i32  digestum,
    constans vacuum* data,
     memoriae_index  octeti)
{
          constans i32* p      = (constans i32*)data;
        memoriae_index  verba  = octeti / magnitudo(i32);
        memoriae_index  i;

    per (i = ZEPHYRUM; i < verba; i++)
    {
        digestum = (digestum ^ p[i]) * DIGESTUM_FACTOR;
    }
    redde digestum;
}


/* ==================================================
 * MUNDUS
 * ================================================== */

CorporaCapacitas
corpora_capacitas_ordinaria (
    vacuum)
{
    CorporaCapacitas c;

    c.corpora  = MMXLVIII;
    c.formae   = 4096u;
    c.convexa  = CCLVI;
    c.tactus   = 16384u;
    c.eventus  = CCLVI;
    redde c;
}

CorporaMores
corpora_mores_ordinarii (
    vacuum)
{
    CorporaMores m;

    m.gravitas              = _vector(0.0f, -9.81f, 0.0f);
    m.tempus                = 1.0f / 60.0f;
    m.subgradus             = IV;
    m.tactus_frequentia     = 30.0f;
    m.tactus_lentor         = 10.0f;
    m.velocitas_expellendi  = 3.0f;
    m.margo                 = 0.02f;
    m.laxitas               = 0.005f;
    m.limen_resultus        = 1.0f;
    m.limen_ictus           = 1.0f;
    m.quies_velocitas       = 0.05f;
    m.quies_tempus          = 0.5f;
    m.velocitas_maxima      = 200.0f;
    m.limes_cadendi         = -100.0f;
    redde m;
}

CorporaMores
corpora_mores_minuti (
    vacuum)
{
    CorporaMores m = corpora_mores_ordinarii();

    m.laxitas            = 0.0005f;
    m.tactus_frequentia  = 120.0f;
    m.subgradus          = XII;
    redde m;
}

CorporaMateria
corpora_materia_ordinaria (
    vacuum)
{
    CorporaMateria m;

    m.densitas   = 1000.0f;
    m.frictio    = 0.6f;
    m.resultus   = 0.0f;
    m.volutatio  = 0.0f;
    redde m;
}

interior b32
_mores_boni (
    constans CorporaMores* m)
{
    redde _vector_finitus(m->gravitas) && m->tempus > 1.0e-5f
        && m->tempus <= 1.0f && m->subgradus > ZEPHYRUM
        && m->subgradus <= LXIV && m->tactus_frequentia > 0.0f
        && _finitus(m->tactus_frequentia) && m->tactus_lentor >= 0.0f
        && _finitus(m->tactus_lentor)
        && m->velocitas_expellendi >= 0.0f
        && _finitus(m->velocitas_expellendi) && m->margo >= 0.0f
        && _finitus(m->margo) && m->laxitas >= 0.0f
        && m->laxitas <= m->margo && m->limen_resultus >= 0.0f
        && m->limen_ictus >= 0.0f && m->quies_velocitas >= 0.0f
        && m->quies_tempus >= 0.0f && m->velocitas_maxima > 0.0f
        && _finitus(m->velocitas_maxima)
        && _finitus(m->limes_cadendi);
}

/* tabula ad VIII octetos ordinata; NIHIL si iam defecit */
interior vacuum*
_tabula (
           Piscina* piscina,
               i32  numerus,
    memoriae_index  latitudo,
               b32* bene)
{
    memoriae_index  octeti = (memoriae_index)numerus * latitudo;
            vacuum* p;

    si (!*bene)
    {
        redde NIHIL;
    }
    p = piscina_allocare(piscina, octeti);
    si (!p)
    {
        *bene = FALSUM;
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, octeti);
    redde p;
}

interior memoriae_index
_ad_octo (
    memoriae_index octeti)
{
    redde (octeti + VII) / VIII * VIII;
}

CorporaMundus*
corpora_creare (
                       Piscina* piscina,
     constans CorporaCapacitas* capacitas,
         constans CorporaMores* mores)
{
    CorporaCapacitas c  = capacitas ? *capacitas
        : corpora_capacitas_ordinaria();
        CorporaMores s  =
            mores ? *mores : corpora_mores_ordinarii();
      memoriae_index  sedes[XI];
      memoriae_index  summa;
       CorporaMundus* m;
          MundusOpus* o;
           character* frustum;
                 b32  bene = VERUM;

    si (   !piscina || !_mores_boni(&s) || c.corpora == ZEPHYRUM
        || c.corpora > CAPACITAS_MAXIMA || c.formae == ZEPHYRUM
        || c.formae > CAPACITAS_MAXIMA || c.convexa == ZEPHYRUM
        || c.convexa > CAPACITAS_MAXIMA || c.tactus == ZEPHYRUM
        || c.tactus > CAPACITAS_MAXIMA || c.eventus == ZEPHYRUM
        || c.eventus > CAPACITAS_MAXIMA)
    {
        redde NIHIL;
    }
    m = (CorporaMundus*)_tabula(piscina, I, magnitudo(CorporaMundus),
        &bene);
    si (!m)
    {
        redde NIHIL;
    }
    summa = _ad_octo(magnitudo(Caput));
    sedes[ZEPHYRUM] = summa;
    summa += _ad_octo(c.corpora * magnitudo(CorporaCorpus));
    sedes[I] = summa;
    summa += _ad_octo(c.formae * magnitudo(FormaStatus));
    sedes[II] = summa;
    summa += _ad_octo(c.convexa * magnitudo(ConvexumStatus));
    sedes[III] = summa;
    summa += _ad_octo(c.tactus * magnitudo(CorporaIunctio));
    sedes[IV] = summa;
    summa += _ad_octo(c.tactus * magnitudo(i32));
    sedes[V] = summa;
    summa += _ad_octo(c.tactus * magnitudo(i32));
    sedes[VI] = summa;
    summa += _ad_octo(c.eventus * magnitudo(CorporaIctus));
    sedes[VII] = summa;
    summa += _ad_octo(c.eventus * magnitudo(CorporaManubrium));
    sedes[VIII] = summa;
    summa += _ad_octo(c.eventus * magnitudo(CorporaManubrium));
    sedes[IX] = summa;
    summa += _ad_octo(c.tactus * magnitudo(Nodus));
    si (summa > (memoriae_index)0x7FFFFFFF)
    {
        redde NIHIL;
    }
    frustum = (character*)_tabula(piscina, I, summa, &bene);
    si (!frustum)
    {
        redde NIHIL;
    }
    m->octeti  = summa;
    m->caput   = (Caput*)(vacuum*)frustum;
    m->corpora     = (CorporaCorpus*)(vacuum*)(frustum
        + sedes[ZEPHYRUM]);
    m->formae      = (FormaStatus*)(vacuum*)(frustum + sedes[I]);
    m->convexa     = (ConvexumStatus*)(vacuum*)(frustum + sedes[II]);
    m->iunctiones  = (CorporaIunctio*)(vacuum*)(frustum + sedes[III]);
    m->ordo        = (i32*)(vacuum*)(frustum + sedes[IV]);
    m->liberae     = (i32*)(vacuum*)(frustum + sedes[V]);
    m->ictus       = (CorporaIctus*)(vacuum*)(frustum + sedes[VI]);
    m->sopita      = (CorporaManubrium*)(vacuum*)(frustum + sedes[VII]);
    m->lapsa       = (CorporaManubrium*)(vacuum*)(frustum
        + sedes[VIII]);
    m->nodi = (Nodus*)(vacuum*)(frustum + sedes[IX]);
    m->index = corpora_index_creare(piscina, c.formae, MARGO_FOLII);
    m->octeti_indicis = corpora_index_magnitudo(c.formae);
    o = &m->opus;
    o->signa = (i32*)_tabula(piscina, c.formae, magnitudo(i32), &bene);
    o->nova = (CorporaPar*)_tabula(piscina, c.tactus,
        magnitudo(CorporaPar), &bene);
    o->nova_altera = (CorporaPar*)_tabula(piscina, c.tactus,
        magnitudo(CorporaPar), &bene);
    o->activae = (i32*)_tabula(piscina, c.tactus, magnitudo(i32),
        &bene);
    o->tangentes = (i32*)_tabula(piscina, c.tactus, magnitudo(i32),
        &bene);
    o->agunt = (i8*)_tabula(piscina, c.corpora, magnitudo(i8), &bene);
    o->exitus = (TactusExitus*)_tabula(piscina, c.tactus,
        magnitudo(TactusExitus), &bene);
    o->parentes = (i32*)_tabula(piscina, c.corpora, magnitudo(i32),
        &bene);
    o->excitanda = (i32*)_tabula(piscina, c.corpora, magnitudo(i32),
        &bene);
    o->insula = (i32*)_tabula(piscina, c.corpora, magnitudo(i32),
        &bene);
    o->sedes = (i32*)_tabula(piscina, c.corpora, magnitudo(i32), &bene);
    o->ordo_corporum = (i32*)_tabula(piscina, c.corpora,
        magnitudo(i32), &bene);
    o->ordo_iunctionum = (i32*)_tabula(piscina, c.tactus,
        magnitudo(i32), &bene);
    o->initia_corporum = (i32*)_tabula(piscina, c.corpora + II,
        magnitudo(i32), &bene);
    o->initia_iunctionum = (i32*)_tabula(piscina, c.corpora + II,
        magnitudo(i32), &bene);
    o->solutor = _tabula(piscina, I, corpora_solutor_magnitudo(
        c.corpora, c.tactus), &bene);
    si (!bene || !m->index)
    {
        redde NIHIL;
    }
    m->caput->signum     = SIGNUM_STATUS;
    m->caput->versio     = VERSIO_STATUS;
    m->caput->octeti     = (i32)summa;
    m->caput->capacitas  = c;
    m->caput->mores      = s;
    corpora_vacare(m);
    redde m;
}

vacuum
corpora_vacare (
    CorporaMundus* m)
{
    Caput caput;
      i32 i;

    si (!m)
    {
        redde;
    }
    /* generationes manent: manubria vetera numquam reviviscunt */
    per (i = ZEPHYRUM; i < m->caput->capacitas.corpora; i++)
    {
        i32 generatio = m->corpora[i].generatio;

        memset(&m->corpora[i], ZEPHYRUM, magnitudo(CorporaCorpus));
        m->corpora[i].generatio = generatio;
    }
    memset(&caput, ZEPHYRUM, magnitudo(caput));
    caput.signum          = m->caput->signum;
    caput.versio          = m->caput->versio;
    caput.octeti          = m->caput->octeti;
    caput.capacitas       = m->caput->capacitas;
    caput.mores           = m->caput->mores;
    caput.corpus_liberum  = -I;
    caput.forma_libera    = -I;
    memset(m->formae, ZEPHYRUM, m->octeti - (memoriae_index)(
        (character*)m->formae - (character*)m->caput));
    *m->caput = caput;
    /* minimus locus primus sumitur */
    per (i = ZEPHYRUM; i < caput.capacitas.tactus; i++)
    {
        m->liberae[i] = caput.capacitas.tactus - I - i;
    }
    m->caput->iunctiones_liberae = caput.capacitas.tactus;
    corpora_index_vacare(m->index);
    si (m->articuli)
    {
        corpora_tabula_vacare(m->articuli);
    }
}

vacuum
corpora_numeri (
    constans CorporaMundus* m,
             CorporaNumeri* numeri)
{
    si (!numeri)
    {
        redde;
    }
    memset(numeri, ZEPHYRUM, magnitudo(*numeri));
    si (!m)
    {
        redde;
    }
    *numeri          = m->caput->numeri;
    numeri->corpora  = m->caput->corpora;
    numeri->formae   = m->caput->formae;
    numeri->convexa  = m->caput->convexa;
    numeri->paria    = m->caput->iunctiones;
}


/* ==================================================
 * EXCITARE
 * ================================================== */

interior vacuum
_insulas_excitare (
    CorporaMundus* m)
{
    i32 i;

    per (i = ZEPHYRUM; i < m->caput->corporum_summa; i++)
    {
        CorporaCorpus* c = &m->corpora[i];

        si (   (c->vexilla & CORPUS_QUIESCENS) != ZEPHYRUM
            && m->opus.excitanda[c->insula]    != ZEPHYRUM)
        {
            c->vexilla  &= ~CORPUS_QUIESCENS;
            c->quies    = 0.0f;
        }
    }
    memset(m->opus.excitanda, ZEPHYRUM, m->caput->capacitas.corpora
        * magnitudo(i32));
}

interior vacuum
_notare_excitandum (
    CorporaMundus* m,
              i32  corpus)
{
    si ((m->corpora[corpus].vexilla & CORPUS_QUIESCENS) != ZEPHYRUM)
    {
        m->opus.excitanda[m->corpora[corpus].insula] = I;
    }
}

/* corpora cum @corpore coniuncta */
interior vacuum
_coniuncta_notare (
    CorporaMundus* m,
              i32  corpus)
{
    s32 n;

    si (!m->articuli)
    {
        redde;
    }
    n = m->articuli->primi[corpus];
    dum (n >= ZEPHYRUM)
    {
        constans CorporaArticulus* a =
            &m->articuli->articuli[(i32)n / II];
                              i32 alterum = a->corpora[I - (i32)n
                                  % II];

        si (alterum != CORPUS_MUNDI)
        {
            _notare_excitandum(m, alterum);
        }
        n = a->sequentes[(i32)n % II];
    }
}

/* corpus, quae tangit, quae cum eo coniuncta sunt */
interior vacuum
_vicina_excitare (
    CorporaMundus* m,
              i32  corpus)
{
    i32 i;

    _notare_excitandum(m, corpus);
    _coniuncta_notare(m, corpus);
    per (i = ZEPHYRUM; i < m->caput->iunctiones; i++)
    {
        constans CorporaIunctio* j = &m->iunctiones[m->ordo[i]];

        si (j->punctorum == ZEPHYRUM)
        {
            perge;
        }
        si (j->corpus_a == corpus)
        {
            _notare_excitandum(m, j->corpus_b);
        }
        si (j->corpus_b == corpus)
        {
            _notare_excitandum(m, j->corpus_a);
        }
    }
    _insulas_excitare(m);
}


/* ==================================================
 * CORPORA
 * ================================================== */

CorporaManubrium
corpora_addere (
             CorporaMundus* m,
      CorporaCorporisGenus  genus,
     constans CorporaSitus* situs)
{
    CorporaManubrium  h;
       CorporaCorpus* c;
                 i32  index;
                 i32  generatio;

    h.index      = ZEPHYRUM;
    h.generatio  = ZEPHYRUM;
    si (   !m || !situs || !_situs_bonus(situs)
        || (genus != CORPORA_FIXUM && genus != CORPORA_MOBILE
        && genus != CORPORA_DUCTUM))
    {
        redde h;
    }
    si (m->caput->corpus_liberum >= ZEPHYRUM)
    {
        index                     = (i32)m->caput->corpus_liberum;
        m->caput->corpus_liberum  = m->corpora[index].forma_prima;
    }
    alioquin si (m->caput->corporum_summa
                 < m->caput->capacitas.corpora)
    {
        index = m->caput->corporum_summa++;
    }
    alioquin
    {
        redde h;
    }
    c          = &m->corpora[index];
    generatio  = c->generatio + I;
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->generatio    = generatio == ZEPHYRUM ? I : generatio;
    c->genus        = (i32)genus;
    c->vexilla      = CORPUS_VIVUM;
    c->forma_prima  = -I;
    c->centrum      = situs->positio;
    c->versio       = stereometria_quaternio_normalizare(situs->versio);
    m->caput->corpora++;
    redde _manubrium(m, index);
}

/* moles, inertia, mensurae ex formis; velocitas puncti manet */
interior vacuum
_moles_computare (
    CorporaMundus* m,
              i32  corpus)
{
         CorporaCorpus* c      = &m->corpora[corpus];
          CorporaSitus  situs  = _situs_corporis(c);
    StereometriaVector  g      = _vector(0.0f, 0.0f, 0.0f);
    StereometriaVector  vetus  = c->centrum;
                   f32  summa  = 0.0f;
                   f32  maxima;
                   s32  f;
                   i32  i;

    /* duobus circuitibus: centrum, deinde inertia (numerus formarum
     * tabulam non poscit) */
    per (f = c->forma_prima; f >= ZEPHYRUM; f = m->formae[f].sequens)
    {
        summa  += m->formae[f].moles.moles;
        g       = _secundum(g, m->formae[f].moles.centrum,
            m->formae[f].moles.moles);
    }
    memset(&c->inertia, ZEPHYRUM, magnitudo(c->inertia));
    memset(&c->inversa, ZEPHYRUM, magnitudo(c->inversa));
    c->moles          = 0.0f;
    c->moles_inversa  = 0.0f;
    c->vexilla        &= ~CORPUS_GYRANS;
    si (c->genus == (i32)CORPORA_MOBILE && summa > 0.0f)
    {
        g = _scalare(g, 1.0f / summa);
        per (f = c->forma_prima; f >= ZEPHYRUM;
            f = m->formae[f].sequens)
        {
            constans CorporaMoles* p = &m->formae[f].moles;
               StereometriaVector  d = _subtrahere(p->centrum, g);
                              f32* e = c->inertia.e;

            per (i = ZEPHYRUM; i < IX; i++)
            {
                e[i] += p->inertia.e[i];
            }
            e[ZEPHYRUM]  += p->moles * (d.y * d.y + d.z * d.z);
            e[IV]        += p->moles * (d.x * d.x + d.z * d.z);
            e[VIII]      += p->moles * (d.x * d.x + d.y * d.y);
            e[I]         -= p->moles * d.x * d.y;
            e[III]       -= p->moles * d.x * d.y;
            e[II]        -= p->moles * d.x * d.z;
            e[VI]        -= p->moles * d.x * d.z;
            e[V]         -= p->moles * d.y * d.z;
            e[VII]       -= p->moles * d.y * d.z;
        }
        si (stereometria_ternaria_symmetrica_inversa(c->inertia,
            &c->inversa))
        {
            constans f32* e = c->inertia.e;

            c->moles = summa;
            c->moles_inversa = 1.0f / summa;
            maxima = e[ZEPHYRUM] > e[IV] ? e[ZEPHYRUM] : e[IV];
            maxima = e[VIII] > maxima ? e[VIII] : maxima;
            maxima = maxima * 1.0e-3f;
            si (   fabs((f64)(e[ZEPHYRUM] - e[IV])) > (f64)maxima
                || fabs((f64)(e[IV] - e[VIII])) > (f64)maxima
                || fabs((f64)e[I]) > (f64)maxima
                || fabs((f64)e[II]) > (f64)maxima
                || fabs((f64)e[V]) > (f64)maxima)
            {
                c->vexilla |= CORPUS_GYRANS;
            }
        }
    }
    alioquin
    {
        g = _vector(0.0f, 0.0f, 0.0f);
    }
    c->centrum_intus  = g;
    c->centrum        = corpora_situs_punctum(&situs, g);
    c->velocitas      = _addere(c->velocitas, _crux(c->angularis,
        _subtrahere(c->centrum, vetus)));
    /* radius et crassitudo */
    c->radius      = 0.0f;
    c->crassitudo  = 0.0f;
    per (f = c->forma_prima; f >= ZEPHYRUM; f = m->formae[f].sequens)
    {
                        constans FormaStatus* s =
                            &m->formae[f];
                                         f32 crassitudo =
                                             s->radius;
                                         f32 distantia =
                                             0.0f;
                                         i32 numerus =
                                             II;
                    constans CorporaConvexum* solidum = NIHIL;

        si (s->convexum >= ZEPHYRUM)
        {
            solidum     = &m->convexa[s->convexum].solidum;
            crassitudo  = m->convexa[s->convexum].interior_radius;
            numerus     = solidum->angulorum;
        }
        per (i = ZEPHYRUM; i < numerus; i++)
        {
            StereometriaVector p = solidum ? solidum->anguli[i]
                : i == ZEPHYRUM ? s->a : s->b;

            p          = _subtrahere(corpora_situs_punctum(&s->situs,
                p), g);
            maxima     = (f32)sqrt((f64)_productum(p, p)) + s->radius;
            distantia  = maxima > distantia ? maxima : distantia;
        }
        c->radius = distantia > c->radius ? distantia : c->radius;
        c->crassitudo = f == c->forma_prima
            || crassitudo < c->crassitudo ? crassitudo : c->crassitudo;
    }
}

/* solidum in tabula invenire aut copiare; -I si plena */
interior s32
_convexum_addere (
               CorporaMundus* m,
    constans CorporaConvexum* solidum)
{
    ConvexumStatus* s;
               s32  liber = -I;
               i32  i;

    per (i = ZEPHYRUM; i < m->caput->capacitas.convexa; i++)
    {
        s = &m->convexa[i];
        si (s->usus == ZEPHYRUM)
        {
            liber = liber < ZEPHYRUM ? (s32)i : liber;
        }
        alioquin si (memcmp(&s->solidum, solidum, magnitudo(*solidum))
                     == ZEPHYRUM)
        {
            s->usus++;
            redde (s32)i;
        }
    }
    si (liber < ZEPHYRUM)
    {
        redde liber;
    }
    s                   = &m->convexa[liber];
    s->solidum          = *solidum;
    s->usus             = I;
    s->interior_radius  = solidum->mensura;
    per (i = ZEPHYRUM; i < solidum->facierum; i++)
    {
        f32 d = solidum->facies[i].distantia - _productum(
            solidum->facies[i].normalis, solidum->medium);

        s->interior_radius = d < s->interior_radius ? d
            : s->interior_radius;
    }
    m->caput->convexa++;
    redde liber;
}

interior vacuum
_convexum_dimittere (
    CorporaMundus* m,
              s32  convexum)
{
    si (   convexum                    >= ZEPHYRUM
        && --m->convexa[convexum].usus == ZEPHYRUM)
    {
        m->caput->convexa--;
    }
}

b32
corpora_formam_addere (
              CorporaMundus* m,
           CorporaManubrium  corpus,
      constans CorporaForma* forma,
      constans CorporaSitus* situs,
    constans CorporaMateria* materia)
{
            s32 c  = _corpus_invenire(m, corpus);
    FormaStatus s;
   CorporaSitus mundi;
   CorporaForma propria;
            i32 index;

    si (   c < ZEPHYRUM || !corpora_forma_valida(forma)
        || (situs && !_situs_bonus(situs)))
    {
        redde FALSUM;
    }
    memset(&s, ZEPHYRUM, magnitudo(s));
    s.genus    = (i32)forma->genus;
    s.a        = forma->a;
    s.b        = forma->b;
    s.radius   = forma->radius;
    s.situs    = situs ? *situs : corpora_situs_identitas();
    s.materia  = materia ? *materia : corpora_materia_ordinaria();
    si (   !(s.materia.frictio >= 0.0f)
        || !_finitus(s.materia.frictio)
        || !(s.materia.resultus >= 0.0f)
        || !(s.materia.resultus <= 1.0f)
        || !(s.materia.volutatio >= 0.0f)
        || !_finitus(s.materia.volutatio)
        || !corpora_moles_formae(forma, s.materia.densitas, &s.moles))
    {
        redde FALSUM;
    }
    s.moles     = corpora_moles_locare(&s.moles, &s.situs);
    s.corpus    = (i32)c;
    s.convexum  = -I;
    s.solum     = -I;
    s.viva      = I;
    s.mota      = I;
    si (   m->caput->forma_libera < ZEPHYRUM
        && m->caput->formarum_summa == m->caput->capacitas.formae)
    {
        redde FALSUM;
    }
    index = m->caput->forma_libera >= ZEPHYRUM
        ? (i32)m->caput->forma_libera : m->caput->formarum_summa;
    si (forma->genus == CORPORA_CONVEXUM)
    {
        s.convexum = _convexum_addere(m, forma->convexum);
        si (s.convexum < ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    mundi    = _situs_corporis(&m->corpora[c]);
    mundi    = _situs_formae(&mundi, &s);
    propria  = _forma(m, &s);
    s.capsa  = corpora_forma_capsa(&propria, &mundi,
        m->caput->mores.margo);
    s.folium = corpora_index_inserere(m->index, s.capsa, index);
    si (s.folium < ZEPHYRUM)
    {
        _convexum_dimittere(m, s.convexum);
        redde FALSUM;
    }
    si (m->caput->forma_libera >= ZEPHYRUM)
    {
        m->caput->forma_libera = m->formae[index].sequens;
    }
    alioquin
    {
        m->caput->formarum_summa++;
    }
    s.sequens                  = m->corpora[c].forma_prima;
    m->formae[index]           = s;
    m->corpora[c].forma_prima  = (s32)index;
    m->caput->formae++;
    _moles_computare(m, (i32)c);
    _vicina_excitare(m, (i32)c);
    redde VERUM;
}

/* tactus soli formae omnes in acervum */
interior vacuum
_solum_formae_dimittere (
    CorporaMundus* m,
              i32  forma)
{
    s32 locus = m->formae[forma].solum;

    dum (locus >= ZEPHYRUM)
    {
        s32 sequens = m->iunctiones[locus].sequens;

        m->nodi[locus].punctorum                    = ZEPHYRUM;
        m->liberae[m->caput->iunctiones_liberae++]  = (i32)locus;
        m->caput->iunctiones_soli--;
        locus = sequens;
    }
    m->formae[forma].solum = -I;
}

interior CorporaManubrium
_manubrium_aut_mundus (
    constans CorporaMundus* m,
                       i32  corpus)
{
    CorporaManubrium h;

    si (corpus != CORPUS_MUNDI)
    {
        redde _manubrium(m, corpus);
    }
    h.index      = ZEPHYRUM;
    h.generatio  = ZEPHYRUM;
    redde h;
}

/* ancora lateris in mundo */
interior StereometriaVector
_locus_articuli (
       constans CorporaMundus* m,
    constans CorporaArticulus* a,
                          i32  latus)
{
    CorporaSitus s;

    si (a->corpora[latus] == CORPUS_MUNDI)
    {
        redde a->ancorae[latus];
    }
    s = _situs_corporis(&m->corpora[a->corpora[latus]]);
    redde corpora_situs_punctum(&s, a->ancorae[latus]);
}

/* paria formarum corporis gradu proximo iterum quaerentur */
interior vacuum
_formas_notare (
    CorporaMundus* m,
              i32  corpus)
{
    s32 f;

    si (corpus == CORPUS_MUNDI)
    {
        redde;
    }
    per (f = m->corpora[corpus].forma_prima; f >= ZEPHYRUM;
        f = m->formae[f].sequens)
    {
        m->formae[f].mota = I;
    }
}

/* articulus abit: quae se tangere non licebat iam licet */
interior vacuum
_articulum_dissolvere (
    CorporaMundus* m,
              i32  articulus)
{
    constans CorporaArticulus* a = &m->articuli->articuli[articulus];
                          i32  k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        si (!a->collidunt)
        {
            _formas_notare(m, a->corpora[k]);
        }
        si (a->corpora[k] != CORPUS_MUNDI)
        {
            m->corpora[a->corpora[k]].quies = 0.0f;
        }
    }
    corpora_tabula_tollere(m->articuli, articulus);
}

/* iunctiones notatas (forma mortua aut capsae seiunctae) tollere;
 * ordo manet. @mortuum: corpus cuius formae iam mortuae sunt; -I:
 * nullum. Iunctio inter corpora quorum nulla forma mota est ex nodo
 * brevi agnoscitur: ipsa (magna) non legitur */
interior vacuum
_iunctiones_purgare (
    CorporaMundus* m,
              s32  mortuum)
{
     i8* mota     = m->opus.agunt;
    i32  scripta  = ZEPHYRUM;
    i32  i;

    memset(mota, ZEPHYRUM, m->caput->capacitas.corpora);
    per (i = ZEPHYRUM; i < m->caput->formarum_summa; i++)
    {
        si (m->formae[i].mota)
        {
            mota[m->formae[i].corpus] = I;
        }
    }
    si (mortuum >= ZEPHYRUM)
    {
        mota[mortuum] = I;
    }
    per (i = ZEPHYRUM; i < m->caput->iunctiones; i++)
    {
                            i32  locus  = m->ordo[i];
                 constans Nodus* v      = &m->nodi[locus];
        constans CorporaIunctio* j;
           constans FormaStatus* a;
           constans FormaStatus* b;
                            b32  manet;

        si (!mota[v->corpus_a] && !mota[v->corpus_b])
        {
            m->ordo[scripta++] = locus;
            perge;
        }
        j      = &m->iunctiones[locus];
        a      = &m->formae[j->forma_a];
        b      = &m->formae[j->forma_b];
        manet  = a->viva && b->viva;
        si (manet && (a->mota || b->mota))
        {
            CorporaCapsa p = corpora_index_capsa(m->index, a->folium);
            CorporaCapsa q = corpora_index_capsa(m->index, b->folium);

            manet = _capsae_tangunt(&p, &q)
                && !corpora_tabula_seiungit(m->articuli, j->corpus_a,
                j->corpus_b);
        }
        si (manet)
        {
            m->ordo[scripta++] = locus;
        }
        alioquin
        {
            m->liberae[m->caput->iunctiones_liberae++] = locus;
        }
    }
    m->caput->iunctiones = scripta;
}

b32
corpora_tollere (
       CorporaMundus* m,
    CorporaManubrium  corpus)
{
    s32 c = _corpus_invenire(m, corpus);
    s32 f;
    i32 generatio;

    si (c < ZEPHYRUM)
    {
        redde FALSUM;
    }
    _vicina_excitare(m, (i32)c);
    dum (m->articuli && m->articuli->primi[c] >= ZEPHYRUM)
    {
        _articulum_dissolvere(m, (i32)m->articuli->primi[c] / II);
    }
    f = m->corpora[c].forma_prima;
    dum (f >= ZEPHYRUM)
    {
        s32 sequens = m->formae[f].sequens;

        _solum_formae_dimittere(m, (i32)f);
        corpora_index_tollere(m->index, m->formae[f].folium);
        _convexum_dimittere(m, m->formae[f].convexum);
        memset(&m->formae[f], ZEPHYRUM, magnitudo(FormaStatus));
        m->formae[f].sequens    = m->caput->forma_libera;
        m->caput->forma_libera  = f;
        m->caput->formae--;
        f = sequens;
    }
    _iunctiones_purgare(m, c);
    generatio = m->corpora[c].generatio;
    memset(&m->corpora[c], ZEPHYRUM, magnitudo(CorporaCorpus));
    m->corpora[c].generatio    = generatio;
    m->corpora[c].forma_prima  = m->caput->corpus_liberum;
    m->caput->corpus_liberum   = c;
    m->caput->corpora--;
    redde VERUM;
}

b32
corpora_vivit (
    constans CorporaMundus* m,
          CorporaManubrium  corpus)
{
    redde _corpus_invenire(m, corpus) >= ZEPHYRUM;
}

CorporaSitus
corpora_situs (
    constans CorporaMundus* m,
          CorporaManubrium  corpus)
{
    s32 c = _corpus_invenire(m, corpus);

    redde c < ZEPHYRUM ? corpora_situs_identitas()
        : _situs_corporis(&m->corpora[c]);
}

/* capsas formarum corporis in arbore renovare */
interior vacuum
_folia_movere (
         CorporaMundus* m,
                   i32  corpus,
    StereometriaVector  motus)
{
    constans CorporaCorpus* c      = &m->corpora[corpus];
              CorporaSitus  situs  = _situs_corporis(c);
                       s32  f;

    per (f = c->forma_prima; f >= ZEPHYRUM; f = m->formae[f].sequens)
    {
        CorporaForma forma = _forma(m, &m->formae[f]);
        CorporaSitus mundi = _situs_formae(&situs, &m->formae[f]);

        m->formae[f].capsa = corpora_forma_capsa(&forma, &mundi,
            m->caput->mores.margo);
        si (corpora_index_movere(m->index, m->formae[f].folium,
            m->formae[f].capsa, motus))
        {
            m->formae[f].mota = I;
        }
    }
}

b32
corpora_situm_ponere (
             CorporaMundus* m,
          CorporaManubrium  corpus,
     constans CorporaSitus* situs)
{
             s32  c = _corpus_invenire(m, corpus);
   CorporaCorpus* p;

    si (c < ZEPHYRUM || !situs || !_situs_bonus(situs))
    {
        redde FALSUM;
    }
    _vicina_excitare(m, (i32)c);
    p          = &m->corpora[c];
    p->versio  = stereometria_quaternio_normalizare(situs->versio);
    p->centrum  = _addere(situs->positio, _vertere(p->versio,
        p->centrum_intus));
    p->vexilla &= ~CORPUS_LAPSUM;
    _folia_movere(m, (i32)c, _vector(0.0f, 0.0f, 0.0f));
    redde VERUM;
}

StereometriaVector
corpora_velocitas (
    constans CorporaMundus* m,
          CorporaManubrium  corpus)
{
    s32 c = _corpus_invenire(m, corpus);

    redde c < ZEPHYRUM ? _vector(0.0f, 0.0f, 0.0f)
        : m->corpora[c].velocitas;
}

StereometriaVector
corpora_velocitas_angularis (
    constans CorporaMundus* m,
          CorporaManubrium  corpus)
{
    s32 c = _corpus_invenire(m, corpus);

    redde c < ZEPHYRUM ? _vector(0.0f, 0.0f, 0.0f)
        : m->corpora[c].angularis;
}

b32
corpora_velocitatem_ponere (
         CorporaMundus* m,
      CorporaManubrium  corpus,
    StereometriaVector  velocitas,
    StereometriaVector  angularis)
{
    s32 c = _corpus_invenire(m, corpus);

    si (   c < ZEPHYRUM || !_vector_finitus(velocitas)
        || !_vector_finitus(angularis)
        || m->corpora[c].genus == (i32)CORPORA_FIXUM)
    {
        redde FALSUM;
    }
    m->corpora[c].velocitas = velocitas;
    m->corpora[c].angularis = angularis;
    redde corpora_excitare(m, corpus);
}

b32
corpora_impellere (
         CorporaMundus* m,
      CorporaManubrium  corpus,
    StereometriaVector  impulsus,
    StereometriaVector  locus)
{
                   s32  c = _corpus_invenire(m, corpus);
         CorporaCorpus* p;
    StereometriaVector  l;

    si (   c < ZEPHYRUM || !_vector_finitus(impulsus)
        || !_vector_finitus(locus)
        || m->corpora[c].genus != (i32)CORPORA_MOBILE)
    {
        redde FALSUM;
    }
    corpora_excitare(m, corpus);
    p             = &m->corpora[c];
    p->velocitas  = _secundum(p->velocitas, impulsus,
        p->moles_inversa);
    l = _vertere(stereometria_quaternio_coniugare(p->versio),
        _crux(_subtrahere(locus, p->centrum), impulsus));
    p->angularis  = _addere(p->angularis, _vertere(p->versio,
        stereometria_ternaria_applicare(p->inversa, l)));
    redde VERUM;
}

b32
corpora_excitare (
       CorporaMundus* m,
    CorporaManubrium  corpus)
{
    s32 c = _corpus_invenire(m, corpus);

    si (c < ZEPHYRUM)
    {
        redde FALSUM;
    }
    m->corpora[c].quies = 0.0f;
    si ((m->corpora[c].vexilla & CORPUS_QUIESCENS) != ZEPHYRUM)
    {
        _notare_excitandum(m, (i32)c);
        _insulas_excitare(m);
    }
    redde VERUM;
}

b32
corpora_quiescit (
    constans CorporaMundus* m,
          CorporaManubrium  corpus)
{
    s32 c = _corpus_invenire(m, corpus);

    redde c >= ZEPHYRUM && (m->corpora[c].vexilla & CORPUS_QUIESCENS)
        != ZEPHYRUM;
}

CorporaMoles
corpora_moles (
    constans CorporaMundus* m,
          CorporaManubrium  corpus)
{
    CorporaMoles moles;
             s32 c = _corpus_invenire(m, corpus);

    memset(&moles, ZEPHYRUM, magnitudo(moles));
    si (c >= ZEPHYRUM)
    {
        moles.moles    = m->corpora[c].moles;
        moles.centrum  = m->corpora[c].centrum_intus;
        moles.inertia  = m->corpora[c].inertia;
    }
    redde moles;
}


/* ==================================================
 * PARIA
 * ================================================== */

interior b32
_par_minus (
    constans CorporaPar* a,
    constans CorporaPar* b)
{
    redde a->minor < b->minor || (a->minor == b->minor
        && a->maior < b->maior);
}

/* fusio ab imo; Redde: tabula in qua ordinata iacent */
interior CorporaPar*
_paria_ordinare (
    CorporaPar* a,
    CorporaPar* b,
           i32  numerus)
{
    i32 latitudo;

    per (latitudo = I; latitudo < numerus; latitudo *= II)
    {
        CorporaPar* t;
               i32  initium;

        per (initium = ZEPHYRUM; initium < numerus;
            initium += latitudo * II)
        {
            i32 i       = initium;
            i32 medium  = initium + latitudo < numerus
                ? initium + latitudo : numerus;
            i32 k       = medium;
            i32 finis   = medium + latitudo < numerus
                ? medium + latitudo : numerus;
            i32 n;

            per (n = initium; n < finis; n++)
            {
                b[n] = i < medium && (k >= finis
                    || !_par_minus(&a[k], &a[i])) ? a[i++] : a[k++];
            }
        }
        t = a;
        a = b;
        b = t;
    }
    redde a;
}

interior vacuum
_iunctionem_creare (
        CorporaMundus* m,
                  i32  locus,
           CorporaPar  par)
{
           CorporaIunctio* j = &m->iunctiones[locus];
     constans FormaStatus* a = &m->formae[par.minor];
     constans FormaStatus* b = &m->formae[par.maior];

    memset(j, ZEPHYRUM, magnitudo(*j));
    j->forma_a   = par.minor;
    j->forma_b   = par.maior;
    j->corpus_a  = a->corpus;
    j->corpus_b  = b->corpus;
    j->frictio      = (f32)sqrt((f64)(a->materia.frictio
        * b->materia.frictio));
    j->resultus     = a->materia.resultus > b->materia.resultus
        ? a->materia.resultus : b->materia.resultus;
    j->resistentia  = a->materia.volutatio > b->materia.volutatio
        ? a->materia.volutatio : b->materia.volutatio;
    m->nodi[locus].corpus_a   = a->corpus;
    m->nodi[locus].corpus_b   = b->corpus;
    m->nodi[locus].punctorum  = ZEPHYRUM;
}

/* primus locus ordinis in [@initium, @finis) cuius par non minus est
 * quam @par; passibus crescentibus ab initio, deinde bisectione */
interior i32
_locus_paris (
    constans CorporaMundus* m,
       constans CorporaPar* par,
                       i32  initium,
                       i32  finis)
{
    i32 passus  = I;
    i32 ultra   = initium;

    dum (ultra < finis)
    {
        CorporaPar vetus;

        vetus.minor = m->iunctiones[m->ordo[ultra]].forma_a;
        vetus.maior = m->iunctiones[m->ordo[ultra]].forma_b;
        si (!_par_minus(&vetus, par))
        {
            finis = ultra;
            frange;
        }
        initium  = ultra + I;
        ultra    = finis - initium > passus ? initium + passus : finis;
        passus   *= II;
    }
    dum (initium < finis)
    {
               i32 medium = initium + (finis - initium) / II;
        CorporaPar vetus;

        vetus.minor = m->iunctiones[m->ordo[medium]].forma_a;
        vetus.maior = m->iunctiones[m->ordo[medium]].forma_b;
        si (_par_minus(&vetus, par))
        {
            initium = medium + I;
        }
        alioquin
        {
            finis = medium;
        }
    }
    redde initium;
}

/* formae motae: paria vetera purgare, nova quaerere, inserere */
interior vacuum
_paria_renovare (
    CorporaMundus* m)
{
         Caput* caput  = m->caput;
    MundusOpus* o      = &m->opus;
    CorporaPar* nova;
           i32  numerus  = ZEPHYRUM;
           i32  addenda;
           i32  motae    = ZEPHYRUM;
           i32  i;
           i32  k;
           i32  n;

    per (i = ZEPHYRUM; i < caput->formarum_summa; i++)
    {
        motae += m->formae[i].mota;
    }
    si (motae == ZEPHYRUM)
    {
        redde;
    }
    _iunctiones_purgare(m, -I);
    per (i = ZEPHYRUM; i < caput->formarum_summa; i++)
    {
           FormaStatus* a = &m->formae[i];
                   i32  inventa;
                   b32  omissa = FALSUM;

        si (a->mota == ZEPHYRUM)
        {
            perge;
        }
        inventa = corpora_index_quaerere(m->index,
            corpora_index_capsa(m->index, a->folium), o->signa,
            caput->capacitas.formae);
        per (k = ZEPHYRUM; k < inventa; k++)
        {
            constans FormaStatus* b = &m->formae[o->signa[k]];

            /* a->mota inferiores iam II factae: vide infra */
            si (   (b->mota != ZEPHYRUM && o->signa[k] <= i)
                || b->corpus == a->corpus
                || (m->corpora[a->corpus].genus != (i32)CORPORA_MOBILE
                && m->corpora[b->corpus].genus != (i32)CORPORA_MOBILE)
                || corpora_tabula_seiungit(m->articuli, a->corpus,
                b->corpus))
            {
                perge;
            }
            si (numerus == caput->capacitas.tactus)
            {
                omissa = VERUM;
                caput->numeri.paria_omissa++;
                perge;
            }
            o->nova[numerus].minor = i < o->signa[k] ? i : o->signa[k];
            o->nova[numerus].maior = i < o->signa[k] ? o->signa[k] : i;
            numerus++;
        }
        a->mota = omissa ? III : II;
    }
    nova = _paria_ordinare(o->nova, o->nova_altera, numerus);
    /* iam nota abicere: ordines duo simul percurruntur */
    addenda  = ZEPHYRUM;
    k        = ZEPHYRUM;
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        k = _locus_paris(m, &nova[i], k, caput->iunctiones);
        si (   k < caput->iunctiones
            && m->iunctiones[m->ordo[k]].forma_a == nova[i].minor
            && m->iunctiones[m->ordo[k]].forma_b == nova[i].maior)
        {
            perge;
        }
        si (addenda == caput->iunctiones_liberae)
        {
            caput->numeri.paria_omissa++;
            m->formae[nova[i].minor].mota = III;
            perge;
        }
        nova[addenda++] = nova[i];
    }
    /* a fine ad initium, in eadem tabula */
    i                  = caput->iunctiones;
    k                  = addenda;
    caput->iunctiones  += addenda;
    n                  = caput->iunctiones;
    dum (k > ZEPHYRUM)
    {
        i32 locus = _locus_paris(m, &nova[k - I], ZEPHYRUM, i);

        /* nova iam non adsunt: quae post locum sunt omnia maiora */
        n -= i - locus;
        memmove(&m->ordo[n], &m->ordo[locus],
            (memoriae_index)(i - locus) * magnitudo(i32));
        i = locus;
        k--;
        m->ordo[--n] = m->liberae[--caput->iunctiones_liberae];
        _iunctionem_creare(m, m->ordo[n], nova[k]);
    }
    /* III: par omissum est, gradu proximo iterum quaeritur */
    per (i = ZEPHYRUM; i < caput->formarum_summa; i++)
    {
        m->formae[i].mota = m->formae[i].mota == III ? I : ZEPHYRUM;
    }
}


/* ==================================================
 * TACTUS
 * ================================================== */

nomen structura {
    constans CorporaMundus* mundus;
                       i32  initium;
                       i32  numerus;
} OpusTactuum;

interior vacuum
_tactus_computare (
    constans OpusTactuum* opus,
            TactusExitus* exitus)
{
    constans CorporaMundus* m = opus->mundus;
                       i32  i;

    per (i = ZEPHYRUM; i < opus->numerus; i++)
    {
        constans CorporaIunctio* j = &m->iunctiones[
            m->opus.activae[opus->initium + i]];
         constans FormaStatus* a = &m->formae[j->forma_a];
         constans FormaStatus* b = &m->formae[j->forma_b];
                 CorporaForma  forma_a;
                 CorporaForma  forma_b;
                 CorporaSitus  situs_a;
                 CorporaSitus  situs_b;

        exitus[i].memoria = j->memoria;
        /* capsae artae utraque margine auctae: seiunctae tactum
         * habere non possunt */
        si (!_capsae_tangunt(&a->capsa, &b->capsa))
        {
            memset(&exitus[i].tactus, ZEPHYRUM,
                magnitudo(exitus[i].tactus));
            perge;
        }
        forma_a = _forma(m, a);
        forma_b = _forma(m, b);
        situs_a = _situs_corporis(&m->corpora[j->corpus_a]);
        situs_a = _situs_formae(&situs_a, a);
        situs_b = _situs_corporis(&m->corpora[j->corpus_b]);
        situs_b = _situs_formae(&situs_b, b);
        corpora_tactus_quaerere(&forma_a, &situs_a, &forma_b, &situs_b,
            m->caput->mores.margo, &exitus[i].memoria,
            &exitus[i].tactus);
    }
}

/* opus operarii: exitus in piscina propria */
interior vacuum*
_tactus_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans OpusTactuum* opus = (constans OpusTactuum*)ingressus;
            TactusExitus* exitus;

    (vacuum)contextus;
    exitus = (TactusExitus*)piscina_allocare(piscina,
        (memoriae_index)opus->numerus * magnitudo(TactusExitus));
    si (exitus)
    {
        _tactus_computare(opus, exitus);
    }
    redde exitus;
}

/* quot partes: dominus unam ipse facit */
interior i32
_partes (
    Opifices* opifices,
         i32  labor,
         i32  minimum)
{
    OpificesNumeri n;
               i32 partes;

    si (!opifices)
    {
        redde I;
    }
    opifices_numeri(opifices, &n);
    partes = n.operarii + I;
    partes = partes > PARTES_MAXIMAE ? PARTES_MAXIMAE : partes;
    si (labor / minimum < partes)
    {
        partes = labor / minimum;
    }
    redde partes == ZEPHYRUM ? I : partes;
}

/* tactum novum in iunctionem: impulsus per vestigia manent */
interior vacuum
_iunctionem_renovare (
           CorporaIunctio* j,
    constans TactusExitus* e)
{
    CorporaTactusStatus vetera[CORPORA_TACTUS_PUNCTA_MAXIMA];
                    i32 numerus = j->punctorum;
                    i32 i;
                    i32 k;

    memcpy(vetera, j->puncta, magnitudo(vetera));
    memset(j->puncta, ZEPHYRUM, magnitudo(j->puncta));
    j->memoria    = e->memoria;
    j->normalis   = e->tactus.normalis;
    j->novus      = numerus == ZEPHYRUM ? I : ZEPHYRUM;
    j->punctorum  = e->tactus.punctorum;
    per (i = ZEPHYRUM; i < j->punctorum; i++)
    {
        CorporaTactusStatus* p = &j->puncta[i];

        p->vestigium    = e->tactus.puncta[i].vestigium;
        p->locus        = e->tactus.puncta[i].locus;
        p->profunditas  = e->tactus.puncta[i].profunditas;
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            si (vetera[k].vestigium == p->vestigium)
            {
                p->impulsus          = vetera[k].impulsus;
                p->impulsus_frictio  = vetera[k].impulsus_frictio;
                frange;
            }
        }
    }
    si (j->punctorum == ZEPHYRUM)
    {
        j->volutatio = _vector(0.0f, 0.0f, 0.0f);
    }
}

interior vacuum
_tactus_renovare (
    CorporaMundus* m,
         Opifices* opifices)
{
         MundusOpus* o       = &m->opus;
        OpusTactuum  opera[PARTES_MAXIMAE];
    OpificisTessera  tesserae[PARTES_MAXIMAE];
                i32  numerus  = ZEPHYRUM;
                i32  partes;
                i32  i;
                b32  excitandum = FALSUM;

    per (i = ZEPHYRUM; i < m->caput->corporum_summa; i++)
    {
        o->agunt[i] = _agit(&m->corpora[i]) ? I : ZEPHYRUM;
    }
    per (i = ZEPHYRUM; i < m->caput->iunctiones; i++)
    {
        constans Nodus* j = &m->nodi[m->ordo[i]];

        si ((o->agunt[j->corpus_a] | o->agunt[j->corpus_b])
            != ZEPHYRUM)
        {
            o->activae[numerus++] = m->ordo[i];
        }
    }
    partes = _partes(opifices, numerus, PARIA_OPERIS);
    per (i = ZEPHYRUM; i < partes; i++)
    {
        opera[i].mundus   = m;
        opera[i].initium  = numerus / partes * i
            + (i < numerus % partes ? i : numerus % partes);
        opera[i].numerus  = numerus / partes
            + (i < numerus % partes ? I : ZEPHYRUM);
        tesserae[i]       = ZEPHYRUM;
        si (i > ZEPHYRUM)
        {
            tesserae[i] = opifices_mittere(opifices, _tactus_opus,
                &opera[i], magnitudo(opera[i]),
                (memoriae_index)opera[i].numerus
                * magnitudo(TactusExitus) + CCLVI);
        }
    }
    _tactus_computare(&opera[ZEPHYRUM], o->exitus);
    per (i = I; i < partes; i++)
    {
         vacuum* exitus   = NIHIL;
        Piscina* piscina  = NIHIL;

        si (tesserae[i] != ZEPHYRUM)
        {
            opifices_exspectare(opifices, tesserae[i], ZEPHYRUM);
            opifices_metere(opifices, tesserae[i], &exitus, &piscina);
        }
        si (exitus)
        {
            memcpy(o->exitus + opera[i].initium, exitus,
                opera[i].numerus * magnitudo(TactusExitus));
        }
        alioquin
        {
            /* opus recusatum aut memoria defecit: hic fit */
            _tactus_computare(&opera[i], o->exitus + opera[i].initium);
        }
        si (piscina)
        {
            piscina_destruere(piscina);
        }
    }
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        CorporaIunctio* j = &m->iunctiones[o->activae[i]];

        si (   o->exitus[i].tactus.punctorum == ZEPHYRUM
            && j->punctorum                  == ZEPHYRUM)
        {
            j->memoria = o->exitus[i].memoria;
            perge;
        }
        _iunctionem_renovare(j, &o->exitus[i]);
        m->nodi[o->activae[i]].punctorum = j->punctorum;
        si (j->punctorum > ZEPHYRUM)
        {
            si (((m->corpora[j->corpus_a].vexilla
                | m->corpora[j->corpus_b].vexilla) & CORPUS_QUIESCENS)
                != ZEPHYRUM)
            {
                _notare_excitandum(m, j->corpus_a);
                _notare_excitandum(m, j->corpus_b);
                excitandum = VERUM;
            }
        }
    }
    si (excitandum)
    {
        _insulas_excitare(m);
    }
    /* tangentes cum corpore vigilante, post excitationem */
    per (i = ZEPHYRUM; i < m->caput->corporum_summa; i++)
    {
        o->agunt[i] = _vigilat(&m->corpora[i]) ? I : ZEPHYRUM;
    }
    numerus                     = ZEPHYRUM;
    m->caput->numeri.tangentia  = ZEPHYRUM;
    per (i = ZEPHYRUM; i < m->caput->iunctiones; i++)
    {
        constans Nodus* j = &m->nodi[m->ordo[i]];

        si (j->punctorum == ZEPHYRUM)
        {
            perge;
        }
        m->caput->numeri.tangentia++;
        si ((o->agunt[j->corpus_a] | o->agunt[j->corpus_b])
            != ZEPHYRUM)
        {
            o->tangentes[numerus++] = m->ordo[i];
        }
    }
    o->tangentium = numerus;
}


/* ==================================================
 * SOLUM
 * ================================================== */

CorporaSoliMores
corpora_solum_ordinarium (
    vacuum)
{
    CorporaSoliMores s;

    memset(&s, ZEPHYRUM, magnitudo(s));
    s.solum.recessus    = 0.05f;
    s.materia           = corpora_materia_ordinaria();
    s.frictio_parietis  = 0.1f;
    s.celeritas_maxima  = 10.0f;
    s.accretio_maxima   = 2.0f;
    redde s;
}

/* tactus veteres soli abeunt, omnia excitantur */
interior vacuum
_solum_mutatum (
    CorporaMundus* m)
{
    i32 i;

    per (i = ZEPHYRUM; i < m->caput->formarum_summa; i++)
    {
        si (m->formae[i].viva)
        {
            _solum_formae_dimittere(m, i);
        }
    }
    per (i = ZEPHYRUM; i < m->caput->corporum_summa; i++)
    {
        m->corpora[i].vexilla  &= ~CORPUS_QUIESCENS;
        m->corpora[i].quies    = 0.0f;
    }
}

b32
corpora_solum_ponere (
                CorporaMundus* m,
    constans CorporaSoliMores* s)
{
    si (!m || m->caput->solum_adest == SOLUM_CLIVUS)
    {
        redde FALSUM;
    }
    si (   s && (!_finitus(s->solum.altitudo)
        || !(s->solum.recessus >= 0.0f) || !(s->solum.recessus <= 1.0f)
        || !_finitus(s->solum.foramen.x) || !_finitus(
        s->solum.foramen.z) || !(s->solum.foramen.radius >= 0.0f)
        || !_finitus(s->solum.foramen.radius)
        || !(s->materia.frictio >= 0.0f)
        || !_finitus(s->materia.frictio)
        || !(s->materia.resultus >= 0.0f)
        || !(s->materia.resultus <= 1.0f)
        || !(s->materia.volutatio >= 0.0f)
        || !_finitus(s->materia.volutatio)
        || !(s->frictio_parietis >= 0.0f)
        || !_finitus(s->frictio_parietis)
        || !(s->celeritas_maxima >= 0.0f)
        || !_finitus(s->celeritas_maxima)
        || !(s->accretio_maxima >= 0.0f)
        || !_finitus(s->accretio_maxima)))
    {
        redde FALSUM;
    }
    memset(&m->caput->solum, ZEPHYRUM, magnitudo(m->caput->solum));
    m->caput->solum_adest = s ? SOLUM_PLANUM : ZEPHYRUM;
    si (s)
    {
        m->caput->solum                            = *s;
        m->caput->solum.solum.foramen.velocitas_x  = 0.0f;
        m->caput->solum.solum.foramen.velocitas_z  = 0.0f;
        m->caput->solum.solum.foramen.accretio     = 0.0f;
    }
    m->caput->petitum_x       = m->caput->solum.solum.foramen.x;
    m->caput->petitum_z       = m->caput->solum.solum.foramen.z;
    m->caput->petitum_radius  = m->caput->solum.solum.foramen.radius;
    _solum_mutatum(m);
    redde VERUM;
}

CorporaForaminisCausa
corpora_foramen_causa (
    constans CorporaMundus* m)
{
    redde !m || m->caput->solum_adest == ZEPHYRUM
        ? CORPORA_FORAMEN_SINE_SOLO
        : m->caput->solum_adest == SOLUM_CLIVUS
        ? CORPORA_FORAMEN_IN_CLIVO : CORPORA_FORAMEN_LICET;
}

b32
corpora_clivum_ponere (
                 CorporaMundus* m,
    constans CorporaCliviMores* s)
{
    i32 i;

    si (   !m || m->caput->solum_adest == SOLUM_PLANUM
        || (s && (!s->clivus || (s->materiae
        && (s->materiarum == ZEPHYRUM
        || s->materiarum > CORPORA_CLIVI_MATERIAE)))))
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; s && s->materiae && i < s->materiarum; i++)
    {
        constans CorporaMateria* k = &s->materiae[i];

        si (   !(k->frictio >= 0.0f) || !_finitus(k->frictio)
            || !(k->resultus >= 0.0f) || !(k->resultus <= 1.0f)
            || !(k->volutatio >= 0.0f) || !_finitus(k->volutatio))
        {
            redde FALSUM;
        }
    }
    m->clivus              = s ? s->clivus : NIHIL;
    m->caput->solum_adest  = s ? SOLUM_CLIVUS : ZEPHYRUM;
    m->materiarum          = I;
    m->materiae[ZEPHYRUM]  = corpora_materia_ordinaria();
    si (s && s->materiae)
    {
        m->materiarum = s->materiarum;
        memcpy(m->materiae, s->materiae, s->materiarum
            * magnitudo(CorporaMateria));
    }
    _solum_mutatum(m);
    redde VERUM;
}

i32
corpora_superficies (
    constans CorporaMundus* m,
        StereometriaVector  locus)
{
    redde m && m->caput->solum_adest == SOLUM_CLIVUS
        && _vector_finitus(locus)
        ? corpora_clivus_genus(m->clivus, locus.x, locus.z) : ZEPHYRUM;
}

b32
corpora_foramen_petere (
    CorporaMundus* m,
              f32  x,
              f32  z,
              f32  radius)
{
    si (   !m || m->caput->solum_adest != SOLUM_PLANUM || !_finitus(x)
        || !_finitus(z) || !(radius >= 0.0f) || !_finitus(radius))
    {
        redde FALSUM;
    }
    m->caput->petitum_x       = x;
    m->caput->petitum_z       = z;
    m->caput->petitum_radius  = radius;
    redde VERUM;
}

CorporaForamen
corpora_foramen (
    constans CorporaMundus* m)
{
    CorporaForamen f;

    si (m)
    {
        redde m->caput->solum.solum.foramen;
    }
    memset(&f, ZEPHYRUM, magnitudo(f));
    redde f;
}

/* velocitates foraminis hoc gradu; quae attingit excitantur.
 * Redde: VERUM si hoc gradu pervenit */
interior b32
_foramen_dirigere (
    CorporaMundus* m)
{
             Caput* caput     = m->caput;
    CorporaForamen* f         = &caput->solum.solum.foramen;
               f32  h         = caput->mores.tempus;
               f32  x         = caput->petitum_x - f->x;
               f32  z         = caput->petitum_z - f->z;
               f32  r         = caput->petitum_radius - f->radius;
               f32  d         = (f32)sqrt((f64)(x * x + z * z));
               f32  via       = caput->solum.celeritas_maxima * h;
               f32  auctus    = caput->solum.accretio_maxima * h;
               b32  pervenit  = VERUM;
      CorporaCapsa  capsa;
               i32  inventa;
               i32  i;

    f->velocitas_x  = 0.0f;
    f->velocitas_z  = 0.0f;
    f->accretio     = 0.0f;
    si (!(f->radius > 0.0f))
    {
        /* clausum nihil tangit: statim transfertur */
        f->x  = caput->petitum_x;
        f->z  = caput->petitum_z;
        x     = 0.0f;
        z     = 0.0f;
        d     = 0.0f;
    }
    si (!(d > 0.0f) && r == 0.0f)
    {
        redde VERUM;
    }
    si (d > via)
    {
        x         *= via / d;
        z         *= via / d;
        pervenit  = FALSUM;
    }
    si (r > auctus || r < -auctus)
    {
        r         = r > 0.0f ? auctus : -auctus;
        pervenit  = FALSUM;
    }
    f->velocitas_x  = x / h;
    f->velocitas_z  = z / h;
    f->accretio     = r / h;
    /* via gradus intra marginem auctam */
    via           = via + auctus + caput->mores.margo;
    capsa.imum    = _vector(f->x - f->radius - via, -FINITUM_MAXIMUM,
        f->z - f->radius - via);
    capsa.summum  = _vector(f->x + f->radius + via,
        caput->solum.solum.altitudo + caput->mores.margo,
        f->z + f->radius + via);
    inventa = corpora_index_quaerere(m->index, capsa, m->opus.signa,
        caput->capacitas.formae);
    per (i = ZEPHYRUM; i < inventa; i++)
    {
        constans FormaStatus* s = &m->formae[m->opus.signa[i]];

        si (corpora_solum_attingit(&caput->solum.solum, &s->capsa, via))
        {
            m->corpora[s->corpus].quies = 0.0f;
            _notare_excitandum(m, s->corpus);
        }
    }
    si (inventa > ZEPHYRUM)
    {
        _insulas_excitare(m);
    }
    redde pervenit;
}

interior vacuum
_foramen_promovere (
    CorporaMundus* m,
              b32  pervenit)
{
    CorporaForamen* f = &m->caput->solum.solum.foramen;
               f32  h = m->caput->mores.tempus;

    f->x       = pervenit ? m->caput->petitum_x
        : f->x + f->velocitas_x * h;
    f->z       = pervenit ? m->caput->petitum_z
        : f->z + f->velocitas_z * h;
    f->radius  = pervenit ? m->caput->petitum_radius
        : f->radius + f->accretio * h;
    f->radius  = f->radius > 0.0f ? f->radius : 0.0f;
}

/* tactus formae novi loco veterum; impulsus per vestigia manent */
interior vacuum
_solum_formae_renovare (
               CorporaMundus* m,
                         i32  forma,
  constans CorporaSoliTactus* t)
{
          CorporaTactusStatus  vetera[CORPORA_SOLI_PUNCTA_MAXIMA];
         constans FormaStatus* s          = &m->formae[forma];
      constans CorporaMateria* solum;
           StereometriaVector  volutatio  = _vector(0.0f, 0.0f, 0.0f);
                          i32  numerus    = ZEPHYRUM;
                          s32  locus;
                          s32  ultimus  = -I;
                          i32  i;
                          i32  k;
                          i32  n;

    per (locus = s->solum; locus >= ZEPHYRUM;
        locus = m->iunctiones[locus].sequens)
    {
        constans CorporaIunctio* j = &m->iunctiones[locus];

        volutatio = _addere(volutatio, j->volutatio);
        per (k = ZEPHYRUM; k < j->punctorum
            && numerus < CORPORA_SOLI_PUNCTA_MAXIMA; k++)
        {
            vetera[numerus++] = j->puncta[k];
        }
    }
    _solum_formae_dimittere(m, forma);
    per (i = ZEPHYRUM; i < t->punctorum; i += n)
    {
         constans CorporaSoliPunctum* p = &t->puncta[i];
                      CorporaIunctio* j;

        n      = i < t->planorum ? t->planorum - i : I;
        solum  = &m->caput->solum.materia;
        si (p->pars == CORPORA_SOLI_CLIVUS)
        {
            /* contigua eiusdem normalis et superficiei */
            dum (   i + n < t->punctorum && p[n].genus == p->genus
                 && p[n].normalis.x == p->normalis.x
                 && p[n].normalis.y == p->normalis.y
                 && p[n].normalis.z == p->normalis.z)
            {
                n++;
            }
            solum = &m->materiae[p->genus < m->materiarum ? p->genus
                : ZEPHYRUM];
        }
        n = n > CORPORA_TACTUS_PUNCTA_MAXIMA
            ? CORPORA_TACTUS_PUNCTA_MAXIMA : n;
        si (m->caput->iunctiones_liberae == ZEPHYRUM)
        {
            m->caput->numeri.paria_omissa++;
            redde;
        }
        locus  = (s32)m->liberae[--m->caput->iunctiones_liberae];
        j      = &m->iunctiones[locus];
        m->caput->iunctiones_soli++;
        memset(j, ZEPHYRUM, magnitudo(*j));
        j->forma_a    = forma;
        j->forma_b    = FORMA_SOLI;
        j->corpus_a   = s->corpus;
        j->corpus_b   = s->corpus;
        j->normalis   = p->normalis;
        j->celeritas  = p->celeritas;
        j->sequens    = -I;
        j->punctorum  = n;
        j->novus      = numerus == ZEPHYRUM ? I : ZEPHYRUM;
        j->frictio    = p->pars == CORPORA_SOLI_PARIES
            ? m->caput->solum.frictio_parietis
            : (f32)sqrt((f64)(s->materia.frictio * solum->frictio));
        j->resultus   = s->materia.resultus > solum->resultus
            ? s->materia.resultus : solum->resultus;
        j->resistentia = p->pars == CORPORA_SOLI_PARIES ? 0.0f
            : s->materia.volutatio > solum->volutatio
            ? s->materia.volutatio : solum->volutatio;
        si (i == ZEPHYRUM && j->resistentia > 0.0f)
        {
            j->volutatio = volutatio;
        }
        per (k = ZEPHYRUM; k < n; k++)
        {
            i32 v;

            j->puncta[k].vestigium    = p[k].vestigium;
            j->puncta[k].locus        = p[k].locus;
            j->puncta[k].profunditas  = p[k].profunditas;
            per (v = ZEPHYRUM; v < numerus; v++)
            {
                si (vetera[v].vestigium == p[k].vestigium)
                {
                    j->puncta[k].impulsus = vetera[v].impulsus;
                    j->puncta[k].impulsus_frictio =
                        vetera[v].impulsus_frictio;
                    frange;
                }
            }
        }
        m->nodi[locus].corpus_a   = s->corpus;
        m->nodi[locus].corpus_b   = s->corpus;
        m->nodi[locus].punctorum  = n;
        si (ultimus < ZEPHYRUM)
        {
            m->formae[forma].solum = locus;
        }
        alioquin
        {
            m->iunctiones[ultimus].sequens = locus;
        }
        ultimus                                  = locus;
        m->opus.tangentes[m->opus.tangentium++]  = (i32)locus;
    }
}

/* capsa per gradum unum mota */
interior CorporaCapsa
_capsa_viae (
    constans CorporaCapsa* capsa,
       StereometriaVector  velocitas,
                      f32  tempus,
                      f32  descensus)
{
    CorporaCapsa c = *capsa;
             f32 x = velocitas.x * tempus;
             f32 z = velocitas.z * tempus;

    c.imum.x    += x < 0.0f ? x : 0.0f;
    c.summum.x  += x > 0.0f ? x : 0.0f;
    c.imum.z    += z < 0.0f ? z : 0.0f;
    c.summum.z  += z > 0.0f ? z : 0.0f;
    c.imum.y    -= descensus;
    redde c;
}

/* vigilantium tactus cum solo, post tactus inter corpora */
interior vacuum
_solum_renovare (
    CorporaMundus* m)
{
    constans CorporaMores* mores     = &m->caput->mores;
                      f32  altitudo  = m->caput->solum.solum.altitudo;
                      b32  clivus    = m->caput->solum_adest
                          == SOLUM_CLIVUS;
                      i32 i;

    per (i = ZEPHYRUM; i < m->caput->corporum_summa; i++)
    {
         constans CorporaCorpus* c = &m->corpora[i];
               CorporaSoliMotus  motus;
                   CorporaSitus  situs;
                            f32  descensus;
                            s32  f;

        si (m->opus.agunt[i] == ZEPHYRUM)
        {
            perge;
        }
        descensus = (f32)sqrt((f64)_productum(c->angularis,
            c->angularis))
            * c->radius - c->velocitas.y;
        descensus = descensus > 0.0f ? descensus * mores->tempus
            : 0.0f;
        motus.centrum    = c->centrum;
        motus.velocitas  = c->velocitas;
        motus.angularis  = c->angularis;
        motus.tempus     = mores->tempus;
        situs            = _situs_corporis(c);
        per (f = c->forma_prima; f >= ZEPHYRUM;
            f = m->formae[f].sequens)
        {
            CorporaSoliTactus tactus;
                 CorporaForma forma;
                 CorporaSitus mundi;

            tactus.punctorum = ZEPHYRUM;
            si (clivus)
            {
                CorporaCapsa capsa = _capsa_viae(&m->formae[f].capsa,
                    c->velocitas, mores->tempus, descensus);

                si (corpora_clivus_attingit(m->clivus, &capsa))
                {
                    forma = _forma(m, &m->formae[f]);
                    mundi = _situs_formae(&situs, &m->formae[f]);
                    corpora_clivus_quaerere(m->clivus, &forma, &mundi,
                        &motus, mores->margo, &tactus);
                }
            }
            alioquin si (m->formae[f].capsa.imum.y - descensus
                         <= altitudo)
            {
                forma = _forma(m, &m->formae[f]);
                mundi = _situs_formae(&situs, &m->formae[f]);
                corpora_solum_quaerere(&m->caput->solum.solum, &forma,
                    &mundi, &motus, mores->margo, &tactus);
            }
            si (   tactus.punctorum > ZEPHYRUM
                || m->formae[f].solum >= ZEPHYRUM)
            {
                _solum_formae_renovare(m, (i32)f, &tactus);
            }
        }
    }
}


/* ==================================================
 * INSULAE
 * ================================================== */

interior i32
_radix (
    i32* parentes,
    i32  i)
{
    dum (parentes[i] != i)
    {
        parentes[i]  = parentes[parentes[i]];
        i            = parentes[i];
    }
    redde i;
}

interior b32
_articuli_adsunt (
    constans CorporaMundus* m)
{
    redde m->articuli && m->articuli->caput->vivi > ZEPHYRUM;
}

/* quod vigilat et cum dormiente coniunctum est, id excitat */
interior vacuum
_articulos_excitare (
    CorporaMundus* m)
{
    b32 excitandum = FALSUM;
    i32 i;
    i32 k;

    per (i = ZEPHYRUM; i < m->articuli->caput->summa; i++)
    {
        constans CorporaArticulus* a = &m->articuli->articuli[i];

        per (k = ZEPHYRUM; a->vivus && k < II; k++)
        {
            i32 p = a->corpora[k];
            i32 q = a->corpora[I - k];

            si (   p != CORPUS_MUNDI && q != CORPUS_MUNDI
                && _agit(&m->corpora[p])
                && (m->corpora[q].vexilla & CORPUS_QUIESCENS)
                != ZEPHYRUM)
            {
                _notare_excitandum(m, q);
                excitandum = VERUM;
            }
        }
    }
    si (excitandum)
    {
        _insulas_excitare(m);
    }
}

/* corpus vigilans articuli; CORPUS_MUNDI si nullum */
interior i32
_articuli_vigilans (
       constans CorporaMundus* m,
    constans CorporaArticulus* a)
{
    i32 k;

    per (k = ZEPHYRUM; a->vivus && k < II; k++)
    {
        si (   a->corpora[k]                != CORPUS_MUNDI
            && m->opus.agunt[a->corpora[k]] != ZEPHYRUM)
        {
            redde a->corpora[k];
        }
    }
    redde CORPUS_MUNDI;
}

/* corpora coniuncta in insulam eandem */
interior vacuum
_articulos_iungere (
    CorporaMundus* m)
{
    i32 i;

    per (i = ZEPHYRUM; i < m->articuli->caput->summa; i++)
    {
        constans CorporaArticulus* a = &m->articuli->articuli[i];
                              i32  p;
                              i32  q;

        si (   !a->vivus || a->corpora[ZEPHYRUM] == CORPUS_MUNDI
            || a->corpora[I]                       == CORPUS_MUNDI
            || m->opus.agunt[a->corpora[ZEPHYRUM]] == ZEPHYRUM
            || m->opus.agunt[a->corpora[I]]        == ZEPHYRUM)
        {
            perge;
        }
        p = _radix(m->opus.parentes, a->corpora[ZEPHYRUM]);
        q = _radix(m->opus.parentes, a->corpora[I]);
        m->opus.parentes[p < q ? q : p] = p < q ? p : q;
    }
}

/* articuli vigilantes ordine insularum, in quaque ordine suo */
interior vacuum
_articulos_ordinare (
    CorporaMundus* m,
              i32  insulae)
{
    MundusOpus* o = &m->opus;
           i32  corpus;
           i32  i;

    memset(o->initia_articulorum, ZEPHYRUM, (insulae + II)
        * magnitudo(i32));
    per (i = ZEPHYRUM; i < m->articuli->caput->summa; i++)
    {
        corpus = _articuli_vigilans(m, &m->articuli->articuli[i]);
        si (corpus != CORPUS_MUNDI)
        {
            o->initia_articulorum[o->insula[corpus] + II]++;
        }
    }
    per (i = II; i < insulae + II; i++)
    {
        o->initia_articulorum[i] += o->initia_articulorum[i - I];
    }
    per (i = ZEPHYRUM; i < m->articuli->caput->summa; i++)
    {
        corpus = _articuli_vigilans(m, &m->articuli->articuli[i]);
        si (corpus != CORPUS_MUNDI)
        {
            o->ordo_articulorum[
                o->initia_articulorum[o->insula[corpus] + I]++] = i;
        }
    }
}

/* labor insularum ante @ultra */
interior i32
_labor (
    constans CorporaMundus* m,
                       i32  ultra)
{
    constans MundusOpus* o = &m->opus;

    redde o->initia_corporum[ultra] + o->initia_iunctionum[ultra] * IV
        + (_articuli_adsunt(m) ? o->initia_articulorum[ultra] * VIII
        : ZEPHYRUM);
}

/* Redde: numerus insularum. Insulae ordine corporis minimi; in
 * quaque corpora et iunctiones ordine suo */
interior i32
_insulas_struere (
    CorporaMundus* m)
{
    MundusOpus* o        = &m->opus;
           i32  summa    = m->caput->corporum_summa;
           i32  insulae  = ZEPHYRUM;
           i32  i;

    per (i = ZEPHYRUM; i < summa; i++)
    {
        o->parentes[i] = i;
    }
    per (i = ZEPHYRUM; i < o->tangentium; i++)
    {
                 constans Nodus* j = &m->nodi[o->tangentes[i]];
                            i32  a;
                            i32  b;

        si (   o->agunt[j->corpus_a] == ZEPHYRUM
            || o->agunt[j->corpus_b] == ZEPHYRUM)
        {
            perge;
        }
        a = _radix(o->parentes, j->corpus_a);
        b = _radix(o->parentes, j->corpus_b);
        si (a < b)
        {
            o->parentes[b] = a;
        }
        alioquin
        {
            o->parentes[a] = b;
        }
    }
    si (_articuli_adsunt(m))
    {
        _articulos_iungere(m);
    }
    memset(o->initia_corporum, ZEPHYRUM, (summa + II)
        * magnitudo(i32));
    memset(o->initia_iunctionum, ZEPHYRUM, (summa + II)
        * magnitudo(i32));
    /* radix insulae est corpus eius minimum: primum occurrit */
    per (i = ZEPHYRUM; i < summa; i++)
    {
        si (o->agunt[i] == ZEPHYRUM)
        {
            perge;
        }
        si (o->parentes[i] == i)
        {
            o->insula[i] = insulae++;
        }
        alioquin
        {
            o->insula[i] = o->insula[_radix(o->parentes, i)];
        }
        o->initia_corporum[o->insula[i] + II]++;
    }
    per (i = ZEPHYRUM; i < o->tangentium; i++)
    {
                 constans Nodus* j =
                     &m->nodi[o->tangentes[i]];
                            b32 a = o->agunt[j->corpus_a] != ZEPHYRUM;

        o->initia_iunctionum[o->insula[a ? j->corpus_a : j->corpus_b]
            + II]++;
    }
    per (i = II; i < insulae + II; i++)
    {
        o->initia_corporum[i]    += o->initia_corporum[i - I];
        o->initia_iunctionum[i]  += o->initia_iunctionum[i - I];
    }
    /* initium insulae k nunc in k + I; scribendo in k + I progreditur
     * et sic initium insulae k + I fit */
    per (i = ZEPHYRUM; i < summa; i++)
    {
        si (o->agunt[i] != ZEPHYRUM)
        {
            o->sedes[i] = o->initia_corporum[o->insula[i] + I]++;
            o->ordo_corporum[o->sedes[i]] = i;
        }
    }
    per (i = ZEPHYRUM; i < o->tangentium; i++)
    {
                 constans Nodus* j =
                     &m->nodi[o->tangentes[i]];
                            b32 a = o->agunt[j->corpus_a] != ZEPHYRUM;

        o->ordo_iunctionum[o->initia_iunctionum[o->insula[a
            ? j->corpus_a : j->corpus_b] + I]++] = o->tangentes[i];
    }
    si (_articuli_adsunt(m))
    {
        _articulos_ordinare(m, insulae);
    }
    redde insulae;
}

interior CorporaPars
_partem_facere (
    constans CorporaMundus* m,
                       i32  prima,
                       i32  ultra)
{
    constans MundusOpus* o = &m->opus;
            CorporaPars  p;

    p.mores          = &m->caput->mores;
    p.corpora        = m->corpora;
    p.iunctiones     = m->iunctiones;
    p.initium        = o->initia_corporum[prima];
    p.corporum       = o->initia_corporum[ultra] - p.initium;
    p.ordo_corporum  = o->ordo_corporum + p.initium;
    p.ordo_iunctionum  = o->ordo_iunctionum
        + o->initia_iunctionum[prima];
    p.iunctionum       = o->initia_iunctionum[ultra]
        - o->initia_iunctionum[prima];
    p.sedes                = o->sedes;
    p.articuli             = NIHIL;
    p.ordo_articulorum     = NIHIL;
    p.articulorum          = ZEPHYRUM;
    p.memoria_articulorum  = o->solutor_articulorum;
    p.regimina             = NIHIL;
    p.exactorum            = ZEPHYRUM;
    p.prima                = prima;
    p.ultra                = ultra;
    p.initia_corporum      = o->initia_corporum;
    p.initia_iunctionum    = o->initia_iunctionum;
    p.initia_articulorum   = o->initia_articulorum;
    p.divisio              = I;
    p.memoria_exactorum    = o->solutor_exactorum;
    si (_articuli_adsunt(m))
    {
        p.articuli          = m->articuli->articuli;
        p.ordo_articulorum  = o->ordo_articulorum
            + o->initia_articulorum[prima];
        p.articulorum       = o->initia_articulorum[ultra]
            - o->initia_articulorum[prima];
        p.regimina          = *m->articuli->adhibita != ZEPHYRUM
            ? m->articuli->regimina : NIHIL;
        p.exactorum         = corpora_articuli_exacti(&p);
    }
    redde p;
}

interior vacuum*
_partis_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
             CorporaPars  pars = *(constans CorporaPars*)ingressus;
           CorporaExitus* exitus;
                  vacuum* memoria;

    (vacuum)contextus;
    exitus   = (CorporaExitus*)piscina_allocare(piscina,
        magnitudo(CorporaExitus));
    memoria  = piscina_allocare(piscina, corpora_solutor_magnitudo(
        pars.corporum, pars.iunctionum));
    si (pars.articulorum > ZEPHYRUM)
    {
        pars.memoria_articulorum = piscina_allocare(piscina,
            corpora_solutor_articulorum_magnitudo(pars.articulorum));
    }
    si (pars.exactorum > ZEPHYRUM)
    {
        pars.memoria_exactorum = piscina_allocare(piscina,
            corpora_solutor_exactorum_magnitudo(pars.exactorum));
    }
    si (   !exitus || !memoria || (pars.articulorum > ZEPHYRUM
        && !pars.memoria_articulorum) || (pars.exactorum > ZEPHYRUM
        && !pars.memoria_exactorum))
    {
        redde NIHIL;
    }
    *exitus = corpora_solutor_solvere(&pars, memoria);
    redde exitus;
}

interior vacuum
_exitum_referre (
             CorporaMundus* m,
      constans CorporaPars* pars,
    constans CorporaExitus* exitus)
{
    i32 i;
    i32 k;

    per (i = ZEPHYRUM; i < pars->corporum; i++)
    {
        /* situs prior in motus manet, ut celeria retineri possint */
          CorporaCorpus* c        = &m->corpora[pars->ordo_corporum[i]];
           CorporaMotus* q        = &exitus->motus[i];
     StereometriaVector  centrum  = c->centrum;
  StereometriaQuaternio  versio   = c->versio;

        c->centrum    = q->centrum;
        c->versio     = q->versio;
        c->velocitas  = q->velocitas;
        c->angularis  = q->angularis;
        q->centrum    = centrum;
        q->versio     = versio;
    }
    per (i = ZEPHYRUM; i < pars->iunctionum; i++)
    {
               CorporaIunctio* j = &m->iunctiones[
                   pars->ordo_iunctionum[i]];
        constans CorporaImpulsus* e = &exitus->impulsus[i];

        j->volutatio = e->volutatio;
        per (k = ZEPHYRUM; k < j->punctorum; k++)
        {
            j->puncta[k].impulsus          = e->impulsus[k];
            j->puncta[k].impulsus_frictio  = e->frictio[k];
        }
    }
}


/* ==================================================
 * CELERIA
 * ================================================== */

interior CorporaSitus
_situs_inter (
     constans CorporaCorpus* c,
      constans CorporaMotus* prior,
                        f32  t)
{
             CorporaSitus s;
    StereometriaQuaternio q = c->versio;
    StereometriaQuaternio p = prior->versio;
       StereometriaVector g = _secundum(prior->centrum,
           _subtrahere(c->centrum, prior->centrum), t);

    q.x        = p.x + (q.x - p.x) * t;
    q.y        = p.y + (q.y - p.y) * t;
    q.z        = p.z + (q.z - p.z) * t;
    q.w        = p.w + (q.w - p.w) * t;
    s.versio   = stereometria_quaternio_normalizare(q);
    s.positio  = _subtrahere(g, _vertere(s.versio, c->centrum_intus));
    redde s;
}

/* nucleus formae: sphaera parva in medio. Formae iam tangentis
 * extrema murum tenuem transire possunt (solutor ea reducit), nucleus
 * numquam. Tota forma hic non valet: capsula circa finem tangentem
 * versa ibi haereret */
interior CorporaForma
_nucleus (
    constans CorporaMundus* m,
      constans FormaStatus* s)
{
    CorporaForma f = _forma(m, s);

    si (s->convexum >= ZEPHYRUM)
    {
        redde corpora_forma_sphaera(f.convexum->medium, 0.5f
            * m->convexa[s->convexum].interior_radius);
    }
    redde corpora_forma_sphaera(_scalare(_addere(f.a, f.b), 0.5f),
        0.5f * f.radius);
}

/* pars gradus qua forma mota fixam nondum tangit; I si numquam;
 * -I si iam initio tangebat. Progressus conservativus: spatium per
 * axem separantem quantum corpus sine ictu ire possit probat.
 * @meta: spatium quod manere debet; 0: nucleus */
interior f32
_progressus (
      constans CorporaMundus* m,
      constans CorporaCorpus* c,
       constans CorporaMotus* prior,
        constans FormaStatus* mota,
       constans CorporaForma* forma_a,
        constans FormaStatus* fixa,
                         f32  rotatio,
                         f32  meta,
          StereometriaVector* normalis)
{
          CorporaForma forma_b  = _forma(m, fixa);
          CorporaSitus situs_b;
    StereometriaVector motus = _subtrahere(c->centrum, prior->centrum);
    StereometriaVector n;
                   f32 t     = 0.0f;
                   i32 i;

    situs_b = _situs_corporis(&m->corpora[fixa->corpus]);
    situs_b = _situs_formae(&situs_b, fixa);
    per (i = ZEPHYRUM; i < ITERATIONES_CELERIS; i++)
    {
        CorporaSitus situs_a = _situs_inter(c, prior, t);
                 f32 spatium;
                 f32 accessus;

        situs_a  = _situs_formae(&situs_a, mota);
        spatium  = corpora_tactus_separatio(forma_a, &situs_a,
            &forma_b, &situs_b, &n);
        si (i == ZEPHYRUM && meta == 0.0f)
        {
            /* nucleus: quamdiu non tangit, propius quam ad dimidium
             * spatium numquam accedit */
            si (spatium < -forma_a->radius)
            {
                redde -1.0f;
            }
            *normalis = n;
            si (!(spatium > 0.0f))
            {
                redde _productum(n, motus) + rotatio > 0.0f ? 0.0f
                    : 1.0f;
            }
            meta = spatium * 0.5f;
        }
        si (spatium < meta)
        {
            redde i == ZEPHYRUM ? -1.0f : t;
        }
        accessus = _productum(n, motus) + rotatio;
        si (!(accessus > 0.0f))
        {
            redde 1.0f;
        }
        t += (spatium - meta * 0.5f) / accessus;
        si (t >= 1.0f)
        {
            redde 1.0f;
        }
    }
    redde t;
}

interior vacuum
_celere_retinere (
              CorporaMundus* m,
                        i32  corpus,
      constans CorporaMotus* prior)
{
         CorporaCorpus* c      = &m->corpora[corpus];
    StereometriaVector  motus  = _subtrahere(c->centrum,
        prior->centrum);
    StereometriaQuaternio d;
                      f32 rotatio;
                      f32 via;
                      f32 minimum = 1.0f;
                      s32 f;
                      i32 i;

    /* quaterniones recta iunguntur, itaque rotatio in media via
     * celerrima est: chorda bis per distantiam ab origine. Solutor
     * plus quam dimidium circulum per gradum non sinit */
    d.x      = c->versio.x - prior->versio.x;
    d.y      = c->versio.y - prior->versio.y;
    d.z      = c->versio.z - prior->versio.z;
    d.w      = c->versio.w - prior->versio.w;
    rotatio  = d.x * d.x + d.y * d.y + d.z * d.z + d.w * d.w;
    rotatio  = rotatio > 3.0f ? 3.0f : rotatio;
    rotatio  = 2.02f * (f32)sqrt((f64)(rotatio
        / (1.0f - 0.25f * rotatio))) * c->radius;
    via      = (f32)sqrt((f64)_productum(motus, motus));
    si (via + rotatio <= PARS_CELERIS * c->crassitudo)
    {
        redde;
    }
    per (f = c->forma_prima; f >= ZEPHYRUM; f = m->formae[f].sequens)
    {
          CorporaForma forma    = _forma(m, &m->formae[f]);
          CorporaForma nucleus  = _nucleus(m, &m->formae[f]);
          CorporaSitus situs    = _situs_inter(c, prior, 0.0f);
          CorporaCapsa capsa;
                   i32 inventa;
    StereometriaVector medium;
                   f32 rotatio_nuclei;

        /* sphaera in se versa locum non mutat: distantia medii sola */
        medium = _subtrahere(corpora_situs_punctum(&m->formae[f].situs,
            nucleus.a), c->centrum_intus);
        rotatio_nuclei = rotatio * (f32)sqrt((f64)_productum(medium,
            medium)) / c->radius;
        /* capsa viae: initium, extensum motu, auctum rotatione */
        situs = _situs_formae(&situs, &m->formae[f]);
        capsa = corpora_forma_capsa(&forma, &situs, rotatio);
        si (motus.x < 0.0f) capsa.imum.x += motus.x;
        alioquin capsa.summum.x += motus.x;
        si (motus.y < 0.0f) capsa.imum.y += motus.y;
        alioquin capsa.summum.y += motus.y;
        si (motus.z < 0.0f) capsa.imum.z += motus.z;
        alioquin capsa.summum.z += motus.z;
        inventa = corpora_index_quaerere(m->index, capsa,
            m->opus.signa, m->caput->capacitas.formae);
        per (i = ZEPHYRUM; i < inventa; i++)
        {
            constans FormaStatus* b = &m->formae[m->opus.signa[i]];
                             f32  t;
                             b32  retenta;
              StereometriaVector  normalis;

            si (   m->corpora[b->corpus].genus != (i32)CORPORA_FIXUM
                || corpora_tabula_seiungit(m->articuli, corpus,
                b->corpus))
            {
                perge;
            }
            t = _progressus(m, c, prior, &m->formae[f], &forma, b,
                rotatio, m->caput->mores.laxitas, &normalis);
            retenta = FALSUM;
            si (t < 0.0f)
            {
                t = _progressus(m, c, prior, &m->formae[f], &nucleus,
                    b, rotatio_nuclei, 0.0f, &normalis);
                /* medium ipsum iam intus: solutori relinquitur */
                t        = t < 0.0f ? 1.0f : t;
                retenta  = t < 1.0f;
            }
            minimum = t < minimum ? t : minimum;
            /* ubi nucleus murum attingit, impetus in murum perit:
             * aliter corpus se versans numquam desineret */
            si (retenta)
            {
                f32 impetus = _productum(c->velocitas, normalis);

                si (impetus > 0.0f)
                {
                    c->velocitas = _secundum(c->velocitas, normalis,
                        -impetus);
                }
            }
        }
    }
    si (m->caput->solum_adest == SOLUM_CLIVUS)
    {
        StereometriaVector normalis;
                       f32 t;

        /* centrum superficiem numquam transit: inde solum ipsum
         * corpus sursum pellit */
        si (   corpora_clivus_iter(m->clivus, prior->centrum, motus,
                0.0f, &t, &normalis) && t > 0.0f && t < minimum)
        {
            f32 impetus = _productum(c->velocitas, normalis);

            minimum = t * 0.99f;
            si (impetus < 0.0f)
            {
                c->velocitas = _secundum(c->velocitas, normalis,
                    -impetus);
            }
        }
    }
    si (minimum < 1.0f)
    {
        CorporaSitus situs = _situs_inter(c, prior, minimum);

        c->centrum  = _secundum(prior->centrum, motus, minimum);
        c->versio   = situs.versio;
        m->caput->numeri.sistuntur++;
    }
}


/* ==================================================
 * GRADUS
 * ================================================== */

interior vacuum
_eventum_corporis (
       CorporaMundus* m,
    CorporaManubrium* tabula,
                 i32* numerus,
                 i32  corpus)
{
    si (*numerus == m->caput->capacitas.eventus)
    {
        m->caput->numeri.eventus_omissi++;
        redde;
    }
    tabula[(*numerus)++] = _manubrium(m, corpus);
}

/* post solutorem, corpus unum: retentio, arbor, casus */
interior vacuum
_corpus_finire (
             CorporaMundus* m,
                       i32  corpus)
{
    CorporaCorpus* c = &m->corpora[corpus];

    _folia_movere(m, corpus, _scalare(c->velocitas,
        m->caput->mores.tempus * GRADUS_PRAEVISI));
    si (   c->centrum.y < m->caput->mores.limes_cadendi
        && (c->vexilla & CORPUS_LAPSUM) == ZEPHYRUM)
    {
        c->vexilla |= CORPUS_LAPSUM;
        _eventum_corporis(m, m->lapsa, &m->caput->lapsa, corpus);
    }
}

/* impulsus in tabulam; quod finem excedit rumpitur */
interior vacuum
_articulos_finire (
             CorporaMundus* m,
      constans CorporaPars* pars,
    constans CorporaExitus* exitus)
{
    CorporaArticuli* t = m->articuli;
                i32  i;
                i32  k;

    per (i = ZEPHYRUM; i < pars->articulorum; i++)
    {
                                 i32 index =
                                     pars->ordo_articulorum[i];
                     CorporaArticulus* a = &t->articuli[index];
    constans CorporaArticulusImpulsus* e = &exitus->articuli[i];
                       CorporaRuptura* r;

        a->impulsus         = e->impulsus;
        a->momentum         = e->momentum;
        a->vis_gradus       = e->vis;
        a->momentum_gradus  = e->vis_momenti;
        si ((t->regimina[index].activum & REGIMEN_DATUM) != ZEPHYRUM)
        {
            i32 exactum = t->regimina[index].activum & REGIMEN_EXACTUM;

            t->regimina[index]          = exitus->regimina[i];
            t->regimina[index].activum  |= exactum;
        }
        t->caput->omissi += e->omissus;
        per (k = ZEPHYRUM; e->vigil != ZEPHYRUM && k < II; k++)
        {
            si (a->corpora[k] != CORPUS_MUNDI)
            {
                m->corpora[a->corpora[k]].quies = 0.0f;
            }
        }
        si (   !(a->vis_maxima > 0.0f && e->vis > a->vis_maxima)
            && !(a->momentum_maximum > 0.0f
            && e->vis_momenti > a->momentum_maximum))
        {
            perge;
        }
        /* tabula rupturarum tam longa est quam articulorum */
        r                       = &t->rupturae[t->caput->rupturae++];
        r->gradus               = m->caput->numeri.gradus;
        r->articulus.index      = index;
        r->articulus.generatio  = a->generatio;
        r->a                     = _manubrium_aut_mundus(m,
            a->corpora[ZEPHYRUM]);
        r->b         = _manubrium_aut_mundus(m, a->corpora[I]);
        r->locus     = _locus_articuli(m, a, I);
        r->vis       = e->vis;
        r->momentum  = e->vis_momenti;
        t->caput->rupti++;
        _articulum_dissolvere(m, index);
    }
}

interior vacuum
_partem_finire (
             CorporaMundus* m,
      constans CorporaPars* pars,
    constans CorporaExitus* exitus)
{
    i32 i;

    _exitum_referre(m, pars, exitus);
    per (i = ZEPHYRUM; i < pars->corporum; i++)
    {
        _celere_retinere(m, pars->ordo_corporum[i], &exitus->motus[i]);
        _corpus_finire(m, pars->ordo_corporum[i]);
    }
    per (i = ZEPHYRUM; i < pars->iunctionum; i++)
    {
         constans CorporaIunctio* j = &m->iunctiones[
             pars->ordo_iunctionum[i]];
        constans CorporaImpulsus* e = &exitus->impulsus[i];
                    CorporaIctus* t;
                             i32  k;

        si (   j->novus == ZEPHYRUM || !(e->summa > 0.0f)
            || e->velocitas < m->caput->mores.limen_ictus)
        {
            perge;
        }
        si (m->caput->ictus == m->caput->capacitas.eventus)
        {
            m->caput->numeri.eventus_omissi++;
            perge;
        }
        t     = &m->ictus[m->caput->ictus++];
        t->a  = _manubrium(m, j->corpus_a);
        si (j->forma_b == FORMA_SOLI)
        {
            t->a.index      = ZEPHYRUM;
            t->a.generatio  = ZEPHYRUM;
        }
        t->b          = _manubrium(m, j->corpus_b);
        t->normalis   = j->normalis;
        t->velocitas  = e->velocitas;
        t->impulsus   = e->summa;
        t->locus      = j->puncta[ZEPHYRUM].locus;
        per (k = I; k < j->punctorum; k++)
        {
            t->locus = _addere(t->locus, j->puncta[k].locus);
        }
        t->locus = _scalare(t->locus, 1.0f / (f32)j->punctorum);
    }
    _articulos_finire(m, pars, exitus);
}

interior vacuum
_insulas_solvere (
    CorporaMundus* m,
         Opifices* opifices,
              i32  insulae)
{
         MundusOpus* o = &m->opus;
        CorporaPars  partes[PARTES_MAXIMAE];
    OpificisTessera  tesserae[PARTES_MAXIMAE];
                i32  labor;
                i32  numerus;
                i32  prima  = ZEPHYRUM;
                i32  i;

    si (insulae == ZEPHYRUM)
    {
        redde;
    }
    labor    = _labor(m, insulae);
    numerus  = _partes(opifices, labor, CXXVIII);
    numerus  = numerus > insulae ? insulae : numerus;
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        /* insulae integrae donec portio impletur */
        i32 ultra = prima;

        dum (   ultra < insulae && (i + I == numerus
            || _labor(m, ultra) * numerus < labor * (i + I)))
        {
            ultra++;
        }
        partes[i]    = _partem_facere(m, prima, ultra);
        prima        = ultra;
        tesserae[i]  = ZEPHYRUM;
        si (i > ZEPHYRUM && partes[i].corporum > ZEPHYRUM)
        {
            tesserae[i] = opifices_mittere(opifices, _partis_opus,
                &partes[i], magnitudo(partes[i]),
                corpora_solutor_magnitudo(partes[i].corporum,
                partes[i].iunctionum)
                    + corpora_solutor_articulorum_magnitudo(
                partes[i].articulorum)
                    + corpora_solutor_exactorum_magnitudo(
                partes[i].exactorum) + MXXIV);
        }
    }
    /* status non mutatur donec omnes partes solutae sunt */
    {
        CorporaExitus exitus = corpora_solutor_solvere(
            &partes[ZEPHYRUM], o->solutor);
              Piscina* piscinae[PARTES_MAXIMAE];
        CorporaExitus* exitus_partium[PARTES_MAXIMAE];

        per (i = I; i < numerus; i++)
        {
            vacuum* p = NIHIL;

            piscinae[i] = NIHIL;
            si (tesserae[i] != ZEPHYRUM)
            {
                opifices_exspectare(opifices, tesserae[i], ZEPHYRUM);
                opifices_metere(opifices, tesserae[i], &p,
                    &piscinae[i]);
            }
            exitus_partium[i] = (CorporaExitus*)p;
        }
        _partem_finire(m, &partes[ZEPHYRUM], &exitus);
        per (i = I; i < numerus; i++)
        {
            si (exitus_partium[i])
            {
                _partem_finire(m, &partes[i], exitus_partium[i]);
            }
            alioquin si (partes[i].corporum > ZEPHYRUM)
            {
                /* insulae seiunctae: ordo solvendi nihil mutat */
                exitus = corpora_solutor_solvere(&partes[i],
                    o->solutor);
                _partem_finire(m, &partes[i], &exitus);
            }
            si (piscinae[i])
            {
                piscina_destruere(piscinae[i]);
            }
        }
    }
}

/* insula tota quiescit cum corpus maxime motum satis diu quievit */
interior vacuum
_quietem_curare (
    CorporaMundus* m,
              i32  insulae)
{
    constans CorporaMores* mores  = &m->caput->mores;
               MundusOpus* o      = &m->opus;
                      i32  k;
                      i32  i;

    per (k = ZEPHYRUM; k < insulae; k++)
    {
        f32 minimum  = FINITUM_MAXIMUM;
        i32 finis    = o->initia_corporum[k + I];

        per (i = o->initia_corporum[k]; i < finis; i++)
        {
            CorporaCorpus* c = &m->corpora[o->ordo_corporum[i]];
                      f32  v;

            v = (f32)sqrt((f64)_productum(c->velocitas, c->velocitas))
                + c->radius * (f32)sqrt((f64)_productum(c->angularis,
                c->angularis));
            c->quies = v < mores->quies_velocitas
                ? c->quies + mores->tempus : 0.0f;
            minimum = c->quies < minimum ? c->quies : minimum;
        }
        si (   !(minimum >= mores->quies_tempus)
            || !(mores->quies_velocitas > 0.0f))
        {
            perge;
        }
        per (i = o->initia_corporum[k]; i < finis; i++)
        {
            CorporaCorpus* c = &m->corpora[o->ordo_corporum[i]];

            c->vexilla    |= CORPUS_QUIESCENS;
            c->insula     = o->ordo_corporum[o->initia_corporum[k]];
            c->velocitas  = _vector(0.0f, 0.0f, 0.0f);
            c->angularis  = c->velocitas;
            _eventum_corporis(m, m->sopita, &m->caput->sopita,
                o->ordo_corporum[i]);
        }
    }
}

vacuum
corpora_gradi (
    CorporaMundus* m,
         Opifices* opifices)
{
    CorporaNumeri* numeri;
              i32  insulae;
              b32  pervenit = VERUM;
              i32  i;

    si (!m)
    {
        redde;
    }
    numeri            = &m->caput->numeri;
    m->caput->ictus   = ZEPHYRUM;
    m->caput->sopita  = ZEPHYRUM;
    m->caput->lapsa   = ZEPHYRUM;
    numeri->gradus++;
    si (m->caput->solum_adest == SOLUM_PLANUM)
    {
        pervenit = _foramen_dirigere(m);
    }
    si (m->articuli)
    {
        m->articuli->caput->rupturae  = ZEPHYRUM;
        m->articuli->caput->omissi    = ZEPHYRUM;
    }
    _paria_renovare(m);
    si (_articuli_adsunt(m))
    {
        _articulos_excitare(m);
    }
    _tactus_renovare(m, opifices);
    si (m->caput->solum_adest != ZEPHYRUM)
    {
        _solum_renovare(m);
    }
    insulae                = _insulas_struere(m);
    numeri->insulae        = insulae;
    numeri->insula_maxima  = ZEPHYRUM;
    numeri->vigilantia     = m->opus.initia_corporum[insulae];
    per (i = ZEPHYRUM; i < insulae; i++)
    {
        i32 n = m->opus.initia_corporum[i + I]
            - m->opus.initia_corporum[i];

        numeri->insula_maxima = n > numeri->insula_maxima ? n
            : numeri->insula_maxima;
    }
    _insulas_solvere(m, opifices, insulae);
    per (i = ZEPHYRUM; i < m->caput->corporum_summa; i++)
    {
        CorporaCorpus* c = &m->corpora[i];

        si (   (c->vexilla & CORPUS_VIVUM) == ZEPHYRUM
            || c->genus != (i32)CORPORA_DUCTUM || !_agit(c))
        {
            perge;
        }
        c->centrum = _secundum(c->centrum, c->velocitas,
            m->caput->mores.tempus);
        c->versio  = stereometria_quaternio_provehere(c->versio,
            c->angularis, m->caput->mores.tempus);
        _corpus_finire(m, i);
    }
    _quietem_curare(m, insulae);
    si (m->caput->solum_adest == SOLUM_PLANUM)
    {
        _foramen_promovere(m, pervenit);
    }
}


/* ==================================================
 * EVENTUS
 * ================================================== */

constans CorporaIctus*
corpora_ictus (
    constans CorporaMundus* m,
                       i32* numerus)
{
    si (numerus)
    {
        *numerus = m ? m->caput->ictus : ZEPHYRUM;
    }
    redde m ? m->ictus : NIHIL;
}

constans CorporaManubrium*
corpora_sopita (
    constans CorporaMundus* m,
                       i32* numerus)
{
    si (numerus)
    {
        *numerus = m ? m->caput->sopita : ZEPHYRUM;
    }
    redde m ? m->sopita : NIHIL;
}

constans CorporaManubrium*
corpora_lapsa (
    constans CorporaMundus* m,
                       i32* numerus)
{
    si (numerus)
    {
        *numerus = m ? m->caput->lapsa : ZEPHYRUM;
    }
    redde m ? m->lapsa : NIHIL;
}


/* ==================================================
 * ARTICULI (corpora_articuli.h)
 * ================================================== */

b32
corpora_articulos_parare (
    CorporaMundus* m,
          Piscina* piscina,
              i32  capacitas)
{
    CorporaArticuli* t;
                b32  bene = VERUM;

    si (!m || !piscina || m->articuli)
    {
        redde FALSUM;
    }
    t = corpora_tabula_creare(piscina, capacitas,
        m->caput->capacitas.corpora);
    si (!t)
    {
        redde FALSUM;
    }
    m->opus.ordo_articulorum = (i32*)_tabula(piscina, capacitas,
        magnitudo(i32), &bene);
    m->opus.initia_articulorum = (i32*)_tabula(piscina,
        m->caput->capacitas.corpora + II, magnitudo(i32), &bene);
    m->opus.solutor_articulorum = _tabula(piscina, I,
        corpora_solutor_articulorum_magnitudo(capacitas), &bene);
    m->articuli = bene ? t : NIHIL;
    redde bene;
}

CorporaArticulusMores
corpora_articulus_ordinarius (
    CorporaArticulusGenus genus)
{
    CorporaArticulusMores s;

    memset(&s, ZEPHYRUM, magnitudo(s));
    s.genus   = genus;
    s.axis.y  = 1.0f;
    redde s;
}

/* CORPUS_MUNDI si nullum; FALSUM si vetus */
interior b32
_latus_invenire (
    constans CorporaMundus* m,
          CorporaManubrium  h,
                       i32* corpus)
{
    s32 c;

    *corpus = CORPUS_MUNDI;
    si (h.index == ZEPHYRUM && h.generatio == ZEPHYRUM)
    {
        redde VERUM;
    }
    c = _corpus_invenire(m, h);
    si (c >= ZEPHYRUM)
    {
        *corpus = (i32)c;
    }
    redde c >= ZEPHYRUM;
}

/* rotatio quae z in @axem fert */
interior StereometriaQuaternio
_basis_axis (
    StereometriaVector axis)
{
    StereometriaQuaternio q;

    q.x = -axis.y;
    q.y = axis.x;
    q.z = 0.0f;
    q.w = 1.0f + axis.z;
    si (q.w < 1.0e-4f)
    {
        q.x = 1.0f;
        q.y = 0.0f;
        q.w = 0.0f;
    }
    redde stereometria_quaternio_normalizare(q);
}

CorporaArticulusManubrium
corpora_articulum_addere (
                     CorporaMundus* m,
    constans CorporaArticulusMores* s)
{
    CorporaArticulusManubrium h;
             CorporaArticulus a;
           StereometriaVector loci[II];
           StereometriaVector axis;
        StereometriaQuaternio basis;
                          f32 longitudo;
                          b32 cum_axe;
                          s32 index;
                          i32 k;

    memset(&h, ZEPHYRUM, magnitudo(h));
    memset(&a, ZEPHYRUM, magnitudo(a));
    si (   !m || !s || !m->articuli
        || (i32)s->genus       >= CORPORA_ARTICULI_GENERA
        || !_latus_invenire(m, s->a, &a.corpora[ZEPHYRUM])
        || !_latus_invenire(m, s->b, &a.corpora[I])
        || a.corpora[ZEPHYRUM] == a.corpora[I]
        || !((a.corpora[ZEPHYRUM] != CORPUS_MUNDI
        && m->corpora[a.corpora[ZEPHYRUM]].genus == (i32)CORPORA_MOBILE)
        || (a.corpora[I] != CORPUS_MUNDI
        && m->corpora[a.corpora[I]].genus == (i32)CORPORA_MOBILE))
        || !_vector_finitus(s->locus) || !(s->vis_maxima >= 0.0f)
        || !_finitus(s->vis_maxima) || !(s->momentum_maximum >= 0.0f)
        || !_finitus(s->momentum_maximum))
    {
        redde h;
    }
    /* sulcus in immoto est: brachium brevius, idem motus */
    si (   s->genus == CORPORA_ARTICULUS_SULCUS
        && (a.corpora[I] == CORPUS_MUNDI
        || m->corpora[a.corpora[I]].genus != (i32)CORPORA_MOBILE))
    {
        k                    = a.corpora[I];
        a.corpora[I]         = a.corpora[ZEPHYRUM];
        a.corpora[ZEPHYRUM]  = k;
    }
    loci[ZEPHYRUM]  = s->locus;
    loci[I]         = s->locus;
    si (s->genus == CORPORA_ARTICULUS_INTERVALLUM)
    {
        StereometriaVector d = _subtrahere(s->locus_b, s->locus);

        si (   !_vector_finitus(s->locus_b) || !(s->longitudo >= 0.0f)
            || !_finitus(s->longitudo))
        {
            redde h;
        }
        loci[I]      = s->locus_b;
        a.longitudo  = s->longitudo > 0.0f ? s->longitudo
            : (f32)sqrt((f64)_productum(d, d));
        si (a.longitudo < INTERVALLUM_MINIMUM)
        {
            redde h;
        }
    }
    cum_axe = s->genus == CORPORA_ARTICULUS_CARDO
        || s->genus == CORPORA_ARTICULUS_SULCUS
        || (s->genus == CORPORA_ARTICULUS_GLOBUS && s->cum_axe);
    axis = cum_axe ? s->axis : _vector(0.0f, 0.0f, 1.0f);
    si (!_vector_finitus(axis))
    {
        redde h;
    }
    longitudo = (f32)sqrt((f64)_productum(axis, axis));
    si (!(longitudo > 1.0e-6f) || !_finitus(longitudo))
    {
        redde h;
    }
    basis = _basis_axis(_scalare(axis, 1.0f / longitudo));
    per (k = ZEPHYRUM; k < II; k++)
    {
           CorporaSitus situs;
  StereometriaQuaternio retro;

        a.ancorae[k]  = loci[k];
        a.bases[k]    = basis;
        si (a.corpora[k] == CORPUS_MUNDI)
        {
            perge;
        }
        situs = _situs_corporis(&m->corpora[a.corpora[k]]);
        retro = stereometria_quaternio_coniugare(situs.versio);
        a.ancorae[k]  = _vertere(retro, _subtrahere(loci[k],
            situs.positio));
        a.bases[k]    = stereometria_quaternio_normalizare(
            stereometria_quaternio_multiplicare(retro, basis));
    }
    a.genus             = (i32)s->genus;
    a.collidunt         = s->collidunt ? I : ZEPHYRUM;
    a.vis_maxima        = s->vis_maxima;
    a.momentum_maximum  = s->momentum_maximum;
    index               = corpora_tabula_inserere(m->articuli, &a);
    si (index < ZEPHYRUM)
    {
        redde h;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        si (a.corpora[k] == CORPUS_MUNDI)
        {
            perge;
        }
        m->corpora[a.corpora[k]].quies = 0.0f;
        _notare_excitandum(m, a.corpora[k]);
        si (!a.collidunt)
        {
            _formas_notare(m, a.corpora[k]);
        }
    }
    _insulas_excitare(m);
    h.index      = (i32)index;
    h.generatio  = m->articuli->articuli[index].generatio;
    redde h;
}

b32
corpora_articulum_tollere (
                CorporaMundus* m,
    CorporaArticulusManubrium  articulus)
{
    s32 index = m ? corpora_tabula_invenire(m->articuli, articulus)
        : -I;
    i32 k;

    si (index < ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        i32 corpus = m->articuli->articuli[index].corpora[k];

        si (corpus != CORPUS_MUNDI)
        {
            _notare_excitandum(m, corpus);
        }
    }
    _insulas_excitare(m);
    _articulum_dissolvere(m, (i32)index);
    redde VERUM;
}

/* basis lateris in mundo */
interior StereometriaQuaternio
_basis_lateris (
       constans CorporaMundus* m,
    constans CorporaArticulus* a,
                          i32  latus)
{
    redde a->corpora[latus] == CORPUS_MUNDI ? a->bases[latus]
        : stereometria_quaternio_multiplicare(
        m->corpora[a->corpora[latus]].versio, a->bases[latus]);
}

/* velocitas loci in corpore; mundi nulla */
interior StereometriaVector
_velocitas_lateris (
       constans CorporaMundus* m,
    constans CorporaArticulus* a,
                          i32  latus,
           StereometriaVector  locus,
           StereometriaVector* angularis)
{
    constans CorporaCorpus* c;

    *angularis = _vector(0.0f, 0.0f, 0.0f);
    si (a->corpora[latus] == CORPUS_MUNDI)
    {
        redde *angularis;
    }
    c           = &m->corpora[a->corpora[latus]];
    *angularis  = c->angularis;
    redde _addere(c->velocitas, _crux(c->angularis, _subtrahere(locus,
        c->centrum)));
}

/* status cursus, coni, velocitatis; loci et axis iam positi sunt */
interior vacuum
_cursum_legere (
     constans CorporaMundus* m,
                        i32  index,
     CorporaArticulusStatus* status)
{
    constans CorporaArticulus* a = &m->articuli->articuli[index];
      constans CorporaRegimen* r = &m->articuli->regimina[index];
           StereometriaVector  d = _subtrahere(status->locus_b,
               status->locus_a);
           StereometriaVector angulares[II];
           StereometriaVector directio = status->axis;
           StereometriaVector v;
                          f32 angulus;
                          f32 longitudo;

    status->cursus     = 0.0f;
    status->velocitas  = 0.0f;
    status->conus      = 0.0f;
    /* in sulco locus b etiam in a sumitur, ut b ad a iaceat */
    v = _velocitas_lateris(m, a, I, status->locus_b, &angulares[I]);
    v = _subtrahere(v, _velocitas_lateris(m, a, ZEPHYRUM,
        a->genus == (i32)CORPORA_ARTICULUS_SULCUS ? status->locus_b
        : status->locus_a, &angulares[ZEPHYRUM]));
    si (   a->genus == (i32)CORPORA_ARTICULUS_CARDO
        || a->genus == (i32)CORPORA_ARTICULUS_GLOBUS)
    {
        angulus = corpora_articuli_torsio(_basis_lateris(m, a,
            ZEPHYRUM), _basis_lateris(m, a, I), &status->conus);
        status->cursus = (f32)((f64)angulus + 6.28318530717958648
            * (f64)((r->activum & REGIMEN_DATUM) != ZEPHYRUM
            ? corpora_articuli_gyri(r->angulus,
            angulus, r->gyri) : ZEPHYRUM));
        si (a->genus == (i32)CORPORA_ARTICULUS_CARDO)
        {
            status->conus = 0.0f;
        }
        alioquin
        {
            directio   = _addere(directio, _vertere(_basis_lateris(m, a,
                I), _vector(0.0f, 0.0f, 1.0f)));
            longitudo  = _productum(directio, status->axis);
            directio   = _scalare(directio, longitudo > 0.01f
                ? 1.0f / longitudo : 0.0f);
        }
        status->velocitas = _productum(directio, _subtrahere(
            angulares[I], angulares[ZEPHYRUM]));
    }
    alioquin si (a->genus == (i32)CORPORA_ARTICULUS_SULCUS)
    {
        status->cursus     = _productum(d, directio);
        status->velocitas  = _productum(v, directio);
    }
    alioquin si (a->genus == (i32)CORPORA_ARTICULUS_INTERVALLUM)
    {
        longitudo       = (f32)sqrt((f64)_productum(d, d));
        status->cursus  = longitudo;
        status->velocitas  = longitudo > 0.0f ? _productum(v, d)
            / longitudo : 0.0f;
    }
}

b32
corpora_articulum_legere (
       constans CorporaMundus* m,
    CorporaArticulusManubrium  articulus,
       CorporaArticulusStatus* status)
{
                          s32 index = m ? corpora_tabula_invenire(
                              m->articuli, articulus) : -I;
    constans CorporaArticulus* a;

    si (index < ZEPHYRUM || !status)
    {
        redde FALSUM;
    }
    a                = &m->articuli->articuli[index];
    status->genus    = (CorporaArticulusGenus)a->genus;
    status->a        = _manubrium_aut_mundus(m, a->corpora[ZEPHYRUM]);
    status->b        = _manubrium_aut_mundus(m, a->corpora[I]);
    status->locus_a  = _locus_articuli(m, a, ZEPHYRUM);
    status->locus_b  = _locus_articuli(m, a, I);
    status->axis     = _vertere(_basis_lateris(m, a, ZEPHYRUM),
        _vector(0.0f, 0.0f, 1.0f));
    status->vis             = a->vis_gradus;
    status->momentum        = a->momentum_gradus;
    status->vis_impulsoris  = m->articuli->regimina[index].vis_gradus;
    _cursum_legere(m, (i32)index, status);
    redde VERUM;
}

interior b32
_regimen_licet (
                                  i32  genus,
     constans CorporaArticulusRegimen* s)
{
    b32 vertitur = genus == (i32)CORPORA_ARTICULUS_CARDO
        || genus == (i32)CORPORA_ARTICULUS_SULCUS;
    f32 maximus  = CORPORA_REGIMEN_CURSUS_MAXIMUS;

    /* non numerus in comparatione quavis cadit */
    redde s->imum >= -maximus && s->summum <= maximus
        && s->imum <= s->summum
        && s->petitum >= -maximus && s->petitum <= maximus
        && (s->frequentia == 0.0f
        || (s->frequentia >= CORPORA_REGIMEN_FREQUENTIA_MINIMA
        && s->frequentia <= CORPORA_REGIMEN_FREQUENTIA_MAXIMA))
        && s->tarditas >= 0.0f
        && s->tarditas <= CORPORA_REGIMEN_TARDITAS_MAXIMA
        && s->vis_impulsoris >= 0.0f
        && s->vis_impulsoris <= CORPORA_REGIMEN_VIS_MAXIMA
        && s->velocitas >= -maximus && s->velocitas <= maximus
        && (s->conus == 0.0f || (genus == (i32)CORPORA_ARTICULUS_GLOBUS
        && s->conus >= CORPORA_REGIMEN_CONUS_MINIMUS
        && s->conus <= 3.1415927f))
        && (!s->cum_finibus || genus != (i32)CORPORA_ARTICULUS_FERRUMEN)
        && (s->frequentia == 0.0f || vertitur
        || genus == (i32)CORPORA_ARTICULUS_INTERVALLUM)
        && (s->vis_impulsoris == 0.0f || vertitur
        || (genus == (i32)CORPORA_ARTICULUS_GLOBUS
        && s->velocitas == 0.0f))
        && (genus != (i32)CORPORA_ARTICULUS_INTERVALLUM
        || (s->petitum >= 0.0f && (!s->cum_finibus
        || (s->imum >= 0.0f && s->summum >= INTERVALLUM_MINIMUM))));
}

/* corpora articuli mutati vigilant */
interior vacuum
_articulum_excitare (
                CorporaMundus* m,
    constans CorporaArticulus* a)
{
    i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        si (a->corpora[k] != CORPUS_MUNDI)
        {
            m->corpora[a->corpora[k]].quies = 0.0f;
            _notare_excitandum(m, a->corpora[k]);
        }
    }
    _insulas_excitare(m);
}

b32
corpora_articulum_regere (
                       CorporaMundus* m,
           CorporaArticulusManubrium  articulus,
    constans CorporaArticulusRegimen* s)
{
                 CorporaRegimen* r;
      constans CorporaArticulus* a;
        CorporaArticulusRegimen  novum;
                            s32  index = m ? corpora_tabula_invenire(
                                m->articuli, articulus) : -I;

    si (index < ZEPHYRUM || !s)
    {
        redde FALSUM;
    }
    a                  = &m->articuli->articuli[index];
    r                  = &m->articuli->regimina[index];
    novum              = *s;
    novum.cum_finibus  = s->cum_finibus ? VERUM : FALSUM;
    si (!_regimen_licet(a->genus, &novum))
    {
        redde FALSUM;
    }
    si (memcmp(&novum, &r->mores, magnitudo(novum)) == ZEPHYRUM)
    {
        redde VERUM;
    }
    si (   !novum.cum_finibus && novum.conus == 0.0f
        && novum.frequentia == 0.0f && novum.vis_impulsoris == 0.0f)
    {
        i32 exactum = r->activum & REGIMEN_EXACTUM;

        memset(r, ZEPHYRUM, magnitudo(*r));
        r->activum = exactum;
    }
    alioquin
    {
        /* angulus nullus cuivis minus quam semigyrum abest */
        r->activum |= REGIMEN_DATUM;
        r->mores = novum;
        r->imus = novum.cum_finibus ? r->imus : 0.0f;
        r->summus = novum.cum_finibus ? r->summus : 0.0f;
        r->conus = novum.conus > 0.0f ? r->conus : 0.0f;
        r->elastrum = novum.frequentia > 0.0f ? r->elastrum : 0.0f;
        r->impulsor = novum.vis_impulsoris > 0.0f ? r->impulsor : 0.0f;
        *m->articuli->adhibita = I;
    }
    _articulum_excitare(m, a);
    redde VERUM;
}

b32
corpora_articulos_exactos_parare (
    CorporaMundus* m,
          Piscina* piscina,
              i32  capacitas)
{
    b32 bene = VERUM;

    si (   !m || !piscina || !m->articuli || m->opus.solutor_exactorum
        || capacitas == ZEPHYRUM
        || capacitas > m->articuli->caput->capacitas)
    {
        redde FALSUM;
    }
    m->opus.solutor_exactorum = _tabula(piscina, I,
        corpora_solutor_exactorum_magnitudo(capacitas), &bene);
    m->opus.capacitas_exactorum = bene ? capacitas : ZEPHYRUM;
    redde bene;
}

b32
corpora_articulum_exacte_solvere (
                CorporaMundus* m,
    CorporaArticulusManubrium  articulus,
                          b32  exacte)
{
     CorporaRegimen* r;
                s32  index = m ? corpora_tabula_invenire(m->articuli,
                    articulus) : -I;

    si (index < ZEPHYRUM)
    {
        redde FALSUM;
    }
    r = &m->articuli->regimina[index];
    si (((r->activum & REGIMEN_EXACTUM) != ZEPHYRUM) == (exacte
        != ZEPHYRUM))
    {
        redde VERUM;
    }
    si (   exacte && corpora_tabula_exacti(m->articuli->regimina,
        m->articuli->caput->summa) >= m->opus.capacitas_exactorum)
    {
        redde FALSUM;
    }
    r->activum              ^= REGIMEN_EXACTUM;
    *m->articuli->adhibita  = I;
    _articulum_excitare(m, &m->articuli->articuli[index]);
    redde VERUM;
}

b32
corpora_articuli_regimen (
       constans CorporaMundus* m,
    CorporaArticulusManubrium  articulus,
      CorporaArticulusRegimen* regimen)
{
    s32 index = m ? corpora_tabula_invenire(m->articuli, articulus)
        : -I;

    si (index < ZEPHYRUM || !regimen)
    {
        redde FALSUM;
    }
    *regimen = m->articuli->regimina[index].mores;
    redde VERUM;
}

constans CorporaRuptura*
corpora_rupturae (
    constans CorporaMundus* m,
                       i32* numerus)
{
    b32 adsunt = m && m->articuli;

    si (numerus)
    {
        *numerus = adsunt ? m->articuli->caput->rupturae : ZEPHYRUM;
    }
    redde adsunt ? m->articuli->rupturae : NIHIL;
}

vacuum
corpora_articulorum_numeri (
        constans CorporaMundus* m,
      CorporaArticulorumNumeri* numeri)
{
    si (!numeri)
    {
        redde;
    }
    memset(numeri, ZEPHYRUM, magnitudo(*numeri));
    si (m && m->articuli)
    {
        numeri->capacitas            = m->articuli->caput->capacitas;
        numeri->articuli             = m->articuli->caput->vivi;
        numeri->recusati             = m->articuli->caput->recusati;
        numeri->rupti                = m->articuli->caput->rupti;
        numeri->capacitas_exactorum  = m->opus.capacitas_exactorum;
        numeri->exacti     = corpora_tabula_exacti(
            m->articuli->regimina, m->articuli->caput->summa);
        numeri->omissi     = m->articuli->caput->omissi;
    }
}


/* ==================================================
 * SERVARE
 * ================================================== */

/* caput octetorum servatorum: digestum, reservatum */
#define OCTETI_CAPITIS       XVI

memoriae_index
corpora_status_magnitudo (
    constans CorporaMundus* m)
{
    redde m ? OCTETI_CAPITIS + m->octeti + m->octeti_indicis
        + (m->articuli ? m->articuli->octeti
        + m->articuli->octeti_regiminum : ZEPHYRUM) : ZEPHYRUM;
}

interior i32
_digerere_statum (
    constans CorporaMundus* m,
                       b32  cum_articulis,
                       b32  cum_regimine)
{
    i32 digestum = _digerere(_digerere(DIGESTUM_INITIUM, m->caput,
        m->octeti), m->index, m->octeti_indicis);

    si (cum_articulis)
    {
        digestum = _digerere(digestum, m->articuli->caput,
            m->articuli->octeti);
    }
    redde cum_regimine ? _digerere(digestum, m->articuli->adhibita,
        m->articuli->octeti_regiminum) : digestum;
}

i32
corpora_digestum (
    constans CorporaMundus* m)
{
    /* tabula numquam adhibita nihil addit: digestum ut sine ea */
    redde m ? _digerere_statum(m, m->articuli
        && m->articuli->caput->summa > ZEPHYRUM, m->articuli
        && *m->articuli->adhibita != ZEPHYRUM) : ZEPHYRUM;
}

/* @corpora: octeti tabulae, qui ordinati non esse possunt. Redde:
 * versio cum summa clivi */
interior i32
_versio_clivi (
             constans CorporaMundus* m,
      constans insignatus character* corpora,
                                i32  numerus)
{
    i32 summa  = corpora_clivus_summa(m->clivus);
    i32 i;
    i32 k;

    per (i = ZEPHYRUM; i < numerus; i++)
    {
        CorporaCorpus c;

        memcpy(&c, corpora + i * magnitudo(c), magnitudo(c));
        si ((c.vexilla & CORPUS_VIVUM) != ZEPHYRUM)
        {
            summa = corpora_clivus_summam_augere(m->clivus, summa,
                c.centrum.x, c.centrum.z);
        }
    }
    per (i = ZEPHYRUM; i < m->materiarum; i++)
    {
        i32 verba[magnitudo(CorporaMateria) / magnitudo(i32)];

        memcpy(verba, &m->materiae[i], magnitudo(verba));
        per (k = ZEPHYRUM; k < magnitudo(verba) / magnitudo(i32); k++)
        {
            summa = (summa ^ verba[k]) * DIGESTUM_FACTOR;
        }
    }
    redde ((summa ^ (summa >> XXIV)) << VIII) | VERSIO_CUM_CLIVO;
}

b32
corpora_servare (
    constans CorporaMundus* m,
                    vacuum* status,
            memoriae_index  octeti)
{
    character* p = (character*)status;
          i32  caput[IV];

    si (!m || !status || octeti < corpora_status_magnitudo(m))
    {
        redde FALSUM;
    }
    caput[ZEPHYRUM]  = SIGNUM_STATUS;
    caput[I]         = m->caput->solum_adest == SOLUM_CLIVUS
        ? _versio_clivi(m, (constans insignatus character*)m->corpora,
        m->caput->corporum_summa) : VERSIO_STATUS;
    caput[II]        = (i32)(m->octeti + m->octeti_indicis);
    caput[III]       = _digerere_statum(m, m->articuli != NIHIL,
        m->articuli != NIHIL);
    memcpy(p, caput, OCTETI_CAPITIS);
    memcpy(p + OCTETI_CAPITIS, m->caput, m->octeti);
    memcpy(p + OCTETI_CAPITIS + m->octeti, m->index, m->octeti_indicis);
    si (m->articuli)
    {
        memcpy(p + OCTETI_CAPITIS + m->octeti + m->octeti_indicis,
            m->articuli->caput, m->articuli->octeti);
        memcpy(p + OCTETI_CAPITIS + m->octeti + m->octeti_indicis
            + m->articuli->octeti, m->articuli->adhibita,
            m->articuli->octeti_regiminum);
    }
    redde VERUM;
}

/* quot articuli status servati exacte solvantur; @p: tabula articulorum */
interior i32
_exacti_servati (
             constans CorporaMundus* m,
      constans insignatus character* p)
{
      constans CorporaArticuli* t     = m->articuli;
                memoriae_index  sedes  = t->octeti
                    + (memoriae_index)((constans character*)t->regimina
                    - (constans character*)t->adhibita);
                         i32 exacti = ZEPHYRUM;
                         i32 i;

    per (i = ZEPHYRUM; i < t->caput->capacitas; i++)
    {
        CorporaRegimen r;

        memcpy(&r, p + sedes + i * magnitudo(r), magnitudo(r));
        exacti += (r.activum & REGIMEN_EXACTUM) != ZEPHYRUM ? I
            : ZEPHYRUM;
    }
    redde exacti;
}

CorporaRestitutionisCausa
corpora_restitutionis_causa (
    constans CorporaMundus* m,
           constans vacuum* status,
            memoriae_index  octeti)
{
    constans insignatus character* p =
        (constans insignatus character*)status;
                              i32 caput[IV];
                            Caput servatum;
                              i32 digestum = DIGESTUM_INITIUM;
                   memoriae_index i;

    si (!m || !status || octeti != corpora_status_magnitudo(m))
    {
        redde CORPORA_RESTITUTIO_ALIENA;
    }
    memcpy(caput, p, OCTETI_CAPITIS);
    memcpy(&servatum, p + OCTETI_CAPITIS, magnitudo(servatum));
    si (   caput[ZEPHYRUM] != SIGNUM_STATUS
        || (caput[I] != VERSIO_STATUS
        && (caput[I] & 0xFFu) != VERSIO_CUM_CLIVO)
        || caput[II]       != (i32)(m->octeti + m->octeti_indicis)
        || servatum.octeti != m->caput->octeti
        || memcmp(&servatum.capacitas, &m->caput->capacitas,
        magnitudo(CorporaCapacitas)) != ZEPHYRUM)
    {
        redde CORPORA_RESTITUTIO_ALIENA;
    }
    si (servatum.solum_adest == SOLUM_CLIVUS && !m->clivus)
    {
        redde CORPORA_RESTITUTIO_SINE_CLIVO;
    }
    /* octeti vocantis ordinati non esse possunt */
    per (i = OCTETI_CAPITIS; i + magnitudo(i32) <= octeti;
        i += magnitudo(i32))
    {
        i32 verbum;

        memcpy(&verbum, p + i, magnitudo(verbum));
        digestum = (digestum ^ verbum) * DIGESTUM_FACTOR;
    }
    si (   digestum != caput[III]
        || servatum.corporum_summa > m->caput->capacitas.corpora)
    {
        redde CORPORA_RESTITUTIO_CORRUPTA;
    }
    /* signum, octeti, capacitates tabulae */
    si (   m->articuli && memcmp(p + OCTETI_CAPITIS + m->octeti
        + m->octeti_indicis, m->articuli->caput, IV * magnitudo(i32))
        != ZEPHYRUM)
    {
        redde CORPORA_RESTITUTIO_ALIENA;
    }
    si (   servatum.solum_adest == SOLUM_CLIVUS
        && caput[I] != VERSIO_STATUS && caput[I] != _versio_clivi(m, p
        + OCTETI_CAPITIS + (memoriae_index)((constans character*)
        m->corpora - (constans character*)m->caput),
        servatum.corporum_summa))
    {
        redde CORPORA_RESTITUTIO_CLIVUS_ALIUS;
    }
    si (   m->articuli && _exacti_servati(m, p + OCTETI_CAPITIS
        + m->octeti + m->octeti_indicis) > m->opus.capacitas_exactorum)
    {
        redde CORPORA_RESTITUTIO_EXACTI;
    }
    redde CORPORA_RESTITUTIO_LICET;
}

b32
corpora_restituere (
      CorporaMundus* m,
    constans vacuum* status,
     memoriae_index  octeti)
{
    constans insignatus character* p =
        (constans insignatus character*)status;

    si (corpora_restitutionis_causa(m, status, octeti)
        != CORPORA_RESTITUTIO_LICET)
    {
        redde FALSUM;
    }
    memcpy(m->caput, p + OCTETI_CAPITIS, m->octeti);
    memcpy(m->index, p + OCTETI_CAPITIS + m->octeti, m->octeti_indicis);
    si (m->articuli)
    {
        memcpy(m->articuli->caput, p + OCTETI_CAPITIS + m->octeti
            + m->octeti_indicis, m->articuli->octeti);
        memcpy(m->articuli->adhibita, p + OCTETI_CAPITIS + m->octeti
            + m->octeti_indicis + m->articuli->octeti,
            m->articuli->octeti_regiminum);
    }
    redde VERUM;
}

interior b32
_articuli_sani (
    constans CorporaMundus* m)
{
    i32 i;
    i32 k;

    si (!corpora_tabula_sana(m->articuli))
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < m->articuli->caput->summa; i++)
    {
        constans CorporaArticulus* a = &m->articuli->articuli[i];

        per (k = ZEPHYRUM; a->vivus && k < II; k++)
        {
            si (   a->corpora[k] != CORPUS_MUNDI
                && (a->corpora[k] >= m->caput->corporum_summa
                || (m->corpora[a->corpora[k]].vexilla & CORPUS_VIVUM)
                == ZEPHYRUM))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

b32
corpora_sani (
    constans CorporaMundus* m)
{
    constans Caput* caput;
               i32  corpora  = ZEPHYRUM;
               i32  formae   = ZEPHYRUM;
               i32  soli     = ZEPHYRUM;
               i32  i;

    si (!m || !corpora_index_sanus(m->index))
    {
        redde FALSUM;
    }
    caput = m->caput;
    per (i = ZEPHYRUM; i < caput->corporum_summa; i++)
    {
        constans CorporaCorpus* c = &m->corpora[i];
                           s32  f;
                           s32  s;

        si ((c->vexilla & CORPUS_VIVUM) == ZEPHYRUM)
        {
            perge;
        }
        corpora++;
        si (   !_vector_finitus(c->centrum)
            || !_vector_finitus(c->velocitas)
            || !_vector_finitus(c->angularis)
            || c->insula >= caput->capacitas.corpora)
        {
            redde FALSUM;
        }
        per (f = c->forma_prima; f >= ZEPHYRUM;
            f = m->formae[f].sequens)
        {
            si (   (i32)f              >= caput->formarum_summa
                || m->formae[f].corpus != i || !m->formae[f].viva
                || ++formae > caput->formae)
            {
                redde FALSUM;
            }
            per (s = m->formae[f].solum; s >= ZEPHYRUM;
                s = m->iunctiones[s].sequens)
            {
                si (   m->iunctiones[s].forma_b != FORMA_SOLI
                    || m->iunctiones[s].forma_a != (i32)f
                    || ++soli > caput->iunctiones_soli)
                {
                    redde FALSUM;
                }
            }
        }
    }
    per (i = ZEPHYRUM; i < caput->iunctiones; i++)
    {
        constans CorporaIunctio* j = &m->iunctiones[m->ordo[i]];

        si (   j->forma_a   >= j->forma_b
            || j->punctorum > CORPORA_TACTUS_PUNCTA_MAXIMA
            || j->punctorum != m->nodi[m->ordo[i]].punctorum
            || j->corpus_a  != m->nodi[m->ordo[i]].corpus_a
            || j->corpus_b  != m->nodi[m->ordo[i]].corpus_b
            || !m->formae[j->forma_a].viva
            || !m->formae[j->forma_b].viva)
        {
            redde FALSUM;
        }
        si (i > ZEPHYRUM)
        {
            constans CorporaIunctio* k =
                &m->iunctiones[m->ordo[i - I]];

            si (   k->forma_a > j->forma_a
                || (k->forma_a == j->forma_a
                && k->forma_b >= j->forma_b))
            {
                redde FALSUM;
            }
        }
    }
    si (m->articuli && !_articuli_sani(m))
    {
        redde FALSUM;
    }
    redde corpora == caput->corpora && formae == caput->formae
        && soli == caput->iunctiones_soli
        && caput->iunctiones + soli + caput->iunctiones_liberae
        == caput->capacitas.tactus
        && corpora_index_numerus(m->index) == caput->formae;
}


/* ==================================================
 * IANUAE PRIVATAE (corpora_interna.h)
 * ================================================== */

i32
corpora_loci (
    constans CorporaMundus* m)
{
    redde m ? m->caput->corporum_summa : ZEPHYRUM;
}

b32
corpora_locum_legere (
    constans CorporaMundus* m,
                       i32  index,
              CorporaLocus* locus)
{
    constans CorporaCorpus* c;

    si (   !m || index >= m->caput->corporum_summa
        || (m->corpora[index].vexilla & CORPUS_VIVUM) == ZEPHYRUM)
    {
        redde FALSUM;
    }
    c                   = &m->corpora[index];
    locus->manubrium    = _manubrium(m, index);
    locus->genus        = (CorporaCorporisGenus)c->genus;
    locus->centrum      = c->centrum;
    locus->velocitas    = c->velocitas;
    locus->moles        = c->moles;
    locus->radius       = c->radius;
    locus->forma_prima  = c->forma_prima;
    redde VERUM;
}

s32
corpora_formam_legere (
    constans CorporaMundus* m,
                       s32  forma,
              CorporaForma* exitus,
              CorporaSitus* situs)
{
    constans FormaStatus* s = &m->formae[forma];

    *exitus  = _forma(m, s);
    *situs   = _situs_corporis(&m->corpora[s->corpus]);
    *situs   = _situs_formae(situs, s);
    redde s->sequens;
}

constans i32*
corpora_fixa_quaerere (
    constans CorporaMundus* m,
              CorporaCapsa  capsa,
                       i32* numerus)
{
    i32* signa    = m->opus.signa;
    i32  inventa  = corpora_index_quaerere(m->index, capsa, signa,
        m->caput->capacitas.formae);
    i32 i;

    *numerus = ZEPHYRUM;
    per (i = ZEPHYRUM; i < inventa; i++)
    {
        si (m->corpora[m->formae[signa[i]].corpus].genus
            == (i32)CORPORA_FIXUM)
        {
            signa[(*numerus)++] = signa[i];
        }
    }
    redde signa;
}

b32
corpora_solum_legere (
    constans CorporaMundus* m,
              CorporaSolum* solum)
{
    si (!m || m->caput->solum_adest != SOLUM_PLANUM)
    {
        redde FALSUM;
    }
    *solum = m->caput->solum.solum;
    redde VERUM;
}

CorporaClivus*
corpora_clivum_legere (
    constans CorporaMundus* m)
{
    redde m
        && m->caput->solum_adest == SOLUM_CLIVUS ? m->clivus : NIHIL;
}
