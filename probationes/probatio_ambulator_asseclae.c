/* probatio_ambulator_asseclae.c - comites in mundo aperto: sequuntur,
 * in ripa exspectant, longe relicti redeunt, limaces vincunt */
#include "latina.h"
#include "ambulator_pugna.h"
#include "credo.h"
#include "piscina.h"
#include <math.h>
#include <string.h>

/* campus planus CLX x CLX unitatum, origo (-80, -80); fluvius per
 * totam latitudinem, z 10 .. 20 */
#define CELLAE_LATERIS  (CLX * MUNDUS_CELLAE_PER_UNITATEM)
#define QUADRUM         (1.0f / 60.0f)
#define RIPA            10.0f
#define RIPA_ALTERA     20.0f
#define COMITUM         VIII

nomen structura {
             AmbulatorPugna a;
                MundusLusor lusor;
                 PugnaMores mores;
                   Peculium peculium;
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
    memset(s->genera + (memoriae_index)CELLAE_LATERIS * XC
        * MUNDUS_CELLAE_PER_UNITATEM, MUNDUS_SOLUM_AQUA,
        (memoriae_index)CELLAE_LATERIS * X * MUNDUS_CELLAE_PER_UNITATEM);
    redde s;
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
    Piscina* piscina)
{
    i32 k;

    memset(l, ZEPHYRUM, magnitudo(*l));
    l->mores = pugna_mores_ordinarii();
    mundus_lusor_initiare(&l->lusor, NIHIL);
    mundus_lusor_solum_ponere(&l->lusor, _campus(piscina));
    (vacuum)mundus_lusor_ponere(&l->lusor, 0.0f, 0.0f);
    ambulator_pugna_incipere(&l->a, &l->mores, VII);
    peculium_incipere(&l->peculium, ZEPHYRUM);
    l->peculium.res[PECULIUM_ASSECLA] = (s32)COMITUM;
    per (k = ZEPHYRUM; k < COMITUM; k++)
    {
        l->peculium.formae[k] = (AsseclaForma)(k % ASSECLAE_FORMAE);
    }
    l->q.mores      = &l->mores;
    l->q.solum      = l->lusor.mundus.solum;
    l->q.aptus      = _nusquam;
    l->q.licet      = VERUM;
    l->q.secundae   = QUADRUM;
    l->q.peculium   = &l->peculium;
    l->q.celeritas  = MUNDUS_CELERITAS_CURSUS;
}

/* certamen et comites; @movetur: et mundus */
interior vacuum
_quadra (
    Ludus* l,
      i32  numerus,
      b32  movetur)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        (vacuum)ambulator_pugna_curare(&l->a, &l->lusor, &l->q);
        si (movetur)
        {
            mundus_lusor_gradi(&l->lusor, QUADRUM);
        }
    }
}

/* comes a persona remotissimus */
interior f32
_distantia_maxima (
    constans Ludus* l)
{
    constans Asseclae* a    = &l->a.asseclae.asseclae;
                  f32  max  = 0.0f;
                  i32  k;

    per (k = ZEPHYRUM; k < a->numerus; k++)
    {
        f32 x = a->comites[k].x - l->lusor.corpus.x;
        f32 z = a->comites[k].z - l->lusor.corpus.z;
        f32 d = (f32)sqrt((f64)(x * x + z * z));

        max = d > max ? d : max;
    }
    redde max;
}

