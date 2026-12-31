/* probatio_castella_loca.c - loca antrorum, castrorum, corvorum eadem
 * sunt sive castella adsunt sive absunt, undecumque persona venit */

#include "latina.h"
#include "credo.h"
#include "ambulator_antra.h"
#include "ambulator_castra.h"
#include "ambulator_corvi.h"
#include "ambulator_silva.h"
#include "castella_loca.h"
#include "castella_situs.h"
#include "piscina.h"
#include <stdio.h>
#include <string.h>

#define SEMEN      VII
#define CAMPUS     II       /* cellae situum -II .. I */
#define CASTELLA   VI

nomen structura {
       TerrenumRegio nuda;
       TerrenumRegio plena;      /* castella inventa adsunt */
  CastellaSitusLocus castella[CASTELLA];
                 i32 numerus;
} Mundus;

interior vacuum
_mundum_parare (
    Mundus* m,
   Piscina* piscina)
{
    s32 a;
    s32 b;

    memset(m, ZEPHYRUM, magnitudo(*m));
    m->nuda   = ambulator_regio(SEMEN, TERRENUM_PLAGA_PINETUM);
    m->plena  = m->nuda;
    per (b = -CAMPUS; b < CAMPUS; b++)
    {
        per (a = -CAMPUS; a < CAMPUS && m->numerus < CASTELLA; a++)
        {
            si (castella_situs_struere(piscina, &m->nuda, NIHIL, a, b,
                &m->castella[m->numerus]))
            {
                m->plena.formae[m->numerus]
                    = m->castella[m->numerus].forma;
                m->numerus++;
            }
        }
    }
}

interior vacuum
_sectio_regio (
    CredoContextus* c)
{
                 Mundus  m;
           CastellaLoca* loca;
 constans TerrenumRegio* r = NIHIL;
                    i32  k;
                    i32  vocatus;
                    s32  i;

    _mundum_parare(&m, c->piscina);
    CREDO_NECESSE (m.numerus >= II);
    loca = castella_loca_creare(c->piscina, &m.plena);
    CREDO_NECESSE (loca != NIHIL);

    CREDO_GRADUS("argumenta prava; sine locis regio data redit");
    CREDO_VERUM (castella_loca_creare(NIHIL, &m.nuda) == NIHIL);
    CREDO_VERUM (castella_loca_creare(c->piscina, NIHIL) == NIHIL);
    CREDO_VERUM (castella_loca_regio(NIHIL, 0.0f, 0.0f, 1.0f, 1.0f)
        == NIHIL);
    CREDO_VERUM (castella_loca_cellae(NIHIL, &m.plena, 160.0f,
        ZEPHYRUM, ZEPHYRUM) == &m.plena);
    CREDO_VERUM (castella_loca_regio(loca, -4096.0f, -4096.0f, 4096.0f,
        4096.0f) == NIHIL);

    CREDO_GRADUS("castellum cellae adest, idem ac ex indice");
    per (k = ZEPHYRUM; k < m.numerus; k++)
    {
        constans CastellaSitusLocus* l = &m.castella[k];
                                f32  q;

        per (vocatus = ZEPHYRUM; vocatus < X; vocatus++)
        {
            r = castella_loca_regio(loca, l->situs.x, l->situs.z,
                l->situs.x, l->situs.z);
            si (r)
            {
                frange;
            }
        }
        CREDO_NECESSE (r != NIHIL);
        per (q = -120.0f; q <= 120.0f; q += 15.0f)
        {
            CREDO_VERUM (terrenum_altitudo(r, l->situs.x + q,
                l->situs.z + 3.0f) == terrenum_altitudo(&m.plena,
                l->situs.x + q, l->situs.z + 3.0f));
        }
    }

    CREDO_GRADUS("situs novus unus per vocatum");
    CREDO_VERUM (castella_loca_regio(loca, 9990.0f, 9990.0f, 10260.0f,
        10260.0f) == NIHIL);

    CREDO_GRADUS("cellae plures quam memoria: prima redit eadem");
    per (i = ZEPHYRUM; i < (s32)CASTELLA_LOCA_CELLAE + II; i++)
    {
        (vacuum)castella_loca_regio(loca,
            (f32)(i + XX) * CASTELLA_SITUS_CELLA + 256.0f, 256.0f,
            (f32)(i + XX) * CASTELLA_SITUS_CELLA + 256.0f, 256.0f);
    }
    r = castella_loca_regio(loca, m.castella[ZEPHYRUM].situs.x,
        m.castella[ZEPHYRUM].situs.z, m.castella[ZEPHYRUM].situs.x,
        m.castella[ZEPHYRUM].situs.z);
    r = r ? r : castella_loca_regio(loca, m.castella[ZEPHYRUM].situs.x,
        m.castella[ZEPHYRUM].situs.z, m.castella[ZEPHYRUM].situs.x,
        m.castella[ZEPHYRUM].situs.z);
    CREDO_NECESSE (r != NIHIL);
    CREDO_VERUM (terrenum_altitudo(r, m.castella[ZEPHYRUM].situs.x,
        m.castella[ZEPHYRUM].situs.z) == terrenum_altitudo(&m.plena,
        m.castella[ZEPHYRUM].situs.x, m.castella[ZEPHYRUM].situs.z));
    castella_loca_destruere(loca);
    castella_loca_destruere(NIHIL);
}

