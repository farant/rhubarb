/* probatio_terrenum_vivum.c - terra infinita circa punctum motum
 *
 * Copiae ipsae alibi probantur (probatio_terrenum_tesserae,
 * probatio_terrenum_longinqua): hic coniunctio earum, foramina,
 * mensurae, exitus. Horologium fictum: quaeque lectio I ms addit. */

#include "latina.h"
#include "credo.h"
#include "ambulator_silva.h"
#include "terrenum_vivum.h"
#include <string.h>

hic_manens s64 metri_hora = ZEPHYRUM;

interior s64
_metrum (vacuum)
{
    redde ++metri_hora;
}

/* metrum inter sectiones non manet */
interior vacuum
_metrum_parare (
    CredoContextus* c)
{
    (vacuum)c;
    metri_hora = ZEPHYRUM;
}

interior vacuum
_dimissa (
             vacuum* contextus,
    constans Statua* statua)
{
    (vacuum)statua;
    (*(i32*)contextus)++;
}

interior vacuum
_sectio_nulla (
    CredoContextus* c)
{
    TerrenumVivum v;

    terrenum_vivum_initiare(&v, c->piscina, NIHIL, NIHIL, _metrum);

    CREDO_GRADUS("sine terra nihil fit, nihil frangitur");
    terrenum_vivum_incipere(&v);
    terrenum_vivum_longe_curare(&v, 0.0f, 0.0f, ZEPHYRUM, 0.0f);
    CREDO_FALSUM (terrenum_vivum_prope_curare(&v, 0.0f, 0.0f, 0.0f,
        0.0f));
    CREDO_AEQUALIS_I32 (terrenum_vivum_opera_pendentia(&v), ZEPHYRUM);
    CREDO_VERUM (terrenum_vivum_propinqua_usque(&v, 0.0f, 0.0f)
        == 0.0f);
    terrenum_vivum_claudere(&v);
    terrenum_vivum_claudere(&v);
    CREDO_AEQUALIS_I32 (v.tesserae_in_quadro, ZEPHYRUM);
}

interior vacuum
_sectio_ambulat (
    CredoContextus* c)
{
             TerrenumRegio regio = ambulator_regio(VII,
                 TERRENUM_PLAGA_PINETUM);
             TerrenumVivum v;
    TerrenumTesseraeNumeri n;
                       i32 dimissae = ZEPHYRUM;
                       i32 structae = ZEPHYRUM;
                       i32 k;
                       f32 ora = TERRENUM_LONGINQUA_LATUS
                           / (f32)TERRENUM_LONGINQUA_FACIES;

    terrenum_vivum_initiare(&v, c->piscina, _dimissa, &dimissae,
        _metrum);
    CREDO_NECESSE (terrenum_vivum_parare(&v, &regio, I));
    CREDO_VERUM (terrenum_vivum_longinquam_parare(&v, &regio, I));

    CREDO_GRADUS("initium: solum gressus statim adest");
    CREDO_VERUM (terrenum_vivum_solum_circa(&v, 16.0f, 16.0f)
        != NIHIL);
    CREDO_AEQUALIS_I32 (v.tesserae_in_quadro, ZEPHYRUM);

    CREDO_GRADUS("foramen: quadratum vivum, una facie contractum");
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        terrenum_vivum_incipere(&v);
        terrenum_vivum_longe_curare(&v, 16.0f, 16.0f, (s64)k * XVI,
            0.0f);
        si (terrenum_vivum_prope_curare(&v, 16.0f, 16.0f, 16.0f, 16.0f))
        {
            structae++;
        }
    }
    CREDO_VERUM (v.foramen[ZEPHYRUM]
        == -TERRENUM_TESSERAE_LATUS + ora);
    CREDO_VERUM (v.foramen[II]
        == 2.0f * TERRENUM_TESSERAE_LATUS - ora);

    CREDO_GRADUS("terra propinqua: ad latus proximum quadrati vivi");
    CREDO_VERUM (terrenum_vivum_propinqua_usque(&v, 16.0f, 16.0f)
        == 16.0f + TERRENUM_TESSERAE_LATUS);
    CREDO_VERUM (terrenum_vivum_propinqua_usque(&v, 16.0f, 28.0f)
        == 4.0f + TERRENUM_TESSERAE_LATUS);
    CREDO_VERUM (terrenum_vivum_propinqua_usque(&v, 9000.0f, 16.0f)
        == 0.0f);

    CREDO_GRADUS("quies: tesserae omnes vivunt, nihil struitur");
    terrenum_vivum_incipere(&v);
    CREDO_FALSUM (terrenum_vivum_prope_curare(&v, 16.0f, 16.0f, 16.0f,
        16.0f));

    CREDO_GRADUS("ambulatio: una per quadrum, veteres nuntiantur");
    per (k = ZEPHYRUM; k < LX; k++)
    {
        f32 x = 16.0f + (f32)k * 4.0f;

        terrenum_vivum_incipere(&v);
        terrenum_vivum_longe_curare(&v, x, 16.0f, (s64)k * XVI, 0.0f);
        si (terrenum_vivum_prope_curare(&v, x, 16.0f, x, 16.0f))
        {
            structae++;
        }
    }
    CREDO_VERUM (structae > ZEPHYRUM);
    CREDO_AEQUALIS_I32 (v.tesserae_in_quadro + v.moles_structae,
        structae);
    CREDO_VERUM (dimissae > ZEPHYRUM);

    CREDO_GRADUS("mensurae: summa et maximum e metro dato");
    CREDO_VERUM (v.ms_tesserarum >= (s64)v.tesserae_in_quadro);
    CREDO_VERUM (v.ms_tesserae_maximum > ZEPHYRUM);
    CREDO_VERUM (v.ms_longinquae >= v.ms_longinquae_maximum);

    CREDO_GRADUS("exitus: omnis tessera viva nuntiatur, bis licet");
    dimissae = ZEPHYRUM;
    terrenum_tesserae_numeri(v.tesserae, &n);
    terrenum_vivum_claudere(&v);
    CREDO_VERUM (dimissae >= n.vivae);
    CREDO_VERUM (v.longinqua == NIHIL);
    dimissae = ZEPHYRUM;
    terrenum_vivum_claudere(&v);
    CREDO_AEQUALIS_I32 (dimissae, ZEPHYRUM);
}

