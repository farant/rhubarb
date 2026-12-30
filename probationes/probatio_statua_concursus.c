/* probatio_statua_concursus.c - facies coplanares: inventae, exacte
 * mensae, tectae a visis distinctae */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "statua_concursus.h"
#include "statua_structor.h"

/* quadratum planum (sursum spectans) ab (x, z) latere dato */
interior vacuum
_quadratum (
    StatuaStructor* s,
               s32  materia,
               f32  x,
               f32  z,
               f32  latus,
               f32  y,
               f32  clivus)
{
    StereometriaVector a = stereometria_vector(x, y, z);
    StereometriaVector b = stereometria_vector(x + latus, y + clivus
        * latus, z);
    StereometriaVector d = stereometria_vector(x + latus, y + clivus
        * latus, z + latus);
    StereometriaVector e      = stereometria_vector(x, y, z + latus);
    StereometriaVector infra  = stereometria_vector(x, y - 1000.0f, z);

    statua_structor_triangulum(s, materia, a, b, d, infra,
        NIHIL);
    statua_structor_triangulum(s, materia, a, d, e, infra,
        NIHIL);
}

/* duo quadrata II x II, alterum per I motum: communis area I */
interior i32
_numerare (
    Piscina* piscina,
        f32  altitudo,
        f32  clivus,
        b32  tegitur,
        f32* area,
        i32* tecti)
{
        StatuaStructor* s = statua_structor_creare(piscina);
                   s32  prima = statua_structor_materia(s, 10.0f, 10.0f,
                       10.0f, FALSUM);
                   s32 altera = statua_structor_materia(s, 90.0f, 90.0f,
                       90.0f, FALSUM);
        constans Statua* statuae[I];
        StatuaConcursus  r[XVI];
                    b32  memoria;
                    i32  n;
                    i32  k;

    _quadratum(s, prima, 0.0f, 0.0f, 2.0f, 5.0f, 0.0f);
    _quadratum(s, altera, 1.0f, 1.0f, 2.0f, 5.0f + altitudo, clivus);
    si (tegitur)
    {
        /* summum solidi cuius corpus ambo continet */
        _quadratum(s, altera, -5.0f, -5.0f, 20.0f, 9.0f, 0.0f);
    }
    statuae[ZEPHYRUM] = statua_structor_finire(s);
    n = statua_concursus_quaerere(piscina, statuae, I, 0.04f, 0.001f, r,
        XVI, &memoria);
    CREDO_VERUM (memoria);
    *area   = 0.0f;
    *tecti  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < n && k < XVI; k++)
    {
        *area   += r[k].area;
        *tecti  += r[k].tectus ? I : ZEPHYRUM;
        CREDO_AEQUALIS_S32 (r[k].axis, I);
        CREDO_VERUM (r[k].positiva);
        CREDO_VERUM (r[k].materiae[ZEPHYRUM] != r[k].materiae[I]);
    }
    redde n;
}

interior vacuum
_sectio_area (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("concursus", M * M);
        f32  area;
        i32  tecti;

    (vacuum)c;
    CREDO_VERUM (_numerare(piscina, 0.01f, 0.0f, FALSUM, &area, &tecti)
        > ZEPHYRUM);
    CREDO_VERUM (area > 0.999f && area < 1.001f);
    CREDO_AEQUALIS_I32 (tecti, ZEPHYRUM);
    /* satis distant */
    CREDO_AEQUALIS_I32 (_numerare(piscina, 0.05f, 0.0f, FALSUM, &area,
        &tecti), ZEPHYRUM);
    /* oblique se secant: fascia sola 0.04 / 0.5 lata, I longa */
    CREDO_VERUM (_numerare(piscina, 0.0f, 0.5f, FALSUM, &area, &tecti)
        > ZEPHYRUM);
    CREDO_VERUM (area > 0.079f && area < 0.081f);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_tecti (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("concursus", M * M);
        f32  area;
        i32  tecti;
        i32  n;

    (vacuum)c;
    n = _numerare(piscina, 0.01f, 0.0f, VERUM, &area, &tecti);
    CREDO_VERUM (n > ZEPHYRUM);
    CREDO_AEQUALIS_I32 (tecti, n);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_argumenta (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("concursus", M * M);
    constans Statua* nulla[I];
    b32 memoria = VERUM;

    (vacuum)c;
    nulla[ZEPHYRUM] = NIHIL;
    CREDO_AEQUALIS_I32 (statua_concursus_quaerere(NIHIL, nulla, I, 0.1f,
        0.1f, NIHIL, ZEPHYRUM, &memoria), ZEPHYRUM);
    CREDO_FALSUM (memoria);
    CREDO_AEQUALIS_I32 (statua_concursus_quaerere(piscina, nulla, I,
        0.1f, 0.1f, NIHIL, ZEPHYRUM, &memoria), ZEPHYRUM);
    CREDO_VERUM (memoria);
    CREDO_AEQUALIS_I32 (statua_concursus_quaerere(piscina, nulla, I,
        0.0f, 0.1f, NIHIL, ZEPHYRUM, &memoria), ZEPHYRUM);
    CREDO_FALSUM (memoria);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "area", _sectio_area, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tecti", _sectio_tecti, NIHIL, NIHIL, NIHIL, NIHIL },
    { "argumenta", _sectio_argumenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("statua_concursus", SECTIONES);
}
