/* probatio_ambulator_pugna.c - limaces et certamen in mundo
 * ambulatoris: nidi circa personam, corpus duorum dominorum, casus et
 * surrectio */
#include "latina.h"
#include "ambulator_pugna.h"
#include "ambulator_pugna_pictura.h"
#include "filum.h"
#include "plastica_motus.h"
#include "credo.h"
#include "piscina.h"
#include <math.h>
#include <string.h>

/* campus planus CLX x CLX unitatum, origo (-80, -80) */
#define CELLAE_LATERIS  (CLX * MUNDUS_CELLAE_PER_UNITATEM)
#define QUADRUM         (1.0f / 60.0f)

nomen structura {
             AmbulatorPugna a;
                MundusLusor lusor;
                 PugnaMores mores;
     AmbulatorPugnaeQuadrum q;
} Ludus;

interior MundusSolum*
_campus (
    Piscina* piscina)
{
       MundusSolum* s = (MundusSolum*)piscina_allocare(piscina,
           magnitudo(MundusSolum));
    memoriae_index cellae = (memoriae_index)CELLAE_LATERIS
        * CELLAE_LATERIS;

    memset(s, ZEPHYRUM, magnitudo(MundusSolum));
    s->origo_x   = -80.0f;
    s->origo_z   = -80.0f;
    s->latitudo  = CELLAE_LATERIS;
    s->altitudo  = CELLAE_LATERIS;
    s->genera    = (i8*)piscina_allocare(piscina, cellae);
    s->altitudines  = (f32*)piscina_allocare(piscina,
        cellae * magnitudo(f32));
    memset(s->genera, MUNDUS_SOLUM_GRESSIBILE, cellae);
    memset(s->altitudines, ZEPHYRUM, cellae * magnitudo(f32));
    redde s;
}

interior b32
_ubique (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    (vacuum)contextus;
    (vacuum)x;
    (vacuum)z;
    redde VERUM;
}

interior b32
_nusquam (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    (vacuum)contextus;
    (vacuum)x;
    (vacuum)z;
    redde FALSUM;
}

interior vacuum
_incipere (
             Ludus* l,
           Piscina* piscina,
    NidiLocusAptus  aptus)
{
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->mores = pugna_mores_ordinarii();
    mundus_lusor_initiare(&l->lusor, NIHIL);
    mundus_lusor_solum_ponere(&l->lusor, _campus(piscina));
    (vacuum)mundus_lusor_ponere(&l->lusor, 0.0f, 0.0f);
    ambulator_pugna_incipere(&l->a, &l->mores, VII);
    l->q.mores     = &l->mores;
    l->q.solum     = l->lusor.mundus.solum;
    l->q.aptus     = aptus;
    l->q.licet     = VERUM;
    l->q.secundae  = QUADRUM;
}

/* quadra ut in ambulatore: certamen, deinde mundus */
interior vacuum
_quadra (
    Ludus* l,
      i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        (vacuum)ambulator_pugna_curare(&l->a, &l->lusor, &l->q);
        mundus_lusor_gradi(&l->lusor, QUADRUM);
    }
}

interior i32
_limacem_ponere (
    Ludus* l,
      f32  x,
      f32  z)
{
    i32 k = pugna_creaturam_addere(&l->a.pugna, &l->mores, PUGNA_LIMAX,
        1.0f, x, z);

    l->a.pugna.creaturae[k].visus        = 9.0f;
    l->a.pugna.creaturae[k].visus_finis  = 16.0f;
    l->a.pugna.creaturae[k].sedes_x      = x;
    l->a.pugna.creaturae[k].sedes_z      = z;
    redde k;
}

