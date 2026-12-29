/* probatio_pugna.c - certamen sine pictura: ictus, catena, fuga,
 * impressio, limaces, undae, cursus iterum actus */

#include "latina.h"
#include "constitutio.h"
#include "piscina.h"
#include "pugna.h"
#include "pugna_automaton.h"
#include "pugna_constitutio.h"
#include "pugna_mores.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

/* conclave sine undis: creaturae manu ponuntur */
interior vacuum
_conclave (
         Pugna* p,
    PugnaMores* m)
{
    *m               = pugna_mores_ordinarii();
    m->undarum_mora  = 1000.0f;
    pugna_incipere(p, m, 16.0f, 12.0f, I, VII);
}

/* @numerum gradus eadem voluntate; redde quot eventus @genus */
interior i32
_gradus (
             Pugna* p,
        PugnaMores* m,
     PugnaVoluntas  v,
               i32  numerus,
 PugnaEventusGenus  genus)
{
    i32 visi = ZEPHYRUM;
    i32 j;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        pugna_gradi(p, m, &v, PUGNA_DT);
        per (j = ZEPHYRUM; j < p->eventuum; j++)
        {
            si (p->eventus[j].genus == genus)
            {
                visi++;
            }
        }
    }
    redde visi;
}

interior PugnaVoluntas
_voluntas (
    f32 x,
    f32 z,
    b32 ictus,
    b32 saltus,
    b32 fuga)
{
    PugnaVoluntas v;

    v.x       = x;
    v.z       = z;
    v.ictus   = ictus;
    v.saltus  = saltus;
    v.fuga    = fuga;
    redde v;
}

/* limax quae nihil agit */
interior i32
_limacem_quietam (
         Pugna* p,
    PugnaMores* m,
           f32  x,
           f32  z)
{
    i32 k = pugna_creaturam_addere(p, m, PUGNA_LIMAX, 1.0f, x, z);

    p->creaturae[k].mora = 1000.0f;
    redde k;
}

interior vacuum
_sectio_motus (
    CredoContextus* c)
{
         Pugna p;
    PugnaMores m;
           f32 z;

    (vacuum)c;
    CREDO_GRADUS("cursus: celeritas summa, deinde stat");
    _conclave(&p, &m);
    (vacuum)_gradus(&p, &m, _voluntas(0.0f, 1.0f, FALSUM, FALSUM,
        FALSUM), XXX, PUGNA_EVENTUS_SALIT);
    CREDO_VERUM(p.athletae[ZEPHYRUM].vz > 6.3f
        && p.athletae[ZEPHYRUM].vz < 6.5f);
    CREDO_VERUM(p.athletae[ZEPHYRUM].z > 2.5f);
    (vacuum)_gradus(&p, &m, _voluntas(0.0f, 0.0f, FALSUM, FALSUM,
        FALSUM), XV, PUGNA_EVENTUS_SALIT);
    CREDO_VERUM(p.athletae[ZEPHYRUM].vz == 0.0f);

    CREDO_GRADUS("murus sistit");
    (vacuum)_gradus(&p, &m, _voluntas(0.0f, 1.0f, FALSUM, FALSUM,
        FALSUM), CC, PUGNA_EVENTUS_SALIT);
    CREDO_VERUM(p.athletae[ZEPHYRUM].z < 5.66f
        && p.athletae[ZEPHYRUM].z > 5.6f);

    CREDO_GRADUS("saltus: bulla tenta semel salit");
    CREDO_AEQUALIS_I32(_gradus(&p, &m, _voluntas(0.0f, 0.0f, FALSUM,
        VERUM, FALSUM), C, PUGNA_EVENTUS_SALIT), I);
    CREDO_VERUM(p.athletae[ZEPHYRUM].in_solo);

    CREDO_GRADUS("fuga: circa 4.3, deinde mora");
    _conclave(&p, &m);
    z = p.athletae[ZEPHYRUM].z;
    CREDO_AEQUALIS_I32(_gradus(&p, &m, _voluntas(0.0f, 0.0f, FALSUM,
        FALSUM, VERUM), XX, PUGNA_EVENTUS_FUGIT), I);
    z = p.athletae[ZEPHYRUM].z - z;
    CREDO_VERUM(z > 4.0f && z < 4.8f);
}

