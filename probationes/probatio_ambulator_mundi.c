/* probatio_ambulator_mundi.c - Probationes mundorum communium
 * (ambulator_mundi.h): optio, numeri, locus in quaque insula suus */
#include "latina.h"
#include "ambulator_mundi.h"
#include "ambulator_silva.h"
#include "credo.h"
#include "possessiones.h"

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
        1386.0f, (s32)XC);
    ambulator_mundi_locum_notare(AMBULATOR_MUNDUS_NOVUS, &p, 174.0f,
        1735.5f, (s32)CCCXXX);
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
        2.0f, ZEPHYRUM);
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

    CREDO_GRADUS("-insula 0: vetus");
    CREDO_VERUM(ambulator_mundus_petitus((s64)ZEPHYRUM)
        == AMBULATOR_MUNDUS_VETUS);

    CREDO_GRADUS("-terrenum 7 -orbis 256: vetus, ut semper");
    CREDO_VERUM(ambulator_mundus_notus((s64)VII, (s64)CCLVI, FALSUM)
        == AMBULATOR_MUNDUS_VETUS);

    CREDO_GRADUS("servatum solum locum veterem habet: initium novae");
    possessiones_incipere(&p);
    ambulator_mundi_locum_notare(AMBULATOR_MUNDUS_VETUS, &p, 12.5f,
        -40.0f, (s32)XC);
    CREDO_FALSUM(ambulator_mundi_locus_valet(m, &p));
    ambulator_mundi_locum_notare(m, &p, 174.0f, 1735.0f, (s32)X);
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
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_mundi", SECTIONES);
}