interior vacuum
_sectio_nidi (
    CredoContextus* contextus)
{
    Ludus l;
      i32 vivae;
      i32 k;

    CREDO_GRADUS("nidi circa personam implentur, non in ipsa");
    _incipere(&l, contextus->piscina, _ubique);
    _quadra(&l, I);
    vivae = pugna_vivae(&l.a.pugna);
    CREDO_VERUM(vivae > ZEPHYRUM);
    CREDO_VERUM(vivae <= AMBULATOR_PUGNAE_LIMACES);
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &l.a.pugna.creaturae[k];

        si (c->adest)
        {
            CREDO_VERUM(c->x * c->x + c->z * c->z > 12.0f * 12.0f);
        }
    }

    CREDO_GRADUS("loco non apto nullae");
    _incipere(&l, contextus->piscina, _nusquam);
    _quadra(&l, C);
    CREDO_AEQUALIS_I32(pugna_vivae(&l.a.pugna), ZEPHYRUM);

    CREDO_GRADUS("persona procul: limaces tolluntur, nidus manet");
    _incipere(&l, contextus->piscina, _ubique);
    _quadra(&l, I);
    CREDO_VERUM(l.a.vivi[AMBULATOR_PUGNAE_NIDI - I].adest);
    {
        AmbulatorNidusVivus v = l.a.vivi[AMBULATOR_PUGNAE_NIDI - I];

        l.lusor.corpus.x  = v.x > 0.0f ? -78.0f : 78.0f;
        l.lusor.corpus.z  = v.z > 0.0f ? -78.0f : 78.0f;
        l.q.aptus         = _nusquam;
        _quadra(&l, LXX);
        CREDO_FALSUM(nidi_vastatus(&l.a.nidi, v.cella_x, v.cella_z));
        CREDO_FALSUM(l.a.vivi[AMBULATOR_PUGNAE_NIDI - I].adest);
    }

    CREDO_GRADUS("limacibus victis nidus vastatus est");
    _incipere(&l, contextus->piscina, _ubique);
    _quadra(&l, I);
    {
        AmbulatorNidusVivus v = l.a.vivi[AMBULATOR_PUGNAE_NIDI - I];

        per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
        {
            l.a.pugna.creaturae[k].motus = PUGNA_MORITUR;
        }
        _quadra(&l, LXX);
        CREDO_VERUM(nidi_vastatus(&l.a.nidi, v.cella_x, v.cella_z));
    }
}

interior vacuum
_sectio_corpus (
    CredoContextus* contextus)
{
            Ludus  l;
     PugnaAthleta* p = &l.a.pugna.athletae[ZEPHYRUM];
              f32  x;
              i32  k;

    CREDO_GRADUS("persona libera ut semper ambulat");
    _incipere(&l, contextus->piscina, _nusquam);
    l.lusor.manus_sursum = 1.0f;
    _quadra(&l, LX);
    CREDO_FALSUM(l.a.fert);
    CREDO_VERUM(l.lusor.corpus.movetur);
    CREDO_VERUM(l.lusor.corpus.x * l.lusor.corpus.x
        + l.lusor.corpus.z * l.lusor.corpus.z > 4.0f);

    CREDO_GRADUS("ictus corpus tenet, finitus dimittit");
    l.lusor.manus_sursum = 0.0f;
    ambulator_pugna_ferire(&l.a);
    _quadra(&l, III);
    CREDO_VERUM(p->actus == PUGNA_FERIT);
    CREDO_VERUM(l.lusor.corpus.fertur);
    _quadra(&l, LX);
    CREDO_VERUM(p->actus == PUGNA_LIBER);
    CREDO_FALSUM(l.lusor.corpus.fertur);
    CREDO_FALSUM(l.lusor.corpus.in_aere);
    l.lusor.manus_sursum  = 1.0f;
    x                     = l.lusor.corpus.x;
    _quadra(&l, XXX);
    CREDO_VERUM(l.lusor.corpus.x != x);
    l.lusor.manus_sursum = 0.0f;

    CREDO_GRADUS("saltus catenam abrumpit et corpus vere salit");
    ambulator_pugna_ferire(&l.a);
    per (k = ZEPHYRUM; k < LX && !p->percussit; k++)
    {
        _quadra(&l, I);
    }
    l.lusor.saltus_manus        = VERUM;
    l.lusor.corpus.salire_vult  = VERUM;
    _quadra(&l, IV);
    CREDO_VERUM(p->actus == PUGNA_LIBER);
    CREDO_VERUM(l.lusor.corpus.in_aere);
    _quadra(&l, X);
    CREDO_VERUM(l.lusor.corpus.y > 1.0f);

    CREDO_GRADUS("ictus in aere: impressio ad solum");
    ambulator_pugna_ferire(&l.a);
    _quadra(&l, I);
    CREDO_VERUM(p->actus == PUGNA_PENDET);
    _quadra(&l, LX);
    CREDO_VERUM(p->actus == PUGNA_LIBER);
    CREDO_VERUM(l.lusor.corpus.y == 0.0f);

    CREDO_GRADUS("sine limace ictus aeris longus manet");
    l.lusor.corpus.icere_vult = VERUM;
    _quadra(&l, II);
    CREDO_VERUM(p->actus == PUGNA_LIBER);
    CREDO_VERUM(l.lusor.corpus.ictus_restat > 0.0f);
    _quadra(&l, LX);

    CREDO_GRADUS("limace petente fuga brevis fit");
    (vacuum)_limacem_ponere(&l, l.lusor.corpus.x + 4.0f,
        l.lusor.corpus.z);
    _quadra(&l, II);
    CREDO_VERUM(ambulator_pugna_pugnatur(&l.a));
    l.lusor.corpus.icere_vult = VERUM;
    _quadra(&l, II);
    CREDO_VERUM(p->actus == PUGNA_FUGIT);
    CREDO_VERUM(l.lusor.corpus.ictus_restat == 0.0f);
}

