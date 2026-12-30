/* oppidum_locus.c - vide oppidum_locus.h */
#include "oppidum_locus.h"
#include "fixus.h"
#include <math.h>
#include <string.h>

#define MEDIUM_Z    48.0f      /* centrum formae infra turrim */
#define RADIUS      178.0f
#define MARGO       30.0f

/* loca (indices ponderum) */
#define LOCUS_AGRI  ZEPHYRUM
#define LOCUS_VIAE  I

interior s32
_partes (
    f32 v)
{
    redde (s32)floor((f64)v * (f64)OPPIDUM_UNITAS + 0.5);
}

interior f32
_fundamentum (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans OppidumLocus* l = (constans OppidumLocus*)datum;

    redde l->libra + (f32)oppidum_clivi_altitudo(&l->clivus,
        _partes(x - OPPIDUM_LOCUS_X), _partes(z - OPPIDUM_LOCUS_Z))
            / (f32)OPPIDUM_UNITAS;
}

interior f32
_libra_altissima (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 1.0e6f;
}

/* agri circa oppidum et trans vallem; silva in dorso et longe */
interior vacuum
_loca (
    constans vacuum* datum,
                f32  x,
                f32  z,
                f32* pondera)
{
    constans OppidumLocus* l = (constans OppidumLocus*)datum;
    s32 p_x = _partes(x - OPPIDUM_LOCUS_X);
    s32 p_z = _partes(z - OPPIDUM_LOCUS_Z);
    s32 d = oppidum_clivi_descensus(&l->clivus, p_x, p_z);
    s32 latus = p_x < ZEPHYRUM ? -p_x : p_x;
    s32 agri   = fixus_duc(fixus_gradatio(-XL * OPPIDUM_UNITAS, -XXV
        * OPPIDUM_UNITAS, d), FIXUS_UNUM - fixus_gradatio(170
            * OPPIDUM_UNITAS, 200 * OPPIDUM_UNITAS, latus));

    f32 tritum = (f32)oppidum_tritum(l->oppidum, p_x, p_z)
        / (f32)FIXUS_UNUM;

    pondera[LOCUS_AGRI] = (f32)agri / (f32)FIXUS_UNUM * (1.0f
        - tritum);
    pondera[LOCUS_VIAE] = tritum;
}

/* forma posita: puncta a centro eius */
interior f32
_formae_altitudo (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans OppidumLocus* l = (constans OppidumLocus*)datum;

    redde (f32)oppidum_solum(l->oppidum, _partes(x), _partes(z
        + MEDIUM_Z)) / (f32)OPPIDUM_UNITAS;
}

interior f32
_formae_spatium (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans OppidumLocus* l = (constans OppidumLocus*)datum;

    redde (f32)oppidum_spatium(l->oppidum, _partes(x), _partes(z
        + MEDIUM_Z)) / (f32)OPPIDUM_UNITAS;
}

b32
oppidum_locum_ponere (
                      Piscina* piscina,
    constans OppidumPraecepta* praecepta,
                          i32  semen_collis,
                TerrenumRegio* regio,
                 OppidumLocus* locus)
{
    hic_manens constans f32  SAXUM[III]  = { 184.0f, 140.0f, 92.0f };
    hic_manens constans f32  VIA[III]    = { 206.0f, 176.0f, 134.0f };
            TerrenumColores* c;
              TerrenumForma* f = NIHIL;
                        i32  k;

    si (!piscina || !praecepta || !regio || !locus)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < TERRENUM_FORMAE_MAXIMAE && !f; k++)
    {
        f = regio->formae[k].altitudo ? NIHIL : &regio->formae[k];
    }
    locus->clivus.semen  = semen_collis;
    locus->libra         = regio->aqua;
    locus->oppidum       = oppidum_struere(piscina, praecepta,
        oppidum_clivi_altitudo, &locus->clivus);
    si (!f || !locus->oppidum)
    {
        redde FALSUM;
    }

    /* ut loca tofi (terrenum_tofi_loca.c) */
    regio->minorum_numerus          = ZEPHYRUM;
    regio->fundamentum.altitudo     = _fundamentum;
    regio->fundamentum.datum        = locus;
    regio->fundamentum.libra        = regio->aqua;
    regio->fundamentum.libra_lenis  = _libra_altissima;
    regio->fundamentum.aqua         = NIHIL;
    regio->loca.pondera             = _loca;
    regio->loca.datum               = locus;
    regio->loca.flexus              = 0.5f;
    regio->locus_nudus              = LOCUS_VIAE + I;
    si (   !terrenum_minorem_loci_addere(regio, TERRENUM_LOCUS_PRATUM,
               LOCUS_AGRI)
        || !terrenum_minorem_loci_addere(regio, TERRENUM_LOCUS_RUPES,
               LOCUS_VIAE))
    {
        redde FALSUM;
    }
    regio->rupes_procul = VERUM;
    memcpy(regio->formula.colores.saxum, SAXUM, magnitudo(SAXUM));
    memcpy(regio->minores[ZEPHYRUM].formula.colores.saxum, SAXUM,
        magnitudo(SAXUM));
    /* via trita: terra calcata (ut in terrenum_tofi_loca.c) */
    c = &regio->minores[I].formula.colores;
    memcpy(c->saxum, VIA, magnitudo(VIA));
    memcpy(c->harena, VIA, magnitudo(VIA));
    memcpy(c->gramen, VIA, magnitudo(VIA));
    memcpy(c->pratum, VIA, magnitudo(VIA));
    memcpy(c->siccum, VIA, magnitudo(VIA));

    memset(f, ZEPHYRUM, magnitudo(*f));
    f->altitudo          = _formae_altitudo;
    f->spatium           = _formae_spatium;
    f->datum             = locus;
    f->x                 = OPPIDUM_LOCUS_X;
    f->z                 = OPPIDUM_LOCUS_Z + MEDIUM_Z;
    f->radius            = RADIUS;
    f->margo             = MARGO;
    f->basis             = regio->aqua;
    f->spatium_rerum     = 6.0f;
    f->spatium_graminis  = 0.4f;
    /* intra oppidum spatium multo infra hoc est (oppidum.c) */
    f->spatium_rupis     = -20.0f;
    /* clivus nudus: formae solae iudicantur */
    f->area_rerum        = RADIUS;
    redde VERUM;
}

f32
oppidum_loci_solum (
    constans OppidumLocus* locus,
                      f32  x,
                      f32  z)
{
    redde locus->libra + (f32)oppidum_solum(locus->oppidum, _partes(x
        - OPPIDUM_LOCUS_X), _partes(z - OPPIDUM_LOCUS_Z))
            / (f32)OPPIDUM_UNITAS;
}

vacuum
oppidum_retis_locus (
    constans OppidumLocus* locus,
                      s32  x,
                      s32  y,
                      s32  z,
                      f32* mundi)
{
    si (locus && mundi)
    {
        mundi[ZEPHYRUM]  = (f32)x / (f32)OPPIDUM_UNITAS
            + OPPIDUM_LOCUS_X;
        mundi[I]         = (f32)y / (f32)OPPIDUM_UNITAS + locus->libra;
        mundi[II]        = (f32)z / (f32)OPPIDUM_UNITAS
            + OPPIDUM_LOCUS_Z;
    }
}