/* aucta: quot fugae gradibus @numerum bulla iterum iterumque pressa */
interior i32
_fugae_pressae (
         Pugna* p,
    PugnaMores* m,
           i32  numerus)
{
    i32 visae = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        visae += _gradus(p, m, _voluntas(0.0f, k % XL < XX ? 1.0f
            : -1.0f, FALSUM, FALSUM, k % II == ZEPHYRUM), I,
            PUGNA_EVENTUS_FUGIT);
    }
    redde visae;
}

/* altitudo summa saltus; @numerus: bulla quotiens premitur, quoties
 * casus incipit */
interior f32
_altitudo_saltus (
         Pugna* p,
    PugnaMores* m,
           i32  pressurae)
{
    PugnaAthleta* a      = &p->athletae[ZEPHYRUM];
             f32  summa  = 0.0f;
             b32  premit = VERUM;
             i32  k;

    per (k = ZEPHYRUM; k < CCC; k++)
    {
        (vacuum)_gradus(p, m, _voluntas(0.0f, 0.0f, FALSUM, premit,
            FALSUM), I, PUGNA_EVENTUS_SALIT);
        premit = FALSUM;
        summa  = a->y > summa ? a->y : summa;
        si (a->in_solo)
        {
            frange;
        }
        si (a->vy < 0.0f && pressurae > I)
        {
            pressurae--;
            premit = VERUM;
            (vacuum)_gradus(p, m, _voluntas(0.0f, 0.0f, FALSUM, FALSUM,
                FALSUM), I, PUGNA_EVENTUS_SALIT);
        }
    }
    redde summa;
}

interior vacuum
_sectio_auctus (
    CredoContextus* c)
{
           Pugna  p;
      PugnaMores  m;
    PugnaAthleta* a = &p.athletae[ZEPHYRUM];
             f32  solita;
             f32  alta;
             i32  sine;
             i32  k;

    (vacuum)c;
    CREDO_GRADUS("fugae additae sine mora continuantur");
    _conclave(&p, &m);
    sine = _fugae_pressae(&p, &m, XLV);
    _conclave(&p, &m);
    a->fugae_additae = II;
    a->fugae_paratae = II;
    CREDO_AEQUALIS_I32(sine, II);
    CREDO_AEQUALIS_I32(_fugae_pressae(&p, &m, XLV), III);
    CREDO_AEQUALIS_I32(a->fugae_paratae, ZEPHYRUM);

    CREDO_GRADUS("additae singulae redeunt, non ultra summam");
    (vacuum)_gradus(&p, &m, _voluntas(0.0f, 0.0f, FALSUM, FALSUM,
        FALSUM), XC, PUGNA_EVENTUS_FUGIT);
    CREDO_AEQUALIS_I32(a->fugae_paratae, I);
    (vacuum)_gradus(&p, &m, _voluntas(0.0f, 0.0f, FALSUM, FALSUM,
        FALSUM), CCC, PUGNA_EVENTUS_FUGIT);
    CREDO_AEQUALIS_I32(a->fugae_paratae, II);

    CREDO_GRADUS("caligae altitudinem duplicant");
    _conclave(&p, &m);
    solita            = _altitudo_saltus(&p, &m, I);
    a->saltus_auctus  = 1.0f;
    alta              = _altitudo_saltus(&p, &m, I);
    CREDO_VERUM(alta > solita * 1.9f && alta < solita * 2.1f);

    CREDO_GRADUS("saltus in aere solitus unus, pinna alterum addit");
    _conclave(&p, &m);
    CREDO_AEQUALIS_S32(m.saltus_aeris, (s32)I);
    alta = _altitudo_saltus(&p, &m, IV);
    CREDO_VERUM(alta > solita * 1.7f && alta < solita * 2.05f);
    a->saltus_additi = I;
    alta = _altitudo_saltus(&p, &m, IV);
    CREDO_VERUM(alta > solita * 2.4f && alta < solita * 3.05f);

    CREDO_GRADUS("numerus solitus nullus: sine pinna nihil in aere");
    m.saltus_aeris    = ZEPHYRUM;
    a->saltus_additi  = ZEPHYRUM;
    CREDO_VERUM(_altitudo_saltus(&p, &m, IV) < solita * 1.05f);
    m.saltus_aeris = I;
    CREDO_AEQUALIS_I32(a->saltus_usi, ZEPHYRUM);

    CREDO_GRADUS("cursus: quisque auctus celeritatem solitam addit");
    per (k = I; k <= V; k++)
    {
        _conclave(&p, &m);
        a->z              = -5.0f;
        a->cursus_auctus  = (f32)k;
        (vacuum)_gradus(&p, &m, _voluntas(0.0f, 1.0f, FALSUM, FALSUM,
            FALSUM), VI, PUGNA_EVENTUS_SALIT);
        CREDO_VERUM(a->vz > m.celeritas * (f32)(k + I) - 0.1f
            && a->vz < m.celeritas * (f32)(k + I) + 0.1f);
        (vacuum)_gradus(&p, &m, _voluntas(0.0f, 0.0f, FALSUM, FALSUM,
            FALSUM), VI, PUGNA_EVENTUS_SALIT);
        CREDO_VERUM(a->vz == 0.0f);
    }

    CREDO_GRADUS("quinquies auctus murum non transit, nec fuga");
    _conclave(&p, &m);
    a->cursus_auctus  = 5.0f;
    a->fugae_additae  = V;
    (vacuum)_gradus(&p, &m, _voluntas(1.0f, 1.0f, FALSUM, FALSUM,
        FALSUM), CC, PUGNA_EVENTUS_SALIT);
    CREDO_VERUM(a->z > 5.6f && a->z < 5.66f);
    CREDO_VERUM(a->x > 7.6f && a->x < 7.66f);
    (vacuum)_fugae_pressae(&p, &m, CC);
    CREDO_VERUM(a->z > -5.67f && a->z < 5.67f);
}

