/* probatio_orbis_viae.c - viae in terris parvis quarum responsum homo
 * videt: campus, clivus, iugum cum sella, flumen, insulae duae */

#include "latina.h"
#include "credo.h"
#include "orbis_viae.h"
#include "orbis_viae_condita.h"
#include <string.h>

#define LATUS   128
#define PASSUS  VIII

nomen structura {
                 s32* altitudo;
                 s32* aqua;
                  i8* genus;
    OrbisViarumTerra  terra;
    OrbisViarumMores  mores;
} Res;

interior Res
_campus (
    CredoContextus* c)
{
    Res r;
    s32 k;

    r.altitudo  = (s32*)piscina_allocare(c->piscina,
        (memoriae_index)(LATUS * LATUS) * magnitudo(s32));
    r.aqua      = (s32*)piscina_allocare(c->piscina,
        (memoriae_index)(LATUS * LATUS) * magnitudo(s32));
    r.genus     = (i8*)piscina_allocare(c->piscina,
        (memoriae_index)(LATUS * LATUS));
    per (k = ZEPHYRUM; k < LATUS * LATUS; k++)
    {
        r.altitudo[k]  = X * ORBIS_VIARUM_UNITAS;
        r.aqua[k]      = ZEPHYRUM;
        r.genus[k]     = ORBIS_TERRA_COMMUNIS;
    }
    r.terra.x0        = ZEPHYRUM;
    r.terra.z0        = ZEPHYRUM;
    r.terra.latus     = LATUS;
    r.terra.passus    = PASSUS;
    r.terra.altitudo  = r.altitudo;
    r.terra.aqua      = r.aqua;
    r.terra.genus     = r.genus;
    r.mores           = orbis_viarum_mores_ordinarii();
    redde r;
}

interior OrbisViarumFinis
_finis (
    s32 x,
    s32 z,
    s32 pondus)
{
    OrbisViarumFinis f;

    f.x       = x * PASSUS;
    f.z       = z * PASSUS;
    f.pondus  = pondus;
    redde f;
}

/* plurimum quod via ulla ab x aut z (puncta) discedit */
interior s32
_extremum (
    constans OrbisViae* v,
                   b32  secundum_z,
                   b32  maximum)
{
    s32 e = maximum ? -0x7FFFFFFF : 0x7FFFFFFF;
    s32 k;

    per (k = ZEPHYRUM; k < v->punctorum; k++)
    {
        s32 a = (secundum_z ? v->puncta[k].z : v->puncta[k].x)
            / (PASSUS * ORBIS_VIARUM_UNITAS);

        si (maximum ? a > e : a < e)
        {
            e = a;
        }
    }
    redde e;
}