interior vacuum
_sectio_lene (
    CredoContextus* c)
{
    TerrenumRegio regio = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    TerrenumVivum v;
              f32 prius;
              i32 k;

    terrenum_vivum_initiare(&v, c->piscina, NIHIL, NIHIL, _metrum);
    CREDO_NECESSE (terrenum_vivum_parare(&v, &regio, I));
    CREDO_VERUM (terrenum_vivum_longinquam_parare(&v, &regio, I));
    (vacuum)terrenum_vivum_solum_circa(&v, 16.0f, 16.0f);
    per (k = ZEPHYRUM; k < L; k++)
    {
        terrenum_vivum_longe_curare(&v, 16.0f, 16.0f, (s64)k * C, 8.0f);
    }

    CREDO_GRADUS("tessera transita: foramen lente, non saltu, it");
    prius = v.foramen[II];
    (vacuum)terrenum_vivum_solum_circa(&v,
        16.0f + TERRENUM_TESSERAE_LATUS, 16.0f);
    terrenum_vivum_longe_curare(&v, 16.0f + TERRENUM_TESSERAE_LATUS,
        16.0f, (s64)L * C, 8.0f);
    CREDO_VERUM (v.foramen[II] > prius);
    CREDO_VERUM (v.foramen[II] < prius + TERRENUM_TESSERAE_LATUS);
    terrenum_vivum_claudere(&v);
}

interior vacuum
_sectio_operarii (
    CredoContextus* c)
{
    TerrenumRegio regio = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    TerrenumVivum v;
              i32 k;

    terrenum_vivum_initiare(&v, c->piscina, NIHIL, NIHIL, _metrum);
    CREDO_NECESSE (terrenum_vivum_parare(&v, &regio, I));
    CREDO_VERUM (terrenum_vivum_longinquam_parare(&v, &regio, I));
    CREDO_VERUM (terrenum_vivum_horizontem_parare(&v, &regio));
    (vacuum)terrenum_vivum_solum_circa(&v, 16.0f, 16.0f);

    CREDO_GRADUS("ordo sine filis: opera mittuntur et metuntur");
    CREDO_VERUM (terrenum_vivum_operarios_parare(&v, ZEPHYRUM));
    per (k = ZEPHYRUM; k < C; k++)
    {
        terrenum_vivum_incipere(&v);
        terrenum_vivum_longe_curare(&v, 16.0f, 16.0f, (s64)k * XVI,
            0.0f);
        (vacuum)terrenum_vivum_prope_curare(&v, 16.0f, 16.0f, 16.0f,
            16.0f);
    }
    CREDO_VERUM (v.foramen_horizontis[II]
        - v.foramen_horizontis[ZEPHYRUM] == TERRENUM_LONGINQUA_LATUS);
    terrenum_vivum_claudere(&v);
    CREDO_VERUM (v.opifices == NIHIL);
    CREDO_AEQUALIS_I32 (terrenum_vivum_opera_pendentia(&v), ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "nulla", _sectio_nulla, _metrum_parare, NIHIL, NIHIL,
        NIHIL },
    { "ambulat", _sectio_ambulat, _metrum_parare, NIHIL, NIHIL,
        NIHIL },
    { "lene", _sectio_lene, _metrum_parare, NIHIL, NIHIL,
        NIHIL },
    { "operarii", _sectio_operarii, _metrum_parare, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum_vivum", SECTIONES);
}
