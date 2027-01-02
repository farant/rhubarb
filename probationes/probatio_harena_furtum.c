/* probatio_harena_furtum.c - furtum: mappae, viae, latebra, pipitus,
 * custodes, corvus, automaton */

#include "latina.h"
#include "credo.h"
#include "harena_furtum.h"
#include "piscina.h"
#include <stdio.h>
#include <string.h>

nomen structura {
     HarenaFurtum f;
            Pugna pugna;
       PugnaMores mores;
    PugnaVoluntas v;
} Res;

interior Res*
_parare (
    CredoContextus* c,
               i64  semen,
               i32  circuitus)
{
    Res* r = (Res*)piscina_allocare_ordinatum(c->piscina, magnitudo(*r),
        VIII);

    memset(r, ZEPHYRUM, magnitudo(*r));
    r->mores = pugna_mores_ordinarii();
    harena_furtum_incipere(&r->f, &r->pugna, &r->mores, semen,
        circuitus);
    redde r;
}

interior vacuum
_gradus (
    Res* r,
    i32  numerus)
{
    dum (numerus--)
    {
        harena_furtum_gradi(&r->f, &r->pugna, &r->mores, &r->v);
    }
}

interior vacuum
_ponere (
    Res* r,
    f32  x,
    f32  z)
{
    r->pugna.athletae[ZEPHYRUM].x  = x;
    r->pugna.athletae[ZEPHYRUM].z  = z;
    r->f.vx                        = 0.0f;
    r->f.vz                        = 0.0f;
}

interior vacuum
_custodem_ponere (
    Res* r,
    i32  k,
    f32  x,
    f32  z,
    f32  ante_x)
{
    PugnaCreatura* c = &r->pugna.creaturae[r->f.custodes[k].creatura];

    c->x       = x;
    c->z       = z;
    c->ante_x  = ante_x;
    c->ante_z  = 0.0f;
}

/* ceteri custodes absunt */
interior vacuum
_solum (
    Res* r,
    i32  relictus)
{
    i32 k;

    per (k = ZEPHYRUM; k < FURTI_CUSTODES; k++)
    {
        r->f.custodes[k].adest = k == relictus;
    }
}

/* omnis locus itineris et rei custodi patet; res rapulo */
interior vacuum
_sectio_mappae (
    CredoContextus* c)
{
    FurtiCampus campus;
       FurtiVia via;
            i32 mappa;
            i32 j;
            i32 k;
            f32 x;
            f32 z;

    (vacuum)c;
    per (mappa = ZEPHYRUM; mappa < FURTI_MAPPAE * II; mappa++)
    {
        furti_campum_facere(&campus, mappa / II, mappa % II
            != ZEPHYRUM);
        CREDO_VERUM(furti_in_angulo(&campus, campus.initium.x,
            campus.initium.z));
        CREDO_VERUM(furti_in_angulo(&campus, campus.corvus.x,
            campus.corvus.z));
        CREDO_FALSUM(furti_in_tapeto(&campus, campus.initium.x,
            campus.initium.z));
        per (k = ZEPHYRUM; k < FURTI_RES + I; k++)
        {
            per (j = ZEPHYRUM; j < FURTI_LOCI; j++)
            {
                FurtiPunctum p = campus.itinera[k][j];

                CREDO_FALSUM(furti_in_angulo(&campus, p.x, p.z));
                memset(&via, ZEPHYRUM, magnitudo(via));
                CREDO_VERUM(furti_viam_petere(&campus, &via, VERUM,
                    0.5f, -0.5f, p.x, p.z, &x, &z));
                memset(&via, ZEPHYRUM, magnitudo(via));
                CREDO_VERUM(furti_viam_petere(&campus, &via, FALSUM,
                    campus.initium.x, campus.initium.z, p.x, p.z, &x,
                    &z));
            }
        }
        /* custos in angulum non intrat */
        memset(&via, ZEPHYRUM, magnitudo(via));
        CREDO_FALSUM(furti_viam_petere(&campus, &via, VERUM, 0.5f, 3.5f,
            campus.corvus.x, campus.corvus.z, &x, &z));
    }
}

/* custos rapulum vacuum non petit, trahentem petit, tactum rem amittit
 * et res domum redit */
