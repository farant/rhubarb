/* probatio_moderamen_lusor.c - moderamina omnia ut lusor unus */
#include "latina.h"
#include "moderamen.h"
#include "moderamen_intentum.h"
#include "moderamen_lusor.h"
#include "credo.h"
#include <string.h>

#define BITUS(k)  ((i32)I << (k))

interior i32
_notitiam (
           ModeramenLusor* lusor,
    ModeramenNotitiaGenus  genus,
                      i32  sedes,
                      i32  bullae,
                      s16  x)
{
    ModeramenNotitia n;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus              = genus;
    n.sedes              = sedes;
    n.lectio.bullae      = bullae;
    n.lectio.sinister_x  = x;
    redde moderamen_lusor_accipere(lusor, &n);
}

interior vacuum
_sectio_ictus (
    CredoContextus* c)
{
    ModeramenLusor l;
               i32 a = BITUS(MODERAMEN_BULLA_INFERA);

    (vacuum)c;
    memset(&l, ZEPHYRUM, magnitudo(l));
    CREDO_GRADUS("bulla in conexione tenta ictus non est");
    CREDO_AEQUALIS_I32(_notitiam(&l, MODERAMEN_NOTITIA_CONEXA,
        ZEPHYRUM, a, ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32(_notitiam(&l, MODERAMEN_NOTITIA_MUTATA,
        ZEPHYRUM, a, ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32(l.conexa, I);
    CREDO_GRADUS("soluta et iterum pressa: ictus, sedis suae");
    (vacuum)_notitiam(&l, MODERAMEN_NOTITIA_CONEXA, I, a, ZEPHYRUM);
    CREDO_AEQUALIS_I32(_notitiam(&l, MODERAMEN_NOTITIA_MUTATA,
        ZEPHYRUM, ZEPHYRUM, ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32(_notitiam(&l, MODERAMEN_NOTITIA_MUTATA,
        ZEPHYRUM, a, ZEPHYRUM), MODERAMEN_ACTIO_AGERE);
    CREDO_GRADUS("seiunctum: numerus, bis non minuitur");
    (vacuum)_notitiam(&l, MODERAMEN_NOTITIA_SEIUNCTA, ZEPHYRUM,
        ZEPHYRUM, ZEPHYRUM);
    (vacuum)_notitiam(&l, MODERAMEN_NOTITIA_SEIUNCTA, ZEPHYRUM,
        ZEPHYRUM, ZEPHYRUM);
    CREDO_AEQUALIS_I32(l.conexa, I);
    CREDO_GRADUS("sedes extra fines nihil mutat");
    CREDO_AEQUALIS_I32(_notitiam(&l, MODERAMEN_NOTITIA_CONEXA,
        MODERAMEN_SEDES_MAXIMAE, a, ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32(l.conexa, I);
}

interior vacuum
_sectio_tenet (
    CredoContextus* c)
{
    ModeramenLusor l;

    (vacuum)c;
    memset(&l, ZEPHYRUM, magnitudo(l));
    CREDO_GRADUS("nullum conexum: nihil tenetur");
    CREDO_FALSUM(moderamen_lusor_tenet(&l,
        MODERAMEN_BULLA_TRAHENS_DEXTER));
    CREDO_FALSUM(moderamen_lusor_tenet(NIHIL, ZEPHYRUM));
    CREDO_GRADUS("bulla tenta in sede quavis; alia non");
    (vacuum)_notitiam(&l, MODERAMEN_NOTITIA_CONEXA, ZEPHYRUM,
        ZEPHYRUM, ZEPHYRUM);
    (vacuum)_notitiam(&l, MODERAMEN_NOTITIA_CONEXA, I,
        BITUS(MODERAMEN_BULLA_TRAHENS_DEXTER), ZEPHYRUM);
    CREDO_VERUM(moderamen_lusor_tenet(&l,
        MODERAMEN_BULLA_TRAHENS_DEXTER));
    CREDO_FALSUM(moderamen_lusor_tenet(&l,
        MODERAMEN_BULLA_TRAHENS_SINISTER));
    CREDO_GRADUS("soluta: non tenetur; extra fines FALSUM");
    (vacuum)_notitiam(&l, MODERAMEN_NOTITIA_MUTATA, I, ZEPHYRUM,
        ZEPHYRUM);
    CREDO_FALSUM(moderamen_lusor_tenet(&l,
        MODERAMEN_BULLA_TRAHENS_DEXTER));
    CREDO_FALSUM(moderamen_lusor_tenet(&l, MODERAMEN_BULLAE_OMNES));
    CREDO_GRADUS("seiunctum bullam tentam non servat");
    (vacuum)_notitiam(&l, MODERAMEN_NOTITIA_MUTATA, I,
        BITUS(MODERAMEN_BULLA_TRAHENS_DEXTER), ZEPHYRUM);
    CREDO_VERUM(moderamen_lusor_tenet(&l,
        MODERAMEN_BULLA_TRAHENS_DEXTER));
    (vacuum)_notitiam(&l, MODERAMEN_NOTITIA_SEIUNCTA, I, ZEPHYRUM,
        ZEPHYRUM);
    CREDO_FALSUM(moderamen_lusor_tenet(&l,
        MODERAMEN_BULLA_TRAHENS_DEXTER));
}

interior vacuum
_sectio_intentum (
    CredoContextus* c)
{
       ModeramenLusor l;
    ModeramenIntentum i;

    (vacuum)c;
    memset(&l, ZEPHYRUM, magnitudo(l));
    CREDO_F32_PROXIMUS(moderamen_intentum_vis(
        moderamen_lusor_intentum(&l)), 0.0f, 0.0001f);
    CREDO_GRADUS("umbra tacens moderamen verum non impedit");
    (vacuum)_notitiam(&l, MODERAMEN_NOTITIA_CONEXA, ZEPHYRUM,
        ZEPHYRUM, ZEPHYRUM);
    (vacuum)_notitiam(&l, MODERAMEN_NOTITIA_CONEXA, I, ZEPHYRUM,
        -32767);
    i = moderamen_lusor_intentum(&l);
    CREDO_F32_PROXIMUS(i.dextrorsum, -1.0f, 0.001f);
    CREDO_GRADUS("longissimum valet, in sede quavis");
    (vacuum)_notitiam(&l, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM,
        ZEPHYRUM, 16000);
    i = moderamen_lusor_intentum(&l);
    CREDO_F32_PROXIMUS(i.dextrorsum, -1.0f, 0.001f);
    CREDO_GRADUS("zona mortua adhibetur; seiunctum tacet");
    (vacuum)_notitiam(&l, MODERAMEN_NOTITIA_SEIUNCTA, I, ZEPHYRUM,
        ZEPHYRUM);
    i = moderamen_lusor_intentum(&l);
    CREDO_VERUM(i.dextrorsum > 0.1f);
    (vacuum)_notitiam(&l, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM,
        ZEPHYRUM, 1500);
    i = moderamen_lusor_intentum(&l);
    CREDO_F32_PROXIMUS(i.dextrorsum, 0.0f, 0.0001f);
}

/* notitia cuius baculus dexter (x, y) est */
interior vacuum
_dextrum (
           ModeramenLusor* lusor,
    ModeramenNotitiaGenus  genus,
                      i32  sedes,
                      s16  x,
                      s16  y)
{
    ModeramenNotitia n;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus            = genus;
    n.sedes            = sedes;
    n.lectio.dexter_x  = x;
    n.lectio.dexter_y  = y;
    (vacuum)moderamen_lusor_accipere(lusor, &n);
}

interior vacuum
_sectio_dexter (
    CredoContextus* c)
{
       ModeramenLusor l;
    ModeramenIntentum i;

    (vacuum)c;
    memset(&l, ZEPHYRUM, magnitudo(l));
    CREDO_F32_PROXIMUS(moderamen_intentum_vis(
        moderamen_lusor_intentum_dexter(&l)), 0.0f, 0.0001f);
    CREDO_GRADUS("baculus dexter fortissimus, in sede quavis");
    _dextrum(&l, MODERAMEN_NOTITIA_CONEXA, ZEPHYRUM, 16000,
        ZEPHYRUM);
    _dextrum(&l, MODERAMEN_NOTITIA_CONEXA, II, ZEPHYRUM, -32767);
    i = moderamen_lusor_intentum_dexter(&l);
    CREDO_F32_PROXIMUS(i.sursum, -1.0f, 0.001f);
    CREDO_F32_PROXIMUS(i.dextrorsum, 0.0f, 0.001f);
    /* dexter sinistrum non movet */
    CREDO_F32_PROXIMUS(moderamen_intentum_vis(
        moderamen_lusor_intentum(&l)), 0.0f, 0.0001f);
    CREDO_GRADUS("seiunctum tacet; zona mortua adhibetur");
    _dextrum(&l, MODERAMEN_NOTITIA_SEIUNCTA, II, ZEPHYRUM, ZEPHYRUM);
    i = moderamen_lusor_intentum_dexter(&l);
    CREDO_VERUM(i.dextrorsum > 0.1f);
    CREDO_F32_PROXIMUS(i.sursum, 0.0f, 0.001f);
    _dextrum(&l, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, 1500, ZEPHYRUM);
    i = moderamen_lusor_intentum_dexter(&l);
    CREDO_F32_PROXIMUS(i.dextrorsum, 0.0f, 0.0001f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ictus", _sectio_ictus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tenet", _sectio_tenet, NIHIL, NIHIL, NIHIL, NIHIL },
    { "intentum", _sectio_intentum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "dexter", _sectio_dexter, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("moderamen_lusor", SECTIONES);
}
