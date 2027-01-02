/* ambulator_oppidum.c - vide ambulator_oppidum.h */

#include "ambulator_oppidum.h"
#include "oppidum_munia_statua.h"
#include <math.h>
#include <string.h>

#define ALVEUS   ((memoriae_index)IV * MXXIV * MXXIV)
#define MARGO    8.0f          /* pinnae, scalae, coronae */

/* ingressus operum: indices ad res quae non mutantur (R1) */
nomen structura {
      constans OppidumLocus* locus;
      constans OppidumMunia* munia;
     constans TexturaGenita* rupes;
    constans OppidumMateria* materia;
} Ingressus;

interior vacuum*
_materiam_facere (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans Ingressus* i  = (constans Ingressus*)ingressus;
        OppidumMateria* m  = (OppidumMateria*)piscina_conari_allocare(
            piscina, magnitudo(OppidumMateria));

    (vacuum)contextus;
    si (   !m || !oppidum_materiam_generare(piscina, i->rupes
        ? &i->rupes->color : NIHIL,
        i->locus->oppidum->praecepta.semen, m))
    {
        redde NIHIL;
    }
    redde m;
}

interior b32
_locare (
             StatuaLocata* l,
                  Piscina* piscina,
          constans Statua* statua,
    constans OppidumLocus* locus)
{
    StereometriaMatrix* matrices = (StereometriaMatrix*)
        piscina_conari_allocare(piscina,
        ((memoriae_index)statua->nodorum
            + I) * magnitudo(StereometriaMatrix));

    memset(l, ZEPHYRUM, magnitudo(*l));
    l->sphaerae = statua_sphaerae_partium(statua, piscina);
    si (!matrices || !l->sphaerae)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, matrices);
    l->statua    = statua;
    l->matrices  = matrices;
    l->locatio   = oppidum_loci_matrix(locus);
    redde VERUM;
}

interior vacuum*
_partes_facere (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
        constans Ingressus* i = (constans Ingressus*)ingressus;
     constans OppidumLocus* l = i->locus;
               OppidumPars  pars[AMBULATOR_OPPIDUM_PARTES];
    AmbulatorOppidumPartes* e = (AmbulatorOppidumPartes*)
        piscina_conari_allocare(piscina,
            magnitudo(AmbulatorOppidumPartes));
                       i32 n;
                       i32 k;

    si (!e)
    {
        redde NIHIL;
    }
    memset(e, ZEPHYRUM, magnitudo(*e));
    memset(pars, ZEPHYRUM, magnitudo(pars));
    n = oppidum_statuas_struere(piscina, l->oppidum, i->materia,
        i->rupes, OPPIDUM_GRADUUM, pars);
    si (n == ZEPHYRUM || opificis_abruptum(contextus))
    {
        redde NIHIL;
    }
    si (   i->munia
        && oppidum_munia_statuas_struere(piscina, i->munia, i->materia,
               i->rupes, &pars[n], &pars[n + I]))
    {
        n += pars[n + I].pictura ? II : I;
    }
    /* extra insulam nulla (oppidum_locus.h) */
    si (   l->substructio
        && oppidum_rupis_statuas_struere(piscina, l->oppidum,
               l->substructio, l->ripa, i->materia, i->rupes, &pars[n]))
    {
        n++;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (   pars[k].pictura && !_locare(&e->picturae[k], piscina,
            pars[k].pictura, l))
        {
            redde NIHIL;
        }
        e->picturae[k].locatio  = oppidum_loci_matrix(l);
        e->gressus[k]           = pars[k].gressus;
        e->triangula            += pars[k].triangula;
        e->simplices            += pars[k].arcus_simplices;
    }
    e->numerus = n;
    si (i->munia)
    {
        (vacuum)ambulator_puteum_parare(&e->puteus, piscina, l,
            i->munia, i->materia, i->rupes);
    }
    redde e;
}

/* circulus omnia aedificia et scalas continens */
interior vacuum
_circulum_ponere (
    AmbulatorOppidum* a)
{
      constans Oppidum* o = a->locus->oppidum;
    StereometriaVector  medium;
                   s32  minima[II];
                   s32  maxima[II];
                   s32  k;
                   s32  j;

    minima[ZEPHYRUM]  = maxima[ZEPHYRUM] = ZEPHYRUM;
    minima[I]         = maxima[I] = ZEPHYRUM;
#define EXTENDERE(q, w) \
    minima[q]  = (w) < minima[q] ? (w) : minima[q]; \
    maxima[q]  = (w) > maxima[q] ? (w) : maxima[q]
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        per (j = ZEPHYRUM; j < IV; j++)
        {
            EXTENDERE(ZEPHYRUM, o->aedificia[k].x[j]);
            EXTENDERE(I, o->aedificia[k].z[j]);
        }
    }
    per (k = ZEPHYRUM; k < o->murorum; k++)
    {
        per (j = ZEPHYRUM; j < II; j++)
        {
            EXTENDERE(ZEPHYRUM, o->muri[k].x[j]);
            EXTENDERE(I, o->muri[k].z[j]);
        }
    }
    si (a->locus->ripa && a->locus->ripa->adest)
    {
        constans OppidumTaenia* v = &a->locus->ripa->via;

        per (j = ZEPHYRUM; j < v->puncta; j++)
        {
            EXTENDERE(ZEPHYRUM, v->a_x[j]);
            EXTENDERE(I, v->a_z[j]);
        }
    }