interior vacuum
_sectio_custos (
    CredoContextus* c)
{
         Res* r    = _parare(c, I, I);
    FurtiRes* res  = &r->f.res[ZEPHYRUM];
         i32  k;
         i32  exclamationes = ZEPHYRUM;

    _solum(r, ZEPHYRUM);
    _ponere(r, 4.5f, -0.5f);
    _custodem_ponere(r, ZEPHYRUM, 1.5f, -0.5f, 1.0f);
    r->f.custodes[ZEPHYRUM].opus = CUSTOS_MORATUR;
    r->f.custodes[ZEPHYRUM].mora = D;
    _gradus(r, XXX);
    CREDO_AEQUALIS_I32((i32)r->f.custodes[ZEPHYRUM].opus,
        (i32)CUSTOS_MORATUR);
    CREDO_VERUM(r->f.custodes[ZEPHYRUM].videt);
    /* rem trahit */
    res->x       = 5.0f;
    res->z       = -0.5f;
    res->status  = FURTI_RES_HUMI;
    res->gradus  = ZEPHYRUM;
    r->v.ictus   = VERUM;
    _gradus(r, I);
    r->v.ictus    = FALSUM;
    CREDO_AEQUALIS_S32(r->f.tenet, ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)res->status, (i32)FURTI_RES_TRAHITUR);
    per (k = ZEPHYRUM; k < CCC && !r->f.tacta; k++)
    {
        _gradus(r, I);
        exclamationes += r->f.eventus.exclamant ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(exclamationes, I);
    CREDO_AEQUALIS_I32(r->f.tacta, I);
    CREDO_AEQUALIS_S32(r->f.tenet, -1);
    CREDO_AEQUALIS_I32((i32)res->status, (i32)FURTI_RES_PORTATUR);
    per (k = ZEPHYRUM; k < M * II && res->status != FURTI_RES_DOMI; k++)
    {
        _gradus(r, I);
    }
    CREDO_AEQUALIS_I32((i32)res->status, (i32)FURTI_RES_DOMI);
    CREDO_VERUM(res->x == res->domus_x && res->z == res->domus_z);
    CREDO_AEQUALIS_I32((i32)r->pugna.exitus, (i32)PUGNA_PUGNATUR);
}

/* in horto quietum latet, motum non latet, trahens non latet */
interior vacuum
_sectio_latebra (
    CredoContextus* c)
{
    Res* r = _parare(c, I, I);
    f32  x = 0.0f;
    f32  z = 0.0f;
    i32  k;

    _solum(r, FURTI_CUSTODES);
    per (k = ZEPHYRUM; k < FURTI_CELLAE; k++)
    {
        si (r->f.campus.cellae[k / FURTI_COLUMNAE][k % FURTI_COLUMNAE]
            == 'v')
        {
            x = (f32)(k % FURTI_COLUMNAE) - 14.5f;
            z = (f32)(k / FURTI_COLUMNAE) - 9.5f;
        }
    }
    _ponere(r, x, z);
    _gradus(r, V);
    CREDO_FALSUM(r->f.latet);
    _gradus(r, XXX);
    CREDO_VERUM(r->f.latet);
    r->v.x = 0.2f;
    _gradus(r, I);
    CREDO_FALSUM(r->f.latet);
    r->v.x                     = 0.0f;
    r->f.tenet                 = ZEPHYRUM;
    r->f.res[ZEPHYRUM].status  = FURTI_RES_TRAHITUR;
    _gradus(r, LX);
    CREDO_FALSUM(r->f.latet);
}

/* pipitus propinquum vocat, longinquum non */
interior vacuum
_sectio_pipitus (
    CredoContextus* c)
{
    Res* r = _parare(c, II, I);

    _solum(r, ZEPHYRUM);
    _ponere(r, 5.5f, -0.5f);
    _custodem_ponere(r, ZEPHYRUM, -0.5f, -0.5f, -1.0f);
    r->v.saltus = VERUM;
    _gradus(r, I);
    CREDO_VERUM(r->f.eventus.pipiit);
    CREDO_AEQUALIS_I32((i32)r->f.custodes[ZEPHYRUM].opus,
        (i32)CUSTOS_QUAERIT);
    /* tenta non iterat */
    _gradus(r, I);
    CREDO_FALSUM(r->f.eventus.pipiit);
    r = _parare(c, II, I);
    _solum(r, ZEPHYRUM);
    _ponere(r, 14.0f, 3.5f);
    _custodem_ponere(r, ZEPHYRUM, -8.0f, -0.5f, -1.0f);
    r->v.saltus = VERUM;
    _gradus(r, I);
    CREDO_VERUM(r->f.custodes[ZEPHYRUM].opus != CUSTOS_QUAERIT);
}

