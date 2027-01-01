/* probatio_index_volvendus.c - fenestra electam sequitur et digitum */
#include "latina.h"
#include "credo.h"
#include "index_volvendus.h"

interior vacuum
_sectio_sequi (
    CredoContextus* c)
{
    i32 omnes;

    (vacuum)c;
    CREDO_GRADUS("index brevis numquam movetur");
    CREDO_AEQUALIS_I32(index_volvendus_sequi(ZEPHYRUM, VII, VIII, VIII),
        ZEPHYRUM);
    CREDO_GRADUS("non plus quam opus est");
    CREDO_AEQUALIS_I32(index_volvendus_sequi(ZEPHYRUM, VIII, VIII, XX),
        I);
    CREDO_AEQUALIS_I32(index_volvendus_sequi(V, VI, VIII, XX), V);
    CREDO_AEQUALIS_I32(index_volvendus_sequi(V, II, VIII, XX), II);
    CREDO_GRADUS("index brevior factus: nihil infra finem vacat");
    CREDO_AEQUALIS_I32(index_volvendus_sequi(XII, X, VIII, XI), III);

    CREDO_GRADUS("omnis electa ex omni loco videtur");
    per (omnes = I; omnes <= XL; omnes++)
    {
        i32 prima;
        i32 electa;

        per (prima = ZEPHYRUM; prima < XL; prima++)
        {
            per (electa = ZEPHYRUM; electa < omnes; electa++)
            {
                i32 p = index_volvendus_sequi(prima, electa, VIII,
                    omnes);

                si (   p > electa || electa >= p + VIII
                    || (p > ZEPHYRUM && p + VIII > omnes))
                {
                    CREDO_AEQUALIS_I32(p, electa);
                }
            }
        }
    }
}

interior vacuum
_sectio_trahere (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_GRADUS("sursum: inferiora; deorsum: superiora");
    CREDO_AEQUALIS_I32(index_volvendus_trahere(IV, -38, XIX, VIII,
        XXXII), VI);
    CREDO_AEQUALIS_I32(index_volvendus_trahere(IV, 38, XIX, VIII,
        XXXII), II);
    CREDO_GRADUS("motus parvus nihil movet");
    CREDO_AEQUALIS_I32(index_volvendus_trahere(IV, 9, XIX, VIII,
        XXXII), IV);
    CREDO_AEQUALIS_I32(index_volvendus_trahere(IV, -9, XIX, VIII,
        XXXII), IV);
    CREDO_GRADUS("fines tenentur");
    CREDO_AEQUALIS_I32(index_volvendus_trahere(IV, 9000, XIX, VIII,
        XXXII), ZEPHYRUM);
    CREDO_AEQUALIS_I32(index_volvendus_trahere(IV, -9000, XIX, VIII,
        XXXII), XXIV);
    CREDO_AEQUALIS_I32(index_volvendus_trahere(ZEPHYRUM, -90, XIX,
        VIII, V), ZEPHYRUM);
}

interior vacuum
_sectio_virgula (
    CredoContextus* c)
{
    i32 y = ZEPHYRUM;
    i32 h = ZEPHYRUM;

    (vacuum)c;
    CREDO_FALSUM(index_volvendus_virgula(ZEPHYRUM, VIII, VIII, C, &y,
        &h));
    CREDO_VERUM(index_volvendus_virgula(ZEPHYRUM, VIII, XXXII, C, &y,
        &h));
    CREDO_AEQUALIS_I32(y, ZEPHYRUM);
    CREDO_AEQUALIS_I32(h, XXV);
    CREDO_VERUM(index_volvendus_virgula(XXIV, VIII, XXXII, C, &y, &h));
    CREDO_AEQUALIS_I32(y + h, C);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "sequi", _sectio_sequi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "trahere", _sectio_trahere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "virgula", _sectio_virgula, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("index_volvendus", SECTIONES);
}
