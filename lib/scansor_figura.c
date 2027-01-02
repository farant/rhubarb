/* scansor_figura.c - vide scansor_figura.h */

#include "scansor_figura.h"
#include <math.h>
#include <string.h>

#define ADDERE(a, b)       stereometria_addere((a), (b))
#define DEMERE(a, b)       stereometria_subtrahere((a), (b))
#define PER(a, k)          stereometria_scalare((a), (k))
#define UMERUS_SUPRA       0.16f    /* pectoris, figurae ordinariae */
#define UMERUS_ORDINARIUS  1.46f    /* supra humum */

nomen enumeratio {
    OS_CORPUS = ZEPHYRUM,
    OS_CAPUT,
    OS_BRACCHIUM,          /* sinistrum, deinde dextrum */
    OS_BRACCHIUM_DEXTRUM,
    OS_ANTEBRACCHIUM,
    OS_ANTEBRACCHIUM_DEXTRUM,
    OS_MANUS,
    OS_MANUS_DEXTRA,
    OS_FEMUR,
    OS_FEMUR_DEXTRUM,
    OS_TIBIA,
    OS_TIBIA_DEXTRA,
    OS_PES,
    OS_PES_DEXTER,
    OSSIUM
} Os;

nomen structura {
    StereometriaVector minimum;
    StereometriaVector maximum;
                   b32 plenum;
} Arca;

hic_manens constans character* constans TITULI[OSSIUM] = {
    "corpus", "caput", "bracchium_sin", "bracchium_dex",
    "antebracchium_sin", "antebracchium_dex", "manus_sin", "manus_dex",
    "crus_sin", "crus_dex", "tibia_sin", "tibia_dex", "pes_sin",
    "pes_dex"
};

/* arca verticum omnium qui os sequuntur, in quiete */
interior Arca
_arcam_metiri (
    constans ScansorFigura* f,
                       i32  os)
{
    constans Statua* s = f->statua;
               Arca  arca;
                i32  n;
                i32  k;

    memset(&arca, ZEPHYRUM, magnitudo(arca));
    per (n = ZEPHYRUM; n < s->nodorum; n++)
    {
        constans StatuaRete* rete;

        si (f->dux[n] != os || s->nodi[n].rete < ZEPHYRUM)
        {
            perge;
        }
        rete = &s->retia[s->nodi[n].rete];
        per (k = ZEPHYRUM; k < rete->partium; k++)
        {
            constans StatuaPars* pars = &s->partes[rete->pars_prima
                + k];
                            i32 v;

            per (v = ZEPHYRUM; v < pars->indicum; v++)
            {
                    constans f32* e = &s->positiones[III
                        * s->indices[pars->index_primus + v]];
              StereometriaVector p = stereometria_punctum_transformare(
                  f->quies[n], stereometria_vector(e[ZEPHYRUM], e[I],
                  e[II]), NIHIL);

                si (!arca.plenum)
                {
                    arca.minimum  = p;
                    arca.maximum  = p;
                    arca.plenum   = VERUM;
                }
                arca.minimum.x = p.x < arca.minimum.x ? p.x
                    : arca.minimum.x;
                arca.minimum.y = p.y < arca.minimum.y ? p.y
                    : arca.minimum.y;
                arca.minimum.z = p.z < arca.minimum.z ? p.z
                    : arca.minimum.z;
                arca.maximum.x = p.x > arca.maximum.x ? p.x
                    : arca.maximum.x;
                arca.maximum.y = p.y > arca.maximum.y ? p.y
                    : arca.maximum.y;
                arca.maximum.z = p.z > arca.maximum.z ? p.z
                    : arca.maximum.z;
            }
        }
    }
    redde arca;
}

/* latus trianguli rectanguli; numquam nihil */
interior f32
_cathetus (
    f32 longum,
    f32 breve)
{
    f32 q = longum * longum - breve * breve;

    redde q > 0.0025f ? (f32)sqrt((f64)q) : 0.05f;
}