/* os cellae quantum differat: 0 idem */
interior i32
_discrepat (
    constans AntrumCella* a,
    constans AntrumCella* b)
{
    redde (i32)(a->cella_x != b->cella_x || a->cella_z != b->cella_z
        || a->patet != b->patet
        || (a->patet && (a->os.x != b->os.x || a->os.y != b->os.y
            || a->os.z != b->os.z || a->os.foras_x != b->os.foras_x
            || a->os.foras_z != b->os.foras_z
            || a->os.semen != b->os.semen)));
}

/* ambulare a puncto longinquo ad castellum k */
interior vacuum
_antra_adire (
            AmbulatorAntra* a,
    constans TerrenumRegio* regio,
                       f32  ab_x,
                       f32  ab_z,
                       f32  ad_x,
                       f32  ad_z)
{
    i32 k;

    ambulator_antra_omnia(a, regio, ab_x, ab_z);
    /* per gradus quaeritur: satis quadrorum ut omnia legantur */
    per (k = ZEPHYRUM; k < MM * II; k++)
    {
        f32 t = k < L ? (f32)k / 50.0f : 1.0f;

        (vacuum)ambulator_antra_curare(a, regio, ab_x + (ad_x - ab_x)
            * t, ab_z + (ad_z - ab_z) * t);
    }
}

interior vacuum
_sectio_antra (
    CredoContextus* c)
{
          Mundus  m;
  AmbulatorAntra* a = (AmbulatorAntra*)piscina_allocare(c->piscina,
      magnitudo(AmbulatorAntra));
  AmbulatorAntra* b = (AmbulatorAntra*)piscina_allocare(c->piscina,
      magnitudo(AmbulatorAntra));
             i32 discrepantia  = ZEPHYRUM;
             i32 sine_locis    = ZEPHYRUM;
             i32 ora           = ZEPHYRUM;
             i32 k;
             i32 j;

    _mundum_parare(&m, c->piscina);
    CREDO_NECESSE (ambulator_antra_incipere(a, c->piscina, SEMEN));
    CREDO_NECESSE (ambulator_antra_incipere(b, c->piscina, SEMEN));
    CREDO_GRADUS("cum castellis, sine eis, ab utroque latere");
    per (k = ZEPHYRUM; k < m.numerus; k++)
    {
        f32 x = m.castella[k].situs.x;
        f32 z = m.castella[k].situs.z;

        antra_incipere(&a->antra, SEMEN);
        antra_incipere(&b->antra, SEMEN);
        a->sedes = castella_loca_creare(c->piscina, &m.nuda);
        b->sedes = castella_loca_creare(c->piscina, &m.nuda);
        _antra_adire(a, &m.nuda, x - 900.0f, z, x, z);
        _antra_adire(b, &m.plena, x + 900.0f, z + 700.0f, x, z);
        CREDO_VERUM (antra_quieta(&a->antra)
            && antra_quieta(&b->antra));
        per (j = ZEPHYRUM; j < ANTRA_VICINA; j++)
        {
            discrepantia += _discrepat(&a->antra.cellae[j],
                &b->antra.cellae[j]);
            ora += a->antra.cellae[j].patet ? I : ZEPHYRUM;
        }
        castella_loca_destruere(a->sedes);
        castella_loca_destruere(b->sedes);
        /* regio data sola: hic discrepare solent (vis probationis) */
        a->sedes = NIHIL;
        b->sedes = NIHIL;
        antra_incipere(&a->antra, SEMEN);
        antra_incipere(&b->antra, SEMEN);
        ambulator_antra_omnia(a, &m.nuda, x, z);
        ambulator_antra_omnia(b, &m.plena, x, z);
        per (j = ZEPHYRUM; j < ANTRA_VICINA; j++)
        {
            sine_locis += _discrepat(&a->antra.cellae[j],
                &b->antra.cellae[j]);
        }
    }
    imprimere("  castella %u, ora %u; sine locis discrepant %u\n",
        (insignatus integer)m.numerus, (insignatus integer)ora,
        (insignatus integer)sine_locis);
    CREDO_VERUM (ora > ZEPHYRUM);
    CREDO_AEQUALIS_I32 (discrepantia, ZEPHYRUM);
    CREDO_VERUM (sine_locis > ZEPHYRUM);
}