/* sedes omnes liberae et custodi patent; machina accensa custodem
 * vocat, is sistit et abit, post quietem iterum accenditur */
interior vacuum
_sectio_machinae (
    CredoContextus* c)
{
             Res* r;
    FurtiMachina* m;
     FurtiCampus  campus;
        FurtiVia  via;
             i32  mappa;
             i32  k;
             i32  gradus;
             f32  x;
             f32  z;

    per (mappa = ZEPHYRUM; mappa < FURTI_MAPPAE * II; mappa++)
    {
        per (k = ZEPHYRUM; k < FURTI_SEDES; k++)
        {
            FurtiPunctum p;

            furti_campum_facere(&campus, mappa / II, mappa % II
                != ZEPHYRUM);
            p = campus.sedes[k];
            CREDO_AEQUALIS_I32((i32)furti_campi_littera(&campus, p.x,
                p.z), (i32)'.');
            (vacuum)furti_machinam_ponere(&campus, k);
            CREDO_AEQUALIS_I32((i32)furti_campi_littera(&campus, p.x,
                p.z), (i32)'m');
            memset(&via, ZEPHYRUM, magnitudo(via));
            CREDO_VERUM(furti_viam_petere(&campus, &via, VERUM, 0.5f,
                -0.5f, p.x, p.z, &x, &z));
        }
    }
    r = _parare(c, III, I);
    m = &r->f.machinae[ZEPHYRUM];
    CREDO_VERUM(r->f.machinae[I].genus != m->genus);
    CREDO_VERUM(r->f.machinae[I].x != m->x || r->f.machinae[I].z
        != m->z);
    _ponere(r, m->x + 1.2f, m->z);
    CREDO_AEQUALIS_S32(harena_furti_machina_proxima(&r->f, &r->pugna),
        ZEPHYRUM);
    r->v.ictus = VERUM;
    _gradus(r, I);
    r->v.ictus = FALSUM;
    CREDO_AEQUALIS_S32(r->f.eventus.accensa, ZEPHYRUM);
    CREDO_VERUM(m->agit);
    CREDO_AEQUALIS_S32(harena_furti_machina_proxima(&r->f, &r->pugna),
        -1);
    gradus = ZEPHYRUM;
    per (k = ZEPHYRUM; k < FURTI_CUSTODES; k++)
    {
        gradus += r->f.custodes[k].adest
            && r->f.custodes[k].opus == CUSTOS_ADVOCATUR;
    }
    CREDO_AEQUALIS_I32(gradus, I);
    per (gradus = ZEPHYRUM; gradus < MM && m->agit; gradus++)
    {
        _gradus(r, I);
    }
    CREDO_FALSUM(m->agit);
    CREDO_AEQUALIS_S32(r->f.eventus.sistitur, ZEPHYRUM);
    CREDO_MAIOR_I32(gradus, FURTI_SISTENDI);
    CREDO_AEQUALIS_S32(harena_furti_machina_proxima(&r->f, &r->pugna),
        -1);
    _gradus(r, D);
    CREDO_FALSUM(m->agit);
    _ponere(r, m->x + 1.2f, m->z);
    CREDO_AEQUALIS_S32(harena_furti_machina_proxima(&r->f, &r->pugna),
        ZEPHYRUM);
}

