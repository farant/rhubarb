/* probatio_ambulator_gigas.c - gigas rarus in mundo ambulatoris: ubi
 * iaceat, quando surgat et desistat, quid victus relinquat */
#include "latina.h"
#include "ambulator_gigas.h"
#include "ambulator_pugna.h"
#include "ambulator_silva.h"
#include "gigas_pictura.h"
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
                 GigasMores gigantis;
     AmbulatorGigantesMores gigantes;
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

interior b32
_locus_verus (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    redde ambulator_gigantis_locus_aptus(
        (constans TerrenumRegio*)contextus, x, z);
}

/* gigantes ubique, limaces nusquam */
interior vacuum
_incipere (
      Ludus* l,
    Piscina* piscina)
{
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->mores          = pugna_mores_ordinarii();
    l->gigantis       = gigas_mores_ordinarii();
    l->gigantes       = ambulator_gigantes_mores_ordinarii();
    l->gigantes.pars  = 1.0f;
    mundus_lusor_initiare(&l->lusor, NIHIL);
    mundus_lusor_solum_ponere(&l->lusor, _campus(piscina));
    (vacuum)mundus_lusor_ponere(&l->lusor, 0.0f, 0.0f);
    ambulator_pugna_incipere(&l->a, &l->mores, VII);
    l->q.mores           = &l->mores;
    l->q.solum           = l->lusor.mundus.solum;
    l->q.aptus           = _nusquam;
    l->q.licet           = VERUM;
    l->q.secundae        = QUADRUM;
    l->q.gigantis        = &l->gigantis;
    l->q.gigantes        = &l->gigantes;
    l->q.gigantis_aptus  = _ubique;
}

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

/* persona ab gigante @distantia secundum x, ad medium campi */
interior vacuum
_personam_ponere (
    Ludus* l,
      f32  distantia)
{
    constans PugnaCreatura* c = &l->a.pugna.creaturae[
        l->a.gigas.gigas.index];

    l->lusor.corpus.x = c->x + (c->x > 0.0f ? -distantia : distantia);
    l->lusor.corpus.z = c->z;
}

interior vacuum
_sectio_locus (
    CredoContextus* contextus)
{
     TerrenumRegio r  = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    AmbulatorGigas g;
             Nidus nidi[C];
               i32 omnes;
               i32 pauci;
               i32 k;

    (vacuum)contextus;
    CREDO_GRADUS("loci: sicci, plani, extra silvam");
    ambulator_gigas_incipere(&g, VII);
    g.nidi.mores.pars = 1.0f;
    omnes = nidi_quaerere(&g.nidi, 0.0f, 0.0f, 0.0f, 900.0f,
        _locus_verus, &r, nidi, C);
    CREDO_VERUM(omnes > ZEPHYRUM);
    per (k = ZEPHYRUM; k < omnes; k++)
    {
        CREDO_VERUM(terrenum_clivus(&r, nidi[k].x, nidi[k].z) < 0.3f);
        CREDO_VERUM(terrenum_silva(&r, nidi[k].x, nidi[k].z) < 0.4f);
        CREDO_VERUM(terrenum_altitudo(&r, nidi[k].x, nidi[k].z)
            > terrenum_aqua_loci(&r, nidi[k].x, nidi[k].z));
    }

    CREDO_GRADUS("raritas mos est: pars minor, pauciores; nulla, nulli");
    g.nidi.mores.pars = 0.3f;
    pauci = nidi_quaerere(&g.nidi, 0.0f, 0.0f, 0.0f, 900.0f,
        _locus_verus, &r, nidi, C);
    CREDO_VERUM(pauci < omnes);
    g.nidi.mores.pars = 0.0f;
    CREDO_AEQUALIS_I32(nidi_quaerere(&g.nidi, 0.0f, 0.0f, 0.0f, 900.0f,
        _locus_verus, &r, nidi, C), ZEPHYRUM);
}

