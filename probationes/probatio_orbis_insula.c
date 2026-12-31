/* probatio_orbis_insula.c - insula ex ordine saxorum: granitum,
 * schistus, tofus, crater, flumen per omnia */

#include "latina.h"
#include "credo.h"
#include "orbis.h"
#include "orbis_insula.h"
#include "piscina.h"
#include <stdio.h>
#include <string.h>

#define LATUS_INSULAE   DXII
#define LATUS_FENESTRAE 576
#define PARVA           CCLVI
/* insula parva seminis VII; muta solum si forma consulto mutatur */
#define AUREUS_ALTITUDINIS 1216028929u
#define AUREUS_TOFI        3305543226u
#define AUREUS_SCHISTI     681526950u

interior OrbisMundus
_mundum_parare (
    s64 semen,
    s32 latus)
{
    OrbisMundus m = orbis_mundus(semen);

    m.formula.insulae_latus = latus;
    redde m;
}

interior i32
_digestum (
    constans s32* campus,
             s32  numerus)
{
    i32 d = 2166136261u;
    s32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        d = (d ^ (i32)campus[k]) * 16777619u;
    }
    redde d;
}

/* ordo saxorum in insula una: partes, crater, flumen */
interior vacuum
_insulam_scrutari (
    CredoContextus* c,
               s64  semen)
{
     OrbisMundus  m = _mundum_parare(semen, LATUS_INSULAE);
     OrbisInsula* o = orbis_insulam_creare(c->piscina, &m,
         LATUS_FENESTRAE);
       OrbisAqua* a;
             s32  numeri[ORBIS_SAXORUM_NUMERUS];
             s32  terrae    = ZEPHYRUM;
             s32  orae      = ZEPHYRUM;
             s32  duplices  = ZEPHYRUM;
             s32  ignifer;
             s32  fons    = ZEPHYRUM;
             s32  fauces  = ZEPHYRUM;
             s32  prima   = 0x7fffffff;
             b32  tactum[ORBIS_SAXORUM_NUMERUS];
             s32  k;

    CREDO_NECESSE(o != NIHIL);
    m.campus = &o->campus;
    a = orbis_aquam_computare(c->piscina, &m, o->campus.x0,
        o->campus.z0, LATUS_FENESTRAE);
    CREDO_NECESSE(a != NIHIL);
    per (k = ZEPHYRUM; k < ORBIS_SAXORUM_NUMERUS; k++)
    {
        numeri[k] = ZEPHYRUM;
        tactum[k] = FALSUM;
    }
    per (k = ZEPHYRUM; k < LATUS_FENESTRAE * LATUS_FENESTRAE; k++)
    {
        s32 c_x = k % LATUS_FENESTRAE;
        s32 c_z = k / LATUS_FENESTRAE;

        si (a->lacus[k] == ORBIS_MARE)
        {
            perge;
        }
        terrae++;
        numeri[(s32)o->saxum[k]]++;
        orae += c_x == ZEPHYRUM || c_z == ZEPHYRUM
            || c_x == LATUS_FENESTRAE - I || c_z == LATUS_FENESTRAE - I
            ? I : ZEPHYRUM;
        si (k % VII == ZEPHYRUM)
        {
            f32 x = ((f32)(o->campus.x0 + c_x) + 0.3f)
                * (f32)ORBIS_CELLA;
            f32 z = ((f32)(o->campus.z0 + c_z) + 0.7f)
                * (f32)ORBIS_CELLA;

            duplices += orbis_insulae_schistus_in(o, x, z) > 0.0f
                && orbis_insulae_tofus_in(o, x, z) > 0.0f
                ? I : ZEPHYRUM;
        }
    }
    imprimere("    semen %d: terra %d, partes %d %d %d %d\n",
        (integer)semen, (integer)terrae,
        (integer)(numeri[ORBIS_SAXUM_FUNDUS] * C / terrae),
        (integer)(numeri[ORBIS_SAXUM_SCHISTUS] * C / terrae),
        (integer)(numeri[ORBIS_SAXUM_GRANITUM] * C / terrae),
        (integer)(numeri[ORBIS_SAXUM_TOFUS] * C / terrae));
    CREDO_GRADUS("partes: planities maxima, saxum quodque satis latum");
    CREDO_MAIOR_S32(terrae, 100000);
    CREDO_AEQUALIS_S32(orae, ZEPHYRUM);
    CREDO_MAIOR_S32(numeri[ORBIS_SAXUM_SCHISTUS] * C / terrae, X);
    CREDO_MAIOR_S32(numeri[ORBIS_SAXUM_GRANITUM] * C / terrae, V);
    CREDO_MAIOR_S32(numeri[ORBIS_SAXUM_TOFUS] * C / terrae, V);
    CREDO_MINOR_S32(numeri[ORBIS_SAXUM_TOFUS] * C / terrae, XXXV);
    CREDO_GRADUS("nullus locus et schistus et tofus est");
    CREDO_AEQUALIS_S32(duplices, ZEPHYRUM);

    CREDO_GRADUS("crater: in meridie, lacus altus, circum tofus");
    CREDO_MAIOR_S32(o->forma.ignifer.z, ZEPHYRUM);
    ignifer = (o->forma.ignifer.z / ORBIS_INSULAE_MINUTA
        - o->campus.z0) * LATUS_FENESTRAE
        + o->forma.ignifer.x / ORBIS_INSULAE_MINUTA - o->campus.x0;
    CREDO_MAIOR_S32(a->lacus[ignifer], ZEPHYRUM);
    CREDO_MAIOR_S32(a->aqua[ignifer] - a->altitudo[ignifer],
        XXV * FIXUS_UNUM);
    CREDO_MAIOR_S32(a->altitudo[ignifer], ZEPHYRUM);
    CREDO_MAIOR_S32((s32)o->saxum[ignifer + o->forma.crater
        / ORBIS_INSULAE_MINUTA + X], II);

    CREDO_GRADUS("labrum supra lacum eminet");
    {
        s32 summum = ZEPHYRUM;
        s32 d;

        per (d = ZEPHYRUM; d < L; d++)
        {
            summum = a->altitudo[ignifer - d] > summum
                ? a->altitudo[ignifer - d] : summum;
        }
        CREDO_MAIOR_S32(summum - a->aqua[ignifer], XXX * FIXUS_UNUM);
    }

    CREDO_GRADUS("flumen a granito per schistum et tofum in mare");
    /* fons: cella granit proxima capiti fluminis; inde per fluxum */
    per (k = ZEPHYRUM; k < LATUS_FENESTRAE * LATUS_FENESTRAE; k++)
    {
        s32 dx  = (k % LATUS_FENESTRAE + o->campus.x0)
            - o->forma.flumen[ZEPHYRUM].x / ORBIS_INSULAE_MINUTA;
        s32 d_z = (k / LATUS_FENESTRAE + o->campus.z0) - XX
            - o->forma.flumen[ZEPHYRUM].z / ORBIS_INSULAE_MINUTA;

        si (   (s32)o->saxum[k] == ORBIS_SAXUM_GRANITUM
            && a->area[k] > XXX
            && dx * dx + d_z * d_z < prima)
        {
            prima  = dx * dx + d_z * d_z;
            fons   = k;
        }
    }
    per (k = ZEPHYRUM; k < LATUS_FENESTRAE * LATUS_FENESTRAE; k++)
    {
        s32 gx;
        s32 g_z;

        si (!orbis_fluxus_vicinus((s32)a->fluxus[fons], &gx, &g_z))
        {
            frange;
        }
        tactum[(s32)o->saxum[fons]] = VERUM;
        /* flumen maius usque ad fundum veterem incidit: tofus in
         * parietibus, non in alveo. Ex utroque latere quaeritur */
        {
            b32 ad_occasum  = FALSUM;
            b32 ad_ortum    = FALSUM;
            s32 d;

            per (d = I; d <= VI; d++)
            {
                ad_occasum  = ad_occasum || (s32)o->saxum[fons - d]
                    == ORBIS_SAXUM_TOFUS;
                ad_ortum    = ad_ortum || (s32)o->saxum[fons + d]
                    == ORBIS_SAXUM_TOFUS;
            }
            fauces += ad_occasum && ad_ortum ? I : ZEPHYRUM;
        }
        fons += g_z * LATUS_FENESTRAE + gx;
    }
    CREDO_AEQUALIS_S32(a->lacus[fons], ORBIS_MARE);
    CREDO_VERUM(tactum[ORBIS_SAXUM_GRANITUM]);
    CREDO_VERUM(tactum[ORBIS_SAXUM_SCHISTUS]);
    imprimere("    cellae fluminis inter parietes tofi: %d\n",
        (integer)fauces);
    CREDO_MAIOR_S32(fauces, XL);
}

