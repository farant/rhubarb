/* ambulator_unda.c - vide ambulator_unda.h */

#include "ambulator_unda.h"

#include <math.h>
#include <string.h>

#define FREMITUS_MORA      0.28f
#define CLIVUS_SAXI        40.0f     /* gradus: rupes, quicumque color */
/* limaces */
#define ICTUS_RADIUS       1.7f
#define ICTUS_IMPULSUS     13.0f
#define ICTUS_DAMNUM       I
#define ICTUS_SURSUM       5.0f
#define ICTUS_ANTE         0.35f     /* pars impulsus ante, non in latus */
#define ICTUS_MEDIUM       0.15f     /* tam prope medium: latus alternum */
#define CRISTAE_RADIUS     4.5f
#define CRISTAE_ANTE       2.0f
#define CRISTAE_IMPULSUS   9.0f
#define CRISTAE_SURSUM     9.0f
#define CRISTAE_DAMNUM     II
#define ICTUS_ALTITUDO     2.5f

hic_manens constans structura {
     constans character* titulus;
                    f32  lucrum;
       SonitusParametra  p;
} SONI[AMBULATOR_UNDAE_SONI] = {
    { "unda_surgit", 0.7f, { 4.0f, 0.02f, 0.18f, 0.7f, 0.45f, 240.0f,
        -1.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 800.0f, 0.0f,
        0.0f, 0.0f, 0.85f, 0.1f } },
    { "unda_fremit", 0.35f, { 4.0f, 0.16f, 0.12f, 0.0f, 0.34f, 190.0f,
        0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 620.0f, 0.0f,
        0.0f, 0.0f, 0.70f, 0.25f } },
    { "unda_descendit", 0.6f, { 4.0f, 0.001f, 0.06f, 0.8f, 0.28f,
        190.0f, -3.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        600.0f, 0.0f, 0.0f, 0.0f, 0.85f, 0.1f } },
    { "unda_finitur", 0.85f, { 4.0f, 0.001f, 0.14f, 0.9f, 0.65f,
        170.0f, -2.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        700.0f, 0.0f, 0.0f, 0.0f, 0.90f, 0.08f } },
    { "unda_erumpit", 0.9f, { 4.0f, 0.001f, 0.12f, 0.9f, 0.55f, 210.0f,
        2.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1100.0f, 0.0f,
        0.0f, 0.0f, 0.80f, 0.12f } }
};