interior vacuum
_corpus_computare (
    ScansorFigura* f)
{
    constans StereometriaVector* o      = f->cardines;
                  ScansorCorpus* c      = &f->corpus;
                           Arca  manus  = _arcam_metiri(f, OS_MANUS);
                           Arca  pes    = _arcam_metiri(f, OS_PES);
                            f32  solum = pes.plenum ? pes.minimum.y
                                : 0.0f;
                            f32 modus = (o[OS_BRACCHIUM].y - solum)
                                / UMERUS_ORDINARIUS;
                            f32 bracchia;
                            f32 crura;
                            f32 coxa;
                            f32 manus_supra;
                            f32 pedes_infra;
                            i32 k;

    /* pectus: inter umeros, paulo infra */
    f->cardines[OSSIUM] = stereometria_vector(0.0f, o[OS_BRACCHIUM].y
        - UMERUS_SUPRA * modus, o[OS_BRACCHIUM].z);
    c->bracchium      = stereometria_longitudo(DEMERE(
        o[OS_ANTEBRACCHIUM], o[OS_BRACCHIUM]));
    c->antebracchium  = stereometria_longitudo(DEMERE(o[OS_MANUS],
        o[OS_ANTEBRACCHIUM])) + (manus.plenum ? o[OS_MANUS].y - 0.5f
        * (manus.minimum.y + manus.maximum.y) : 0.0f);
    c->femur          = stereometria_longitudo(DEMERE(o[OS_TIBIA],
        o[OS_FEMUR]));
    c->tibia          = stereometria_longitudo(DEMERE(o[OS_PES],
        o[OS_TIBIA]));
    c->talus          = o[OS_PES].y - solum;
    c->pes            = pes.plenum ? 0.85f * (pes.maximum.z
        - o[OS_PES].z) : 0.22f * modus;
    bracchia  = c->bracchium + c->antebracchium;
    crura     = c->femur + c->tibia;
    /* genua stantis paulum flexa: humus inaequalis attingitur */
    c->statura        = o[OSSIUM].y - solum - 0.035f * crura;
    /* bracchia brevia corpus ad murum trahunt */
    c->distantia      = 0.40f * modus < 0.58f * bracchia ? 0.40f
        * modus : 0.58f * bracchia;
    coxa              = o[OS_FEMUR].y - o[OSSIUM].y;
    manus_supra       = UMERUS_SUPRA * modus + _cathetus(0.78f
        * bracchia, c->distantia);
    pedes_infra       = coxa - _cathetus(0.74f * crura, c->distantia
        - c->pes) - c->talus;
    per (k = ZEPHYRUM; k < SCANSOR_MEMBRA; k++)
    {
        f32 latus  = (k & I) ? 1.0f : -1.0f;
        b32 est    = k <= SCANSOR_MANUS_DEXTRA;
        f32 x      = o[est ? OS_BRACCHIUM : OS_FEMUR].x;

        x                        = x < 0.0f ? -x : x;
        c->radices[k][ZEPHYRUM]  = latus * x;
        c->radices[k][I]         = est ? UMERUS_SUPRA * modus : coxa;
        c->quies[k][ZEPHYRUM]    = latus * (x + 0.055f * modus);
        c->quies[k][I]           = est ? manus_supra : pedes_infra;
    }
    c->passus[ZEPHYRUM]  = 0.455f * bracchia;
    c->passus[I]         = 0.405f * crura;
    c->pedes_infra       = 0.786f * (manus_supra - pedes_infra);
    c->pendens           = UMERUS_SUPRA * modus + 0.705f * bracchia;
}

