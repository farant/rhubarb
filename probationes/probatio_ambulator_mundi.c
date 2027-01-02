/* probatio_ambulator_mundi.c - Probationes mundorum communium
 * (ambulator_mundi.h): optio, numeri, locus in quaque insula suus */
#include "latina.h"
#include "ambulator_mundi.h"
#include "ambulator_silva.h"
#include "credo.h"
#include "possessiones.h"
#include <math.h>
#include <string.h>

interior vacuum
_sectio_optio (
    CredoContextus* c)
{
    constans AmbulatorMundusDatum* d;

    (vacuum)c;
    CREDO_GRADUS("0 vetus, I nova, tacita ordinaria");
    CREDO_VERUM(ambulator_mundus_petitus((s64)ZEPHYRUM)
        == AMBULATOR_MUNDUS_VETUS);
    CREDO_VERUM(ambulator_mundus_petitus((s64)I)
        == AMBULATOR_MUNDUS_NOVUS);
    CREDO_VERUM(ambulator_mundus_petitus(
        (s64)AMBULATOR_INSULA_TACITA) == AMBULATOR_MUNDUS_ORDINARIUS);

    CREDO_GRADUS("numeri insulae veteris numquam mutantur");
    d = ambulator_mundus_datum(AMBULATOR_MUNDUS_VETUS);
    CREDO_NECESSE(d != NIHIL);
    CREDO_AEQUALIS_S32(d->semen, (s32)VII);
    CREDO_AEQUALIS_S32(d->latus, (s32)CCLVI);
    CREDO_FALSUM(d->ex_saxis);
    CREDO_AEQUALIS_S32(d->calor, ZEPHYRUM);
    CREDO_AEQUALIS_S32(d->initium_x, (s32)129);
    CREDO_AEQUALIS_S32(d->initium_z, (s32)1386);
    CREDO_AEQUALIS_S32(d->gyrus, (s32)327);
    CREDO_AEQUALIS_S32(d->oppidum, ZEPHYRUM);
    CREDO_VERUM(ambulator_mundus_datum(AMBULATOR_MUNDUS_ALIUS)
        == NIHIL);

    CREDO_GRADUS("mundus nominatus: communis solum si omnia congruunt");
    CREDO_VERUM(ambulator_mundus_notus((s64)VII, (s64)CCLVI, FALSUM)
        == AMBULATOR_MUNDUS_VETUS);
    CREDO_VERUM(ambulator_mundus_notus((s64)I, (s64)DXII, VERUM)
        == AMBULATOR_MUNDUS_NOVUS);
    CREDO_VERUM(ambulator_mundus_notus((s64)VII, (s64)CCLVI, VERUM)
        == AMBULATOR_MUNDUS_ALIUS);
    CREDO_VERUM(ambulator_mundus_notus((s64)I, (s64)DXII, FALSUM)
        == AMBULATOR_MUNDUS_ALIUS);
    CREDO_VERUM(ambulator_mundus_notus((s64)VII, (s64)DXII, FALSUM)
        == AMBULATOR_MUNDUS_ALIUS);
}