/* extra tabulam gressus: generator ipse */
interior b32
_procul (
    vacuum* ctx,
       f32  x,
       f32  z,
       f32* y,
       b32* aqua)
{
    constans AmbulatorUnda* a = (constans AmbulatorUnda*)ctx;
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

interior UndaSolum
_solum (
    constans AmbulatorUnda* a,
                       b32  nivalis)
{
    f32 rgb[III];

    si (a->lusor.in_aqua)
    {
        redde UNDA_SOLUM_AQUA;
    }
    si (nivalis)
    {
        redde UNDA_SOLUM_NIX;
    }
    si (a->lusor.inclinatio > CLIVUS_SAXI)
    {
        redde UNDA_SOLUM_SAXUM;
    }
    si (!a->regio)
    {
        redde UNDA_SOLUM_TERRA;
    }
    terrenum_color_soli(a->regio, a->lusor.x, a->lusor.z, rgb);
    si (rgb[I] > rgb[ZEPHYRUM] * 1.02f && rgb[I] > rgb[II] * 1.1f)
    {
        redde UNDA_SOLUM_HERBA;
    }
    commutatio (pulvis_genus_proximum(rgb))
    {
        casus PULVIS_HARENA:
            redde UNDA_SOLUM_HARENA;
        casus PULVIS_SAXUM:
            redde UNDA_SOLUM_SAXUM;
        ordinarius:
            redde UNDA_SOLUM_TERRA;
    }
}

interior vacuum
_sonare (
    constans AmbulatorUnda* a,
       AmbulatorUndaeSonus  sonus,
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
    AmbulatorUnda* a,
              f32  secundae)
{
    constans UndaLusor* u = &a->lusor;

    si (u->incepit)
    {
        _sonare(a, AMBULATOR_UNDAE_SURGIT, 1.0f);
        a->fremitus_mora = FREMITUS_MORA;
    }
    si (u->descendit)
    {
        _sonare(a, AMBULATOR_UNDAE_DESCENDIT, 1.0f);
    }
    si (u->finita)
    {
        _sonare(a, AMBULATOR_UNDAE_FINITUR, u->desiluit ? 0.6f : 1.0f);
    }
    si (u->erumpit)
    {
        _sonare(a, AMBULATOR_UNDAE_ERUMPIT, u->labro ? 1.2f : 1.0f);
    }
    si (!u->vehitur || u->volat)
    {
        redde;
    }
    /* onerata crebrius fremit */
    a->fremitus_mora -= secundae * (1.0f + 1.5f * u->onus);
    si (a->fremitus_mora <= 0.0f)
    {
        a->fremitus_mora = FREMITUS_MORA;
        _sonare(a, AMBULATOR_UNDAE_FREMIT,
            (u->celeritas < u->mores.celeritas ? u->celeritas
                / u->mores.celeritas : 1.0f) + 0.4f * u->onus);
    }
}

interior b32
_ictu_digna (
    constans PugnaCreatura* c,
                       f32  y)
{
    redde c->adest && !c->aliena
        && c->motus != PUGNA_MORITUR && c->motus != PUGNA_PARTITUR
        && c->y > y - ICTUS_ALTITUDO && c->y < y + ICTUS_ALTITUDO;
}

/* limaces a via depellit; ubi finitur crista tollit */
interior vacuum
_limaces_iactare (
             AmbulatorUnda* a,
                     Pugna* pugna,
       constans PugnaMores* mores)
{
    constans UndaLusor* u       = &a->lusor;
                   f64  r       = (f64)(u->facies * STEREOMETRIA_PI
                       / 180.0f);
                   f32 ante    = u->finita ? CRISTAE_ANTE : 0.0f;
                   f32 radius  = u->finita ? CRISTAE_RADIUS
                       : ICTUS_RADIUS;
                   f32 x = u->x + (f32)sin(r) * ante;
                   f32 z = u->z + (f32)cos(r) * ante;
                   i32 k;

    si (!u->finita && (!u->vehitur || u->volat))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        PugnaCreatura* c = &pugna->creaturae[k];
                  f32  d_x;
                  f32  d_z;
                  f32  d;

        si (   !_ictu_digna(c, u->y)
            || (!u->finita && c->motus == PUGNA_DOLET))
        {
            perge;
        }
        d_x  = c->x - x;
        d_z  = c->z - z;
        d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
        si (d > radius)
        {
            perge;
        }
        si (u->finita)
        {
            /* a crista undique et ante */
            d_x = d_x / (d + 0.1f) + (f32)sin(r) * 0.6f;
            d_z = d_z / (d + 0.1f) + (f32)cos(r) * 0.6f;
        }
        alioquin
        {
            /* e via in latus, etiam si recte ante undam stat */
            f32 latus = d_x * (f32)cos(r) - d_z * (f32)sin(r);

            latus = latus > ICTUS_MEDIUM ? 1.0f
                : latus < -ICTUS_MEDIUM ? -1.0f
                : k % II == ZEPHYRUM ? 1.0f : -1.0f;
            d_x = (f32)cos(r) * latus + (f32)sin(r) * ICTUS_ANTE;
            d_z = -(f32)sin(r) * latus + (f32)cos(r) * ICTUS_ANTE;
        }
        d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z)) + 0.001f;
        (vacuum)pugna_creaturam_percutere(pugna, mores, k,
            u->finita ? CRISTAE_DAMNUM : ICTUS_DAMNUM, d_x / d, d_z / d,
            u->finita ? CRISTAE_IMPULSUS : ICTUS_IMPULSUS);
        c->vy = u->finita ? CRISTAE_SURSUM : ICTUS_SURSUM;
    }
}

b32
ambulator_undam_initiare (
             AmbulatorUnda* a,
                   Piscina* piscina,
    constans TerrenumRegio* regio)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    unda_lusor_initiare(&a->lusor, NIHIL);
    a->regio             = regio;
    a->lusor.procul      = _procul;
    a->lusor.procul_ctx  = a;
    a->pictura           = unda_pictura_creare(piscina);
    a->positura          = unda_positura_creare(piscina);
    a->scintillae        = unda_scintillas_creare(piscina);
    redde a->pictura && a->positura && a->scintillae;
}

