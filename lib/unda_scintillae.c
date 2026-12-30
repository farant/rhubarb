/* unda_scintillae.c - onus undae visum; caput include/unda_scintillae.h
 */

#include "unda_scintillae.h"
#include "particulae.h"
#include "statua_structor.h"
#include "stereometria.h"

#include <math.h>
#include <string.h>

/* tactus brevis (saltus parvus) nihil ostendit: secundae */
#define MORA              0.15f
#define ORTUS             14.0f     /* quam cito onus visum sequitur */
#define OCCASUS           9.0f

/* fragmenta gyrantia */
#define GYRUS_LENTUS      3.0f      /* radiani per s, onere nullo */
#define GYRUS_CITUS       9.0f      /* et pleno */
#define RADIUS_LATUS      2.1f
#define RADIUS_ARTUS      1.25f
#define SURGENDI_CURSUS   0.9f      /* altitudines per s */
#define MENSURA_PARVA     0.3f
#define MENSURA_MAGNA     0.5f
#define MICANDI_CURSUS    16.0f

/* anulus oneris pleni */
#define ANULI_TEMPUS      0.45f
#define ANULI_RADIUS      5.0f
#define ANULI_MENSURA     0.7f

/* scintillae volantes per secundam, onere nullo et pleno */
#define VOLANTES_RARAE    14.0f
#define VOLANTES_CREBRAE  46.0f
#define VOLANTES_ANULI    XVI
#define VOLANTES_ERUPTAE  XXVI

/* angulus aureus (radiani): loca fragmentorum aequa sparsio */
#define ANGULUS_AUREUS    2.399963f

nomen enumeratio {
    COLOR_ARDENS = ZEPHYRUM,
    COLOR_AUREUS,
    COLORES
} Color;

structura UndaScintillae {
       constans Statua* statuae[COLORES];
    StereometriaMatrix* matrices[COLORES];
            Particulae* particulae;
                   f32  x;
                   f32  y;
                   f32  z;
                   f32  altitudo;
                   f32  onus;         /* visum: lenitum */
                   b32  plenum;
                   b32  plenum_nunc;
                   f32  gyrus;        /* radiani */
                   f32  tempus;
                   f32  anulus;       /* secundae ab eruptione; < 0:
                                      * nullus */
                  f32 anuli_locus[III];
                  f32 debitae;      /* volantes nondum emissae */
};

/* color sRGB cuiusque; ardens saturatus ut in nive quoque legatur */
hic_manens constans f32 TINCTURAE[COLORES][III] = {
    { 255.0f, 84.0f, 8.0f },
    { 255.0f, 188.0f, 36.0f }
};

UndaScintillae*
unda_scintillas_creare (
    Piscina* piscina)
{
    UndaScintillae* s;
               i32  k;

    si (!piscina)
    {
        redde NIHIL;
    }
    s = (UndaScintillae*)piscina_conari_allocare(piscina,
        magnitudo(UndaScintillae));
    si (!s)
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->anulus = -1.0f;
    per (k = ZEPHYRUM; k < COLORES; k++)
    {
        StatuaStructor* structor = statua_structor_creare(piscina);
                Statua* statua;
                   s32  materia;

        si (!structor)
        {
            redde NIHIL;
        }
        materia = statua_structor_materia(structor,
            TINCTURAE[k][ZEPHYRUM], TINCTURAE[k][I], TINCTURAE[k][II],
            FALSUM);
        /* fragmentum oblongum longitudinis I */
        statua_structor_gleba(structor, materia,
            stereometria_vector(0.0f, 0.0f, 0.0f),
            stereometria_vector(0.24f, 0.5f, 0.24f), 0.2f,
            (i32)(XXIII + k));
        statua = statua_structor_finire(structor);
        si (!statua)
        {
            redde NIHIL;
        }
        statua->materiae[ZEPHYRUM].emissiva = VERUM;
        s->matrices[k] = (StereometriaMatrix*)piscina_conari_allocare(
            piscina, ((memoriae_index)statua->nodorum + I)
                * magnitudo(StereometriaMatrix));
        si (!s->matrices[k])
        {
            redde NIHIL;
        }
        statua_positura(statua, -I, 0.0f, s->matrices[k]);
        s->statuae[k] = statua;
    }
    s->particulae = particulae_creare(piscina, UNDA_SCINTILLAE_VOLANTES,
        (i64)MMXXVI);
    redde s->particulae ? s : NIHIL;
}