interior vacuum
_sectio_locus (
    CredoContextus* c)
{
    Possessiones p;

    (vacuum)c;
    possessiones_incipere(&p);
    CREDO_GRADUS("persona nova locum nusquam habet");
    CREDO_FALSUM(ambulator_mundi_locus_valet(AMBULATOR_MUNDUS_VETUS,
        &p));
    CREDO_FALSUM(ambulator_mundi_locus_valet(AMBULATOR_MUNDUS_NOVUS,
        &p));

    CREDO_GRADUS("in insula nova ambulatur: vetus manet");
    ambulator_mundi_locum_notare(AMBULATOR_MUNDUS_VETUS, &p, -123.45f,
        1386.0f, (s32)XC, FALSUM);
    ambulator_mundi_locum_notare(AMBULATOR_MUNDUS_NOVUS, &p, 174.0f,
        1735.5f, (s32)CCCXXX, FALSUM);
    CREDO_VERUM(ambulator_mundi_locus_valet(AMBULATOR_MUNDUS_VETUS,
        &p));
    CREDO_VERUM(ambulator_mundi_locus_valet(AMBULATOR_MUNDUS_NOVUS,
        &p));
    CREDO_AEQUALIS_S32(p.locus.terrenum, (s32)VII);
    CREDO_AEQUALIS_S32(p.locus.orbis, (s32)CCLVI);
    CREDO_AEQUALIS_S32(p.locus.x, (s32)-12345);
    CREDO_AEQUALIS_S32(p.locus.gyrus, (s32)XC);
    CREDO_AEQUALIS_S32(p.locus_insulae.terrenum, (s32)I);
    CREDO_AEQUALIS_S32(p.locus_insulae.orbis, (s32)-512);
    CREDO_AEQUALIS_S32(p.locus_insulae.z, (s32)173550);
    CREDO_VERUM(ambulator_mundi_locus(AMBULATOR_MUNDUS_NOVUS, &p)
        == &p.locus_insulae);

    CREDO_GRADUS("mundus alius nihil notat, nihil legit");
    ambulator_mundi_locum_notare(AMBULATOR_MUNDUS_ALIUS, &p, 1.0f,
        2.0f, ZEPHYRUM, FALSUM);
    CREDO_AEQUALIS_S32(p.locus.x, (s32)-12345);
    CREDO_FALSUM(ambulator_mundi_locus_valet(AMBULATOR_MUNDUS_ALIUS,
        &p));
    CREDO_VERUM(ambulator_mundi_locus(AMBULATOR_MUNDUS_ALIUS, &p)
        == NIHIL);

    CREDO_GRADUS("locus alterius insulae aut gyrus pravus non valet");
    p.locus_insulae.orbis = DXII;
    CREDO_FALSUM(ambulator_mundi_locus_valet(AMBULATOR_MUNDUS_NOVUS,
        &p));
    p.locus.gyrus = 360;
    CREDO_FALSUM(ambulator_mundi_locus_valet(AMBULATOR_MUNDUS_VETUS,
        &p));
}

/* terra probationis: planum altum X, lacus circa originem radii L
 * (libra XX), rupes ab x C ad x CX */
interior f32
_solum_ficti (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    si (x * x + z * z < 2500.0f)
    {
        redde 2.0f;
    }
    redde x < 100.0f ? 22.0f : x > 110.0f ? 122.0f
        : 22.0f + (x - 100.0f) * 10.0f;
}

interior vacuum
_sectio_tutum (
    CredoContextus* c)
{
    TerrenumRegio* r = (TerrenumRegio*)piscina_allocare(c->piscina,
        magnitudo(TerrenumRegio));
    f32 x;
    f32 z;

    CREDO_NECESSE(r != NIHIL);
    *r = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    r->fundamentum.altitudo = _solum_ficti;
    r->aqua = 20.0f;

    CREDO_GRADUS("solum bonum: locus ad litteram manet");
    x = -80.25f;
    z = 7.5f;
    CREDO_VERUM(ambulator_mundi_solum_tutum(r, &x, &z));
    CREDO_VERUM(x == -80.25f && z == 7.5f);

    CREDO_GRADUS("nunc lacus: ad ripam proximam");
    x = 30.0f;
    z = 0.0f;
    CREDO_VERUM(ambulator_mundi_solum_tutum(r, &x, &z));
    CREDO_VERUM(x * x + z * z >= 2500.0f);
    CREDO_VERUM((x - 30.0f) * (x - 30.0f) + z * z < 900.0f);
    CREDO_VERUM(terrenum_altitudo(r, x, z) > r->aqua);

    CREDO_GRADUS("nunc in rupe media, in aere: ad planum proximum");
    x = 105.0f;
    z = 200.0f;
    CREDO_VERUM(ambulator_mundi_solum_tutum(r, &x, &z));
    CREDO_VERUM(terrenum_clivus(r, x, z) <= 0.5f);
    CREDO_VERUM((x - 105.0f) * (x - 105.0f)
        + (z - 200.0f) * (z - 200.0f) < 900.0f);

    CREDO_GRADUS("mare undique: nihil, locus intactus");
    r->aqua  = 1000.0f;
    x        = 3.0f;
    z        = 4.0f;
    CREDO_FALSUM(ambulator_mundi_solum_tutum(r, &x, &z));
    CREDO_VERUM(x == 3.0f && z == 4.0f);
}

/* tabula gressus: solum nudum; domus (tectum VIII altius) circa 0 0
 * semilatere IV; fovea quadrata in domo altera (20 0), undique
 * muris clausa */
#define TABULAE_LATUS  320