#undef EXTENDERE
    medium = oppidum_loci_in_mundum(a->locus, stereometria_vector(
        (f32)(minima[ZEPHYRUM] + maxima[ZEPHYRUM]) * 0.5f
            / (f32)OPPIDUM_UNITAS, 0.0f,
        (f32)(minima[I] + maxima[I]) * 0.5f / (f32)OPPIDUM_UNITAS));
    a->x = medium.x;
    a->z = medium.z;
    {
        f64 d_x = (f64)(maxima[ZEPHYRUM] - minima[ZEPHYRUM]);
        f64 d_z = (f64)(maxima[I] - minima[I]);

        a->radius = (f32)(sqrt(d_x * d_x + d_z * d_z) * 0.5
            / (f64)OPPIDUM_UNITAS) + MARGO;
    }
}

b32
ambulator_oppidum_initiare (
            AmbulatorOppidum* a,
                     Piscina* piscina,
       constans OppidumLocus* locus,
       constans OppidumMunia* munia,
      constans TexturaGenita* rupes,
    AmbulatorOppidumDimissio  dimissio,
                      vacuum* contextus)
{
    constans Statua* longe;

    si (!a)
    {
        redde FALSUM;
    }
    memset(a, ZEPHYRUM, magnitudo(*a));
    si (!piscina || !locus || !locus->oppidum)
    {
        redde FALSUM;
    }
    a->materia  = (OppidumMateria*)piscina_allocare(piscina,
        magnitudo(OppidumMateria));
    longe       = oppidum_longinquam_struere(piscina, locus->oppidum,
        locus->substructio);
    si (   !a->materia || !longe
        || !_locare(&a->longinqua, piscina, longe, locus))
    {
        memset(a, ZEPHYRUM, magnitudo(*a));
        redde FALSUM;
    }
    memset(a->materia, ZEPHYRUM, magnitudo(*a->materia));
    a->locus      = locus;
    a->munia      = munia;
    a->rupes      = rupes;
    a->dimissio   = dimissio;
    a->contextus  = contextus;
    _circulum_ponere(a);
    redde VERUM;
}

f32
ambulator_oppidum_distantia (
    constans AmbulatorOppidum* a,
                          f32  x,
                          f32  z)
{
    f32 d_x  = x - a->x;
    f32 d_z  = z - a->z;
    f32 d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z)) - a->radius;

    redde d > 0.0f ? d : 0.0f;
}

interior Ingressus
_ingressus (
    constans AmbulatorOppidum* a)
{
    Ingressus i;

    memset(&i, ZEPHYRUM, magnitudo(i));
    i.locus    = a->locus;
    i.munia    = a->munia;
    i.rupes    = a->rupes;
    i.materia  = a->materia;
    redde i;
}

/* opus proximum: texturae si desunt, deinde partes */
interior OpificisOpus
_opus_proximum (
    constans AmbulatorOppidum* a)
{
    redde a->materia_parata ? _partes_facere : _materiam_facere;
}

interior vacuum
_mittere (
    AmbulatorOppidum* a,
            Opifices* opifices)
{
    Ingressus i = _ingressus(a);

    a->tessera = opifices_mittere(opifices, _opus_proximum(a), &i,
        magnitudo(i), ALVEUS);
}

interior vacuum
_accipere (
    AmbulatorOppidum* a,
              vacuum* exitus,
             Piscina* piscina)
{
    si (!exitus)
    {
        si (piscina)
        {
            piscina_destruere(piscina);
        }
        a->defecit = VERUM;
        redde;
    }
    si (!a->materia_parata)
    {
        *a->materia        = *(OppidumMateria*)exitus;
        a->materiae        = piscina;
        a->materia_parata  = VERUM;
        redde;
    }
    a->partes   = (AmbulatorOppidumPartes*)exitus;
    a->piscina  = piscina;
    a->accessus++;
}

/* in vocatu ipso: tesserae primae ante operarios struuntur */
interior vacuum
_statim_facere (
    AmbulatorOppidum* a)
{
    dum (!a->partes && !a->defecit)
    {
        Ingressus  i       = _ingressus(a);
          Piscina* piscina  = piscina_generare_dynamicum("oppidi opus",
              ALVEUS);

        _accipere(a, piscina ? _opus_proximum(a)(&i, piscina, NIHIL)
            : NIHIL, piscina);
    }
}

/* Redde: VERUM si opus messum est */
interior b32
_metere (
    AmbulatorOppidum* a,
            Opifices* opifices)
{
     vacuum* exitus   = NIHIL;
    Piscina* piscina  = NIHIL;

    si (!opifices_metere(opifices, a->tessera, &exitus, &piscina))
    {
        redde FALSUM;
    }
    a->tessera = ZEPHYRUM;
    _accipere(a, exitus, piscina);
    redde VERUM;
}