interior vacuum
_sectio_sequuntur (
    CredoContextus* contextus)
{
            Ludus  l;
     MundusAuctus  auctus;
              f32  pessimum = 0.0f;
              i32  k;

    CREDO_GRADUS("tot adsunt quot emuntur, formis suis");
    _incipere(&l, contextus->piscina);
    _quadra(&l, LX, VERUM);
    CREDO_AEQUALIS_I32(l.a.asseclae.asseclae.numerus, COMITUM);
    CREDO_VERUM(l.a.asseclae.asseclae.comites[I].forma
        == ASSECLA_SPINA);
    CREDO_VERUM(_distantia_maxima(&l) < 6.0f);

    CREDO_GRADUS("currentem sequuntur, etiam calceis celerem");
    memset(&auctus, ZEPHYRUM, magnitudo(auctus));
    auctus.cursus = 0.6f;
    mundus_corpus_augere(&l.lusor.corpus, &auctus);
    l.q.celeritas                         = MUNDUS_CELERITAS_CURSUS
        * 1.6f;
    l.lusor.cursus_clavis                 = VERUM;
    l.lusor.tentae[MUNDUS_LUSOR_SURSUM]   = VERUM;
    per (k = ZEPHYRUM; k < CCXL; k++)
    {
        _quadra(&l, I, VERUM);
        si (k > LX && _distantia_maxima(&l) > pessimum)
        {
            pessimum = _distantia_maxima(&l);
        }
    }
    CREDO_VERUM(l.lusor.corpus.celeritas > 14.0f);
    CREDO_VERUM(pessimum < 12.0f);

    CREDO_GRADUS("sine peculio nulli");
    _incipere(&l, contextus->piscina);
    l.q.peculium = NIHIL;
    _quadra(&l, LX, VERUM);
    CREDO_AEQUALIS_I32(l.a.asseclae.asseclae.numerus, ZEPHYRUM);
}

interior vacuum
_sectio_ripa (
    CredoContextus* contextus)
{
                Ludus  l;
    constans Asseclae* a = &l.a.asseclae.asseclae;
                  i32  j;
                  i32  k;
                  b32  sicci = VERUM;

    CREDO_GRADUS("persona natat: comites in ripa manent");
    _incipere(&l, contextus->piscina);
    _quadra(&l, LX, FALSUM);
    l.q.licet = FALSUM;
    per (j = ZEPHYRUM; j < CCXL; j++)
    {
        l.lusor.corpus.z = 0.1f * (f32)j;
        _quadra(&l, I, FALSUM);
        per (k = ZEPHYRUM; k < a->numerus; k++)
        {
            sicci = sicci && a->comites[k].z < RIPA
                && a->comites[k].actus != ASSECLA_REDIT;
        }
    }
    CREDO_VERUM(sicci);

    CREDO_GRADUS("in ripa altera stat: ad eam saliunt");
    l.lusor.corpus.z  = 25.0f;
    l.q.licet         = VERUM;
    _quadra(&l, CXX, FALSUM);
    per (k = ZEPHYRUM; k < a->numerus; k++)
    {
        CREDO_VERUM(a->comites[k].z > RIPA_ALTERA);
        CREDO_F32_PROXIMUS(a->comites[k].y, 0.0f, 0.01f);
    }

    CREDO_GRADUS("procul lata: iuxta eam nascuntur");
    l.lusor.corpus.x  = -70.0f;
    l.lusor.corpus.z  = -70.0f;
    _quadra(&l, II, FALSUM);
    CREDO_VERUM(_distantia_maxima(&l) < 6.0f);
}

interior vacuum
_sectio_pugna (
    CredoContextus* contextus)
{
    Ludus l;
      i32 limax;
      i32 k;

    CREDO_GRADUS("limacem sine persona vincunt");
    _incipere(&l, contextus->piscina);
    _quadra(&l, XXX, FALSUM);
    limax = pugna_creaturam_addere(&l.a.pugna, &l.mores, PUGNA_LIMAX,
        1.0f, 3.0f, 0.0f);
    CREDO_NECESSE(limax != PUGNA_NEMO);
    per (k = ZEPHYRUM; k < DC && pugna_vivae(&l.a.pugna) > ZEPHYRUM;
        k++)
    {
        _quadra(&l, I, FALSUM);
    }
    CREDO_AEQUALIS_I32(pugna_vivae(&l.a.pugna), ZEPHYRUM);

    CREDO_GRADUS("purgata pugna novi nascuntur");
    ambulator_pugna_purgare(&l.a, &l.lusor);
    CREDO_AEQUALIS_I32(l.a.asseclae.asseclae.numerus, ZEPHYRUM);
    _quadra(&l, II, FALSUM);
    CREDO_AEQUALIS_I32(l.a.asseclae.asseclae.numerus, COMITUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "sequuntur", _sectio_sequuntur, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ripa", _sectio_ripa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pugna", _sectio_pugna, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_asseclae", SECTIONES);
}
