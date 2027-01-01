/* ambulator_sedes.c - vide ambulator_sedes.h */

#include "ambulator_sedes.h"
#include "ambulator_gigas.h"
#include "ambulator_mundi.h"
#include "antrum.h"
#include "castella_situs.h"
#include "castra.h"
#include "fixus.h"
#include "oppidum_situs.h"
#include "orbis_insulae_loca.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define PROCUL            1.0e6f
/* discrepantia castelli et ascensus terrae in partes integras: machinae
 * quae ultimo bito differunt eundem ordinem legunt */
#define PARTES            256.0f
#define SORTIS_CLAVIS     9101
#define CASTRA_A_CASTELLO 260.0f   /* medium cellae apud castellum */
#define CASTELLI_A_OPPIDO 30.0f    /* radius castelli cum margine */
#define GIGAS_A_CASTELLO  150.0f   /* forma castelli gigantem abigit */
#define CATARACTAE_DIMIDIUM 16.0f  /* trans cursum */
#define CIRCI_ULTRA  1.05f   /* vestigium circi: pars longitudinis */
#define TENENDAE_ORDO     (-2147483647)
#define ANTRI_PUNCTA      IV       /* quot per latus cellae */
#define ANTRI_ASCENSUS    6.0f     /* paries os non fert infra hunc */

nomen structura {
    s32 ordo;          /* minor prior */
    s32 sors;
    s32 cella_x;
    s32 cella_z;
    f32 x;             /* unde distantia metitur */
    f32 z;
} Candidata;

nomen structura {
     AmbulatorSedes* sedes;
          Candidata* candidatae;
          Candidata* electae;
                i32  numerus;
                i32  electarum;
} Quaestor;

AmbulatorSedesMores
ambulator_sedes_mores_ordinarii (
    s32 semen,
    s32 latus)
{
    /* prope initium insulae communis novae: castellum, castra, antrum */
    hic_manens constans AmbulatorSedesTenenda TENENDAE[] = {
        { TERRENUM_SEDES_CASTELLUM, 274.0f, 1738.0f },
        { TERRENUM_SEDES_CASTRA, 275.0f, 1851.0f },
        { TERRENUM_SEDES_ANTRUM, 42.0f, 1574.0f }
    };
    /* oppidum primum: in ora rupis tofi supra flumen maximum, ad
     * occidentem descendens */
    hic_manens constans AmbulatorSedesOppidum OPPIDA[] = {
        { 292, 1436, XII }
    };
    constans AmbulatorMundusDatum* novus
        = ambulator_mundus_datum(AMBULATOR_MUNDUS_NOVUS);
    AmbulatorSedesMores m;

    memset(&m, ZEPHYRUM, magnitudo(m));
    m.distantia[TERRENUM_SEDES_CASTELLUM]  = 760.0f;
    m.distantia[TERRENUM_SEDES_CASTRA]     = 280.0f;
    m.distantia[TERRENUM_SEDES_ANTRUM]     = 150.0f;
    m.distantia[TERRENUM_SEDES_GIGAS]      = 500.0f;
    si (semen == novus->semen && latus == novus->latus)
    {
        m.tenendarum = (i32)(magnitudo(TENENDAE)
            / magnitudo(TENENDAE[ZEPHYRUM]));
        memcpy(m.tenendae, TENENDAE, magnitudo(TENENDAE));
        m.oppidorum = (i32)(magnitudo(OPPIDA)
            / magnitudo(OPPIDA[ZEPHYRUM]));
        memcpy(m.oppida, OPPIDA, magnitudo(OPPIDA));
    }
    redde m;
}


/* ==================================================
 * Vocationes regionis
 * ================================================== */

interior b32
_licet (
    constans vacuum* datum,
                i32  genus,
                s32  cella_x,
                s32  cella_z)
{
    constans AmbulatorSedesGenus* g;

    si (genus >= (i32)TERRENUM_SEDIUM_GENERA)
    {
        redde VERUM;
    }
    g = &((constans AmbulatorSedes*)datum)->genera[genus];
    si (   cella_x < -g->semis || cella_x >= g->semis
        || cella_z < -g->semis || cella_z >= g->semis)
    {
        redde FALSUM;
    }
    redde g->licet[(cella_z + g->semis) * g->semis * II + cella_x
        + g->semis] != ZEPHYRUM;
}