vacuum
ambulator_undam_sonare (
    AmbulatorUnda* a,
     SonusAmbiens* ambiens)
{
    i32 k;

    a->ambiens = ambiens;
    per (k = ZEPHYRUM; k < AMBULATOR_UNDAE_SONI; k++)
    {
        (vacuum)sonus_brevis_parare(ambiens, SONI[k].titulus,
            &SONI[k].p, (i64)(k + CCC), &a->soni[k]);
    }
}

vacuum
ambulator_undam_premere (
    AmbulatorUnda* a,
      MundusLusor* lusor)
{
    si (unda_lusor_vehitur(&a->lusor))
    {
        si (a->lusor.onerat)
        {
            unda_lusor_salire(&a->lusor);
            redde;
        }
        unda_lusor_desinere(&a->lusor);
        redde;
    }
    (vacuum)unda_lusor_incipere(&a->lusor, lusor);
}

b32
ambulator_undam_exitum_capere (
    AmbulatorUnda* a,
              b32  tenta,
              b32  nova)
{
    si (!tenta)
    {
        a->exitus_tacet = FALSUM;
        redde FALSUM;
    }
    si (nova && !a->exitus_tacet && ambulator_unda_tenet(a))
    {
        si (unda_lusor_vehitur(&a->lusor))
        {
            unda_lusor_desinere(&a->lusor);
        }
        a->exitus_tacet = VERUM;
    }
    redde a->exitus_tacet;
}

vacuum
ambulator_undam_exitum_tacere (
    AmbulatorUnda* a,
              b32  tenta)
{
    a->exitus_tacet = tenta && ambulator_unda_tenet(a);
}

vacuum
ambulator_undam_personae (
      AmbulatorUnda* a,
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
    (vacuum)unda_posituram_personae(a->positura, persona, tituli);
}

b32
ambulator_unda_tenet (
    constans AmbulatorUnda* a)
{
    redde a->lusor.vehitur || a->lusor.desilit;
}

b32
ambulator_undam_curare (
                      AmbulatorUnda* a,
                        MundusLusor* lusor,
     constans AmbulatorUndaeQuadrum* q)
{
    b32 agitur;

    a->lusor.mores  = *q->mores;
    agitur          = unda_lusor_curare(&a->lusor, lusor, q->secundae);
    si (a->lusor.vehitur || a->lusor.finita)
    {
        a->solum = _solum(a, q->nivalis);
    }
    _sonos_curare(a, q->secundae);
    si (   a->positura
        && unda_posituram_gradui(a->positura, &a->lusor, q->secundae))
    {
        agitur = VERUM;
    }
    si (q->pugna)
    {
        _limaces_iactare(a, &q->pugna->pugna, q->pugnae_mores);
    }
    si (   a->pictura
        && unda_picturam_gradui(a->pictura, &a->lusor, a->solum,
               q->secundae))
    {
        agitur = VERUM;
    }
    si (   a->scintillae
        && unda_scintillas_gradui(a->scintillae, &a->lusor,
               lusor->corpus.x, lusor->corpus.y, lusor->corpus.z,
               lusor->forma.altitudo, q->secundae))
    {
        agitur = VERUM;
    }
    redde agitur;
}

i32
ambulator_undam_locare (
    constans AmbulatorUnda* a,
             StatuaLocatae* index)
{
    i32 n = ZEPHYRUM;

    si (a->pictura)
    {
        n += unda_picturam_locare(a->pictura, index);
    }
    si (a->scintillae)
    {
        n += unda_scintillas_locare(a->scintillae, index);
    }
    redde n;
}

vacuum
ambulator_undae_pulvis (
    constans AmbulatorUnda* a,
              PulvisCorpus* corpus,
                       s32* genus)
{
    hic_manens constans s32 GENERA[UNDA_SOLUM_GENERA] = {
        PULVIS_TERRA, PULVIS_HARENA, PULVIS_SAXUM, PULVIS_NIX,
        PULVIS_AQUA, PULVIS_TERRA
    };

    si (!a->lusor.vehitur)
    {
        redde;
    }
    corpus->x            = a->lusor.x;
    corpus->y            = a->lusor.y;
    corpus->z            = a->lusor.z;
    corpus->celeritas_y  = a->lusor.vy;
    corpus->in_aere      = a->lusor.volat;
    corpus->in_solo      = !a->lusor.volat;
    corpus->motus        = PULVIS_MOTUS_UNDA;
    *genus               = GENERA[a->solum];
}
