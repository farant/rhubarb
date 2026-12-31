/* oppidum_locatio.c - vide oppidum_locatio.h */
#include "oppidum_locatio.h"
#include "fixus.h"

#define QUADRANS  (OPPIDUM_LOCATIO_DIRECTIONES / IV)
#define U         OPPIDUM_LOCATIO_UNITAS

/* sinus XVI directionum, FIXUS_UNUM = I; cosinus quadrante post */
hic_manens constans s32
    SINUS[OPPIDUM_LOCATIO_DIRECTIONES + QUADRANS] = {
    0, 25080, 46341, 60547, 65536, 60547, 46341, 25080,
    0, -25080, -46341, -60547, -65536, -60547, -46341, -25080,
    0, 25080, 46341, 60547
};

OppidumLocatio
oppidum_locatio (
    s32 x,
    s32 z,
    s32 libra,
    s32 directio)
{
    OppidumLocatio l;

    l.x         = x;
    l.z         = z;
    l.libra     = libra;
    l.directio  = (directio % OPPIDUM_LOCATIO_DIRECTIONES
        + OPPIDUM_LOCATIO_DIRECTIONES) % OPPIDUM_LOCATIO_DIRECTIONES;
    redde l;
}

/* dimidium a nihilo */
interior s32
_rotundare (
    s64 v)
{
    redde v < ZEPHYRUM ? -(s32)((-v + FIXUS_UNUM / II) / FIXUS_UNUM)
        : (s32)((v + FIXUS_UNUM / II) / FIXUS_UNUM);
}

/* z ad (sinus, cosinus), x ad (cosinus, -sinus) */
interior vacuum
_vertere (
    s32  sinus,
    s32  cosinus,
    s32  x,
    s32  z,
    s32* exitus_x,
    s32* exitus_z)
{
    *exitus_x  = _rotundare((s64)x * cosinus + (s64)z * sinus);
    *exitus_z  = _rotundare((s64)z * cosinus - (s64)x * sinus);
}

vacuum
oppidum_locatio_vectorem_in_mundum (
    constans OppidumLocatio* l,
                        s32  x,
                        s32  z,
                       s32*  mundi_x,
                       s32*  mundi_z)
{
    _vertere(SINUS[l->directio], SINUS[l->directio + QUADRANS], x, z,
        mundi_x, mundi_z);
}

vacuum
oppidum_locatio_vectorem_in_oppidum (
    constans OppidumLocatio* l,
                        s32  mundi_x,
                        s32  mundi_z,
                       s32*  x,
                       s32*  z)
{
    _vertere(-SINUS[l->directio], SINUS[l->directio + QUADRANS],
        mundi_x, mundi_z, x, z);
}

vacuum
oppidum_locatio_in_mundum (
    constans OppidumLocatio* l,
                        s32  x,
                        s32  z,
                       s32*  mundi_x,
                       s32*  mundi_z)
{
    oppidum_locatio_vectorem_in_mundum(l, x, z, mundi_x, mundi_z);
    *mundi_x += l->x * U;
    *mundi_z += l->z * U;
}

vacuum
oppidum_locatio_in_oppidum (
    constans OppidumLocatio* l,
                        s32  mundi_x,
                        s32  mundi_z,
                       s32*  x,
                       s32*  z)
{
    oppidum_locatio_vectorem_in_oppidum(l, mundi_x - l->x * U, mundi_z
        - l->z * U, x, z);
}

/* directio 0: vector ipse, ne -0 quidem mutetur */
interior StereometriaVector
_fluitantem_vertere (
    constans OppidumLocatio* l,
         StereometriaVector  v,
                        b32  retro)
{
    f32 s = (f32)SINUS[l->directio] / (f32)FIXUS_UNUM;
    f32 c = (f32)SINUS[l->directio + QUADRANS] / (f32)FIXUS_UNUM;

    si (l->directio == ZEPHYRUM)
    {
        redde v;
    }
    s = retro ? -s : s;
    redde stereometria_vector(v.x * c + v.z * s, v.y, v.z * c - v.x
        * s);
}

StereometriaVector
oppidum_locatio_punctum_in_mundum (
    constans OppidumLocatio* l,
         StereometriaVector  punctum)
{
    StereometriaVector v = _fluitantem_vertere(l, punctum, FALSUM);

    redde stereometria_vector(v.x + (f32)l->x, v.y + (f32)l->libra
        / (f32)U, v.z + (f32)l->z);
}

StereometriaVector
oppidum_locatio_punctum_in_oppidum (
    constans OppidumLocatio* l,
         StereometriaVector  punctum)
{
    redde _fluitantem_vertere(l, stereometria_vector(punctum.x
        - (f32)l->x, punctum.y - (f32)l->libra / (f32)U, punctum.z
        - (f32)l->z), VERUM);
}

StereometriaVector
oppidum_locatio_solem_in_oppidum (
    constans OppidumLocatio* l,
         StereometriaVector  sol)
{
    redde _fluitantem_vertere(l, sol, VERUM);
}

/* columnae: imagines axium, deinde locus turris */
StereometriaMatrix
oppidum_locatio_matrix (
    constans OppidumLocatio* l)
{
    StereometriaMatrix m = stereometria_identitas();
    StereometriaVector x = _fluitantem_vertere(l,
        stereometria_vector(1.0f, 0.0f, 0.0f), FALSUM);
    StereometriaVector z = _fluitantem_vertere(l,
        stereometria_vector(0.0f, 0.0f, 1.0f), FALSUM);

    m.e[ZEPHYRUM]  = x.x;
    m.e[II]        = x.z;
    m.e[VIII]      = z.x;
    m.e[X]         = z.z;
    m.e[XII]       = (f32)l->x;
    m.e[XIII]      = (f32)l->libra / (f32)U;
    m.e[XIV]       = (f32)l->z;
    redde m;
}

s32
oppidum_locatio_altitudo (
    constans vacuum* terra,
                s32  x,
                s32  z)
{
    constans OppidumLocatioTerra* t =
        (constans OppidumLocatioTerra*)terra;
    s32 mundi_x;
    s32 mundi_z;

    oppidum_locatio_in_mundum(&t->locatio, x, z, &mundi_x, &mundi_z);
    redde t->altitudo(t->datum, mundi_x, mundi_z) - t->locatio.libra;
}
