/* ambulator_aliger.c - vide ambulator_aliger.h */

#include "ambulator_aliger.h"
#include "chorda.h"
#include "figura.h"
#include "thema.h"

#include <stdio.h>
#include <string.h>

#define NEGATAE_MORA      1.8f      /* s: signum negatae vocationis */
#define AURAE_MORA        0.42f
#define AURAE_CELERITAS   19.0f     /* ab hac aura sibilat */
#define CORPUS_RADIUS     0.7f
#define SIGNI_LITTERA     VI        /* pixela */
#define SIGNI_LINEA       XII
#define TACTUS_PLENUS     8.0f
#define SUB_MORA        0.5f      /* secundae inter inspectiones soli */
#define SUB_SICCUM      0.3f      /* solum tantum supra aquam */
#define SUB_CLIVUS      0.5f      /* altitudo per unitatem */

hic_manens constans structura {
     constans character* titulus;
                    f32  lucrum;
       SonitusParametra  p;
} SONI[AMBULATOR_ALIGERI_SONI] = {
    { "aliger_ala", 0.40f, { 4.0f, 0.05f, 0.07f, 0.2f, 0.20f, 330.0f,
        -2.2f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 900.0f, 0.0f,
        0.0f, 0.0f, 0.80f, 0.15f } },
    { "aliger_surgit", 0.45f, { 4.0f, 0.06f, 0.16f, 0.3f, 0.45f,
        260.0f, 1.8f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1000.0f,
        0.0f, 0.0f, 0.0f, 0.80f, 0.12f } },
    { "aliger_tangit", 0.60f, { 4.0f, 0.001f, 0.05f, 0.8f, 0.22f,
        200.0f, -3.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        650.0f, 0.0f, 0.0f, 0.0f, 0.85f, 0.1f } },
    { "aliger_pulsus", 0.70f, { 4.0f, 0.001f, 0.06f, 0.9f, 0.25f,
        260.0f, -3.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        1100.0f, 0.0f, 0.0f, 0.0f, 0.90f, 0.1f } },
    { "aliger_aura", 0.22f, { 4.0f, 0.22f, 0.15f, 0.0f, 0.40f, 420.0f,
        0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1300.0f, 260.0f,
        0.0f, 0.0f, 0.70f, 0.25f } },
    { "aliger_frondes", 0.55f, { 4.0f, 0.02f, 0.18f, 0.2f, 0.35f,
        900.0f, -1.2f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        3200.0f, 500.0f, 0.0f, 0.0f, 0.75f, 0.35f } }
};

/* extra tabulam gressus: generator ipse */
interior b32
_procul (
    vacuum* datum,
       f32  x,
       f32  z,
       f32* y,
       b32* aqua)
{
    constans AmbulatorAliger* a = (constans AmbulatorAliger*)datum;
                         f32  libra;

    si (!a->regio)
    {
        redde FALSUM;
    }
    *y     = terrenum_altitudo(a->regio, x, z);
    libra  = terrenum_aqua_loci(a->regio, x, z);
    *aqua  = libra > *y;
    si (*aqua)
    {
        *y = libra;
    }
    redde VERUM;
}

interior b32
_molle (
    vacuum* datum,
       f32  x,
       f32  y,
       f32  z,
       f32  normalis[III],
       f32* altum)
{
    constans AmbulatorAliger* a = (constans AmbulatorAliger*)datum;
          StereometriaVector  n;

    si (!arborum_comae_tangere(&a->comae, x, y, z, CORPUS_RADIUS, &n,
        altum))
    {
        redde FALSUM;
    }
    normalis[ZEPHYRUM]  = n.x;
    normalis[I]         = n.y;
    normalis[II]        = n.z;
    redde VERUM;
}

interior vacuum
_sonare (
    constans AmbulatorAliger* a,
       AmbulatorAligeriSonus  sonus,
                         f32  lucrum)
{
    si (a->ambiens)
    {
        (vacuum)sonus_brevis_sonare(a->ambiens, &a->soni[sonus],
            SONI[sonus].lucrum * lucrum, 0.0f);
    }
}