/* spatium a terra oppidi, negativum intra eam */
interior f32
_spatium_oppidi (
    constans AmbulatorSedesOppidum* o,
                               f32  x,
                               f32  z)
{
    s32 v_x  = ZEPHYRUM;
    s32 v_z  = 1024;
    f32 a    = x - (f32)o->x;
    f32 b    = z - (f32)o->z;
    f32 deorsum;
    f32 trans;

    (vacuum)oppidum_situs_directio(o->directio, &v_x, &v_z);
    deorsum  = (a * (f32)v_x + b * (f32)v_z) / 1024.0f;
    trans    = (f32)fabs((f64)((a * (f32)v_z - b * (f32)v_x)
        / 1024.0f)) - (f32)AMBULATOR_SEDES_OPPIDI_SEMI_LATITUDO;
    deorsum = deorsum < 0.0f
        ? -deorsum - (f32)AMBULATOR_SEDES_OPPIDI_SUPRA
        : deorsum - (f32)AMBULATOR_SEDES_OPPIDI_INFRA;
    si (deorsum > 0.0f && trans > 0.0f)
    {
        redde (f32)sqrt((f64)(deorsum * deorsum + trans * trans));
    }
    redde deorsum > trans ? deorsum : trans;
}

interior f32
_servatum (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans AmbulatorSedes* s        = (constans AmbulatorSedes*)datum;
     constans OrbisTerrenum* o        = s->orbis;
                        f32  optimum  = PROCUL;
                        s32  k;

    per (k = ZEPHYRUM; k < o->locorum; k++)
    {
        constans OrbisInsulaLocus* l    = &o->loca[k];
                              f32  d_x  = x - l->x;
                              f32  d_z  = z - l->z;
        /* latus exterius circi longe ultra oram in clivum descendit */
        f32 ultra  = l->genus == ORBIS_LOCUS_CIRCUS ? CIRCI_ULTRA
            : 0.5f;
        f32 lata   = l->genus == ORBIS_LOCUS_CATARACTA
            ? CATARACTAE_DIMIDIUM : l->latitudo * ultra;
        f32 secus  = (f32)fabs((f64)(d_x * l->cursus_x
            + d_z * l->cursus_z))
            - l->longitudo * ultra;
        f32 trans  = (f32)fabs((f64)(d_x * l->cursus_z
            - d_z * l->cursus_x)) - lata;
        f32 d;

        si (secus > 0.0f && trans > 0.0f)
        {
            d = (f32)sqrt((f64)(secus * secus + trans * trans));
        }
        alioquin
        {
            d = secus > trans ? secus : trans;
        }
        optimum = d < optimum ? d : optimum;
    }
    per (k = ZEPHYRUM; k < (s32)s->oppidorum; k++)
    {
        f32 d = _spatium_oppidi(&s->oppida[k], x, z);

        optimum = d < optimum ? d : optimum;
    }
    redde optimum;
}


/* ==================================================
 * Eligere
 * ================================================== */

interior integer
_conferre (
    constans vacuum* a,
    constans vacuum* b)
{
    constans Candidata* p = (constans Candidata*)a;
    constans Candidata* q = (constans Candidata*)b;

    si (p->ordo != q->ordo)
    {
        redde p->ordo < q->ordo ? -I : I;
    }
    si (p->sors != q->sors)
    {
        redde p->sors < q->sors ? -I : I;
    }
    si (p->cella_z != q->cella_z)
    {
        redde p->cella_z < q->cella_z ? -I : I;
    }
    redde p->cella_x < q->cella_x ? -I : p->cella_x > q->cella_x;
}