interior vacuum
_sectio_ordo (
    CredoContextus* c)
{
    hic_manens constans s64 SEMINA[V] = { 1, 3, 5, 7, 11 };
                        s32 k;

    per (k = ZEPHYRUM; k < V; k++)
    {
        _insulam_scrutari(c, SEMINA[k]);
    }
}

/* campi omnes octeto per octetum */
interior b32
_insulae_pares (
    constans OrbisInsula* a,
    constans OrbisInsula* b,
                     s32  cellae)
{
    memoriae_index n = (memoriae_index)cellae * magnitudo(s32);

    redde memcmp(a->altitudo, b->altitudo, n) == ZEPHYRUM
        && memcmp(a->summum, b->summum, n) == ZEPHYRUM
        && memcmp(a->granum, b->granum, n) == ZEPHYRUM
        && memcmp(a->tofus, b->tofus, n) == ZEPHYRUM
        && memcmp(a->tectum, b->tectum, n) == ZEPHYRUM
        && memcmp(a->fauces, b->fauces, n) == ZEPHYRUM
        && memcmp(a->costa, b->costa, n) == ZEPHYRUM
        && memcmp(a->confinium_schisti, b->confinium_schisti, n)
            == ZEPHYRUM
        && memcmp(a->confinium_tofi, b->confinium_tofi, n) == ZEPHYRUM
        && memcmp(a->saxum, b->saxum, (memoriae_index)cellae)
            == ZEPHYRUM;
}

