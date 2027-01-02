/* ambulator_vicani.c - vide ambulator_vicani.h */

#include "ambulator_vicani.h"
#include "ambulator_oppidum.h"
#include <math.h>
#include <string.h>

interior f32
_unitates (
    s32 partes)
{
    redde (f32)partes / (f32)OPPIDUM_UNITAS;
}

interior s32
_stationis_genus (
    s32 genus)
{
    commutatio (genus)
    {
        casus OPPIDUM_STATIO_IANUA:
            redde VITA_STATIO_IANUA;
        casus OPPIDUM_STATIO_ECCLESIA:
            redde VITA_STATIO_ECCLESIA;
        casus OPPIDUM_STATIO_SPECULA:
            redde VITA_STATIO_SPECULA;
        casus OPPIDUM_STATIO_PUTEUS:
            redde VITA_STATIO_PUTEUS;
        casus OPPIDUM_STATIO_PORTA:
            redde VITA_STATIO_PORTA;
        ordinarius:
            redde VITA_STATIO_AREA;
    }
}

/* quid vicani in statione operis agant; VITA_OPUS_NULLUM: praeteritur */
interior s32
_opus (
          constans OppidumMunia* munia,
    constans OppidumMuniaStatio* s)
{
    s32 genus = munia->munia->loci[s->locus].genus;

    si (s->punctum < 0)
    {
        redde VITA_OPUS_NULLUM;
    }
    si (genus == MUNIA_PUTEUS)
    {
        redde s->statio.actio == MUNIA_ACTIO_HAURIT ? VITA_OPUS_HAURIT
            : VITA_OPUS_NULLUM;
    }
    si (genus == MUNIA_FERRARIA)
    {
        redde s->statio.actio == MUNIA_ACTIO_CALEFACIT
            ? VITA_OPUS_CALEFACIT
            : s->statio.actio == MUNIA_ACTIO_TUNDIT ? VITA_OPUS_TUNDIT
            : VITA_OPUS_NULLUM;
    }
    si (genus != MUNIA_PISTRINUM)
    {
        redde VITA_OPUS_NULLUM;
    }
    commutatio (s->statio.actio)
    {
        casus MUNIA_ACTIO_COQUIT:
            redde VITA_OPUS_COQUIT;
        casus MUNIA_ACTIO_VENDIT:
            redde VITA_OPUS_VENDIT;
        casus MUNIA_ACTIO_EMIT:
            redde VITA_OPUS_EMIT;
        ordinarius:
            redde VITA_OPUS_NULLUM;
    }
}

