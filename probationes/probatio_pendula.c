/* probatio_pendula.c - partes laxae: quiescunt, tardantur, resident,
 * finem servant */

#include "credo.h"
#include "heros.h"
#include "heros_vulpes.h"
#include "pendula.h"
#include <math.h>
#include <string.h>

hic_manens           Piscina* piscina_suitae;
hic_manens          Sceletus  sceletus;
hic_manens           Pendula  pendula;
hic_manens StereometriaMatrix matrices[HEROIS_ARTICULI];

#define QUADRUM  (1.0f / 60.0f)

interior vacuum
_parare (vacuum)
{
       i32  k;
    Statua* s;
    chorda* t;

    si (sceletus.statua == NIHIL)
    {
        s = heros_vulpes(piscina_suitae);
        t = (chorda*)piscina_allocare(piscina_suitae,
            (memoriae_index)HEROIS_ARTICULI * magnitudo(chorda));
        per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
        {
            t[k] = chorda_ex_literis(heros_articuli_titulus(k),
                piscina_suitae);
        }
        CREDO_VERUM(sceletus_legere(&sceletus, s, t, piscina_suitae));
    }
    CREDO_VERUM(pendula_ex_sceleto(&pendula, &sceletus,
        piscina_suitae));
}

/* quadrum unum figurae quiescentis ad @x, versae @gyro; redde:
 * distantia partis @nodus a loco suo */
interior f32
_agere (
     i32 nodus,
     f32 x,
     f32 gyrus,
     f32 dt)
{
    StereometriaMatrix l = stereometria_multiplicare(
        stereometria_translatio(stereometria_vector(x, 0.0f, 0.0f)),
        stereometria_rotatio_y(gyrus));
    StereometriaVector p = sceletus.media[nodus];

    memcpy(matrices, sceletus.quies, magnitudo(matrices));
    pendula_agere(&pendula, matrices, &l, stereometria_vector(0.0f,
        0.0f,
        0.0f), dt);
    redde stereometria_longitudo(stereometria_subtrahere(
        stereometria_punctum_transformare(matrices[nodus], p, NIHIL),
        stereometria_punctum_transformare(sceletus.quies[nodus], p,
            NIHIL)));
}

interior vacuum
_sectio_partes (
    CredoContextus* ctx)
{
    b32 cauda = FALSUM;
    i32 k;

    (vacuum)ctx;
    _parare();
    CREDO_GRADUS("partes ex titulis");
    CREDO_VERUM(pendula.numerus >= X);
    per (k = ZEPHYRUM; k < pendula.numerus; k++)
    {
        cauda = cauda || pendula.rationes[k].nodus == (s32)HEROIS_CAUDA;
        CREDO_VERUM(stereometria_longitudo(pendula.rationes[k].brachium)
            > 0.0f);
    }
    CREDO_VERUM(cauda);
}

interior vacuum
_sectio_motus (
    CredoContextus* ctx)
{
    f32 summum = 0.0f;
    f32 v;
    i32 k;

    (vacuum)ctx;
    _parare();
    CREDO_GRADUS("stans nihil mutat, quocumque versa");
    per (k = ZEPHYRUM; k < XXX; k++)
    {
        CREDO_VERUM(_agere(HEROIS_CAUDA, 3.0f, 1.0f, QUADRUM) < 0.001f);
    }
    CREDO_GRADUS("impulsa cauda tardatur, non ultra finem, et residet");
    per (k = ZEPHYRUM; k < X; k++)
    {
        v       = _agere(HEROIS_CAUDA, 3.0f + 0.1f * (f32)k, 1.0f,
            QUADRUM);
        summum  = v > summum ? v : summum;
    }
    CREDO_VERUM(summum > 0.05f);
    CREDO_VERUM(summum < 1.5f);
    per (k = ZEPHYRUM; k < CCXL; k++)
    {
        v = _agere(HEROIS_CAUDA, 3.9f, 1.0f, QUADRUM);
    }
    CREDO_VERUM(v < 0.005f);
    CREDO_GRADUS("corpus ipsum non tangitur");
    CREDO_AEQUALIS_I32((i32)memcmp(&matrices[HEROIS_CORPUS],
        &sceletus.quies[HEROIS_CORPUS], magnitudo(StereometriaMatrix)),
        ZEPHYRUM);
}

interior vacuum
_sectio_tempus (
    CredoContextus* ctx)
{
    f32 celeriter  = 0.0f;
    f32 tarde      = 0.0f;
    i32 k;

    (vacuum)ctx;
    CREDO_GRADUS("XXX et CXX quadra per secundam idem fere dant");
    _parare();
    per (k = ZEPHYRUM; k <= XII; k++)
    {
        tarde = _agere(HEROIS_CAUDA, 0.1f * (f32)k, 0.0f, 1.0f / 30.0f);
    }
    _parare();
    per (k = ZEPHYRUM; k <= XLVIII; k++)
    {
        celeriter = _agere(HEROIS_CAUDA, 0.025f * (f32)k, 0.0f, 1.0f
            / 120.0f);
    }
    CREDO_VERUM(tarde > 0.02f);
    CREDO_F32_PROXIMUS(tarde, celeriter, 0.05f);
    CREDO_GRADUS("quadrum immane non explodit; tempus nullum licet");
    CREDO_VERUM(_agere(HEROIS_CAUDA, 1.0f, 0.0f, 5.0f) < 1.5f);
    CREDO_VERUM(_agere(HEROIS_CAUDA, 1.0f, 0.0f, 0.0f) < 1.5f);
    CREDO_GRADUS("post translationem quiescit");
    pendula_quiescere(&pendula);
    CREDO_VERUM(_agere(HEROIS_CAUDA, 500.0f, 0.0f, QUADRUM) < 0.001f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "partes", _sectio_partes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "motus", _sectio_motus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tempus", _sectio_tempus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    s32 exitus;

    piscina_suitae  = piscina_generare_dynamicum("probatio_pendula",
        I << XXII);
    exitus          = credo_suitam_currere("pendula", SECTIONES);
    piscina_destruere(piscina_suitae);
    redde exitus;
}