interior vacuum
_sectio_constantia (
    CredoContextus* c)
{
    OrbisMundus  m = _mundum_parare(VII, PARVA);
    OrbisMundus  n = _mundum_parare(VIII, PARVA);
    OrbisInsula* a = orbis_insulam_creare(c->piscina, &m, PARVA);
    OrbisInsula* b = orbis_insulam_creare(c->piscina, &m, PARVA);
    OrbisInsula* d = orbis_insulam_creare(c->piscina, &n, PARVA);

    CREDO_NECESSE(a != NIHIL && b != NIHIL && d != NIHIL);
    CREDO_GRADUS("semen idem insulam eandem dat, aliud aliam");
    imprimere("    digestum altitudinis %lu, tofi %lu, schisti %lu\n",
        (insignatus longus)_digestum(a->altitudo, PARVA * PARVA),
        (insignatus longus)_digestum(a->tofus, PARVA * PARVA),
        (insignatus longus)_digestum(a->confinium_schisti,
        PARVA * PARVA));
    CREDO_VERUM(_digestum(a->altitudo, PARVA * PARVA)
        == _digestum(b->altitudo, PARVA * PARVA));
    CREDO_VERUM(_digestum(a->altitudo, PARVA * PARVA)
        != _digestum(d->altitudo, PARVA * PARVA));
    CREDO_GRADUS("valores aurei: omnis machina eandem insulam facit");
    CREDO_VERUM(_digestum(a->altitudo, PARVA * PARVA)
        == AUREUS_ALTITUDINIS);
    CREDO_VERUM(_digestum(a->tofus, PARVA * PARVA) == AUREUS_TOFI);
    CREDO_VERUM(_digestum(a->confinium_schisti, PARVA * PARVA)
        == AUREUS_SCHISTI);
    CREDO_GRADUS("operarii quotlibet: insula ad bitum eadem");
    {
        hic_manens constans s32 OPERARII[V] = { 1, 2, 3, 7, -1 };
                            i32 k;

        per (k = ZEPHYRUM; k < V; k++)
        {
            OrbisInsula* e = orbis_insulam_ab_operariis_creare(
                c->piscina, &m, PARVA, OPERARII[k]);

            CREDO_NECESSE(e != NIHIL);
            CREDO_VERUM(_insulae_pares(a, e, PARVA * PARVA));
        }
    }
    CREDO_GRADUS("argumenta mala: NIHIL");
    CREDO_NIHIL(orbis_insulam_creare(NIHIL, &m, PARVA));
    CREDO_NIHIL(orbis_insulam_creare(c->piscina, NIHIL, PARVA));
    CREDO_NIHIL(orbis_insulam_creare(c->piscina, &m, PARVA - I));
    m.formula.insulae_latus = CXXVIII;
    CREDO_NIHIL(orbis_insulam_creare(c->piscina, &m, PARVA));
}