interior vacuum
_sectio_ictus (
    CredoContextus* c)
{
            Pugna p;
       PugnaMores m;
    PugnaVoluntas quies   = _voluntas(0.0f, 0.0f, FALSUM, FALSUM,
        FALSUM);
    PugnaVoluntas ferit   = _voluntas(0.0f, 0.0f, VERUM, FALSUM,
        FALSUM);
              i32 k;
              i32 percussa;

    (vacuum)c;
    CREDO_GRADUS("ictus unus: ad metam accedit, laedit, propellit");
    _conclave(&p, &m);
    k         = _limacem_quietam(&p, &m, 1.5f, 1.8f);
    percussa  = _gradus(&p, &m, ferit, II, PUGNA_EVENTUS_PERCUTIT);
    percussa  += _gradus(&p, &m, quies, XXX, PUGNA_EVENTUS_PERCUTIT);
    CREDO_AEQUALIS_I32(percussa, I);
    CREDO_AEQUALIS_S32(p.creaturae[k].vita, III);
    CREDO_VERUM(p.creaturae[k].z > 1.9f);
    CREDO_VERUM(p.athletae[ZEPHYRUM].ante_x > 0.5f);

    CREDO_GRADUS("portata brevior metam longinquam non attingit");
    per (k = ZEPHYRUM; k < II; k++)
    {
        _conclave(&p, &m);
        m.appulsus_maximus            = 0.0f;
        p.athletae[ZEPHYRUM].portata  = k ? -0.6f : 0.0f;
        (vacuum)_limacem_quietam(&p, &m, 0.0f, 2.2f);
        percussa = _gradus(&p, &m, ferit, II, PUGNA_EVENTUS_PERCUTIT);
        percussa += _gradus(&p, &m, quies, XXX, PUGNA_EVENTUS_PERCUTIT);
        CREDO_AEQUALIS_I32(percussa, I - k);
    }

    CREDO_GRADUS("sine auxilio ictus creaturam a latere non invenit");
    _conclave(&p, &m);
    m.auxilium_distantia = 0.0f;
    k = _limacem_quietam(&p, &m, 2.0f, -0.5f);
    percussa = _gradus(&p, &m, ferit, II, PUGNA_EVENTUS_PERCUTIT);
    percussa += _gradus(&p, &m, quies, XXX, PUGNA_EVENTUS_PERCUTIT);
    CREDO_AEQUALIS_I32(percussa, ZEPHYRUM);

    CREDO_GRADUS("catena trium limacem plenam partitur");
    _conclave(&p, &m);
    k         = _limacem_quietam(&p, &m, 0.0f, 2.0f);
    percussa  = ZEPHYRUM;
    {
        i32 partita = ZEPHYRUM;
        i32 j;

        per (j = ZEPHYRUM; j < XV; j++)
        {
            partita += _gradus(&p, &m, ferit, III,
                PUGNA_EVENTUS_PARTITUR);
            partita += _gradus(&p, &m, quies, III,
                PUGNA_EVENTUS_PARTITUR);
            si (partita)
            {
                frange;
            }
        }
        CREDO_AEQUALIS_I32(partita, I);
        CREDO_AEQUALIS_I32(pugna_vivae(&p), II);
        CREDO_AEQUALIS_I32(p.athletae[ZEPHYRUM].ictus, II);
        per (j = ZEPHYRUM; j < PUGNA_CREATURAE; j++)
        {
            si (p.creaturae[j].adest)
            {
                CREDO_VERUM(p.creaturae[j].scala < 0.7f);
                CREDO_AEQUALIS_S32(p.creaturae[j].vita, II);
            }
        }
    }

    CREDO_GRADUS("gelu: percutiens haeret, alia limax movetur");
    _conclave(&p, &m);
    (vacuum)_limacem_quietam(&p, &m, 0.0f, 1.6f);
    k                    = _limacem_quietam(&p, &m, 6.0f, -4.0f);
    p.creaturae[k].mora  = 0.0f;
    dum (   !_gradus(&p, &m, ferit, I, PUGNA_EVENTUS_PERCUTIT)
         && p.passus < C)
    {
        perge;
    }
    CREDO_VERUM(p.athletae[ZEPHYRUM].gelu > 0.0f);
    {
        f32 tempus  = p.athletae[ZEPHYRUM].tempus;
        f32 aliae   = p.creaturae[k].tempus;

        (vacuum)_gradus(&p, &m, quies, II, PUGNA_EVENTUS_PERCUTIT);
        CREDO_VERUM(p.athletae[ZEPHYRUM].tempus == tempus);
        CREDO_VERUM(p.creaturae[k].tempus != aliae);
    }

    CREDO_GRADUS("impressio: ex aere prope tria damna");
    _conclave(&p, &m);
    k = _limacem_quietam(&p, &m, 0.0f, 1.0f);
    (vacuum)_gradus(&p, &m, _voluntas(0.0f, 0.0f, FALSUM, VERUM,
        FALSUM), XV, PUGNA_EVENTUS_SALIT);
    CREDO_AEQUALIS_I32(_gradus(&p, &m, ferit, XL,
        PUGNA_EVENTUS_IMPRIMIT), I);
    CREDO_AEQUALIS_S32(p.creaturae[k].vita, I);
}