interior vacuum
_tabulam_implere (
               MundusSolum* s,
    constans TerrenumRegio* r)
{
    i32 a;
    i32 b;

    per (b = ZEPHYRUM; b < TABULAE_LATUS; b++)
    {
        per (a = ZEPHYRUM; a < TABULAE_LATUS; a++)
        {
            f32 x = s->origo_x + ((f32)a + 0.5f) * 0.25f;
            f32 z = s->origo_z + ((f32)b + 0.5f) * 0.25f;
            f32 p = (f32)fabs((f64)x);
            f32 q = (f32)fabs((f64)z);
            f32 y = terrenum_altitudo(r, x, z);
            f32 h = p < 4.0f && q < 4.0f ? y + 8.0f : y;

            p  = (f32)fabs((f64)(x - 20.0f));
            h  = p < 5.0f && q < 5.0f && (p > 3.0f || q > 3.0f)
                ? y + 8.0f : h;
            s->genera[b * TABULAE_LATUS + a] =
                (i8)MUNDUS_SOLUM_GRESSIBILE;
            s->altitudines[b * TABULAE_LATUS + a] = h;
        }
    }
}

interior f32
_planum_fictum (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 22.0f;
}

/* columna praerupta circa (-20, 0): nemo inde pedibus exit */
interior f32
_turris_ficta (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    redde fabs((f64)(x + 20.0f)) < 3.0 && fabs((f64)z) < 3.0 ? 32.0f
        : 22.0f;
}

/* saxum (moles terrae vestitae) solo V altius circa (x, z) */
interior vacuum
_saxum_ponere (
    MundusSolum* s,
            f32  x,
            f32  z)
{
    i32 k;

    per (k = ZEPHYRUM; k < TABULAE_LATUS * TABULAE_LATUS; k++)
    {
        f32 p = s->origo_x + ((f32)(k % TABULAE_LATUS) + 0.5f) * 0.25f
            - x;
        f32 q = s->origo_z + ((f32)(k / TABULAE_LATUS) + 0.5f) * 0.25f
            - z;

        si (p * p + q * q < 4.0f)
        {
            s->altitudines[k] += 5.0f;
        }
    }
}

/* spatium a domo aut fovea tabulae */
interior f32
_opera_ficta (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    f32 p = (f32)fabs((f64)x);
    f32 q = (f32)fabs((f64)(x - 20.0f));
    f32 r = (f32)fabs((f64)z);

    (vacuum)datum;
    p = (p > r ? p : r) - 4.0f;
    q = (q > r ? q : r) - 5.0f;
    redde p < q ? p : q;
}

interior f32
_forma_plana (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 0.0f;
}

interior vacuum
_sectio_liberum (
    CredoContextus* c)
{
    TerrenumRegio* r = (TerrenumRegio*)piscina_allocare(c->piscina,
        magnitudo(TerrenumRegio));
      MundusSolum* s = (MundusSolum*)piscina_allocare(c->piscina,
          magnitudo(MundusSolum));
              f32 x;
              f32 z;

    CREDO_NECESSE(r != NIHIL && s != NIHIL);
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->origo_x   = -40.0f;
    s->origo_z   = -40.0f;
    s->latitudo  = TABULAE_LATUS;
    s->altitudo  = TABULAE_LATUS;
    s->genera       = (i8*)piscina_allocare(c->piscina,
        TABULAE_LATUS * TABULAE_LATUS);
    s->altitudines  = (f32*)piscina_allocare_ordinatum(c->piscina,
        TABULAE_LATUS * TABULAE_LATUS * magnitudo(f32), IV);
    CREDO_NECESSE(s->genera != NIHIL && s->altitudines != NIHIL);
    *r = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    r->fundamentum.altitudo = _planum_fictum;
    r->aqua = 20.0f;
    r->formae[ZEPHYRUM].altitudo = _forma_plana;
    r->formae[ZEPHYRUM].spatium = _opera_ficta;
    r->formae[ZEPHYRUM].radius = 30.0f;
    r->formae[ZEPHYRUM].margo = 1.0f;
    r->formae[ZEPHYRUM].basis = 22.0f;
    _tabulam_implere(s, r);

    CREDO_GRADUS("locus bonus ad litteram manet");
    x = -10.25f;
    z = 7.5f;
    CREDO_VERUM(ambulator_mundi_locum_liberum(s, r, 0.35f, VERUM, &x,
        &z));
    CREDO_VERUM(x == -10.25f && z == 7.5f);

    CREDO_GRADUS("servatum vetus nunc sub tecto: in viam proximam");
    x = 3.0f;
    z = 0.5f;
    CREDO_VERUM(ambulator_mundi_locum_liberum(s, r, 0.35f, VERUM, &x,
        &z));
    CREDO_VERUM(x > 4.0f && x < 6.0f && z > -2.0f && z < 3.0f);

    CREDO_GRADUS("qui in tecto servatus est in tecto manet");
    x = 1.0f;
    z = 0.5f;
    CREDO_VERUM(ambulator_mundi_locum_liberum(s, r, 0.35f, FALSUM, &x,
        &z));
    CREDO_VERUM(x == 1.0f && z == 0.5f);

    CREDO_GRADUS("fovea clausa locus liber non est");
    x = 20.0f;
    z = 0.0f;
    CREDO_VERUM(ambulator_mundi_locum_liberum(s, r, 0.35f, VERUM, &x,
        &z));
    CREDO_VERUM(fabs((f64)(x - 20.0f)) > 5.0 || fabs((f64)z) > 5.0);

    CREDO_GRADUS("moles saxi extra oppidum: qui in ea stabat manet");
    _saxum_ponere(s, -30.0f, 25.0f);
    x = -30.0f;
    z = 25.0f;
    CREDO_VERUM(ambulator_mundi_locum_liberum(s, r, 0.35f, VERUM, &x,
        &z));
    CREDO_VERUM(x == -30.0f && z == 25.0f);

    CREDO_GRADUS("praeruptum et aqua priora locum bonum non tollunt");
    r->fundamentum.altitudo = _turris_ficta;
    _tabulam_implere(s, r);
    x = -20.0f;
    z = 0.0f;
    CREDO_VERUM(ambulator_mundi_locum_liberum(s, r, 0.35f, VERUM, &x,
        &z));
    CREDO_VERUM(x == -20.0f && z == 0.0f);
    r->fundamentum.altitudo  = _planum_fictum;
    r->aqua                  = 22.5f;
    _tabulam_implere(s, r);
    x = -10.25f;
    z = 7.5f;
    CREDO_VERUM(ambulator_mundi_locum_liberum(s, r, 0.35f, VERUM, &x,
        &z));
    CREDO_VERUM(x == -10.25f && z == 7.5f);

    CREDO_GRADUS("nihil in tabula: negat, locus intactus");
    x = 500.0f;
    z = 500.0f;
    CREDO_FALSUM(ambulator_mundi_locum_liberum(s, r, 0.35f, VERUM, &x,
        &z));
    CREDO_VERUM(x == 500.0f && z == 500.0f);
}