interior vacuum
_sonos_curare (
    AmbulatorAliger* a,
                f32  secundae)
{
    constans Aliger* m = &a->lusor.machina;
                f32  vis;

    a->negata = a->negata > secundae ? a->negata - secundae : 0.0f;
    si (   !a->lusor.vehitur
        && a->lusor.vocatio.modus == ALIGER_VOCATIO_QUIETA)
    {
        redde;
    }
    si (m->pulsat)
    {
        _sonare(a, AMBULATOR_ALIGERI_ALA, m->volat ? 1.0f : 0.6f);
    }
    si (m->emissa)
    {
        _sonare(a, AMBULATOR_ALIGERI_SURGIT, 1.0f);
    }
    si (m->descendit)
    {
        vis = m->descensus_vis / TACTUS_PLENUS;
        _sonare(a, AMBULATOR_ALIGERI_TANGIT, 0.35f + 0.65f
            * (vis > 1.0f ? 1.0f : vis));
    }
    si (m->repulsa)
    {
        _sonare(a, AMBULATOR_ALIGERI_PULSUS, 1.0f);
    }
    si (m->frondes > 0.0f)
    {
        _sonare(a, AMBULATOR_ALIGERI_FRONDES, 0.3f + 0.7f * m->frondes);
    }
    a->aurae_mora -= secundae;
    si (   m->volat && a->aurae_mora <= 0.0f
        && m->celeritas > AURAE_CELERITAS)
    {
        vis            = (m->celeritas - AURAE_CELERITAS) / 16.0f;
        a->aurae_mora  = AURAE_MORA;
        _sonare(a, AMBULATOR_ALIGERI_AURA, 0.25f + (vis > 1.0f ? 1.0f
            : vis));
    }
}

b32
ambulator_aligerum_initiare (
           AmbulatorAliger* a,
                   Piscina* piscina,
    constans TerrenumRegio* regio,
           constans Statua* statua,
           constans chorda* tituli)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    aliger_lusor_initiare(&a->lusor, NIHIL);
    a->regio               = regio;
    a->lusor.procul        = _procul;
    a->lusor.procul_datum  = a;
    a->lusor.molle         = _molle;
    a->lusor.molle_datum   = a;
    arborum_comae_initiare(&a->comae);
    a->statua    = aliger_statuam_creare(piscina, statua, tituli);
    a->positura  = sessor_posituram_creare(piscina);
    redde a->statua != NIHIL;
}

vacuum
ambulator_aligerum_sonare (
    AmbulatorAliger* a,
       SonusAmbiens* ambiens)
{
    i32 k;

    a->ambiens = ambiens;
    per (k = ZEPHYRUM; k < AMBULATOR_ALIGERI_SONI; k++)
    {
        (vacuum)sonus_brevis_parare(ambiens, SONI[k].titulus,
            &SONI[k].p, (i64)(k + CD), &a->soni[k]);
    }
}

b32
ambulator_aliger_propinquus (
    constans AmbulatorAliger* a,
        constans MundusLusor* lusor)
{
    redde aliger_lusor_prope(&a->lusor, lusor);
}

vacuum
ambulator_aligerum_evocare (
    AmbulatorAliger* a,
        MundusLusor* lusor)
{
    si (a->statua)
    {
        (vacuum)aliger_lusor_evocare(&a->lusor, lusor);
    }
}

b32
ambulator_aligerum_vocare (
    AmbulatorAliger* a,
        MundusLusor* lusor)
{
    si (!a->statua)
    {
        redde FALSUM;
    }
    si (aliger_lusor_vocare(&a->lusor, lusor))
    {
        a->negata = 0.0f;
        redde VERUM;
    }
    /* iam veniens aut iam propinqua non negatur */
    si (   a->lusor.vocatio.modus == ALIGER_VOCATIO_QUIETA
        && !aliger_lusor_prope(&a->lusor, lusor))
    {
        a->negata = NEGATAE_MORA;
    }
    redde FALSUM;
}

b32
ambulator_aligerum_agere (
    AmbulatorAliger* a,
        MundusLusor* lusor)
{
    si (a->lusor.vehitur)
    {
        redde aliger_lusor_descendere(&a->lusor);
    }
    redde a->statua && aliger_lusor_prope(&a->lusor, lusor)
        && aliger_lusor_ascendere(&a->lusor, lusor);
}

vacuum
ambulator_aligerum_signum_pingere (
    constans AmbulatorAliger* a,
        constans MundusLusor* lusor,
                     Mandata* md,
                         s32  x,
                         s32  y,
                         s32  latitudo,
                         s32  altitudo,
          constans character* bulla)
{
    character linea[XXXII];
        Fines f;
          b32 prope = aliger_lusor_prope(&a->lusor, lusor);

    si (   !a->statua || (prope && !bulla)
        || (!prope && a->negata <= 0.0f))
    {
        redde;
    }
    si (prope)
    {
        sprintf(linea, "%s Ride", bulla);
    }
    alioquin
    {
        sprintf(linea, "No room here");
    }
    f.latitudo  = (s32)strlen(linea) * SIGNI_LITTERA + VIII;
    f.altitudo  = SIGNI_LINEA + II;
    f.x         = x + (latitudo - f.latitudo) / II;
    f.y         = y + altitudo - altitudo / IV;
    mandata_rectangulum(md, f, figura_color_thematis(COLOR_BACKGROUND),
        VERUM);
    mandata_textus(md, f.x + IV, f.y + III, chorda_ex_literis(linea,
        md->piscina), ZEPHYRUM, figura_color_thematis(COLOR_TEXT));
}