interior vacuum
_sectio_limax (
    CredoContextus* c)
{
            Pugna p;
       PugnaMores m;
    PugnaVoluntas quies   = _voluntas(0.0f, 0.0f, FALSUM, FALSUM,
        FALSUM);
              i32 k;
              i32 gradus;
              i32 admonitio  = ZEPHYRUM;
              i32 vulnus     = ZEPHYRUM;

    (vacuum)c;
    CREDO_GRADUS("limax ante ictum admonet, semel laedit");
    _conclave(&p, &m);
    k = pugna_creaturam_addere(&p, &m, PUGNA_LIMAX, 1.0f, 0.0f, 2.0f);
    per (gradus = I; gradus < DC && !vulnus; gradus++)
    {
        i32 j;

        pugna_gradi(&p, &m, &quies, PUGNA_DT);
        per (j = ZEPHYRUM; j < p.eventuum; j++)
        {
            si (p.eventus[j].genus == PUGNA_EVENTUS_ADMONET)
            {
                admonitio = gradus;
            }
            si (p.eventus[j].genus == PUGNA_EVENTUS_LAEDITUR)
            {
                vulnus = gradus;
            }
        }
    }
    CREDO_VERUM(admonitio > ZEPHYRUM && vulnus > ZEPHYRUM);
    CREDO_VERUM(vulnus - admonitio >= XXX);
    CREDO_AEQUALIS_S32(p.athletae[ZEPHYRUM].vita, IV);
    CREDO_VERUM(p.athletae[ZEPHYRUM].tutum > 0.0f);

    CREDO_GRADUS("fuga per impetum tuta est");
    _conclave(&p, &m);
    m.fuga_tempus = 100.0f;
    k = pugna_creaturam_addere(&p, &m, PUGNA_LIMAX, 1.0f, 0.0f, 1.0f);
    m.fuga_celeritas = 0.0f;
    CREDO_AEQUALIS_I32(_gradus(&p, &m, _voluntas(0.0f, 0.0f, FALSUM,
        FALSUM, VERUM), CCC, PUGNA_EVENTUS_LAEDITUR), ZEPHYRUM);
    CREDO_VERUM(p.creaturae[k].adest);

    CREDO_GRADUS("athleta quietus tandem perdit");
    m = pugna_mores_ordinarii();
    pugna_incipere(&p, &m, 16.0f, 12.0f, I, III);
    CREDO_AEQUALIS_I32(_gradus(&p, &m, quies, 7200u,
        PUGNA_EVENTUS_CECIDIT), I);
    CREDO_VERUM(p.exitus == PUGNA_PERDITA);
}

