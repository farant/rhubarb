/* probatio_ambulator_mundi.c - Probationes mundorum communium
 * (ambulator_mundi.h): optio, numeri, locus in quaque insula suus */
#include "latina.h"
#include "ambulator_mundi.h"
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

hic_manens constans CredoSectio SECTIONES[] = {
    { "optio", _sectio_optio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "locus", _sectio_locus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_mundi", SECTIONES);
}
