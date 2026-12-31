/* probatio_oppidum_situs.c - loca oppidorum in terra ficta: planities
 * superior, clivus ad orientem, vallis cum lacu */

#include "latina.h"
#include "credo.h"
#include "fixus.h"
#include "oppidum_situs.h"
#include "orbis.h"
#include "piscina.h"
#include <string.h>

#define LATUS          LXIV
#define CELLAE         (LATUS * LATUS)
/* clivus: ab hoc x per CXXXVI unitates, 0.45 */
#define CRISTA         CD
#define LATITUDO_CLIVI 136
#define SUMMUM         80            /* unitates */

nomen structura {
        OrbisAqua aqua;
    OrbisTerrenum orbis;
              s32 altitudo[CELLAE];
              s32 libra[CELLAE];
              s32 area[CELLAE];
              s32 lacus[CELLAE];
} Fictum;

/* partes unitatis (OPPIDUM_SITUS_UNITAS) */
interior s32
_altitudo (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    s32 d = fixus_coge(x - CRISTA, ZEPHYRUM, LATITUDO_CLIVI);

    (vacuum)datum;
    (vacuum)z;
    redde SUMMUM * OPPIDUM_SITUS_UNITAS - d * OPPIDUM_SITUS_UNITAS * IX
        / XX;
}

interior s32
_planities (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde XX * OPPIDUM_SITUS_UNITAS;
}

/* NIHIL ubi memoria deest: orbis tunc deest, et suita cadit */
interior OppidumSitusTerra
_fingere (
                 Piscina* piscina,
    OppidumSitusAltitudo  altitudo)
{
    Fictum* f = (Fictum*)piscina_allocare(piscina,
        magnitudo(Fictum));
    OppidumSitusTerra t;
                  s32 k;

    memset(&t, ZEPHYRUM, magnitudo(t));
    si (!f)
    {
        redde t;
    }
    memset(f, ZEPHYRUM, magnitudo(*f));
    per (k = ZEPHYRUM; k < CELLAE; k++)
    {
        s32 c_x = k % LATUS;
        s32 c_z = k / LATUS;

        f->altitudo[k]  = altitudo(NIHIL, c_x * ORBIS_CELLA
            + ORBIS_CELLA / II, c_z * ORBIS_CELLA) * (FIXUS_UNUM
                / OPPIDUM_SITUS_UNITAS);
        f->libra[k]  = f->altitudo[k];
        f->area[k]   = I;
        /* lacus in valle; circa eum via patet */
        si (c_x >= XL && c_x < XLIV && c_z >= XX && c_z < XL)
        {
            f->lacus[k] = I;
            f->libra[k] += FIXUS_UNUM;
        }
    }
    f->aqua.latus     = LATUS;
    f->aqua.altitudo  = f->altitudo;
    f->aqua.aqua      = f->libra;
    f->aqua.area      = f->area;
    f->aqua.lacus     = f->lacus;
    f->aqua.lacuum    = I;
    f->orbis.aqua     = &f->aqua;
    t.orbis           = &f->orbis;
    t.altitudo        = altitudo;
    t.datum           = NIHIL;
    redde t;
}

/* spatium parvum, ut loca plura capiantur */
interior OppidumSitusMores
_mores (
    vacuum)
{
    OppidumSitusMores m = oppidum_situs_mores_ordinarii();

    m.spatium = CC;
    redde m;
}

interior vacuum
_sectio_directiones (
    CredoContextus* c)
{
    s32 x;
    s32 z;

    (vacuum)c;
    CREDO_VERUM(oppidum_situs_directio(ZEPHYRUM, &x, &z));
    CREDO_AEQUALIS_S32(x, ZEPHYRUM);
    CREDO_AEQUALIS_S32(z, 1024);
    CREDO_VERUM(oppidum_situs_directio(IV, &x, &z));
    CREDO_AEQUALIS_S32(x, 1024);
    CREDO_AEQUALIS_S32(z, ZEPHYRUM);
    CREDO_VERUM(oppidum_situs_directio(XII, &x, &z));
    CREDO_AEQUALIS_S32(x, -1024);
    CREDO_FALSUM(oppidum_situs_directio(-I, &x, &z));
    CREDO_FALSUM(oppidum_situs_directio(XVI, &x, &z));
    CREDO_FALSUM(oppidum_situs_directio(ZEPHYRUM, NIHIL, &z));
    CREDO_VERUM(oppidum_situs_virtutis_titulus(ZEPHYRUM) != NIHIL);
    CREDO_VERUM(oppidum_situs_virtutis_titulus((s32)OPPIDUM_VIRTUTES)
        == NIHIL);
}

