/* probatio_quaestio_operis.c - loca in filis operariis quaesita eadem
 * sunt ac per gradus: antra, corvi, castra, lapides, castella */

#include "latina.h"
#include "credo.h"
#include "ambulator_antra.h"
#include "ambulator_castra.h"
#include "ambulator_corvi.h"
#include "ambulator_silva.h"
#include "castella_loca.h"
#include "opifices.h"
#include "piscina.h"
#include "quaestio_operis.h"
#include "stelae.h"
#include <stdio.h>
#include <string.h>

#define SEMEN     VII
#define VOCATUS   200000
#define LOCA      IV

hic_manens constans f32 VIA[LOCA][II] = {
    { 40.0f, 60.0f }, { 420.0f, -130.0f }, { -650.0f, 300.0f },
    { 900.0f, 800.0f }
};

nomen structura {
     AmbulatorAntra  antra;
     AmbulatorCorvi  corvi;
    AmbulatorCastra  castra;
        StelaeIndex  stelae;
     QuaestioOperis  opus;
       CastellaLoca* loca;
} Quaerens;

interior vacuum
_incipere (
                  Quaerens* q,
                   Piscina* piscina,
    constans TerrenumRegio* regio)
{
    memset(q, ZEPHYRUM, magnitudo(*q));
    q->loca = castella_loca_creare(piscina, regio);
    (vacuum)ambulator_antra_incipere(&q->antra, piscina, SEMEN);
    q->antra.sedes = q->loca;
    (vacuum)ambulator_corvi_incipere(&q->corvi, piscina, SEMEN);
    q->corvi.sedes = q->loca;
    (vacuum)ambulator_castra_incipere(&q->castra, piscina, SEMEN,
        NIHIL);
    q->castra.sedes = q->loca;
    stelarum_indicem_incipere(&q->stelae, SEMEN);
}

/* quadrum unum ut ludus agit. VERUM: omnia lecta */
interior b32
_quadrum (
                  Quaerens* q,
                  Opifices* o,
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    b32 corvi;

    (vacuum)ambulator_castra_curare(&q->castra, regio, x, z);
    (vacuum)ambulator_antra_curare(&q->antra, regio, x, z);
    si (castra_index_quietus(&q->castra.index))
    {
        si (q->stelae.quaeritur && o)
        {
            StelaeResponsum r;

            stelae_responsum_incipere(&r, &q->stelae);
            si (quaestio_operis_gradui(&q->opus, o, NIHIL,
                stelae_responsum_quaerere, &r, magnitudo(r), regio))
            {
                (vacuum)stelae_responsum_ponere(&q->stelae, &r);
            }
        }
        alioquin
        {
            (vacuum)stelarum_indicem_curare(&q->stelae, regio,
                &q->castra.index, x, z);
        }
    }
    corvi = ambulator_corvi_curare(&q->corvi, regio, &q->antra.antra, x,
        z, VI);
    redde !corvi && castra_index_quietus(&q->castra.index)
        && antra_quieta(&q->antra.antra)
        && stelarum_index_quietus(&q->stelae)
        && !q->castra.index.quaeritur && !q->stelae.quaeritur;
}

interior b32
_cellae_eaedem (
    constans AntrumCella* a,
    constans AntrumCella* b,
                     i32  numerus,
                     i32* patentes)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (   a[k].lecta   != b[k].lecta || a[k].patet != b[k].patet
            || a[k].cella_x != b[k].cella_x
            || a[k].cella_z != b[k].cella_z
            || (a[k].patet && memcmp(&a[k].os, &b[k].os,
                magnitudo(a[k].os)) != ZEPHYRUM))
        {
            redde FALSUM;
        }
        *patentes += a[k].patet ? I : ZEPHYRUM;
    }
    redde VERUM;
}