interior vacuum
_sectio_castra (
    CredoContextus* c)
{
           Mundus  m;
  AmbulatorCastra* a = (AmbulatorCastra*)piscina_allocare_ordinatum(
      c->piscina, magnitudo(AmbulatorCastra), VIII);
  AmbulatorCastra* b = (AmbulatorCastra*)piscina_allocare_ordinatum(
      c->piscina, magnitudo(AmbulatorCastra), VIII);
              i32 mala     = ZEPHYRUM;
              i32 numerus  = ZEPHYRUM;
              i32 k;
              i32 j;

    _mundum_parare(&m, c->piscina);
    CREDO_NECESSE (ambulator_castra_incipere(a, c->piscina, SEMEN,
        NIHIL));
    CREDO_NECESSE (ambulator_castra_incipere(b, c->piscina, SEMEN,
        NIHIL));
    a->sedes = castella_loca_creare(c->piscina, &m.nuda);
    b->sedes = castella_loca_creare(c->piscina, &m.nuda);
    CREDO_GRADUS("castra eadem cum castellis et sine eis");
    per (k = ZEPHYRUM; k < m.numerus; k++)
    {
        f32 x = m.castella[k].situs.x;
        f32 z = m.castella[k].situs.z;

        castra_indicem_incipere(&a->index, SEMEN);
        castra_indicem_incipere(&b->index, SEMEN);
        ambulator_castra_omnia(b, &m.plena, x + 900.0f, z);
        per (j = ZEPHYRUM; j < CCC; j++)
        {
            (vacuum)ambulator_castra_curare(a, &m.nuda, x, z);
            (vacuum)ambulator_castra_curare(b, &m.plena, x, z);
        }
        per (j = ZEPHYRUM; j < CASTRA_VICINA; j++)
        {
            constans CastraCella* p = &a->index.cellae[j];
            constans CastraCella* q = &b->index.cellae[j];

            numerus += p->adsunt ? I : ZEPHYRUM;
            si (   !p->lecta || !q->lecta
                || p->cella_x != q->cella_x || p->cella_z != q->cella_z
                || p->adsunt  != q->adsunt
                || (p->adsunt && (p->castra.x != q->castra.x
                    || p->castra.y != q->castra.y
                    || p->castra.z != q->castra.z)))
            {
                mala++;
            }
        }
    }
    CREDO_VERUM (numerus > ZEPHYRUM);
    CREDO_AEQUALIS_I32 (mala, ZEPHYRUM);
    castella_loca_destruere(a->sedes);
    castella_loca_destruere(b->sedes);
}

interior vacuum
_sectio_corvi (
    CredoContextus* c)
{
          Mundus  m;
  AmbulatorCorvi* a = (AmbulatorCorvi*)piscina_allocare_ordinatum(
      c->piscina, magnitudo(AmbulatorCorvi), VIII);
           Antra nullae;
             i32 mala  = ZEPHYRUM;
             i32 ora   = ZEPHYRUM;
             i32 k;
             f32 x;
             f32 z;

    _mundum_parare(&m, c->piscina);
    CREDO_NECESSE (m.numerus > ZEPHYRUM);
    x = m.castella[ZEPHYRUM].situs.x + 500.0f;
    z = m.castella[ZEPHYRUM].situs.z;
    CREDO_NECESSE (ambulator_corvi_incipere(a, c->piscina, SEMEN));
    antra_incipere(&nullae, SEMEN);
    a->sedes = castella_loca_creare(c->piscina, &m.nuda);
    CREDO_GRADUS("greges ad ora quae index antrorum postea aperit");
    per (k = ZEPHYRUM; k < M * M
        && ambulator_corvi_curare(a, &m.nuda, &nullae, x, z, C); k++)
    {
        ;
    }
    CREDO_VERUM (k < M * M);
    per (k = ZEPHYRUM; k < AMBULATOR_CORVI_CELLAE; k++)
    {
        constans AntrumCella* p = &a->cellae[k];
                 AntrumCella  q;
      constans TerrenumRegio* r = NIHIL;

        si (!p->lecta)
        {
            perge;
        }
        dum (!r)
        {
            r = castella_loca_cellae(a->sedes, NIHIL, ANTRUM_CELLA,
                p->cella_x, p->cella_z);
        }
        q        = *p;
        q.patet  = antrum_cellae(SEMEN, nullae.pars, r, p->cella_x,
            p->cella_z, &q.os);
        mala  += _discrepat(p, &q);
        ora   += p->patet ? I : ZEPHYRUM;
    }
    CREDO_VERUM (ora > ZEPHYRUM);
    CREDO_AEQUALIS_I32 (mala, ZEPHYRUM);
    castella_loca_destruere(a->sedes);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "regio", _sectio_regio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "antra", _sectio_antra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "castra", _sectio_castra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "corvi", _sectio_corvi, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("castella_loca", SECTIONES);
}
