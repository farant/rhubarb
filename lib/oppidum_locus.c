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

/* punctum mundi in partibus oppidi */
interior vacuum
_punctum (
    constans OppidumLocus* l,
                      f32  x,
                      f32  z,
                      s32* p_x,
                      s32* p_z)
{
    StereometriaVector v = oppidum_locatio_punctum_in_oppidum(
        &l->locatio, stereometria_vector(x, 0.0f, z));

    *p_x = _partes(v.x);
    *p_z = _partes(v.z);
}

interior f32
_fundamentum (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans OppidumLocus* l = (constans OppidumLocus*)datum;
                      s32  p_x;
                      s32  p_z;

    _punctum(l, x, z, &p_x, &p_z);
    redde l->libra + (f32)oppidum_clivi_altitudo(&l->clivus, p_x, p_z)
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
                      s32  p_x;
                      s32  p_z;
                      s32  d;
                      s32  latus;
                      s32  agri;
                      f32  tritum;

    _punctum(l, x, z, &p_x, &p_z);
    d      = oppidum_clivi_descensus(&l->clivus, p_x, p_z);
    latus  = p_x < ZEPHYRUM ? -p_x : p_x;
    agri   = fixus_duc(fixus_gradatio(-XL * OPPIDUM_UNITAS, -XXV
        * OPPIDUM_UNITAS, d), FIXUS_UNUM - fixus_gradatio(170
            * OPPIDUM_UNITAS, 200 * OPPIDUM_UNITAS, latus));
    tritum = (f32)oppidum_tritum(l->oppidum, p_x, p_z)
        / (f32)FIXUS_UNUM;

    pondera[LOCUS_AGRI] = (f32)agri / (f32)FIXUS_UNUM * (1.0f
        - tritum);
    pondera[LOCUS_VIAE] = tritum;
}

/* forma posita: punctum a centro eius (axes mundi) in oppido. Vector
 * vertitur, turris loco vacat */
interior vacuum
_punctum_formae (
    constans OppidumLocus* l,
                      f32  x,
                      f32  z,
                      s32* p_x,
                      s32* p_z)
{
    StereometriaVector v = oppidum_locatio_solem_in_oppidum(
        &l->locatio, stereometria_vector(x, 0.0f, z));

    *p_x = _partes(v.x);
    *p_z = _partes(v.z + MEDIUM_Z);
}

interior f32
_formae_altitudo (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans OppidumLocus* l = (constans OppidumLocus*)datum;

    s32 p_x;
    s32 p_z;

    _punctum_formae(l, x, z, &p_x, &p_z);
    redde (f32)oppidum_solum(l->oppidum, p_x, p_z)
        / (f32)OPPIDUM_UNITAS;
}

interior f32
_formae_spatium (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans OppidumLocus* l = (constans OppidumLocus*)datum;

    s32 p_x;
    s32 p_z;

    _punctum_formae(l, x, z, &p_x, &p_z);
    redde (f32)oppidum_spatium(l->oppidum, p_x, p_z)
        / (f32)OPPIDUM_UNITAS;
}

/* solum servatum: res hospitis (lapides scripti) a muris procul et extra
 * vias. A_MURIS radio vocantis accedit */
#define A_MURIS      0.4f
#define VIA_SUMMA    0.25f

interior f32
_servatum (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    f32 loca[TERRENUM_LOCI_MAXIMI];
    i32 k;

    per (k = ZEPHYRUM; k < TERRENUM_LOCI_MAXIMI; k++)
    {
        loca[k] = 0.0f;
    }
    _loca(datum, x, z, loca);
    redde loca[LOCUS_VIAE] > VIA_SUMMA ? 0.0f
        : _formae_spatium(datum, x, z) - A_MURIS;
}

b32
oppidum_locum_ponere (
                      Piscina* piscina,
    constans OppidumPraecepta* praecepta,
                          i32  semen_collis,
                          s32  directio,
                TerrenumRegio* regio,
                 OppidumLocus* locus)
{
    hic_manens constans f32  SAXUM[III]  = { 184.0f, 140.0f, 92.0f };
    hic_manens constans f32  VIA[III]    = { 206.0f, 176.0f, 134.0f };
            TerrenumColores* c;
              TerrenumForma* f = NIHIL;
         StereometriaVector  centrum;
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
    locus->locatio       = oppidum_locatio((s32)OPPIDUM_LOCUS_X,
        (s32)OPPIDUM_LOCUS_Z, ZEPHYRUM, directio);
    locus->oppidum       = oppidum_struere(piscina, praecepta,
        oppidum_clivi_altitudo, &locus->clivus);
    si (!f || !locus->oppidum)
    {
        redde FALSUM;
    }
    /* sol mundi in axes oppidi, antequam res ponuntur */
    per (k = ZEPHYRUM; k < OPPIDUM_SOLES; k++)
    {
        s32* sol = locus->oppidum->soles[k];

        oppidum_locatio_vectorem_in_oppidum(&locus->locatio,
            sol[ZEPHYRUM], sol[II], &sol[ZEPHYRUM], &sol[II]);
    }
    centrum = oppidum_locatio_punctum_in_mundum(&locus->locatio,
        stereometria_vector(0.0f, 0.0f, MEDIUM_Z));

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
    si (!regio->opera.servatum)
    {
        regio->opera.servatum  = _servatum;
        regio->opera.datum     = locus;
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
    f->x                 = centrum.x;
    f->z                 = centrum.z;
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
    s32 p_x;
    s32 p_z;

    _punctum(locus, x, z, &p_x, &p_z);
    redde locus->libra + (f32)oppidum_solum(locus->oppidum, p_x, p_z)
        / (f32)OPPIDUM_UNITAS;
}

StereometriaVector
oppidum_loci_in_mundum (
    constans OppidumLocus* locus,
       StereometriaVector  punctum)
{
    StereometriaVector v = oppidum_locatio_punctum_in_mundum(
        &locus->locatio, punctum);

    v.y = punctum.y + locus->libra;
    redde v;
}

StereometriaVector
oppidum_loci_in_oppidum (
    constans OppidumLocus* locus,
       StereometriaVector  punctum)
{
    StereometriaVector v = oppidum_locatio_punctum_in_oppidum(
        &locus->locatio, punctum);

    v.y = punctum.y - locus->libra;
    redde v;
}

vacuum
oppidum_loci_directionem (
    constans OppidumLocus* locus,
                      s32* d_x,
                      s32* d_z)
{
    oppidum_locatio_vectorem_in_mundum(&locus->locatio, *d_x, *d_z, d_x,
        d_z);
}

StereometriaMatrix
oppidum_loci_matrix (
    constans OppidumLocus* locus)
{
    StereometriaMatrix m = oppidum_locatio_matrix(&locus->locatio);

    m.e[XIII] = locus->libra;
    redde m;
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
        StereometriaVector v = oppidum_loci_in_mundum(locus,
            stereometria_vector((f32)x / (f32)OPPIDUM_UNITAS, (f32)y
                / (f32)OPPIDUM_UNITAS, (f32)z / (f32)OPPIDUM_UNITAS));

        mundi[ZEPHYRUM]  = v.x;
        mundi[I]         = v.y;
        mundi[II]        = v.z;
    }
}