interior vacuum
_volantes_emittere (
    UndaScintillae* s,
             Color  color,
               i32  numerus,
               f32  celeritas,
               f32  dispersio,
      constans f32* impetus)
{
    ParticulaeRecepta r = particulae_recepta_ordinaria();

    r.genus              = (s32)color;
    r.vita_minima        = 0.35f;
    r.vita_maxima        = 0.8f;
    r.dispersio          = dispersio;
    r.celeritas_minima   = 0.5f * celeritas;
    r.celeritas_maxima   = celeritas;
    r.radius             = 0.9f;
    r.gravitas           = 2.0f;
    r.resistentia        = 1.6f;
    r.mensura_initio     = 0.24f;
    r.mensura_summa      = 0.3f;
    r.mensura_fine       = 0.0f;
    r.summum             = 0.2f;
    r.mensurae_varietas  = 0.4f;
    r.gyrus              = 300.0f;
    (vacuum)particulae_emittere(s->particulae, &r, s->x, s->y + 0.1f,
        s->z, numerus, impetus);
}

b32
unda_scintillas_gradui (
        UndaScintillae* s,
    constans UndaLusor* u,
                   f32  x,
                   f32  y,
                   f32  z,
                   f32  altitudo,
                   f32  secundae)
{
    f32 onus = ZEPHYRUM;
    f32 motus[III];
    f64 r;

    si (!s || !u)
    {
        redde FALSUM;
    }
    s->x            = x;
    s->y            = y;
    s->z            = z;
    s->altitudo     = altitudo > 0.0f ? altitudo : 1.0f;
    s->plenum_nunc  = FALSUM;
    si (!(secundae > 0.0f))
    {
        redde s->onus > 0.0f;
    }
    si (u->vehitur)
    {
        onus = u->onerat && u->oneris_tempus >= MORA ? u->onus : 0.0f;
        onus = u->onus_servatum > onus ? u->onus_servatum : onus;
    }
    /* cum unda eunt, paulum tardius: retro trahi videntur */
    r                = (f64)(u->facies * STEREOMETRIA_PI / 180.0f);
    motus[ZEPHYRUM]  = u->vehitur ? 0.75f * u->planum * (f32)sin(r)
        : 0.0f;
    motus[I]         = u->vehitur ? 0.75f * u->vy : 0.0f;
    motus[II]        = u->vehitur ? 0.75f * u->planum * (f32)cos(r)
        : 0.0f;

    s->tempus  += secundae;
    s->gyrus   += secundae * (GYRUS_LENTUS
        + (GYRUS_CITUS - GYRUS_LENTUS) * s->onus);
    s->onus    += (onus - s->onus) * (1.0f - (f32)exp(-(f64)(secundae
        * (onus > s->onus ? ORTUS : OCCASUS))));
    si (onus <= 0.0f && s->onus < 0.02f)
    {
        s->onus = 0.0f;
    }

    si (onus >= 1.0f && !s->plenum)
    {
        s->plenum       = VERUM;
        s->plenum_nunc  = VERUM;
        s->anulus       = 0.0f;
        _volantes_emittere(s, COLOR_AUREUS, VOLANTES_ANULI, 7.0f, 1.2f,
            motus);
    }
    alioquin si (onus <= 0.0f)
    {
        s->plenum = FALSUM;
    }
    si (s->anulus >= 0.0f)
    {
        s->anulus += secundae;
        si (s->anulus >= ANULI_TEMPUS)
        {
            s->anulus = -1.0f;
        }
    }

    si (onus > 0.0f)
    {
        s->debitae += secundae * (VOLANTES_RARAE
            + (VOLANTES_CREBRAE - VOLANTES_RARAE) * onus);
        si (s->debitae >= 1.0f)
        {
            i32 n = (i32)s->debitae;

            s->debitae -= (f32)n;
            _volantes_emittere(s, s->plenum ? COLOR_AUREUS
                : COLOR_ARDENS, n, 4.0f, 0.5f, motus);
        }
    }
    si (u->erumpit)
    {
        /* tardae manent: caudam post undam faciunt */
        motus[ZEPHYRUM]  *= 0.4f;
        motus[I]         *= 0.4f;
        motus[II]        *= 0.4f;
        _volantes_emittere(s, COLOR_AUREUS, VOLANTES_ERUPTAE, 6.0f,
            1.0f, motus);
    }
    particulae_gradi(s->particulae, secundae, NIHIL, NIHIL, NIHIL);
    redde s->onus > 0.0f || s->anulus >= 0.0f
        || particulae_numerus(s->particulae) > ZEPHYRUM;
}

b32
unda_scintillae_plenae (
    constans UndaScintillae* s)
{
    redde s && s->plenum_nunc;
}