interior vacuum
_sectio_somnus (
    CredoContextus* contextus)
{
            Ludus  l;
            Gigas* g = &l.a.gigas.gigas;
     PugnaAthleta* p = &l.a.pugna.athletae[ZEPHYRUM];
              i32  k;

    CREDO_GRADUS("unus iacet, nec limax numeratur nec certamen est");
    _incipere(&l, contextus->piscina);
    _quadra(&l, CXX);
    CREDO_VERUM(g->adest);
    CREDO_VERUM(g->actus == GIGAS_DORMIT);
    CREDO_AEQUALIS_I32(ambulator_pugna_limaces(&l.a), ZEPHYRUM);
    CREDO_FALSUM(ambulator_pugna_pugnatur(&l.a));

    CREDO_GRADUS("procul dormit, prope surgit");
    CREDO_VERUM(g->visus > AMBULATOR_GIGANTIS_VISUS);
    _personam_ponere(&l, g->visus + 2.0f);
    _quadra(&l, CXX);
    CREDO_VERUM(g->actus == GIGAS_DORMIT);
    _personam_ponere(&l, 8.0f);
    _quadra(&l, II);
    CREDO_VERUM(g->actus == GIGAS_SURGIT);
    CREDO_VERUM(ambulator_pugna_pugnatur(&l.a));

    CREDO_GRADUS("persona fugiente desistit et vitam recuperat");
    _quadra(&l, CC);
    CREDO_VERUM(gigas_quatere(g, &l.a.pugna, X, 0.0f));
    _personam_ponere(&l, g->visus_finis + 3.0f);
    per (k = ZEPHYRUM; k < 900 && g->actus != GIGAS_DORMIT; k++)
    {
        _quadra(&l, I);
    }
    _quadra(&l, II);
    CREDO_VERUM(g->actus == GIGAS_DORMIT);
    CREDO_AEQUALIS_S32(g->vita, g->vita_summa);
    CREDO_FALSUM(ambulator_pugna_pugnatur(&l.a));

    CREDO_GRADUS("persona sine cordibus: considit, nec statim surgit");
    _personam_ponere(&l, 5.0f);
    p->vita = I;
    per (k = ZEPHYRUM; k < 3600 && p->actus != PUGNA_IACET; k++)
    {
        _quadra(&l, I);
    }
    CREDO_VERUM(p->actus == PUGNA_IACET);
    _quadra(&l, CC);
    CREDO_VERUM(p->actus == PUGNA_LIBER);
    CREDO_VERUM(g->actus == GIGAS_DORMIT);
}

interior vacuum
_sectio_finis (
    CredoContextus* contextus)
{
    Ludus  l;
    Gigas* g = &l.a.gigas.gigas;
      s32  cella_x;
      s32  cella_z;
      i32  dona = ZEPHYRUM;
      i32  k;

    CREDO_GRADUS("victus: corda relinquit, cadaver manet, nidus vacat");
    _incipere(&l, contextus->piscina);
    _quadra(&l, I);
    CREDO_VERUM(g->adest);
    cella_x = l.a.gigas.cella_x;
    cella_z = l.a.gigas.cella_z;
    _personam_ponere(&l, 9.0f);
    _quadra(&l, CCC);
    l.q.licet = FALSUM;
    per (k = ZEPHYRUM; k < 600 && !g->cecidit; k++)
    {
        (vacuum)gigas_quatere(g, &l.a.pugna, C, 0.0f);
        _quadra(&l, I);
    }
    CREDO_VERUM(g->cecidit);
    per (k = ZEPHYRUM; k < PUGNA_DONA; k++)
    {
        dona += l.a.pugna.dona[k].adest ? I : ZEPHYRUM;
    }
    CREDO_VERUM(dona >= III);
    CREDO_VERUM(nidi_vastatus(&l.a.gigas.nidi, cella_x, cella_z));
    CREDO_FALSUM(ambulator_pugna_pugnatur(&l.a));
    _quadra(&l, 600);
    CREDO_VERUM(g->adest);
    CREDO_FALSUM(ambulator_gigas_agitur(&l.a.gigas));

    CREDO_GRADUS("purgatio et eum tollit");
    ambulator_pugna_purgare(&l.a, &l.lusor);
    CREDO_FALSUM(g->adest);
    CREDO_AEQUALIS_I32(pugna_vivae(&l.a.pugna), ZEPHYRUM);

    CREDO_GRADUS("sine moribus gigas nullus");
    _incipere(&l, contextus->piscina);
    l.q.gigantis = NIHIL;
    _quadra(&l, CXX);
    CREDO_FALSUM(g->adest);

    CREDO_GRADUS("limaces gigantem vitant");
    _incipere(&l, contextus->piscina);
    l.q.aptus = _ubique;
    _quadra(&l, I);
    CREDO_VERUM(ambulator_pugna_limaces(&l.a) > ZEPHYRUM);
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &l.a.pugna.creaturae[k];
        constans PugnaCreatura* b = &l.a.pugna.creaturae[g->index];

        si (c->adest && !c->aliena)
        {
            CREDO_VERUM((c->x - b->x) * (c->x - b->x)
                + (c->z - b->z) * (c->z - b->z) > 20.0f * 20.0f);
        }
    }
}