interior vacuum
_sectio_vita (
    CredoContextus* contextus)
{
            Ludus  l;
     PugnaAthleta* p = &l.a.pugna.athletae[ZEPHYRUM];
              s32  minima;
              i32  k;
              b32  iacuit = FALSUM;

    CREDO_GRADUS("limaces stantem laedunt; sine cordibus iacet, surgit");
    _incipere(&l, contextus->piscina, _nusquam);
    (vacuum)_limacem_ponere(&l, 2.0f, 0.0f);
    (vacuum)_limacem_ponere(&l, -2.0f, 0.0f);
    minima = l.mores.vita;
    per (k = ZEPHYRUM; k < 7200 && !iacuit; k++)
    {
        _quadra(&l, I);
        minima = p->vita < minima ? p->vita : minima;
        iacuit = p->actus == PUGNA_IACET;
    }
    CREDO_VERUM(iacuit);
    CREDO_VERUM(minima <= ZEPHYRUM);
    _quadra(&l, CLXXX);
    CREDO_VERUM(p->actus == PUGNA_LIBER);
    CREDO_AEQUALIS_S32(p->vita, l.mores.vita);
    CREDO_FALSUM(l.lusor.corpus.fertur);

    CREDO_GRADUS("post casum limaces quiescunt");
    CREDO_FALSUM(ambulator_pugna_pugnatur(&l.a));

    CREDO_GRADUS("extra certamen corda lente redeunt");
    _incipere(&l, contextus->piscina, _nusquam);
    p->vita = l.mores.vita - I;
    _quadra(&l, LX);
    CREDO_AEQUALIS_S32(p->vita, l.mores.vita - I);
    _quadra(&l, 10 * LX);
    CREDO_AEQUALIS_S32(p->vita, l.mores.vita);

    CREDO_GRADUS("nox ad focum corda statim implet et monstrat");
    _incipere(&l, contextus->piscina, _nusquam);
    p->vita = I;
    ambulator_pugna_corda_implere(&l.a, &l.mores);
    CREDO_AEQUALIS_S32(p->vita, l.mores.vita);
    CREDO_VERUM(l.a.conspicua > 0.0f);
    _quadra(&l, LX);
    CREDO_AEQUALIS_S32(p->vita, l.mores.vita);

    CREDO_GRADUS("corda plena manent, nihil monstratur");
    _incipere(&l, contextus->piscina, _nusquam);
    ambulator_pugna_corda_implere(&l.a, &l.mores);
    CREDO_AEQUALIS_S32(p->vita, l.mores.vita);
    CREDO_VERUM(l.a.conspicua == 0.0f);

    CREDO_GRADUS("qui iacet a nocte non sanatur: ipse surgit");
    p->actus  = PUGNA_IACET;
    p->vita   = ZEPHYRUM;
    ambulator_pugna_corda_implere(&l.a, &l.mores);
    CREDO_AEQUALIS_S32(p->vita, ZEPHYRUM);

    CREDO_GRADUS("persona quae pugnare non potest nec ferit nec laeditur");
    _incipere(&l, contextus->piscina, _nusquam);
    l.q.licet = FALSUM;
    (vacuum)_limacem_ponere(&l, 1.6f, 0.0f);
    ambulator_pugna_ferire(&l.a);
    _quadra(&l, 1200);
    CREDO_AEQUALIS_S32(p->vita, l.mores.vita);
    CREDO_VERUM(p->actus == PUGNA_LIBER);

    CREDO_GRADUS("purgatio omnia tollit");
    ambulator_pugna_purgare(&l.a, &l.lusor);
    CREDO_AEQUALIS_I32(pugna_vivae(&l.a.pugna), ZEPHYRUM);
    CREDO_FALSUM(l.lusor.corpus.fertur);
}