interior i32
_fragmentum_locare (
    constans UndaScintillae* s,
              StatuaLocatae* index,
                      Color  color,
         StereometriaVector  locus,
                        f32  angulus,
                        f32  nutus,
                        f32  mensura)
{
    StatuaLocata l;

    si (mensura <= 0.01f)
    {
        redde ZEPHYRUM;
    }
    l.statua    = s->statuae[color];
    l.matrices  = s->matrices[color];
    l.sphaerae  = NIHIL;
    l.locatio   = stereometria_multiplicare(
        stereometria_translatio(locus), stereometria_multiplicare(
            stereometria_rotatio_y(angulus), stereometria_ex_trs(
                stereometria_vector(0.0f, 0.0f, 0.0f),
                stereometria_quaternio_ex_axe(
                    stereometria_vector(0.0f, 0.0f, 1.0f), nutus),
                stereometria_vector(mensura, mensura, mensura))));
    redde statua_locatae_seriem_addere(index, &l, I);
}

i32
unda_scintillas_locare (
    constans UndaScintillae* s,
              StatuaLocatae* index)
{
    i32 n = ZEPHYRUM;
    i32 numerus;
    i32 k;

    si (!s || !index)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; s->onus > 0.0f && k < UNDA_SCINTILLAE_GYRANTES;
        k++)
    {
        /* unum post alterum apparet; ultimum paulo ante plenum */
        f32 pars     = s->onus * 1.1f * (f32)UNDA_SCINTILLAE_GYRANTES
            - (f32)k;
        f32 angulus  = s->gyrus + (f32)k * ANGULUS_AUREUS;
        f32 radius   = RADIUS_LATUS + (RADIUS_ARTUS - RADIUS_LATUS)
            * s->onus;
        f32 sursum   = s->tempus * SURGENDI_CURSUS + (f32)k * 0.381966f;
        f32 mensura  = MENSURA_PARVA + (MENSURA_MAGNA - MENSURA_PARVA)
            * s->onus;

        si (pars <= 0.0f)
        {
            frange;
        }
        sursum   -= (f32)floor((f64)sursum);
        mensura  *= pars < 1.0f ? pars : 1.0f;
        /* in imo et in summo evanescunt */
        mensura  *= (f32)sqrt(sin((f64)(sursum * STEREOMETRIA_PI)));
        si (s->plenum)
        {
            mensura *= 1.15f + 0.3f * (f32)sin((f64)(s->tempus
                * MICANDI_CURSUS + (f32)k));
        }
        n += _fragmentum_locare(s, index, s->plenum ? COLOR_AUREUS
            : COLOR_ARDENS, stereometria_vector(
                s->x + radius * (f32)sin((f64)angulus),
                s->y + s->altitudo * (0.05f + 1.15f * sursum),
                s->z + radius * (f32)cos((f64)angulus)), angulus, 0.35f,
            mensura);
    }
    per (k = ZEPHYRUM; s->anulus >= 0.0f && k < UNDA_SCINTILLAE_ANULI;
        k++)
    {
        f32 t        = s->anulus / ANULI_TEMPUS;
        f32 angulus  = 2.0f * STEREOMETRIA_PI * (f32)k
            / (f32)UNDA_SCINTILLAE_ANULI;
        f32 radius   = 0.8f + (ANULI_RADIUS - 0.8f) * (1.0f
            - (1.0f - t) * (1.0f - t));

        n += _fragmentum_locare(s, index, COLOR_AUREUS,
            stereometria_vector(s->x + radius * (f32)sin((f64)angulus),
                s->y + 0.5f * s->altitudo,
                s->z + radius * (f32)cos((f64)angulus)), angulus,
            0.5f * STEREOMETRIA_PI, ANULI_MENSURA * (1.0f - t * t));
    }
    numerus = particulae_numerus(s->particulae);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        ParticulaVisa v;

        si (   !particulae_legere(s->particulae, k, &v)
            || v.genus < ZEPHYRUM || v.genus >= (s32)COLORES)
        {
            perge;
        }
        n += _fragmentum_locare(s, index, (Color)v.genus,
            stereometria_vector(v.x, v.y, v.z),
            (f32)(v.signum & LXIII), v.angulus * STEREOMETRIA_PI
                / 180.0f, v.mensura);
    }
    redde n;
}

vacuum
unda_scintillas_purgare (
    UndaScintillae* s)
{
    si (!s)
    {
        redde;
    }
    particulae_purgare(s->particulae);
    s->onus         = 0.0f;
    s->anulus       = -1.0f;
    s->plenum       = FALSUM;
    s->plenum_nunc  = FALSUM;
    s->debitae      = 0.0f;
}