interior vacuum
_sectio_spora (
    CredoContextus* c)
{
            Pugna p;
       PugnaMores m;
    PugnaVoluntas quies      = _voluntas(0.0f, 0.0f, FALSUM, FALSUM,
        FALSUM);
              i32 gradus;
              i32 k;
              i32 admonitio  = ZEPHYRUM;
              i32 vulnus     = ZEPHYRUM;
              i32 simul      = ZEPHYRUM;
              f32 initium;

    (vacuum)c;
    CREDO_GRADUS("spora retro nititur, deinde ferit; duae simul summa");
    _conclave(&p, &m);
    per (k = ZEPHYRUM; k < V; k++)
    {
        CREDO_VERUM(pugna_creaturam_addere(&p, &m, PUGNA_SPORA, 0.85f,
            (f32)k - 2.0f, 4.0f) != PUGNA_NEMO);
    }
    per (gradus = I; gradus < DC && !vulnus; gradus++)
    {
        i32 oppugnant = ZEPHYRUM;

        pugna_gradi(&p, &m, &quies, PUGNA_DT);
        per (k = ZEPHYRUM; k < p.eventuum; k++)
        {
            si (   p.eventus[k].genus == PUGNA_EVENTUS_ADMONET
                && !admonitio)
            {
                admonitio = gradus;
            }
            si (p.eventus[k].genus == PUGNA_EVENTUS_LAEDITUR)
            {
                vulnus = gradus;
            }
        }
        per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
        {
            si (   p.creaturae[k].adest
                && (p.creaturae[k].motus == PUGNA_ADMONET
                    || p.creaturae[k].motus == PUGNA_IRRUIT))
            {
                oppugnant++;
            }
        }
        simul = oppugnant > simul ? oppugnant : simul;
    }
    CREDO_VERUM(admonitio > ZEPHYRUM && vulnus >= admonitio + XXXV);
    CREDO_AEQUALIS_I32(simul, II);

    CREDO_GRADUS("ultima fugit, sola nata non fugit");
    _conclave(&p, &m);
    m.spora_conspectus = 0.0f;           /* mites manent */
    (vacuum)pugna_creaturam_addere(&p, &m, PUGNA_SPORA, 0.85f, 0.0f,
        2.0f);
    pugna_gradi(&p, &m, &quies, PUGNA_DT);
    CREDO_VERUM(p.creaturae[ZEPHYRUM].motus == PUGNA_AMBULAT);
    k = pugna_creaturam_addere(&p, &m, PUGNA_SPORA, 0.85f, 1.0f, 2.0f);
    p.creaturae[k].adest = FALSUM;
    pugna_gradi(&p, &m, &quies, PUGNA_DT);
    CREDO_VERUM(p.creaturae[ZEPHYRUM].motus == PUGNA_TIMET);
    initium = p.creaturae[ZEPHYRUM].z;
    CREDO_AEQUALIS_I32(_gradus(&p, &m, quies, LX,
        PUGNA_EVENTUS_ADMONET), ZEPHYRUM);
    CREDO_VERUM(p.creaturae[ZEPHYRUM].z > initium + 1.0f);

    CREDO_GRADUS("mites simul vertuntur; mitis non oppugnat");
    _conclave(&p, &m);
    (vacuum)pugna_creaturam_addere(&p, &m, PUGNA_SPORA, 0.85f, 0.0f,
        4.0f);
    (vacuum)pugna_creaturam_addere(&p, &m, PUGNA_SPORA, 0.85f, 5.0f,
        5.0f);
    CREDO_AEQUALIS_I32(_gradus(&p, &m, quies, II,
        PUGNA_EVENTUS_MUTATUR), I);
    CREDO_VERUM(p.creaturae[ZEPHYRUM].motus == PUGNA_MUTATUR);
    CREDO_VERUM(p.creaturae[I].motus == PUGNA_MUTATUR);
    CREDO_AEQUALIS_I32(_gradus(&p, &m, quies, LX,
        PUGNA_EVENTUS_ADMONET), ZEPHYRUM);
    (vacuum)_gradus(&p, &m, quies, XV, PUGNA_EVENTUS_ADMONET);
    CREDO_VERUM(p.creaturae[ZEPHYRUM].irata && p.creaturae[I].irata);

    CREDO_GRADUS("ultima irata primum mitis fit, deinde fugit");
    p.creaturae[I].adest = FALSUM;
    CREDO_AEQUALIS_I32(_gradus(&p, &m, quies, CC,
        PUGNA_EVENTUS_REVERTITUR), I);
    CREDO_FALSUM(p.creaturae[ZEPHYRUM].irata);
    CREDO_VERUM(p.creaturae[ZEPHYRUM].motus == PUGNA_TIMET);
}