vacuum
ambulator_aligerum_personae (
    AmbulatorAliger* a,
    constans Statua* persona,
    constans chorda* tituli,
                i32  generatio)
{
    si (   !a->positura || (persona == a->persona
               && generatio == a->generatio))
    {
        redde;
    }
    a->persona    = persona;
    a->generatio  = generatio;
    (vacuum)sessor_posituram_personae(a->positura, persona, tituli);
}

b32
ambulator_aliger_tenet (
    constans AmbulatorAliger* a)
{
    redde a->lusor.vehitur;
}

/* solum sub machina semel per dimidiam secundam inspicitur */
interior vacuum
_solum_sub_se_legere (
    AmbulatorAliger* a,
                f32  secundae)
{
    constans Aliger* m = &a->lusor.machina;
                f32  y;
                f32  d_x;
                f32  d_z;

    si (!a->lusor.vehitur)
    {
        a->sub_valet  = FALSUM;
        a->sub_mora   = 0.0f;
        redde;
    }
    a->sub_mora -= secundae;
    si (!a->regio || a->sub_mora > 0.0f)
    {
        redde;
    }
    a->sub_mora  = SUB_MORA;
    y            = terrenum_altitudo(a->regio, m->x, m->z);
    si (terrenum_aqua_loci(a->regio, m->x, m->z) > y - SUB_SICCUM)
    {
        redde;
    }
    d_x  = terrenum_altitudo(a->regio, m->x + 1.0f, m->z)
        - terrenum_altitudo(a->regio, m->x - 1.0f, m->z);
    d_z  = terrenum_altitudo(a->regio, m->x, m->z + 1.0f)
        - terrenum_altitudo(a->regio, m->x, m->z - 1.0f);
    si (d_x * d_x + d_z * d_z > 4.0f * SUB_CLIVUS * SUB_CLIVUS)
    {
        redde;
    }
    a->sub_x      = m->x;
    a->sub_z      = m->z;
    a->sub_valet  = VERUM;
}

b32
ambulator_aliger_solum_tutum (
    constans AmbulatorAliger* a,
                         f32* x,
                         f32* z)
{
    si (!a->sub_valet || !a->lusor.vehitur)
    {
        redde FALSUM;
    }
    *x = a->sub_x;
    *z = a->sub_z;
    redde VERUM;
}

vacuum
ambulator_aligerum_purgare (
    AmbulatorAliger* a,
        MundusLusor* lusor)
{
    si (a->lusor.vehitur)
    {
        aliger_lusor_purgare(&a->lusor, lusor);
    }
}

b32
ambulator_aligerum_curare (
              AmbulatorAliger* a,
                  MundusLusor* lusor,
    constans AligerLusorMores* mores,
                          f32  secundae)
{
    b32 agitur;

    si (!a->statua)
    {
        redde FALSUM;
    }
    a->lusor.mores  = *mores;
    agitur          = aliger_lusor_curare(&a->lusor, lusor, secundae);
    _sonos_curare(a, secundae);
    _solum_sub_se_legere(a, secundae);
    aliger_statuam_gradui(a->statua, &a->lusor.machina, secundae);
    redde agitur;
}

vacuum
ambulator_aligerum_arbores (
          AmbulatorAliger* a,
    constans StatuaLocata* arbores,
                      i32  numerus)
{
    arborum_comae_colligere(&a->comae, arbores, a->lusor.vehitur
        ? numerus : ZEPHYRUM, a->lusor.machina.x, a->lusor.machina.z);
}

vacuum
ambulator_aligerum_locare (
    AmbulatorAliger* a,
      StatuaLocatae* index)
{
    StatuaLocata l;

    si (!a->statua || !a->lusor.adest)
    {
        redde;
    }
    aliger_statuam_locare(a->statua, &a->lusor.picta, a->lusor.libra,
        &l);
    (vacuum)statua_locatae_seriem_addere(index, &l, I);
}

vacuum
ambulator_aligeri_personam (
    constans AmbulatorAliger* a,
                         f32  facies,
                StatuaLocata* locata)
{
    SessorSedes sedes;

    si (!a->statua || !a->positura || !a->lusor.vehitur)
    {
        redde;
    }
    aliger_statuae_sedes(a->statua, &sedes);
    sessor_posituram_locare(a->positura, &sedes, facies,
        aliger_lusor_sedet(&a->lusor), locata);
}