/* cantus omnes attrahit, nemo tangit; deinde somniant et abeunt */
interior vacuum
_sectio_cantus (
    CredoContextus* c)
{
    Res* r = _parare(c, V, I);
    f32  x;
    f32  z;
    i32  k;
    i32  prope = ZEPHYRUM;
    i32  capti = ZEPHYRUM;

    _ponere(r, 0.5f, -0.5f);
    r->v.fuga  = VERUM;
    r->v.x     = 0.70710678f;
    r->v.z     = -0.70710678f;
    _gradus(r, I);
    CREDO_VERUM(r->f.cantat);
    CREDO_VERUM(r->f.cantus_y > 0.99f && r->f.cantus_y < 1.01f);
    x = r->pugna.athletae[ZEPHYRUM].x;
    z = r->pugna.athletae[ZEPHYRUM].z;
    _gradus(r, MD);
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].x == x);
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].z == z);
    CREDO_AEQUALIS_I32(r->f.tacta, ZEPHYRUM);
    per (k = ZEPHYRUM; k < FURTI_RES; k++)
    {
        constans PugnaCreatura* q
            = &r->pugna.creaturae[r->f.custodes[k].creatura];
        f32 d_x = q->x - x;
        f32 d_z = q->z - z;

        capti += r->f.custodes[k].opus == CUSTOS_AUSCULTAT;
        prope += d_x * d_x + d_z * d_z < 9.0f;
    }
    CREDO_AEQUALIS_I32(capti, FURTI_RES);
    CREDO_AEQUALIS_I32(prope, FURTI_RES);
    r->v.fuga  = FALSUM;
    r->v.x     = 0.0f;
    r->v.z     = 0.0f;
    _gradus(r, CC);
    CREDO_FALSUM(r->f.cantat);
    per (k = ZEPHYRUM; k < FURTI_RES; k++)
    {
        CREDO_VERUM(r->f.custodes[k].opus == CUSTOS_AUSCULTAT);
    }
    _gradus(r, CC);
    per (k = ZEPHYRUM; k < FURTI_RES; k++)
    {
        CREDO_VERUM(r->f.custodes[k].opus != CUSTOS_AUSCULTAT);
    }
    CREDO_AEQUALIS_I32(r->f.tacta, ZEPHYRUM);
}

/* tribus redditis armarium pellitur, transitus patet, ludus finitur */
interior vacuum
_sectio_corvus (
    CredoContextus* c)
{
    Res* r = _parare(c, III, I);
    i32  k;

    _solum(r, FURTI_CUSTODES);
    per (k = ZEPHYRUM; k < FURTI_RES; k++)
    {
        CREDO_AEQUALIS_I32(harena_furti_redditae(&r->f), k);
        r->f.tenet          = (s32)k;
        r->f.res[k].status  = FURTI_RES_TRAHITUR;
        _ponere(r, r->f.campus.tapetum[I].x, r->f.campus.tapetum[I].z);
        _gradus(r, I);
        CREDO_AEQUALIS_S32(r->f.eventus.reddita, (s32)k);
    }
    CREDO_AEQUALIS_I32((i32)r->f.phasis, (i32)FURTUM_AD_ARMARIUM);
    /* clausum non transitur */
    _ponere(r, r->f.campus.armarium.x, r->f.campus.armarium.z + 1.0f);
    r->v.z = -1.0f;
    _gradus(r, LX);
    CREDO_AEQUALIS_I32((i32)r->pugna.exitus, (i32)PUGNA_PUGNATUR);
    per (k = ZEPHYRUM; k < M && r->f.phasis != FURTUM_PATET; k++)
    {
        _gradus(r, I);
    }
    CREDO_AEQUALIS_I32((i32)r->f.phasis, (i32)FURTUM_PATET);
    _gradus(r, LX);
    CREDO_AEQUALIS_I32((i32)r->pugna.exitus, (i32)PUGNA_VICTA);
}

/* machina omnia semina vincit, et bis eodem modo */
interior vacuum
_sectio_automaton (
    CredoContextus* c)
{
    i32 semen;
    i32 iter;

    per (semen = I; semen <= XII; semen++)
    {
        i32 signa[II];

        per (iter = ZEPHYRUM; iter < II; iter++)
        {
            Res* r = _parare(c, (i64)semen, I + semen % III);

            dum (   r->pugna.exitus == PUGNA_PUGNATUR
                 && r->f.passus < 60000u)
            {
                r->v = harena_furtum_automaton(&r->f, &r->pugna);
                _gradus(r, I);
            }
            signa[iter] = harena_furti_signatura(&r->f, &r->pugna);
            CREDO_AEQUALIS_I32((i32)r->pugna.exitus, (i32)PUGNA_VICTA);
            si (!iter)
            {
                imprimere("semen %u: passus %u tacta %u redditae %u"
                    " machinae %u %u cantus %u\n",
                    semen, r->f.passus, r->f.tacta,
                    harena_furti_redditae(&r->f),
                    r->f.machinae[ZEPHYRUM].usus,
                    r->f.machinae[I].usus, r->f.cantus_summa);
            }
        }
        CREDO_AEQUALIS_I32(signa[ZEPHYRUM], signa[I]);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "mappae", _sectio_mappae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "custos", _sectio_custos, NIHIL, NIHIL, NIHIL, NIHIL },
    { "latebra", _sectio_latebra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pipitus", _sectio_pipitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "machinae", _sectio_machinae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cantus", _sectio_cantus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "corvus", _sectio_corvus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "automaton", _sectio_automaton, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_furtum", SECTIONES);
}