interior vacuum
_sectio_donum (
    CredoContextus* c)
{
            Pugna p;
       PugnaMores m;
    PugnaVoluntas quies = _voluntas(0.0f, 0.0f, FALSUM, FALSUM,
        FALSUM);

    (vacuum)c;
    CREDO_GRADUS("mors cor relinquit; vulneratus solus capit");
    _conclave(&p, &m);
    m.doni_sors    = 1.0f;
    m.spora_vita   = I;
    m.oppugnantes  = ZEPHYRUM;
    (vacuum)pugna_creaturam_addere(&p, &m, PUGNA_SPORA, 0.85f, 0.0f,
        1.2f);
    CREDO_AEQUALIS_I32(_gradus(&p, &m, _voluntas(0.0f, 0.0f, VERUM,
        FALSUM, FALSUM), XXX, PUGNA_EVENTUS_DONUM), I);
    CREDO_VERUM(p.dona[ZEPHYRUM].adest);
    p.athletae[ZEPHYRUM].x = p.dona[ZEPHYRUM].x;
    p.athletae[ZEPHYRUM].z = p.dona[ZEPHYRUM].z;
    CREDO_AEQUALIS_I32(_gradus(&p, &m, quies, X,
        PUGNA_EVENTUS_SANAT), ZEPHYRUM);
    p.athletae[ZEPHYRUM].vita = II;
    CREDO_AEQUALIS_I32(_gradus(&p, &m, quies, X,
        PUGNA_EVENTUS_SANAT), I);
    CREDO_AEQUALIS_S32(p.athletae[ZEPHYRUM].vita, III);
    CREDO_FALSUM(p.dona[ZEPHYRUM].adest);

    CREDO_GRADUS("cor neglectum evanescit; sors nulla nihil dat");
    p.dona[ZEPHYRUM].adest   = VERUM;
    p.dona[ZEPHYRUM].x       = 5.0f;
    p.dona[ZEPHYRUM].tempus  = 0.5f;
    (vacuum)_gradus(&p, &m, quies, XL, PUGNA_EVENTUS_SANAT);
    CREDO_FALSUM(p.dona[ZEPHYRUM].adest);
}