/* quid homo accipiat: IV casus */
interior vacuum
_sectio_ordinarius (
    CredoContextus* c)
{
    constans AmbulatorMundusDatum* d;
                     Possessiones  p;
                  AmbulatorMundus  m;

    (vacuum)c;
    CREDO_GRADUS("nullus mundus nominatus: insula nova");
    m = ambulator_mundus_petitus((s64)AMBULATOR_INSULA_TACITA);
    CREDO_VERUM(m == AMBULATOR_MUNDUS_NOVUS);
    d = ambulator_mundus_datum(m);
    CREDO_NECESSE(d != NIHIL);
    CREDO_AEQUALIS_S32(d->semen, (s32)I);
    CREDO_AEQUALIS_S32(d->latus, (s32)DXII);
    CREDO_VERUM(d->ex_saxis);
    CREDO_AEQUALIS_S32(d->oppidum, II);

    CREDO_GRADUS("-insula 0: vetus");
    CREDO_VERUM(ambulator_mundus_petitus((s64)ZEPHYRUM)
        == AMBULATOR_MUNDUS_VETUS);

    CREDO_GRADUS("-terrenum 7 -orbis 256: vetus, ut semper");
    CREDO_VERUM(ambulator_mundus_notus((s64)VII, (s64)CCLVI, FALSUM)
        == AMBULATOR_MUNDUS_VETUS);

    CREDO_GRADUS("servatum solum locum veterem habet: initium novae");
    possessiones_incipere(&p);
    ambulator_mundi_locum_notare(AMBULATOR_MUNDUS_VETUS, &p, 12.5f,
        -40.0f, (s32)XC, FALSUM);
    CREDO_FALSUM(ambulator_mundi_locus_valet(m, &p));
    ambulator_mundi_locum_notare(m, &p, 174.0f, 1735.0f, (s32)X,
        FALSUM);
    CREDO_VERUM(ambulator_mundi_locus_valet(AMBULATOR_MUNDUS_VETUS,
        &p));
    CREDO_AEQUALIS_S32(p.locus.x, (s32)1250);
    CREDO_AEQUALIS_S32(p.locus.z, (s32)-4000);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "optio", _sectio_optio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ordinarius", _sectio_ordinarius, NIHIL, NIHIL, NIHIL, NIHIL },
    { "locus", _sectio_locus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tutum", _sectio_tutum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "liberum", _sectio_liberum, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_mundi", SECTIONES);
}