/* oculus leniter recedit et redit; ictus eum quatiunt */
interior vacuum
_sectio_oculus (
    CredoContextus* contextus)
{
             Ludus  l;
             Gigas* g = &l.a.gigas.gigas;
    AmbulatorGigas* a = &l.a.gigas;
               f32  prior;
               f32  tremor   = 0.0f;
               b32  lenis    = VERUM;
               b32  crescit  = VERUM;
               i32  k;

    CREDO_GRADUS("moles: corpus bis tantum, longius videt");
    _incipere(&l, contextus->piscina);
    _quadra(&l, II);
    CREDO_VERUM(g->adest);
    CREDO_F32_PROXIMUS(a->mores.altitudo, 2.0f * l.gigantis.altitudo,
        0.001f);
    CREDO_F32_PROXIMUS(l.a.pugna.creaturae[g->index].scala,
        0.58f * a->mores.altitudo, 0.001f);
    CREDO_VERUM(g->visus_finis > AMBULATOR_GIGANTIS_FINIS);
    CREDO_F32_PROXIMUS(ambulator_gigantis_recessus(a), 0.0f, 0.0001f);

    CREDO_GRADUS("vigilante recedit sine saltu");
    _personam_ponere(&l, 9.0f);
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        prior = ambulator_gigantis_recessus(a);
        _quadra(&l, I);
        crescit  = crescit && ambulator_gigantis_recessus(a) >= prior;
        lenis    = lenis
            && ambulator_gigantis_recessus(a) - prior < 0.02f;
    }
    CREDO_VERUM(crescit);
    CREDO_VERUM(lenis);
    CREDO_F32_PROXIMUS(ambulator_gigantis_recessus(a), 1.0f, 0.0001f);

    CREDO_GRADUS("ictus quatiunt, deinde quies");
    per (k = ZEPHYRUM; k < 900; k++)
    {
        _quadra(&l, I);
        l.a.pugna.athletae[ZEPHYRUM].vita = V;
        tremor = a->tremor > tremor ? a->tremor : tremor;
    }
    CREDO_VERUM(tremor > 0.05f);
    CREDO_VERUM(tremor < 0.5f);

    CREDO_GRADUS("persona procul: redit");
    _personam_ponere(&l, g->visus_finis + 3.0f);
    _quadra(&l, 900);
    CREDO_VERUM(g->actus == GIGAS_DORMIT);
    CREDO_F32_PROXIMUS(ambulator_gigantis_recessus(a), 0.0f, 0.0001f);
    CREDO_VERUM(a->tremor < 0.002f);
}

/* sine plagulis GLB: formae simplices */
interior vacuum
_sectio_pictura (
    CredoContextus* contextus)
{
                    Ludus  l;
            StatuaFructus  nullus;
             GigasPictura* p;
            StatuaLocatae* index = statua_locatae_creare(
                contextus->piscina, 720);
    StatuaLocatarumNumeri numeri;

    memset(&nullus, ZEPHYRUM, magnitudo(nullus));
    p = gigas_pictura_creare(contextus->piscina, &nullus, &nullus);
    CREDO_NON_NIHIL(p);
    CREDO_NON_NIHIL(index);
    si (!p || !index)
    {
        redde;
    }

    CREDO_GRADUS("ante initium nihil; dormiens corpus unum");
    gigas_picturam_locare(p, index, 0.5f, 0.0f);
    statua_locatae_numeri(index, &numeri);
    CREDO_AEQUALIS_I32(numeri.numerus, ZEPHYRUM);
    _incipere(&l, contextus->piscina);
    _quadra(&l, I);
    gigas_picturam_incipere(p, &l.a.gigas.gigas, &l.a.pugna);
    CREDO_VERUM(gigas_picturae_parata(p));
    gigas_picturam_locare(p, index, 0.5f, 0.0f);
    statua_locatae_numeri(index, &numeri);
    CREDO_AEQUALIS_I32(numeri.numerus, I);

    CREDO_GRADUS("unda in campo aperto tota pingitur");
    l.a.gigas.gigas.undae[ZEPHYRUM].adest   = VERUM;
    l.a.gigas.gigas.undae[ZEPHYRUM].x       = 0.0f;
    l.a.gigas.gigas.undae[ZEPHYRUM].z       = 0.0f;
    l.a.gigas.gigas.undae[ZEPHYRUM].tempus  = 1.0f;
    l.a.gigas.gigas.undae[ZEPHYRUM].radius  = 10.0f;
    gigas_picturam_gradui(p, &l.a.gigas.gigas, &l.a.pugna,
        &l.gigantis);
    statua_locatae_vacare(index);
    gigas_picturam_locare(p, index, 1.0f, 0.1f);
    statua_locatae_numeri(index, &numeri);
    CREDO_VERUM(numeri.numerus > LX);

    CREDO_GRADUS("dimissus non pingitur");
    gigas_picturam_dimittere(p);
    statua_locatae_vacare(index);
    gigas_picturam_locare(p, index, 1.0f, 0.2f);
    statua_locatae_numeri(index, &numeri);
    CREDO_AEQUALIS_I32(numeri.numerus, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "locum", _sectio_locus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "somnum", _sectio_somnus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "finem", _sectio_finis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "oculum", _sectio_oculus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "picturam", _sectio_pictura, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_gigas", SECTIONES);
}