/* partes acceptas ostendere: prope statim, longe cum paratae sunt */
interior vacuum
_aperire (
    AmbulatorOppidum* a,
                 f32  distantia)
{
    si (a->partes && !a->apertum && !a->relictum)
    {
        a->apertum = distantia < AMBULATOR_OPPIDUM_PARATUM
            || !a->praeparatio
            || a->praeparatio(a->contextus, a->partes);
    }
}

b32
ambulator_oppidum_curare (
    AmbulatorOppidum* a,
            Opifices* opifices,
                 f32  x,
                 f32  z)
{
    b32 aderat = ambulator_oppidum_adest(a);
    f32 d;

    si (!a || !a->locus)
    {
        redde FALSUM;
    }
    d = ambulator_oppidum_distantia(a, x, z);
    si (d > AMBULATOR_OPPIDUM_ABEST)
    {
        si (a->tessera && opifices)
        {
            /* longe iam est: opus nemini servit */
            opifices_abicere(opifices, a->tessera);
            a->tessera = ZEPHYRUM;
        }
        si (a->partes && !a->relictum)
        {
            a->relictum = VERUM;
            a->discessus++;
        }
        redde aderat;
    }
    si (d < AMBULATOR_OPPIDUM_INCIPIT && a->relictum)
    {
        a->relictum = FALSUM;      /* redit antequam purgatae sunt */
    }
    si (!opifices)
    {
        si (d < AMBULATOR_OPPIDUM_PARATUM)
        {
            _statim_facere(a);
        }
        _aperire(a, d);
        redde ambulator_oppidum_adest(a) != aderat;
    }
    si (   d < AMBULATOR_OPPIDUM_INCIPIT && !a->partes && !a->defecit
        && !a->tessera)
    {
        _mittere(a, opifices);
    }
    si (a->tessera)
    {
        (vacuum)_metere(a, opifices);
    }
    dum (   d < AMBULATOR_OPPIDUM_PARATUM && !a->partes
         && !a->defecit)
    {
        si (!a->tessera)
        {
            _mittere(a, opifices);
        }
        si (!a->tessera)
        {
            frange;            /* ordo plenus: quadro proximo iterum */
        }
        (vacuum)opifices_exspectare(opifices, a->tessera, ZEPHYRUM);
        si (!_metere(a, opifices))
        {
            frange;
        }
    }
    _aperire(a, d);
    redde ambulator_oppidum_adest(a) != aderat;
}

vacuum
ambulator_oppidum_purgare (
    AmbulatorOppidum* a)
{
    i32 k;

    si (!a || !a->partes || !a->relictum)
    {
        redde;
    }
    per (k = ZEPHYRUM; a->dimissio && k < a->partes->numerus; k++)
    {
        si (a->partes->picturae[k].statua)
        {
            a->dimissio(a->contextus, a->partes->picturae[k].statua);
        }
    }
    si (a->dimissio && a->partes->puteus.numerus > ZEPHYRUM)
    {
        constans OppidumPuteusMobilis* m = &a->partes->puteus.mobilis;

        a->dimissio(a->contextus, m->situla);
        a->dimissio(a->contextus, m->situla_plena);
        a->dimissio(a->contextus, m->funis);
        a->dimissio(a->contextus, m->retinaculum);
    }
    piscina_destruere(a->piscina);
    a->piscina   = NIHIL;
    a->partes    = NIHIL;
    a->apertum   = FALSUM;
    a->relictum  = FALSUM;
}

b32
ambulator_oppidum_adest (
    constans AmbulatorOppidum* a)
{
    redde a && a->partes && a->apertum && !a->relictum;
}

AmbulatorPuteus*
ambulator_oppidum_puteus (
    AmbulatorOppidum* a)
{
    redde ambulator_oppidum_adest(a) ? &a->partes->puteus : NIHIL;
}

i32
ambulator_oppidum_opera (
    constans AmbulatorOppidum*  a,
                 StatuaLocata*  picturae,
              constans Statua** gressus,
                          i32   capacitas)
{
    i32 k;

    si (!a || !a->locus || capacitas == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    si (!ambulator_oppidum_adest(a))
    {
        picturae[ZEPHYRUM]  = a->longinqua;
        gressus[ZEPHYRUM]   = NIHIL;
        redde I;
    }
    per (k = ZEPHYRUM; k < a->partes->numerus && k < capacitas; k++)
    {
        picturae[k]  = a->partes->picturae[k];
        gressus[k]   = a->partes->gressus[k];
    }
    redde k;
}

vacuum
ambulator_oppidum_finire (
    AmbulatorOppidum* a,
            Opifices* opifices)
{
    si (!a)
    {
        redde;
    }
    si (a->tessera && opifices)
    {
        opifices_abicere(opifices, a->tessera);
        a->tessera = ZEPHYRUM;
    }
    si (a->piscina)
    {
        piscina_destruere(a->piscina);
    }
    si (a->materiae)
    {
        piscina_destruere(a->materiae);
    }
    memset(a, ZEPHYRUM, magnitudo(*a));
}