interior vacuum
_sectio_cursus (
    CredoContextus* c)
{
         Pugna p;
         Pugna q;
    PugnaMores m = pugna_mores_ordinarii();
           i32 k;
           i32 undae      = ZEPHYRUM;
           i32 discrimen  = ZEPHYRUM;

    (vacuum)c;
    CREDO_GRADUS("automaton undas omnes vincit");
    m.vita = L;
    pugna_incipere(&p, &m, 16.0f, 12.0f, I, XLII);
    CREDO_VERUM(pugna_capsam_addere(&p, 4.0f, 2.0f, 1.5f, 1.5f));
    pugna_incipere(&q, &m, 16.0f, 12.0f, I, XLII);
    CREDO_VERUM(pugna_capsam_addere(&q, 4.0f, 2.0f, 1.5f, 1.5f));
    per (k = ZEPHYRUM; k < 18000u && p.exitus == PUGNA_PUGNATUR; k++)
    {
        PugnaVoluntas v = pugna_automaton_voluntas(&p, ZEPHYRUM);
                  i32 j;

        pugna_gradi(&p, &m, &v, PUGNA_DT);
        pugna_gradi(&q, &m, &v, PUGNA_DT);
        si (pugna_signatura(&p) != pugna_signatura(&q))
        {
            discrimen++;
        }
        per (j = ZEPHYRUM; j < p.eventuum; j++)
        {
            si (p.eventus[j].genus == PUGNA_EVENTUS_UNDA)
            {
                undae++;
            }
        }
    }
    CREDO_VERUM(p.exitus == PUGNA_VICTA);
    CREDO_AEQUALIS_I32(undae, IV);

    CREDO_GRADUS("cursus idem idem dat, in omni machina");
    CREDO_AEQUALIS_I32(discrimen, ZEPHYRUM);
    imprimere("  gradus %u, vita %d, signatura %u\n", p.passus,
        p.athletae[ZEPHYRUM].vita, pugna_signatura(&p));
}

interior vacuum
_sectio_constitutio (
    CredoContextus* c)
{
          Constitutio* tabula = constitutio_creare(c->piscina);
    ConstitutioAuctor  auctor;
     ConstitutioCausa  causa;
           PugnaMores  m      = pugna_mores_ordinarii();

    CREDO_GRADUS("mores in tabula communi");
    causa.textus[ZEPHYRUM] = '\0';
    si (!pugna_constitutio_instituere(tabula, &m, &causa))
    {
        imprimere("  causa: %s\n", causa.textus);
        CREDO_VERUM(FALSUM);
        redde;
    }
    (vacuum)constitutio_ligata_scribere(tabula, VERUM);
    CREDO_VERUM(m.ictus[II].damnum == II);
    memset(&auctor, ZEPHYRUM, magnitudo(auctor));
    auctor.auctor = chorda_ex_literis("probatio", c->piscina);
    CREDO_VERUM(constitutio_ponere(tabula, CONSTITUTIO_MANUS, &auctor,
        "pugna.ictus.tertius.damnum", constitutio_valor_numerus(IX),
        &causa));
    (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
    CREDO_AEQUALIS_S32(m.ictus[II].damnum, IX);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "motus", _sectio_motus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "auctus", _sectio_auctus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ictus", _sectio_ictus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "limax", _sectio_limax, NIHIL, NIHIL, NIHIL, NIHIL },
    { "spora", _sectio_spora, NIHIL, NIHIL, NIHIL, NIHIL },
    { "donum", _sectio_donum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursus", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constitutio", _sectio_constitutio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("pugna", SECTIONES);
}