interior vacuum
_sectio_pictura (
    CredoContextus* contextus)
{
                      Ludus  l;
                 PugnaMores* m = &l.mores;
                     chorda  textus = filum_legere_totum(
                         "plastica/figurae/limax.stml",
                         contextus->piscina);
    AmbulatorPugnaPictura* p = ambulator_pugna_pictura_creare(
        contextus->piscina, textus);
            StatuaLocatae* index = statua_locatae_creare(
                contextus->piscina, AMBULATOR_PUGNAE_LOCATAE);
     PlasticaFiguraFructus  f;
              StatuaLocata  locata;
        StereometriaMatrix* matrices;
     StatuaLocatarumNumeri  numeri;
                       i32  k;
                       f32  candor[IV];

    CREDO_GRADUS("quaeque limax una locata; pulvis in vaporibus");
    _incipere(&l, contextus->piscina, _nusquam);
    CREDO_NON_NIHIL(p);
    CREDO_NON_NIHIL(index);
    si (!p || !index)
    {
        redde;
    }
    (vacuum)_limacem_ponere(&l, 6.0f, 0.0f);
    (vacuum)_limacem_ponere(&l, -6.0f, 0.0f);
    CREDO_AEQUALIS_I32(ambulator_pugna_pictura_locare(p, index,
        &l.a.pugna, &l.a.prior, m, 0.5f), ZEPHYRUM);
    statua_locatae_numeri(index, &numeri);
    CREDO_AEQUALIS_I32(numeri.numerus, II);

    CREDO_GRADUS("frusta oculo proxima absunt, longinqua integra");
    ambulator_pugna_picturam_spargere(p, AMBULATOR_FRUSTUM_FLAMMAE,
        0.0f, 5.0f, 0.0f, X, 1.0f, 0.3f, 1.0f);
    ambulator_pugna_picturam_spargere(p, AMBULATOR_FRUSTUM_PULVERIS,
        0.0f, 5.0f, 0.0f, X, 1.0f, 0.3f, 1.0f);
    ambulator_pugna_picturam_gradui(p, &l.a.pugna);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        /* sine vi; vi plena procul; vi plena prope; medium */
        hic_manens constans f32 ALTA[]  = { 5.0f, 15.0f, 5.0f, 7.4f };
        hic_manens constans f32 VIS[]   = { 0.0f, 1.0f, 1.0f, 1.0f };

        ambulator_pugna_picturam_tenuare(p, 0.0f, ALTA[k], 0.0f,
            VIS[k]);
        statua_locatae_vacare(index);
        CREDO_AEQUALIS_I32(ambulator_pugna_pictura_locare(p, index,
            &l.a.pugna, &l.a.prior, m, 0.5f), k == II ? ZEPHYRUM : X);
        statua_locatae_numeri(index, &numeri);
        CREDO_AEQUALIS_I32(numeri.numerus, k == II ? II : XII);
        candor[k] = ambulator_pugna_pictura_vapores(p)[ZEPHYRUM].candor;
    }
    CREDO_F32_PROXIMUS(candor[I], candor[ZEPHYRUM], 0.0001f);
    CREDO_VERUM(candor[III] < 0.9f * candor[ZEPHYRUM]);
    CREDO_VERUM(candor[III] > 0.0f);

    CREDO_GRADUS("persona sine cyclis pugnae: corpus totum vertitur");
    f = plastica_figura_legere(textus, ZEPHYRUM, contextus->piscina);
    CREDO_VERUM(f.successus);
    ambulator_pugna_pictura_personam_ponere(p, f.statua, NIHIL,
        ZEPHYRUM);
    matrices = (StereometriaMatrix*)piscina_allocare(contextus->piscina,
        (memoriae_index)f.statua->nodorum
            * magnitudo(StereometriaMatrix));
    statua_positura(f.statua, ZEPHYRUM, 0.0f, matrices);
    memset(&locata, ZEPHYRUM, magnitudo(locata));
    locata.statua    = f.statua;
    locata.matrices  = matrices;
    locata.locatio   = stereometria_ex_trs(
        stereometria_vector(0.0f, 0.0f, 0.0f),
        stereometria_quaternio_identitas(),
        stereometria_vector(1.0f, 1.0f, 1.0f));
    CREDO_VERUM(ambulator_pugna_pictura_personam(p, &l.a.pugna,
        &l.a.prior, m, 0.0f, &locata));
    CREDO_VERUM(locata.matrices == matrices);
    ambulator_pugna_ferire(&l.a);
    per (k = ZEPHYRUM; k < III; k++)
    {
        _quadra(&l, I);
    }
    CREDO_VERUM(l.a.pugna.athletae[ZEPHYRUM].actus == PUGNA_FERIT);
    CREDO_VERUM(ambulator_pugna_pictura_personam(p, &l.a.pugna,
        &l.a.prior, m, 0.0f, &locata));
    CREDO_VERUM(locata.matrices != matrices);
    CREDO_VERUM(locata.locatio.e[ZEPHYRUM] < 0.9999f);
    ambulator_pugna_pictura_destruere(p);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "nidos", _sectio_nidi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "corpus", _sectio_corpus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vitam", _sectio_vita, NIHIL, NIHIL, NIHIL, NIHIL },
    { "picturam", _sectio_pictura, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_pugna", SECTIONES);
}