interior vacuum
_sectio_puncta (
    CredoContextus* c)
{
    OrbisMundus  m = _mundum_parare(VII, LATUS_INSULAE);
    OrbisInsula* o = orbis_insulam_creare(c->piscina, &m,
        LATUS_FENESTRAE);
      OrbisAqua* a;
            s32  inferiora  = ZEPHYRUM;
            s32  mutata     = ZEPHYRUM;
            s32  ardua      = ZEPHYRUM;
            s32  ante       = ZEPHYRUM;
            s32  nodus      = ORBIS_INSULAE_NODI / II;
            f32  cursus_x;
            f32  cursus_z;
            f32  dx;
            f32  d_z;
            s32  k;

    CREDO_NECESSE(o != NIHIL);
    m.campus  = &o->campus;
    a         = orbis_aquam_computare(c->piscina, &m, o->campus.x0,
        o->campus.z0, LATUS_FENESTRAE);
    CREDO_NECESSE(a != NIHIL);
    CREDO_GRADUS("parietes faucium ardui, solum numquam depressum");
    per (k = ZEPHYRUM; k < 60000; k++)
    {
        f32 x    = (f32)(k * 7919 % 8192 - 4096);
        f32 z    = (f32)(k * 1049 % 4000);
        f32 s    = orbis_aquae_solum_in(a, x, z);
        f32 h    = orbis_insulae_solum_in(o, x, z, s);
        f32 s_b  = orbis_aquae_solum_in(a, x + 1.0f, z);
        f32 h_b  = orbis_insulae_solum_in(o, x + 1.0f, z, s_b);
        f32 d    = s_b > s ? s_b - s : s - s_b;

        inferiora  += h < s ? I : ZEPHYRUM;
        mutata     += h > s ? I : ZEPHYRUM;
        ante       += d > 1.6f ? I : ZEPHYRUM;
        d          = h_b > h ? h_b - h : h - h_b;
        ardua      += d > 1.6f ? I : ZEPHYRUM;
    }
    imprimere("    mutata %d, ardua %d ante, %d post\n",
        (integer)mutata, (integer)ante, (integer)ardua);
    CREDO_AEQUALIS_S32(inferiora, ZEPHYRUM);
    CREDO_MAIOR_S32(mutata, C);
    CREDO_MAIOR_S32(ardua, ante + L);
    CREDO_GRADUS("strata schisti secundum iugum currunt");
    /* in latere meridiano medii iugi, L cellae a crista */
    dx   = (f32)(o->forma.iugum[nodus + I].x
        - o->forma.iugum[nodus - I].x);
    d_z  = (f32)(o->forma.iugum[nodus + I].z
        - o->forma.iugum[nodus - I].z);
    CREDO_VERUM(orbis_insulae_cursus_in(o,
        (f32)o->forma.iugum[nodus].x / 16.0f,
        (f32)o->forma.iugum[nodus].z / 16.0f + 800.0f, &cursus_x,
        &cursus_z));
    CREDO_VERUM(cursus_x * cursus_x + cursus_z * cursus_z > 0.99f);
    /* cosinus anguli > 0.7: flexus iugi serpit */
    CREDO_VERUM((cursus_x * dx + cursus_z * d_z)
        * (cursus_x * dx + cursus_z * d_z)
        > 0.49f * (dx * dx + d_z * d_z));
    CREDO_GRADUS("extra insulam et sine insula");
    CREDO_AEQUALIS_S32(orbis_insulae_saxum_in(NIHIL, 0.0f, 0.0f),
        ORBIS_SAXUM_FUNDUS);
    CREDO_VERUM(orbis_insulae_tofus_in(o, 1.0e6f, 0.0f) < 0.0f);
    CREDO_VERUM(orbis_insulae_schistus_in(o, 1.0e6f, 0.0f) < 0.0f);
    CREDO_VERUM(orbis_insulae_solum_in(NIHIL, 0.0f, 0.0f, 3.0f)
        == 3.0f);
    CREDO_FALSUM(orbis_insulae_cursus_in(NIHIL, 0.0f, 0.0f, &cursus_x,
        &cursus_z));
    CREDO_NIHIL(orbis_saxi_titulus(ORBIS_SAXORUM_NUMERUS));
    CREDO_NON_NIHIL(orbis_saxi_titulus(ORBIS_SAXUM_TOFUS));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ordo", _sectio_ordo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constantia", _sectio_constantia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "puncta", _sectio_puncta, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("orbis_insula", SECTIONES);
}