interior vacuum
_conferre (
    CredoContextus* c,
          Quaerens* a,
          Quaerens* b,
               i32* castrorum,
               i32* lapidum,
               i32* antrorum)
{
    i32 k;
    i32 n;

    (vacuum)c;
    CREDO_VERUM (_cellae_eaedem(a->antra.antra.cellae,
        b->antra.antra.cellae, ANTRA_VICINA, antrorum));
    CREDO_VERUM (_cellae_eaedem(a->corvi.cellae, b->corvi.cellae,
        AMBULATOR_CORVI_CELLAE, antrorum));
    per (k = ZEPHYRUM; k < CASTRA_VICINA; k++)
    {
        constans CastraCella* p = &a->castra.index.cellae[k];
        constans CastraCella* q = &b->castra.index.cellae[k];

        CREDO_VERUM (p->cella_x == q->cella_x && p->cella_z
            == q->cella_z && p->adsunt == q->adsunt);
        CREDO_VERUM (!p->adsunt || memcmp(&p->castra, &q->castra,
            magnitudo(p->castra)) == ZEPHYRUM);
        *castrorum += p->adsunt ? I : ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < STELARUM_VICINA; k++)
    {
        constans StelaeCella* p = &a->stelae.cellae[k];
        constans StelaeCella* q = &b->stelae.cellae[k];

        CREDO_VERUM (p->cella_x == q->cella_x && p->cella_z
            == q->cella_z && p->numerus == q->numerus);
        per (n = ZEPHYRUM; n < p->numerus; n++)
        {
            CREDO_VERUM (p->stelae[n].semen == q->stelae[n].semen
                && !(p->stelae[n].x < q->stelae[n].x)
                && !(p->stelae[n].x > q->stelae[n].x)
                && !(p->stelae[n].y < q->stelae[n].y)
                && !(p->stelae[n].y > q->stelae[n].y)
                && !(p->stelae[n].z < q->stelae[n].z)
                && !(p->stelae[n].z > q->stelae[n].z)
                && p->stelae[n].locus == q->stelae[n].locus);
            (*lapidum)++;
        }
    }
}

interior vacuum
_sectio_eadem (
    CredoContextus* c)
{
    TerrenumRegio regio = ambulator_regio(SEMEN,
        TERRENUM_PLAGA_PINETUM);
         Quaerens* gradatim = (Quaerens*)piscina_allocare_ordinatum(
             c->piscina, magnitudo(Quaerens), VIII);
         Quaerens* in_filis = (Quaerens*)piscina_allocare_ordinatum(
             c->piscina, magnitudo(Quaerens), VIII);
         Opifices* o          = opifices_creare(III, c->piscina);
              i32  castrorum  = ZEPHYRUM;
              i32  lapidum    = ZEPHYRUM;
              i32  antrorum   = ZEPHYRUM;
              i32  k;

    CREDO_NECESSE (o != NIHIL);
    _incipere(gradatim, c->piscina, &regio);
    _incipere(in_filis, c->piscina, &regio);
    castella_loca_opifices_ponere(in_filis->loca, o);
    CREDO_VERUM (castella_loca_opifices(in_filis->loca) == o);
    CREDO_VERUM (castella_loca_opifices(gradatim->loca) == NIHIL);
    CREDO_VERUM (castella_loca_opifices(NIHIL) == NIHIL);
    per (k = ZEPHYRUM; k < LOCA; k++)
    {
        i32 n;

        per (n = ZEPHYRUM; n < VOCATUS && !_quadrum(gradatim, NIHIL,
            &regio, VIA[k][ZEPHYRUM], VIA[k][I]); n++)
        {
            /* per gradus */
        }
        CREDO_VERUM (n < VOCATUS);
        per (n = ZEPHYRUM; !_quadrum(in_filis, o, &regio,
            VIA[k][ZEPHYRUM], VIA[k][I]); n++)
        {
            si (in_filis->antra.opus.tessera)
            {
                (vacuum)opifices_exspectare(o,
                    in_filis->antra.opus.tessera, ZEPHYRUM);
            }
            si (in_filis->castra.opus.tessera)
            {
                (vacuum)opifices_exspectare(o,
                    in_filis->castra.opus.tessera, ZEPHYRUM);
            }
            si (in_filis->corvi.opus.tessera)
            {
                (vacuum)opifices_exspectare(o,
                    in_filis->corvi.opus.tessera, ZEPHYRUM);
            }
            si (in_filis->opus.tessera)
            {
                (vacuum)opifices_exspectare(o, in_filis->opus.tessera,
                    ZEPHYRUM);
            }
        }
        _conferre(c, gradatim, in_filis, &castrorum, &lapidum,
            &antrorum);
    }
    imprimere("antra %u, castra %u, lapides %u\n",
        (insignatus integer)antrorum, (insignatus integer)castrorum,
        (insignatus integer)lapidum);
    CREDO_VERUM (antrorum > X && castrorum > II && lapidum > II);
    CREDO_VERUM (!quaestio_operis_currit(&in_filis->opus));
    opifices_destruere(o);
    castella_loca_destruere(gradatim->loca);
    castella_loca_destruere(in_filis->loca);
}