interior b32
_tenenda (
    constans AmbulatorSedesMores* mores,
                             i32  genus,
                             f32  latus,
                             s32  cella_x,
                             s32  cella_z)
{
    i32 k;

    per (k = ZEPHYRUM; k < mores->tenendarum; k++)
    {
        constans AmbulatorSedesTenenda* t = &mores->tenendae[k];

        si (   t->genus                        == genus
            && (s32)floor((f64)(t->x / latus)) == cella_x
            && (s32)floor((f64)(t->z / latus)) == cella_z)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* candidatae ordinantur; quaeque licet si ab electis distat */
interior vacuum
_eligere (
    Quaestor* q,
         i32  genus,
         f32  distantia)
{
    AmbulatorSedesGenus* g = &q->sedes->genera[genus];
                    i32  k;
                    i32  j;

    qsort(q->candidatae, (size_t)q->numerus, magnitudo(Candidata),
        _conferre);
    q->electarum = ZEPHYRUM;
    per (k = ZEPHYRUM; k < q->numerus; k++)
    {
        constans Candidata* c       = &q->candidatae[k];
                       b32  distat  = VERUM;

        /* tenendae omnes manent, etsi inter se propinquae */
        per (j = ZEPHYRUM; c->ordo != TENENDAE_ORDO && distat
            && j < q->electarum; j++)
        {
            f32 d_x = c->x - q->electae[j].x;
            f32 d_z = c->z - q->electae[j].z;

            distat = d_x * d_x + d_z * d_z >= distantia * distantia;
        }
        si (distat)
        {
            q->electae[q->electarum++] = *c;
            g->licet[(c->cella_z + g->semis) * g->semis * II
                + c->cella_x + g->semis] = I;
        }
    }
    g->numerus = (s32)q->electarum;
}

/* pars cellae, 0.1 .. 0.9 */
interior f32
_pars (
    s32 sors,
    i32 clavis)
{
    redde 0.1f + 0.8f * (f32)(fixus_dispersio((i32)sors, clavis,
        SORTIS_CLAVIS) >> XVI) / 65536.0f;
}

/* quantum terra intra cellam ascendat; ZEPHYRUM: sub aqua */
interior f32
_ascensus (
    constans TerrenumRegio* regio,
                       f32  latus,
                       s32  cella_x,
                       s32  cella_z)
{
    f32 summum  = -PROCUL;
    f32 imum    = PROCUL;
    b32 sicca   = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < ANTRI_PUNCTA * ANTRI_PUNCTA; k++)
    {
        f32 x = ((f32)cella_x + ((f32)(k % ANTRI_PUNCTA) + 0.5f)
            / (f32)ANTRI_PUNCTA) * latus;
        f32 z = ((f32)cella_z + ((f32)(k / ANTRI_PUNCTA) + 0.5f)
            / (f32)ANTRI_PUNCTA) * latus;
        f32 y = terrenum_altitudo_nuda(regio, x, z);

        summum  = y > summum ? y : summum;
        imum    = y < imum ? y : imum;
        sicca   = sicca || y > terrenum_aqua_loci(regio, x, z) + 1.0f;
    }
    redde sicca ? summum - imum + 0.01f : 0.0f;
}

interior vacuum
_candidatas_legere (
                         Quaestor* q,
     constans AmbulatorSedesMores* mores,
           constans TerrenumRegio* regio,
                              i32  genus,
               constans Candidata* castella,
                              i32  castellorum)
{
    constans AmbulatorSedesGenus* g = &q->sedes->genera[genus];
                             s32  a;
                             s32  b;

    q->numerus = ZEPHYRUM;
    per (b = -g->semis; b < g->semis; b++)
    {
        per (a = -g->semis; a < g->semis; a++)
        {
            Candidata* c = &q->candidatae[q->numerus];
                  f32  altum;
                  i32  k;

            c->cella_x = a;
            c->cella_z = b;
            c->sors     = (s32)(fixus_dispersio((i32)a, (i32)b,
                regio->semen + SORTIS_CLAVIS + genus) >> I);
            /* punctum cellae suum, ne craticula in electis appareat */
            c->x   = ((f32)a + _pars(c->sors, I)) * g->latus;
            c->z   = ((f32)b + _pars(c->sors, II)) * g->latus;
            altum  = _ascensus(regio, g->latus, a, b);
            si (!(altum > 0.0f))
            {
                perge;
            }
            si (genus == (i32)TERRENUM_SEDES_CASTELLUM)
            {
                CastellaSitus situs;

                si (!castella_situs_quaerere(regio, NIHIL, a, b,
                    &situs))
                {
                    perge;
                }
                c->x     = situs.x;
                c->z     = situs.z;
                c->ordo  = (s32)(situs.discrepantia * PARTES);
            }
            alioquin si (genus == (i32)TERRENUM_SEDES_ANTRUM)
            {
                si (altum < ANTRI_ASCENSUS)
                {
                    perge;
                }
                c->ordo = -(s32)altum;
            }
            alioquin
            {
                CastraQuaesitio quaesitio;

                /* apud castellum electum prima, deinde ubi pratum
                 * licet, deinde quae antrum aut lacum poscunt */
                castra_quaestionem_incipere(&quaesitio,
                    (i64)regio->semen, castra_mores_ordinarii(), a, b);
                si (quaesitio.gradus != ZEPHYRUM)
                {
                    perge;      /* sors castra hic negat */
                }
                c->ordo = quaesitio.prato_licet ? I : II;
                per (k = ZEPHYRUM; k < castellorum; k++)
                {
                    f32 d_x = c->x - castella[k].x;
                    f32 d_z = c->z - castella[k].z;

                    si (d_x * d_x + d_z * d_z < CASTRA_A_CASTELLO
                        * CASTRA_A_CASTELLO)
                    {
                        c->ordo = ZEPHYRUM;
                    }
                }
            }
            si (_tenenda(mores, genus, g->latus, a, b))
            {
                c->ordo = TENENDAE_ORDO;
            }
            q->numerus++;
        }
    }
}

/* contextus nidorum: regio nuda */
interior b32
_gigas_stat (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    redde ambulator_gigantis_locus_aptus(
        (constans TerrenumRegio*)contextus, x, z);
}

/* nidi gigantum qui ex semine nascuntur, sicut lusori: rupibus pluribus
 * cincti prius, prope castella electa nulli */
interior b32
_gigantes_legere (
                         Quaestor* q,
     constans AmbulatorSedesMores* mores,
                    TerrenumRegio* regio,
                          Piscina* labor,
               constans Candidata* castella,
                              i32  castellorum)
{
    constans AmbulatorSedesGenus* g =
        &q->sedes->genera[TERRENUM_SEDES_GIGAS];
                             i32 cellae = (i32)(g->semis * g->semis)
                                 * IV;
                           Nidus* nidi = (Nidus*)piscina_allocare(labor,
                               magnitudo(Nidus) * cellae);
                  AmbulatorGigas* gigas =
                      (AmbulatorGigas*)piscina_allocare_ordinatum(labor,
                      magnitudo(AmbulatorGigas), VIII);
                             i32 numerus;
                             i32 k;
                             i32 j;

    q->numerus = ZEPHYRUM;
    si (!nidi || !gigas)
    {
        redde FALSUM;
    }
    ambulator_gigas_incipere(gigas, (i64)regio->semen);
    gigas->nidi.mores.pars = ambulator_gigantes_mores_ordinarii().pars;
    numerus = nidi_quaerere(&gigas->nidi, 0.0f, 0.0f, 0.0f,
        (f32)g->semis * g->latus * 1.42f, _gigas_stat, regio, nidi,
        cellae);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        Candidata* c       = &q->candidatae[q->numerus];
              b32  procul  = VERUM;

        c->cella_x  = nidi[k].cella_x;
        c->cella_z  = nidi[k].cella_z;
        c->x        = nidi[k].x;
        c->z        = nidi[k].z;
        c->sors     = (s32)(fixus_dispersio((i32)c->cella_x,
            (i32)c->cella_z, regio->semen + SORTIS_CLAVIS
            + (i32)TERRENUM_SEDES_GIGAS) >> I);
        c->ordo     = -(s32)ambulator_gigantis_locum_aestimare(regio,
            c->x, c->z);
        si (_tenenda(mores, (i32)TERRENUM_SEDES_GIGAS, g->latus,
                c->cella_x, c->cella_z))
        {
            c->ordo = TENENDAE_ORDO;
        }
        per (j = ZEPHYRUM; j < castellorum && procul; j++)
        {
            f32 d_x = c->x - castella[j].x;
            f32 d_z = c->z - castella[j].z;

            procul = d_x * d_x + d_z * d_z >= GIGAS_A_CASTELLO
                * GIGAS_A_CASTELLO;
        }
        si (   procul && c->cella_x >= -g->semis
            && c->cella_x < g->semis && c->cella_z >= -g->semis
            && c->cella_z < g->semis)
        {
            q->numerus++;
        }
    }
    redde VERUM;
}