interior vacuum
_sectio_campus (
    CredoContextus* c)
{
                 Res  r = _campus(c);
    OrbisViarumFinis  f[III];
           OrbisViae* v;

    f[ZEPHYRUM] = _finis(X, LX, XXX);
    f[I] = _finis(C, LX, XXX);
    v = orbis_vias_computare(c->piscina, &r.terra, &r.mores, f, II);
    CREDO_NECESSE (v != NIHIL);
    CREDO_GRADUS ("in campo via recta, una, sine biviis mediis");
    CREDO_AEQUALIS_S32 (v->viarum, I);
    CREDO_AEQUALIS_S32 (v->biviorum, II);
    CREDO_AEQUALIS_S32 (v->nexuum, I);
    CREDO_AEQUALIS_S32 (v->viae[ZEPHYRUM].numerus, XCI);
    CREDO_AEQUALIS_S32 (_extremum(v, VERUM, FALSUM), LX);
    CREDO_AEQUALIS_S32 (_extremum(v, VERUM, VERUM), LX);
    CREDO_AEQUALIS_I32 (v->viae[ZEPHYRUM].genus, ORBIS_VIA_STRATA);

    CREDO_GRADUS ("finis tertius: itinera coeunt, bivium nascitur");
    f[II] = _finis(LV, XC, XXX);
    v = orbis_vias_computare(c->piscina, &r.terra, &r.mores, f, III);
    CREDO_NECESSE (v != NIHIL);
    CREDO_AEQUALIS_S32 (v->disiuncti, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (v->nexuum, II);
}

interior vacuum
_sectio_clivus (
    CredoContextus* c)
{
    Res r = _campus(c);
    OrbisViarumFinis f[II];
    OrbisViae* v;
    s32 k;
    s32 arduae     = ZEPHYRUM;
    s32 longitudo  = ZEPHYRUM;      /* ab x et z separatim: |dx| + |dz| */

    /* clivus 30/100 secundum z: ascensus rectus vetitus fere */
    per (k = ZEPHYRUM; k < LATUS * LATUS; k++)
    {
        r.altitudo[k] = k / LATUS * PASSUS * ORBIS_VIARUM_UNITAS * III
            / X;
    }
    f[ZEPHYRUM] = _finis(LX, XX, XXX);
    f[I] = _finis(LX, C, XXX);
    v = orbis_vias_computare(c->piscina, &r.terra, &r.mores, f, II);
    CREDO_NECESSE (v != NIHIL);
    per (k = ZEPHYRUM; k + I < v->punctorum; k++)
    {
        constans OrbisViaePunctum* a   = &v->puncta[k];
                              s64  d_x  =
                                  (s64)(a[I].x - a->x);
                              s64 d_z  =
                                  (s64)(a[I].z - a->z);
                              s64 h    =
                                  (s64)(a[I].y - a->y);

        /* 22/100 aut plus */
        longitudo += (s32)((d_x < ZEPHYRUM ? -d_x : d_x)
            + (d_z < ZEPHYRUM ? -d_z : d_z));
        arduae += h * h * 10000 > (d_x * d_x + d_z * d_z) * 484;
    }
    CREDO_GRADUS ("via flectitur, non recta ascendit");
    CREDO_MAIOR_S32 (longitudo, 120 * PASSUS * ORBIS_VIARUM_UNITAS);
    CREDO_GRADUS ("etiam lenita: flexus rari, non gradu quoque");
    CREDO_MINOR_S32 (arduae * V, v->punctorum);
}

interior vacuum
_sectio_sella (
    CredoContextus* c)
{
                 Res  r = _campus(c);
    OrbisViarumFinis  f[II];
           OrbisViae* v;
                 s32  k;
                 s32  per_sellam = ZEPHYRUM;

    /* iugum LX unitates altum in x = 64, sella ad z = 100 */
    per (k = ZEPHYRUM; k < LATUS * LATUS; k++)
    {
        s32 d = k % LATUS - LXIV;
        s32 e = k / LATUS - C;

        d = d < ZEPHYRUM ? -d : d;
        e = e < ZEPHYRUM ? -e : e;
        si (d < XII)
        {
            s32 h = LX * (XII - d) / XII;

            r.altitudo[k] += (e < VI ? ZEPHYRUM : h)
                * ORBIS_VIARUM_UNITAS;
        }
    }
    f[ZEPHYRUM] = _finis(XX, LX, XXX);
    f[I] = _finis(CX, LX, XXX);
    v = orbis_vias_computare(c->piscina, &r.terra, &r.mores, f, II);
    CREDO_NECESSE (v != NIHIL);
    per (k = ZEPHYRUM; k < v->punctorum; k++)
    {
        s32 x = v->puncta[k].x / (PASSUS * ORBIS_VIARUM_UNITAS);
        s32 z = v->puncta[k].z / (PASSUS * ORBIS_VIARUM_UNITAS);

        per_sellam += x == LXIV && z > 93 && z < 107;
    }
    CREDO_GRADUS ("per sellam, non super iugum");
    CREDO_MAIOR_S32 (per_sellam, ZEPHYRUM);
    CREDO_MAIOR_S32 (_extremum(v, VERUM, VERUM), 92);
}

interior vacuum
_sectio_flumen (
    CredoContextus* c)
{
                 Res  r = _campus(c);
    OrbisViarumFinis  f[II];
           OrbisViae* v;
                 s32  k;

    /* flumen latum XX, sed ad z = 70 .. 74 latum IV */
    per (k = ZEPHYRUM; k < LATUS; k++)
    {
        r.aqua[k * LATUS + LXIV] = (k >= LXX && k <= LXXIV ? IV : XX)
            * ORBIS_VIARUM_UNITAS;
    }
    f[ZEPHYRUM] = _finis(XX, LX, XXX);
    f[I] = _finis(CX, LX, XXX);
    v = orbis_vias_computare(c->piscina, &r.terra, &r.mores, f, II);
    CREDO_NECESSE (v != NIHIL);
    CREDO_GRADUS ("ad vadum flectitur");
    CREDO_AEQUALIS_S32 (v->transituum, I);
    CREDO_AEQUALIS_I32 (v->transitus[ZEPHYRUM].genus,
        ORBIS_TRANSITUS_VADUM);
    CREDO_MAIOR_S32 (v->transitus[ZEPHYRUM].z, LXIX * PASSUS
        * ORBIS_VIARUM_UNITAS);

    CREDO_GRADUS ("sine vado pons");
    per (k = LXX; k <= LXXIV; k++)
    {
        r.aqua[k * LATUS + LXIV] = XX * ORBIS_VIARUM_UNITAS;
    }
    v = orbis_vias_computare(c->piscina, &r.terra, &r.mores, f, II);
    CREDO_NECESSE (v != NIHIL);
    CREDO_AEQUALIS_S32 (v->transituum, I);
    CREDO_AEQUALIS_I32 (v->transitus[ZEPHYRUM].genus,
        ORBIS_TRANSITUS_PONS);

    CREDO_GRADUS ("mare nemo transit");
    per (k = ZEPHYRUM; k < LATUS; k++)
    {
        r.aqua[k * LATUS + LXIV] = ORBIS_VIARUM_MARE;
    }
    v = orbis_vias_computare(c->piscina, &r.terra, &r.mores, f, II);
    CREDO_NECESSE (v != NIHIL);
    CREDO_AEQUALIS_S32 (v->viarum, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (v->disiuncti, II);
}

interior vacuum
_sectio_semitae (
    CredoContextus* c)
{
                 Res  r = _campus(c);
    OrbisViarumFinis  f[IV];
           OrbisViae* v;

    r.mores.semita_longissima = 200;
    f[ZEPHYRUM] = _finis(X, LX, XXX);
    f[I] = _finis(C, LX, XXX);
    f[II] = _finis(LV, LXX, ZEPHYRUM);
    f[III] = _finis(LV, CXX, ZEPHYRUM);
    v = orbis_vias_computare(c->piscina, &r.terra, &r.mores, f, IV);
    CREDO_NECESSE (v != NIHIL);
    CREDO_AEQUALIS_S32 (v->relicti, I);
    CREDO_AEQUALIS_S32 (v->viarum, III);
    CREDO_AEQUALIS_S32 (v->biviorum, IV);
}

interior vacuum
_sectio_trames (
    CredoContextus* c)
{
                 Res  r = _campus(c);
    OrbisViarumFinis  f[II];
           OrbisViae* v;
                 s32  k;
                 s32  calles  = ZEPHYRUM;
                 s32  viae    = ZEPHYRUM;

    /* iugum clivo 50/100, a z = 0 ad 118: plaustrum circumit, iumentum
     * transit */
    per (k = ZEPHYRUM; k < LATUS * LATUS; k++)
    {
        s32 d = k % LATUS - LXIV;

        d = d < ZEPHYRUM ? -d : d;
        si (d < XII && k / LATUS < 118)
        {
            r.altitudo[k] += (XII - d) * PASSUS * ORBIS_VIARUM_UNITAS
                / II;
        }
    }
    r.mores.circuitus_iumentis = 1100;
    r.mores.vetus_iumentis = 900;
    f[ZEPHYRUM] = _finis(XL, IV, XXX);
    f[I] = _finis(LXXXVIII, IV, XXX);
    v = orbis_vias_computare(c->piscina, &r.terra, &r.mores, f, II);
    CREDO_NECESSE (v != NIHIL);
    CREDO_AEQUALIS_S32 (v->nexuum, II);
    per (k = ZEPHYRUM; k < v->viarum; k++)
    {
        calles  += v->viae[k].genus == ORBIS_VIA_CALLIS;
        viae    += v->viae[k].genus == ORBIS_VIA_STRATA;
    }
    CREDO_MAIOR_S32 (calles, ZEPHYRUM);
    CREDO_MAIOR_S32 (viae, ZEPHYRUM);
}

interior vacuum
_sectio_condita (
    CredoContextus* c)
{
                 Res  r = _campus(c);
    OrbisViarumFinis  f[III];
           OrbisViae* v;
           OrbisViae* w;
              chorda  o;
              chorda  curta;
                  i8  signum[SHA1_DIGEST_MENSURA];
                  i8  aliud[SHA1_DIGEST_MENSURA];

    f[ZEPHYRUM] = _finis(X, LX, XXX);
    f[I] = _finis(C, LX, XXX);
    f[II] = _finis(LV, XC, XXX);
    v = orbis_vias_computare(c->piscina, &r.terra, &r.mores, f, III);
    CREDO_NECESSE (v != NIHIL);
    CREDO_NECESSE (orbis_viarum_signum(&r.terra, &r.mores, f, III,
        signum));
    o = orbis_vias_in_octetos(c->piscina, v, signum);
    CREDO_NECESSE (o.mensura > ZEPHYRUM);

    CREDO_GRADUS ("rete lectum idem est ac computatum");
    w = orbis_vias_ex_octetis(c->piscina, o, signum);
    CREDO_NECESSE (w != NIHIL);
    CREDO_AEQUALIS_S32 (w->punctorum, v->punctorum);
    CREDO_AEQUALIS_S32 (w->viarum, v->viarum);
    CREDO_AEQUALIS_S32 (w->biviorum, v->biviorum);
    CREDO_AEQUALIS_S32 (w->nexuum, v->nexuum);
    CREDO_VERUM (memcmp(w->puncta, v->puncta,
        (memoriae_index)v->punctorum * magnitudo(OrbisViaePunctum))
        == ZEPHYRUM);
    CREDO_VERUM (memcmp(w->viae, v->viae,
        (memoriae_index)v->viarum * magnitudo(OrbisVia)) == ZEPHYRUM);

    CREDO_GRADUS ("punctum terrae unum aut finis mutatus: signum aliud");
    r.altitudo[LATUS * LX + L] += I;
    CREDO_VERUM (orbis_viarum_signum(&r.terra, &r.mores, f, III,
        aliud));
    CREDO_NIHIL (orbis_vias_ex_octetis(c->piscina, o, aliud));
    r.altitudo[LATUS * LX + L]  -= I;
    f[II].pondus                += I;
    CREDO_VERUM (orbis_viarum_signum(&r.terra, &r.mores, f, III,
        aliud));
    CREDO_NIHIL (orbis_vias_ex_octetis(c->piscina, o, aliud));

    CREDO_GRADUS ("plagula truncata aut corrupta recusatur");
    curta          = o;
    curta.mensura  = o.mensura / II;
    CREDO_NIHIL (orbis_vias_ex_octetis(c->piscina, curta, signum));
    curta.mensura = ZEPHYRUM;
    CREDO_NIHIL (orbis_vias_ex_octetis(c->piscina, curta, signum));
    o.datum[o.mensura / II] = (i8)(o.datum[o.mensura / II] ^ I);
    CREDO_NIHIL (orbis_vias_ex_octetis(c->piscina, o, signum));
}

interior vacuum
_sectio_vitia (
    CredoContextus* c)
{
                 Res r = _campus(c);
    OrbisViarumFinis f[II];

    f[ZEPHYRUM]  = _finis(X, LX, XXX);
    f[I]         = _finis(X, LX, XXX);
    CREDO_NIHIL (orbis_vias_computare(NIHIL, &r.terra, &r.mores, f,
        II));
    CREDO_NIHIL (orbis_vias_computare(c->piscina, NIHIL, &r.mores, f,
        II));
    CREDO_NIHIL (orbis_vias_computare(c->piscina, &r.terra, &r.mores,
        f, ZEPHYRUM));
    CREDO_GRADUS ("fines duo in eodem puncto: nulla via, nulla ruina");
    CREDO_NON_NIHIL (orbis_vias_computare(c->piscina, &r.terra,
        &r.mores, f, II));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "campus", _sectio_campus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "clivus", _sectio_clivus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sella", _sectio_sella, NIHIL, NIHIL, NIHIL, NIHIL },
    { "flumen", _sectio_flumen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "semitae", _sectio_semitae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "trames", _sectio_trames, NIHIL, NIHIL, NIHIL, NIHIL },
    { "condita", _sectio_condita, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vitia", _sectio_vitia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("orbis_viae", SECTIONES);
}