/* status fictus: functio numerum summat */
interior vacuum
_summare (
                    vacuum* status,
    constans TerrenumRegio* regio)
{
    s32* s = (s32*)status;

    (vacuum)regio;
    s[I]   = s[ZEPHYRUM] * III;
    s[II]  = VERUM;
}

interior vacuum
_sectio_mutata (
    CredoContextus* c)
{
     TerrenumRegio regio = ambulator_regio(SEMEN,
         TERRENUM_PLAGA_PINETUM);
    QuaestioOperis  q;
          Opifices* o = opifices_creare(I, c->piscina);
               s32  status[III];
                i8  nimius[QUAESTIONIS_OCTETI + VIII];

    memset(&q, ZEPHYRUM, magnitudo(q));
    memset(status, ZEPHYRUM, magnitudo(status));

    CREDO_GRADUS("sine ordine, et statu nimio: in ipso vocatu");
    status[ZEPHYRUM] = V;
    CREDO_VERUM (quaestio_operis_gradui(&q, NIHIL, NIHIL, _summare,
        status, magnitudo(status), &regio));
    CREDO_AEQUALIS_S32 (status[I], XV);
    memset(nimius, ZEPHYRUM, magnitudo(nimius));
    CREDO_VERUM (quaestio_operis_gradui(&q, o, NIHIL, _summare,
        nimius, magnitudo(nimius), &regio));
    CREDO_VERUM (!quaestio_operis_currit(&q));

    CREDO_GRADUS("in filo: mittitur, deinde redditur");
    memset(status, ZEPHYRUM, magnitudo(status));
    status[ZEPHYRUM] = VII;
    CREDO_VERUM (!quaestio_operis_gradui(&q, o, NIHIL, _summare,
        status, magnitudo(status), &regio));
    CREDO_VERUM (quaestio_operis_currit(&q));
    CREDO_AEQUALIS_S32 (status[I], ZEPHYRUM);
    CREDO_VERUM (opifices_exspectare(o, q.tessera, ZEPHYRUM));
    CREDO_VERUM (quaestio_operis_gradui(&q, o, NIHIL, _summare,
        status, magnitudo(status), &regio));
    CREDO_AEQUALIS_S32 (status[I], XXI);
    CREDO_VERUM (!quaestio_operis_currit(&q));

    CREDO_GRADUS("status interim mutatus: responsum vetus perit");
    memset(status, ZEPHYRUM, magnitudo(status));
    status[ZEPHYRUM] = VII;
    CREDO_VERUM (!quaestio_operis_gradui(&q, o, NIHIL, _summare,
        status, magnitudo(status), &regio));
    CREDO_VERUM (opifices_exspectare(o, q.tessera, ZEPHYRUM));
    status[ZEPHYRUM] = X;
    CREDO_VERUM (!quaestio_operis_gradui(&q, o, NIHIL, _summare,
        status, magnitudo(status), &regio));
    CREDO_AEQUALIS_S32 (status[I], ZEPHYRUM);
    CREDO_VERUM (opifices_exspectare(o, q.tessera, ZEPHYRUM));
    CREDO_VERUM (quaestio_operis_gradui(&q, o, NIHIL, _summare,
        status, magnitudo(status), &regio));
    CREDO_AEQUALIS_S32 (status[I], XXX);
    opifices_destruere(o);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "eadem", _sectio_eadem, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mutata", _sectio_mutata, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("quaestio_operis", SECTIONES);
}