/* castellum cuius locus in terra oppidi erat abest, nec in cella sua
 * iuxta oppidum locum alium quaerit */
interior vacuum
_oppidis_cedere (
        AmbulatorSedes* sedes,
    constans Candidata* castella,
                   i32  castellorum)
{
    AmbulatorSedesGenus* g = &sedes->genera[TERRENUM_SEDES_CASTELLUM];
                    i32  k;
                    s32  j;

    per (k = ZEPHYRUM; k < castellorum; k++)
    {
        per (j = ZEPHYRUM; j < (s32)sedes->oppidorum; j++)
        {
            i8* licet = &g->licet[(castella[k].cella_z + g->semis)
                * g->semis * II + castella[k].cella_x + g->semis];

            si (   *licet && _spatium_oppidi(&sedes->oppida[j],
                    castella[k].x, castella[k].z) < CASTELLI_A_OPPIDO)
            {
                *licet = ZEPHYRUM;
                g->numerus--;
            }
        }
    }
}

b32
ambulator_sedes_parare (
                   AmbulatorSedes* sedes,
                          Piscina* piscina,
           constans OrbisTerrenum* orbis,
     constans AmbulatorSedesMores* mores,
                    TerrenumRegio* regio)
{
    hic_manens constans f32 LATERA[TERRENUM_SEDIUM_GENERA] = {
        CASTELLA_SITUS_CELLA, CASTRA_CELLA, ANTRUM_CELLA,
        AMBULATOR_GIGANTIS_CELLA
    };
    AmbulatorSedesMores  m;
          TerrenumRegio  nuda;
               Quaestor  q;
                Piscina* labor;
              Candidata* castella;
                    i32  castellorum;
                    i32  capacitas = ZEPHYRUM;
                    i32  g;

    si (   !sedes || !piscina || !orbis || !orbis->insula || !mores
        || !regio)
    {
        redde FALSUM;
    }
    m = *mores;
    memset(sedes, ZEPHYRUM, magnitudo(*sedes));
    sedes->orbis = orbis;
    memcpy(sedes->oppida, m.oppida, magnitudo(sedes->oppida));
    per (g = ZEPHYRUM; g < (i32)TERRENUM_SEDIUM_GENERA; g++)
    {
        AmbulatorSedesGenus* genus = &sedes->genera[g];
                        i32  cellae;

        genus->latus  = LATERA[g];
        genus->semis  = (s32)ceil((f64)((f32)orbis->insula->campus.latus
            * (f32)ORBIS_CELLA * 0.5f / LATERA[g]));
        cellae        = (i32)(genus->semis * genus->semis) * IV;
        genus->licet  = (i8*)piscina_allocare(piscina,
            (memoriae_index)cellae);
        si (!genus->licet)
        {
            redde FALSUM;
        }
        memset(genus->licet, ZEPHYRUM, (size_t)cellae);
        capacitas = cellae > capacitas ? cellae : capacitas;
    }
    labor = piscina_generare_dynamicum("ambulator_sedes",
        (memoriae_index)MXXIV * MXXIV);
    si (!labor)
    {
        redde FALSUM;
    }
    q.sedes       = sedes;
    q.candidatae  = (Candidata*)piscina_allocare(labor,
        magnitudo(Candidata) * capacitas);
    q.electae     = (Candidata*)piscina_allocare(labor,
        magnitudo(Candidata) * capacitas);
    castella      = (Candidata*)piscina_allocare(labor,
        magnitudo(Candidata) * capacitas);
    si (!q.candidatae || !q.electae || !castella)
    {
        piscina_destruere(labor);
        redde FALSUM;
    }
    /* servata iam in candidatis valent, electio nondum */
    nuda                 = *regio;
    nuda.opera.licet     = NIHIL;
    nuda.opera.servatum  = _servatum;
    nuda.opera.datum     = sedes;
    _candidatas_legere(&q, &m, &nuda, (i32)TERRENUM_SEDES_CASTELLUM,
        NIHIL, ZEPHYRUM);
    _eligere(&q, (i32)TERRENUM_SEDES_CASTELLUM,
        m.distantia[TERRENUM_SEDES_CASTELLUM]);
    memcpy(castella, q.electae, magnitudo(Candidata) * q.electarum);
    castellorum = q.electarum;
    _candidatas_legere(&q, &m, &nuda, (i32)TERRENUM_SEDES_ANTRUM,
        NIHIL, ZEPHYRUM);
    _eligere(&q, (i32)TERRENUM_SEDES_ANTRUM,
        m.distantia[TERRENUM_SEDES_ANTRUM]);
    _candidatas_legere(&q, &m, &nuda, (i32)TERRENUM_SEDES_CASTRA,
        castella, castellorum);
    _eligere(&q, (i32)TERRENUM_SEDES_CASTRA,
        m.distantia[TERRENUM_SEDES_CASTRA]);
    si (!_gigantes_legere(&q, &m, &nuda, labor, castella, castellorum))
    {
        piscina_destruere(labor);
        redde FALSUM;
    }
    _eligere(&q, (i32)TERRENUM_SEDES_GIGAS,
        m.distantia[TERRENUM_SEDES_GIGAS]);
    /* oppida POST electionem: quod in terra eorum staret cedit, cetera
     * insulae eadem manent quae sine oppido essent */
    sedes->oppidorum = m.oppidorum < AMBULATOR_SEDES_OPPIDA
        ? m.oppidorum : AMBULATOR_SEDES_OPPIDA;
    _oppidis_cedere(sedes, castella, castellorum);
    regio->opera        = nuda.opera;
    regio->opera.licet  = _licet;
    piscina_destruere(labor);
    redde VERUM;
}