b32
ambulator_vicorum_rete (
                  Piscina* piscina,
    constans OppidumLocus* locus,
     constans OppidumRete* oppidi,
    constans OppidumMunia* munia,
                 VitaRete* rete)
{
    f32 mundi[III];
    s32 d_x;
    s32 d_z;
    s32 k;

    si (!piscina || !locus || !oppidi || !rete)
    {
        redde FALSUM;
    }
    memset(rete, ZEPHYRUM, magnitudo(*rete));
    rete->punctorum  = oppidi->punctorum;
    rete->iterum     = oppidi->iterum;
    rete->stationum  = oppidi->stationum;
    rete->vicini     = oppidi->vicini;
    rete->puncta     = (VitaPunctum*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(oppidi->punctorum + 1)
            * magnitudo(VitaPunctum), IV);
    rete->itinera    = (VitaIter*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(oppidi->iterum + 1) * magnitudo(VitaIter), IV);
    rete->stationes  = (VitaStatio*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(oppidi->stationum + (munia ? munia->stationum
            : 0) + 1) * magnitudo(VitaStatio), IV);
    si (!rete->puncta || !rete->itinera || !rete->stationes)
    {
        redde FALSUM;
    }
    per (k = 0; k < oppidi->punctorum; k++)
    {
        constans OppidumRetisPunctum* p = &oppidi->puncta[k];
                         VitaPunctum* q = &rete->puncta[k];

        oppidum_retis_locus(locus, p->x, p->y, p->z, mundi);
        q->x         = mundi[ZEPHYRUM];
        q->y         = mundi[I];
        q->z         = mundi[II];
        q->latitudo  = _unitates(p->latitudo);
        q->primus    = p->primus;
        q->numerus   = p->numerus;
    }
    per (k = 0; k < oppidi->iterum; k++)
    {
        rete->itinera[k].a = oppidi->itinera[k].a;
        rete->itinera[k].b = oppidi->itinera[k].b;
        rete->itinera[k].longitudo  = _unitates(
            oppidi->itinera[k].longitudo);
        rete->itinera[k].latitudo   = _unitates(
            oppidi->itinera[k].latitudo);
    }
    per (k = 0; k < oppidi->stationum; k++)
    {
        constans OppidumRetisStatio* p = &oppidi->stationes[k];
                         VitaStatio* q = &rete->stationes[k];

        oppidum_retis_locus(locus, p->x, p->y, p->z, mundi);
        q->x  = mundi[ZEPHYRUM];
        q->y  = mundi[I];
        q->z  = mundi[II];
        d_x   = p->d_x;
        d_z   = p->d_z;
        oppidum_loci_directionem(locus, &d_x, &d_z);
        q->d_x      = (f32)d_x / (f32)OPPIDUM_RETIS_DIRECTIO;
        q->d_z      = (f32)d_z / (f32)OPPIDUM_RETIS_DIRECTIO;
        q->genus    = _stationis_genus(p->genus);
        q->punctum  = p->punctum;
        q->par      = p->par;
        q->opus     = VITA_OPUS_NULLUM;
    }
    per (k = 0; munia && k < munia->stationum; k++)
    {
        constans OppidumMuniaStatio* p     = &munia->stationes[k];
                                s32  opus  = _opus(munia, p);
                         VitaStatio* q;

        si (!opus)
        {
            perge;
        }
        q = &rete->stationes[rete->stationum++];
        oppidum_retis_locus(locus, p->statio.x, p->statio.y,
            p->statio.z, mundi);
        q->x  = mundi[ZEPHYRUM];
        q->y  = mundi[I];
        q->z  = mundi[II];
        d_x   = p->statio.d_x;
        d_z   = p->statio.d_z;
        oppidum_loci_directionem(locus, &d_x, &d_z);
        q->d_x = (f32)d_x / (f32)MUNIA_DIRECTIO;
        q->d_z = (f32)d_z / (f32)MUNIA_DIRECTIO;
        q->genus    = opus == VITA_OPUS_HAURIT ? VITA_STATIO_PUTEUS
            : VITA_STATIO_IANUA;
        q->punctum  = p->punctum;
        q->par      = -1;
        q->opus     = opus;
    }
    redde VERUM;
}

b32
ambulator_vicanos_parare (
          AmbulatorVicani* v,
                  Piscina* piscina,
    constans OppidumLocus* locus,
    constans OppidumMunia* munia,
                      i32  semen,
                      s32  numerus)
{
             OppidumRete* oppidi;
                VitaRete  rete;

    memset(v, ZEPHYRUM, magnitudo(*v));
    oppidi = oppidum_rete_struere(piscina, locus->oppidum);
    (vacuum)oppidum_munia_stationes_liberare(oppidi, munia);
    si (   !oppidi
        || !ambulator_vicorum_rete(piscina, locus, oppidi, munia,
            &rete))
    {
        redde FALSUM;
    }
    v->vita     = incola_vitam_creare(piscina, &rete, semen, numerus);
    v->pictura  = incola_vitae_picturam_differre(piscina, v->vita);
    si (!v->pictura)
    {
        v->vita = NIHIL;
    }
    redde v->vita != NIHIL;
}

/* OpificisOpus: ingressus index picturae est */
interior vacuum*
_statuas_facere (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    (vacuum)contextus;
    redde incola_vitae_statuas_struere(
        *(constans IncolaVitaPictura* constans*)ingressus, piscina);
}

interior vacuum
_statuas_accipere (
    AmbulatorVicani* v,
             vacuum* exitus,
            Piscina* piscina)
{
    si (!exitus)
    {
        si (piscina)
        {
            piscina_destruere(piscina);
        }
        v->defecit = VERUM;
        redde;
    }
    v->piscina = piscina;
    incola_vitae_statuas_dare(v->pictura, (Statua**)exitus);
}