b32
scansor_figuram_legere (
      ScansorFigura* f,
    constans Statua* statua,
    constans chorda* tituli,
            Piscina* piscina)
{
    s32 ossa[OSSIUM];
    i32 k;
    i32 n;

    memset(f, ZEPHYRUM, magnitudo(*f));
    si (!statua || !tituli || statua->nodorum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    f->statua  = statua;
    f->quies   = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, (memoriae_index)statua->nodorum
        * magnitudo(StereometriaMatrix), VIII);
    f->dux     = (i32*)piscina_allocare(piscina,
        (memoriae_index)statua->nodorum * magnitudo(i32));
    si (!f->quies || !f->dux)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, f->quies);
    per (k = ZEPHYRUM; k < (i32)OSSIUM; k++)
    {
        ossa[k] = -I;
        per (n = ZEPHYRUM; n < statua->nodorum && ossa[k] < ZEPHYRUM;
             n++)
        {
            si (chorda_aequalis_literis(tituli[n], TITULI[k]))
            {
                ossa[k] = (s32)n;
            }
        }
        si (ossa[k] < ZEPHYRUM)
        {
            redde FALSUM;
        }
        f->cardines[k] = stereometria_punctum_transformare(
            f->quies[ossa[k]], stereometria_vector(0.0f, 0.0f, 0.0f),
            NIHIL);
    }
    per (n = ZEPHYRUM; n < statua->nodorum; n++)
    {
        s32 m = (s32)n;

        f->dux[n] = OS_CORPUS;
        dum (m >= ZEPHYRUM)
        {
            per (k = ZEPHYRUM; k < (i32)OSSIUM && ossa[k] != m; k++)
            {
            }
            si (k < (i32)OSSIUM)
            {
                f->dux[n] = k;
                frange;
            }
            m = statua->nodi[m].parens;
        }
    }
    _corpus_computare(f);
    redde VERUM;
}

vacuum
scansor_figuram_ponere (
      constans ScansorFigura* f,
    constans ScansorPositura* p,
          StereometriaMatrix* matrices)
{
    StereometriaMatrix motus[OSSIUM];
    StereometriaVector cervix;
    StereometriaVector sursum;
                   i32 k;
                   i32 n;

    motus[OS_CORPUS] = membrum_os_locare(p->pectus, DEMERE(p->pectus,
        p->sursum), p->frons);
    cervix = DEMERE(f->cardines[OS_CAPUT], f->cardines[OSSIUM]);
    cervix = ADDERE(p->pectus, ADDERE(PER(p->sursum, cervix.y), PER(
        p->frons, cervix.z)));
    sursum = DEMERE(p->sursum, PER(p->spectat, stereometria_productum(
        p->sursum, p->spectat)));
    motus[OS_CAPUT] = membrum_os_locare(cervix, DEMERE(cervix, sursum),
        p->spectat);
    per (k = ZEPHYRUM; k < II; k++)
    {
        constans MembrumFlexum* b      = &p->membra[k];
        constans MembrumFlexum* c      = &p->membra[SCANSOR_PES_SINISTER
            + k];
           constans ScansorPes* pes    = &p->pedes[k];
                           f32  totum  = f->corpus.antebracchium;
            StereometriaVector  carpus = stereometria_miscere(b->medium,
                b->finis, stereometria_longitudo(DEMERE(
                f->cardines[OS_MANUS], f->cardines[OS_ANTEBRACCHIUM]))
                / (totum > 0.01f ? totum : 0.01f));

        motus[OS_BRACCHIUM + k]      = membrum_os_locare(b->radix,
            b->medium, p->frons);
        motus[OS_ANTEBRACCHIUM + k]  = membrum_os_locare(b->medium,
            b->finis, p->frons);
        motus[OS_MANUS + k]          = membrum_os_locare(carpus,
            b->finis, p->frons);
        motus[OS_FEMUR + k]          = membrum_os_locare(c->radix,
            c->medium, p->frons);
        motus[OS_TIBIA + k]          = membrum_os_locare(c->medium,
            c->finis, p->frons);
        motus[OS_PES + k]            = membrum_os_locare(c->finis,
            DEMERE(c->finis, pes->sursum), pes->via);
    }
    per (k = ZEPHYRUM; k < (i32)OSSIUM; k++)
    {
        StereometriaMatrix t = stereometria_translatio(PER(
            f->cardines[k == OS_CORPUS ? OSSIUM : k], -1.0f));

        motus[k] = stereometria_multiplicare(motus[k], t);
    }
    per (n = ZEPHYRUM; n < f->statua->nodorum; n++)
    {
        matrices[n] = stereometria_multiplicare(motus[f->dux[n]],
            f->quies[n]);
    }
}