interior vacuum
_sectio_clivus (
    CredoContextus* c)
{
    OppidumSitusTerra terra = _fingere(c->piscina, _altitudo);
    OppidumSitusMores mores = _mores();
         OppidumSitus loca[XX];
                  s32 n;
                  s32 k;
                  s32 j;

    n = oppidum_situs_quaerere(c->piscina, &terra, &mores, NIHIL,
        ZEPHYRUM, loca, XX);
    CREDO_MAIOR_AUT_AEQUALIS_S32(n, III);
    CREDO_MINOR_S32(n, XX);
    per (k = ZEPHYRUM; k < n; k++)
    {
        /* deorsum: ad orientem, a crista */
        CREDO_MAIOR_AUT_AEQUALIS_S32(loca[k].directio, II);
        CREDO_MINOR_AUT_AEQUALIS_S32(loca[k].directio, VI);
        CREDO_MAIOR_S32(loca[k].x, CRISTA - L);
        CREDO_MINOR_S32(loca[k].x, CRISTA + LATITUDO_CLIVI);
        CREDO_MAIOR_S32(loca[k].descensus, XX * OPPIDUM_SITUS_UNITAS);
        CREDO_MAIOR_S32(loca[k].pretium, ZEPHYRUM);
        CREDO_MINOR_AUT_AEQUALIS_S32(loca[k].pretium, M);
        CREDO_FALSUM(loca[k].mare);
        CREDO_AEQUALIS_S32(loca[k].virtutes[OPPIDUM_VIRTUS_TOFUS],
            ZEPHYRUM);
        per (j = ZEPHYRUM; j < k; j++)
        {
            s32 a = loca[k].x - loca[j].x;
            s32 b = loca[k].z - loca[j].z;

            CREDO_MAIOR_AUT_AEQUALIS_S32(a * a + b * b, mores.spatium
                * mores.spatium);
        }
        si (k > ZEPHYRUM)
        {
            CREDO_MINOR_AUT_AEQUALIS_S32(loca[k].pretium, loca[k
                - I].pretium);
        }
    }
    /* lacus prope optimum */
    CREDO_MAIOR_AUT_AEQUALIS_S32(loca[ZEPHYRUM].aqua, ZEPHYRUM);
    CREDO_MINOR_AUT_AEQUALIS_S32(loca[ZEPHYRUM].aqua,
        mores.aqua_longissima);
}

interior vacuum
_sectio_tenentur (
    CredoContextus* c)
{
    OppidumSitusTerra terra = _fingere(c->piscina, _altitudo);
    OppidumSitusMores mores = _mores();
   OppidumSitusTentus opus;
         OppidumSitus libera[I];
         OppidumSitus loca[XX];
                  s32 n;
                  s32 k;

    CREDO_NECESSE(oppidum_situs_quaerere(c->piscina, &terra, &mores,
        NIHIL, ZEPHYRUM, libera, I) == I);
    opus.x       = libera[ZEPHYRUM].x;
    opus.z       = libera[ZEPHYRUM].z;
    opus.radius  = L;
    n = oppidum_situs_quaerere(c->piscina, &terra, &mores, &opus, I,
        loca, XX);
    CREDO_MAIOR_S32(n, ZEPHYRUM);
    per (k = ZEPHYRUM; k < n; k++)
    {
        s32 a = loca[k].x - opus.x;
        s32 b = loca[k].z - opus.z;

        CREDO_MAIOR_AUT_AEQUALIS_S32(a * a + b * b, opus.radius
            * opus.radius);
    }
    /* circulus terram totam tegit */
    opus.radius = M;
    CREDO_AEQUALIS_S32(oppidum_situs_quaerere(c->piscina, &terra,
        &mores, &opus, I, loca, XX), ZEPHYRUM);
}

interior vacuum
_sectio_constantia (
    CredoContextus* c)
{
    OppidumSitusTerra terra = _fingere(c->piscina, _altitudo);
    OppidumSitusMores mores = _mores();
         OppidumSitus prima[VIII];
         OppidumSitus altera[VIII];
                  s32 n;

    memset(prima, ZEPHYRUM, magnitudo(prima));
    memset(altera, ZEPHYRUM, magnitudo(altera));
    n = oppidum_situs_quaerere(c->piscina, &terra, &mores, NIHIL,
        ZEPHYRUM, prima, VIII);
    CREDO_AEQUALIS_S32(oppidum_situs_quaerere(c->piscina, &terra,
        &mores, NIHIL, ZEPHYRUM, altera, VIII), n);
    CREDO_VERUM(memcmp(prima, altera, magnitudo(prima)) == ZEPHYRUM);
}

interior vacuum
_sectio_nihil (
    CredoContextus* c)
{
    OppidumSitusTerra terra = _fingere(c->piscina, _planities);
    OppidumSitusMores mores = _mores();
    OppidumSitusTerra manca;
         OppidumSitus locus;

    /* campus planus: nullum oppidum in clivo */
    CREDO_AEQUALIS_S32(oppidum_situs_quaerere(c->piscina, &terra,
        &mores, NIHIL, ZEPHYRUM, &locus, I), ZEPHYRUM);
    terra = _fingere(c->piscina, _altitudo);
    CREDO_AEQUALIS_S32(oppidum_situs_quaerere(NIHIL, &terra, &mores,
        NIHIL, ZEPHYRUM, &locus, I), ZEPHYRUM);
    CREDO_AEQUALIS_S32(oppidum_situs_quaerere(c->piscina, NIHIL, &mores,
        NIHIL, ZEPHYRUM, &locus, I), ZEPHYRUM);
    CREDO_AEQUALIS_S32(oppidum_situs_quaerere(c->piscina, &terra, NIHIL,
        NIHIL, ZEPHYRUM, &locus, I), ZEPHYRUM);
    CREDO_AEQUALIS_S32(oppidum_situs_quaerere(c->piscina, &terra,
        &mores, NIHIL, ZEPHYRUM, NIHIL, I), ZEPHYRUM);
    CREDO_AEQUALIS_S32(oppidum_situs_quaerere(c->piscina, &terra,
        &mores, NIHIL, ZEPHYRUM, &locus, ZEPHYRUM), ZEPHYRUM);
    manca        = terra;
    manca.orbis  = NIHIL;
    CREDO_AEQUALIS_S32(oppidum_situs_quaerere(c->piscina, &manca,
        &mores, NIHIL, ZEPHYRUM, &locus, I), ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "directiones", _sectio_directiones, NIHIL, NIHIL, NIHIL, NIHIL },
    { "clivus", _sectio_clivus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tenentur", _sectio_tenentur, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constantia", _sectio_constantia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nihil", _sectio_nihil, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("oppidum_situs", SECTIONES);
}