vacuum
ambulator_vicanos_curare (
    AmbulatorVicani* v,
           Opifices* opifices,
                f32  distantia)
{
    constans IncolaVitaPictura* p;
                        vacuum* exitus   = NIHIL;
                       Piscina* piscina  = NIHIL;

    si (   !v || !v->pictura || v->piscina || v->defecit
        || (!v->tessera && distantia >= AMBULATOR_OPPIDUM_INCIPIT))
    {
        redde;
    }
    p = v->pictura;
    si (!opifices)
    {
        piscina = piscina_generare_dynamicum("vicanorum statuae", I
            << XX);
        _statuas_accipere(v, piscina ? _statuas_facere(&p, piscina,
            NIHIL) : NIHIL, piscina);
        redde;
    }
    si (!v->tessera)
    {
        v->tessera = opifices_mittere(opifices, _statuas_facere, &p,
            magnitudo(p), I << XX);
    }
    si (v->tessera && distantia < AMBULATOR_OPPIDUM_PARATUM)
    {
        (vacuum)opifices_exspectare(opifices, v->tessera, ZEPHYRUM);
    }
    si (   v->tessera && opifices_metere(opifices, v->tessera, &exitus,
        &piscina))
    {
        v->tessera = ZEPHYRUM;
        _statuas_accipere(v, exitus, piscina);
    }
}

vacuum
ambulator_vicanos_finire (
    AmbulatorVicani* v,
           Opifices* opifices)
{
    si (v->tessera && opifices)
    {
        opifices_abicere(opifices, v->tessera);
    }
    si (v->piscina)
    {
        piscina_destruere(v->piscina);
    }
    memset(v, ZEPHYRUM, magnitudo(*v));
}

b32
ambulator_vicanos_gradui (
    AmbulatorVicani* v,
                f32  x,
                f32  y,
                f32  z,
                f32  secundae)
{
    VitaSpectator spectator;
              s32 k;

    si (!v->vita)
    {
        redde FALSUM;
    }
    spectator.adest  = VERUM;
    spectator.x      = x;
    spectator.y      = y;
    spectator.z      = z;
    incola_vitam_agere(v->vita, secundae, &spectator);
    per (k = 0; k < v->vita->incolarum; k++)
    {
        f32 d_x = v->vita->incolae[k].x - x;
        f32 d_z = v->vita->incolae[k].z - z;

        si (d_x * d_x + d_z * d_z < INCOLA_VITAE_VISUS
            * INCOLA_VITAE_VISUS)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
ambulator_vicanis_cedere (
    constans AmbulatorVicani* v,
        constans MundusSolum* solum,
                MundusCorpus* corpus)
{
    b32 motum = FALSUM;
    s32 k;

    si (!v->vita || !solum || corpus->fertur || corpus->scandit)
    {
        redde FALSUM;
    }
    per (k = 0; k < v->vita->incolarum; k++)
    {
        constans VitaIncola* a    = &v->vita->incolae[k];
                        f32  d_x  = corpus->x - a->x;
                        f32  d_z  = corpus->z - a->z;
                        f32  d    = d_x * d_x + d_z * d_z;
                        f32  y;

        si (   d >= AMBULATOR_VICANI_SPATIUM * AMBULATOR_VICANI_SPATIUM
            || d < 0.0001f || fabs((f64)(corpus->y - a->y)) > 1.5)
        {
            perge;
        }
        d    = AMBULATOR_VICANI_SPATIUM / (f32)sqrt((f64)d);
        d_x  = a->x + d_x * d;
        d_z  = a->z + d_z * d;
        si (!mundus_solum_licet(solum, corpus->x, corpus->z, d_x, d_z,
            corpus->radius))
        {
            perge;
        }
        corpus->x = d_x;
        corpus->z = d_z;
        si (!corpus->in_aere && mundus_solum_altitudo(solum, d_x, d_z,
            &y))
        {
            corpus->y = y;
        }
        motum = VERUM;
    }
    redde motum;
}

vacuum
ambulator_vicanos_locare (
       AmbulatorVicani* v,
    StereometriaVector  oculus,
         StatuaLocatae* index)
{
    si (v->pictura)
    {
        incola_vitam_locare(v->pictura, index, oculus.x, oculus.z);
    }
}
