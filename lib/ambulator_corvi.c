/* ambulator_corvi.c - vide ambulator_corvi.h */

#include "ambulator_corvi.h"
#include "antrum_statua.h"
#include "constitutio_mores.h"
#include "mathematica.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

#define PI                3.14159265f
#define DIMIDIUM          ((s32)(AMBULATOR_CORVI_LATUS / II))
#define RETENTIO          1.1f      /* pars conspectus: tum dimittitur */
#define ARBORUM           6.0f      /* supra terram in cacumine */
#define PORTAE_PERTICAE   VI
#define NOX_AB            20.0f
#define NOX_AD            4.5f
#define AMPLIFICANDI      55.0f     /* hinc corvi crescunt */
#define SEDENTIS_SCALA    1.3f
#define DUCUM_PRIMI       7.0f      /* secundae ante primos duces */
#define DUCTUS_MINIMUS    45.0f     /* propius nemo ducendus est */
#define DUCUM_ANTE        9.0f      /* solum et hoc ante aves legitur */
#define DUCUM_CRESCENDI   25.0f     /* hinc duces crescunt */
#define DUCUM_APPARITIO   1.2f
#define VOCIS_LONGE       50.0f     /* ultra: vox quasi propior */
#define VOCIS_LOCUS       30.0f

/* loca in porta (antrum_statua.c): superliminare et lapis summus */
hic_manens constans CorviLocus IN_PORTA[PORTAE_PERTICAE] = {
    { -2.5f, 4.12f, 0.45f }, { -1.45f, 4.14f, 0.55f },
    { 2.45f, 4.12f, 0.4f }, { 1.35f, 4.14f, 0.55f },
    { -0.45f, 4.77f, 0.3f }, { 0.4f, 4.77f, 0.25f }
};

hic_manens constans ConstitutioMos MORES[] = {
    { "corvi.numerus", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorCorviMores, grex.numerus),
      "0", "20", "1",
      "Crows over each dungeon entrance; 0 for none" },
    { "corvi.sedentes", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorCorviMores, grex.sedentes),
      "0", "20", "1",
      "How many of them sit on the gate by day" },
    { "corvi.altum", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorCorviMores, grex.altum),
      "0", "80", "1",
      "How far above the cliff and trees the circling begins" },
    { "corvi.crassum", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorCorviMores, grex.crassum),
      "2", "100", "2",
      "How tall the column of circling crows is" },
    { "corvi.radius", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorCorviMores, grex.radius),
      "5", "40", "1",
      "How wide the crows circle" },
    { "corvi.celeritas", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorCorviMores, grex.celeritas),
      "2", "20", "0.5",
      "How fast the crows fly" },
    { "corvi.metus", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorCorviMores, grex.metus),
      "0", "40", "1",
      "How close you come before sitting crows fly up" },
    { "corvi.conspectus", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorCorviMores, conspectus),
      "50", "800", "50",
      "From how far away flocks are visible" },
    { "corvi.amplificatio", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorCorviMores, amplificatio),
      "1", "12", "0.5",
      "How much larger than life distant crows are drawn" },
    { "corvi.ductus", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorCorviMores, ductus),
      "0", "700", "20",
      "Within this distance of an entrance crows come and lead the way" },
    { "corvi.ductus_mora", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorCorviMores, ductus_mora),
      "2", "300", "5",
      "Seconds between two visits of the leading crows" }
};

AmbulatorCorviMores
ambulator_corvi_mores_ordinarii (vacuum)
{
    AmbulatorCorviMores m;

    m.grex          = corvi_mores_ordinarii();
    m.conspectus    = 700.0f;
    m.amplificatio  = 5.0f;
    m.ductus        = 420.0f;
    m.ductus_mora   = 28.0f;
    redde m;
}

b32
ambulator_corvi_constitutio_instituere (
            Constitutio* tabula,
    AmbulatorCorviMores* mores,
       ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "corvi", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}

b32
ambulator_corvi_incipere (
    AmbulatorCorvi* a,
           Piscina* piscina,
               i64  semen)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->semen       = semen;
    a->ducum_mora  = DUCUM_PRIMI;
    a->vocis_mora  = 4.0f;
    sors_seminare(&a->sors, semen, 0xCA3A);
    a->valet = corvi_picturam_struere(&a->pictura, piscina);
    redde a->valet;
}

/* cella (c_x, c_z) semper eundem locum memoriae tenet */
interior AntrumCella*
_cella (
    AmbulatorCorvi* a,
               s32  c_x,
               s32  c_z)
{
    s32 latus  = (s32)AMBULATOR_CORVI_LATUS;
    s32 m_x    = (c_x % latus + latus) % latus;
    s32 m_z    = (c_z % latus + latus) % latus;

    redde &a->cellae[m_z * latus + m_x];
}

b32
ambulator_corvi_curare (
           AmbulatorCorvi* a,
    constans TerrenumRegio* regio,
            constans Antra* portae,
                       f32  x,
                       f32  z,
                       i32  puncta)
{
    s32 media_x = (s32)floor((f64)(x / ANTRUM_CELLA));
    s32 media_z = (s32)floor((f64)(z / ANTRUM_CELLA));
    s32 ordo;
    s32 i;
    s32 j;
    i32 k;

    si (!a->valet)
    {
        redde FALSUM;
    }
    a->regio = regio;
    per (k = ZEPHYRUM; k < ANTRA_VICINA; k++)
    {
        constans AntrumCella* c = &portae->cellae[k];

        si (   c->lecta
            && c->cella_x - media_x <= DIMIDIUM
            && media_x - c->cella_x <= DIMIDIUM
            && c->cella_z - media_z <= DIMIDIUM
            && media_z - c->cella_z <= DIMIDIUM)
        {
            *_cella(a, c->cella_x, c->cella_z) = *c;
        }
    }
    si (a->quaeritur)
    {
           Opifices* opifices = castella_loca_opifices(a->sedes);
        AntrumCella* c = _cella(a, a->quaestio.cella_x,
            a->quaestio.cella_z);

        /* regio data altitudines docet, haec loca */
        regio = castella_loca_cellae(a->sedes, regio, ANTRUM_CELLA,
            a->quaestio.cella_x, a->quaestio.cella_z);
        si (   !regio
            || !(opifices || quaestio_operis_currit(&a->opus)
                ? quaestio_operis_gradui(&a->opus, opifices, a->sedes,
                    antrum_quaestionem_finire, &a->quaestio,
                    magnitudo(a->quaestio), regio)
                : antrum_quaestionem_gradui(&a->quaestio, regio,
                    puncta)))
        {
            redde VERUM;
        }
        a->quaeritur  = FALSUM;
        c->cella_x    = a->quaestio.cella_x;
        c->cella_z    = a->quaestio.cella_z;
        c->lecta      = VERUM;
        c->patet      = a->quaestio.patet;
        c->os         = a->quaestio.os;
        redde VERUM;
    }
    /* anuli a medio; intimos index portarum ipse mox leget */
    per (ordo = III; ordo <= DIMIDIUM; ordo++)
    {
        per (j = -ordo; j <= ordo; j++)
        {
            per (i = -ordo; i <= ordo; i++)
            {
                AntrumCella* c = _cella(a, media_x + i, media_z + j);

                si (   (i > -ordo && i < ordo && j > -ordo && j < ordo)
                    || (c->lecta && c->cella_x == media_x + i
                        && c->cella_z == media_z + j))
                {
                    perge;
                }
                antrum_quaestionem_incipere(&a->quaestio, a->semen,
                    portae->pars, media_x + i, media_z + j);
                a->quaeritur = VERUM;
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

/* loca sedendi: in porta, deinde in humo ante eam, media via libera */
interior vacuum
_sedem_struere (
    constans TerrenumRegio* regio,
           constans Antrum* os,
                       f32  radius,
                CorviSedes* sedes)
{
    StereometriaMatrix locatio = antrum_locatio(os);
                   i32 k;

    memset(sedes, ZEPHYRUM, magnitudo(*sedes));
    sedes->medium.x  = os->x;
    sedes->medium.y  = os->y;
    sedes->medium.z  = os->z;
    sedes->foras_x   = os->foras_x;
    sedes->foras_z   = os->foras_z;
    per (k = ZEPHYRUM; k < CORVI_PERTICAE; k++)
    {
        StereometriaVector p;

        si (k < PORTAE_PERTICAE)
        {
            p = stereometria_punctum_transformare(locatio,
                stereometria_vector(IN_PORTA[k].x, IN_PORTA[k].y,
                    IN_PORTA[k].z), NIHIL);
        }
        alioquin
        {
            i32 n      = k - PORTAE_PERTICAE;
            f32 latus  = (n % II) ? 1.0f : -1.0f;
            f32 ante   = 2.4f + 0.85f * (f32)(n / II);
            f32 foris  = 1.7f + 0.9f * (f32)((n * III) % IV);

            p    = stereometria_punctum_transformare(locatio,
                stereometria_vector(latus * foris, 0.0f, ante), NIHIL);
            p.y  = terrenum_altitudo(regio, p.x, p.z) + 0.02f;
        }
        sedes->perticae[k].x = p.x;
        sedes->perticae[k].y = p.y;
        sedes->perticae[k].z = p.z;
    }
    sedes->perticarum  = CORVI_PERTICAE;
    sedes->cacumen     = os->y;
    per (k = ZEPHYRUM; k < XXIV; k++)
    {
        f64 sinus;
        f64 cosinus;
        f32 longe = radius * (k < VIII ? 0.45f : 1.1f);
        f32 y;

        mathematica_sinus_cosinus((f64)k * 0.3926990817, &sinus,
            &cosinus);
        y = terrenum_altitudo(regio, os->x + (f32)sinus * longe,
            os->z + (f32)cosinus * longe);
        sedes->cacumen = y > sedes->cacumen ? y : sedes->cacumen;
    }
    sedes->cacumen += ARBORUM;
}

interior f32
_distantia (
    f32 d_x,
    f32 d_z)
{
    redde (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
}

/* os in cellis notum, cuius semen datum est */
interior constans Antrum*
_os_seminis (
    constans AmbulatorCorvi* a,
                        i64  semen)
{
    i32 k;

    per (k = ZEPHYRUM; k < AMBULATOR_CORVI_CELLAE; k++)
    {
        si (a->cellae[k].patet && a->cellae[k].os.semen == semen)
        {
            redde &a->cellae[k].os;
        }
    }
    redde NIHIL;
}

/* aves gregis volantes ab oculo */
interior vacuum
_gregem_avertere (
    constans AmbulatorCorvi* a,
                      Corvi* g,
                        f32  secundae)
{
    i32 k;

    per (k = ZEPHYRUM; a->oculus_notus && k < g->numerus; k++)
    {
        corvi_oculum_vitare(&g->aves[k], &a->oculus,
            secundae > 0.1f ? 0.1f : secundae);
    }
}

/* greges ad ora in conspectu; ceteri dimittuntur */
interior vacuum
_greges_curare (
                  AmbulatorCorvi* a,
    constans AmbulatorCorviMores* mores,
                             f32  x,
                             f32  z,
                             b32  nox)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < AMBULATOR_CORVI_GREGES; k++)
    {
         AmbulatorGrexCorvorum* g   = &a->greges[k];
               constans Antrum* os = g->vivit ? _os_seminis(a, g->semen)
                   : NIHIL;

        g->vivit = os != NIHIL
            && os->x == g->corvi.sedes.medium.x
            && os->z == g->corvi.sedes.medium.z
            && _distantia(os->x - x, os->z - z)
                < mores->conspectus * RETENTIO;
    }
    per (k = ZEPHYRUM; k < AMBULATOR_CORVI_CELLAE; k++)
    {
           constans Antrum* os     = &a->cellae[k].os;
     AmbulatorGrexCorvorum* locus  = NIHIL;
                CorviSedes  sedes;

        si (   !a->cellae[k].patet
            || _distantia(os->x - x, os->z - z) > mores->conspectus)
        {
            perge;
        }
        per (j = ZEPHYRUM; j < AMBULATOR_CORVI_GREGES; j++)
        {
            AmbulatorGrexCorvorum* g = &a->greges[j];

            si (g->vivit && g->semen == os->semen)
            {
                frange;
            }
            si (!g->vivit && !locus)
            {
                locus = g;
            }
        }
        si (j < AMBULATOR_CORVI_GREGES || !locus)
        {
            perge;
        }
        _sedem_struere(a->regio, os, mores->grex.radius, &sedes);
        corvi_incipere(&locus->corvi, os->semen, &mores->grex, &sedes,
            nox);
        locus->semen = os->semen;
        locus->vivit = VERUM;
    }
}

/* os proximum cuius grex vivit, aut NIHIL */
interior constans CorviSedes*
_proxima (
    constans AmbulatorCorvi* a,
                        f32  x,
                        f32  z,
                        f32* distantia)
{
    constans CorviSedes* optima = NIHIL;
                    i32  k;

    per (k = ZEPHYRUM; k < AMBULATOR_CORVI_GREGES; k++)
    {
        constans CorviSedes* s = &a->greges[k].corvi.sedes;
                        f32  d;

        si (   !a->greges[k].vivit
            || a->greges[k].corvi.numerus == ZEPHYRUM)
        {
            perge;
        }
        d = _distantia(s->medium.x - x, s->medium.z - z);
        si (!optima || d < *distantia)
        {
            optima      = s;
            *distantia  = d;
        }
    }
    redde optima;
}

/* duces evocare et movere; vocem gregis longinqui parare */
interior vacuum
_duces_curare (
                  AmbulatorCorvi* a,
    constans AmbulatorCorviMores* mores,
                             f32  x,
                             f32  z,
                             b32  nox,
                             f32  secundae)
{
                    f32  distantia  = 0.0f;
    constans CorviSedes* s          = _proxima(a, x, z, &distantia);
                    f32  solum      = terrenum_altitudo(a->regio, x, z);
                    f32  sola[CORVI_DUCES];
                    i32  k;

    a->vocis_mora -= secundae;
    si (s && a->vocis_mora <= 0.0f)
    {
        a->vocis_mora = 7.0f + 11.0f * sors_f32(&a->sors);
        si (   !nox && distantia > VOCIS_LONGE
            && distantia < mores->ductus)
        {
            a->vox         = VERUM;
            a->vox_loci.x  = x + (s->medium.x - x) / distantia
                * VOCIS_LOCUS;
            a->vox_loci.z  = z + (s->medium.z - z) / distantia
                * VOCIS_LOCUS;
        }
    }
    si (a->duces.numerus == ZEPHYRUM)
    {
        si (   nox || !s || distantia < DUCTUS_MINIMUS
            || distantia > mores->ductus)
        {
            redde;
        }
        a->ducum_mora -= secundae;
        si (a->ducum_mora > 0.0f)
        {
            redde;
        }
        a->ducum_mora = mores->ductus_mora;
        a->ducum_ordo++;
        corvi_duces_evocare(&a->duces, a->semen + a->ducum_ordo, x, z,
            solum, &s->medium);
    }
    per (k = ZEPHYRUM; k < CORVI_DUCES; k++)
    {
        constans Corvus* c    = &a->duces.aves[k];
                    f32  l    = _distantia(c->vx, c->vz) + 0.01f;
                    f32  hic  = terrenum_altitudo(a->regio, c->x, c->z);
                    f32  ibi = terrenum_altitudo(a->regio,
                        c->x + c->vx / l * DUCUM_ANTE,
                        c->z + c->vz / l * DUCUM_ANTE);

        sola[k] = ibi > hic ? ibi : hic;
    }
    (vacuum)corvi_duces_gradi(&a->duces, &mores->grex, secundae, sola,
        x, solum, z, a->oculus_notus ? &a->oculus : NIHIL);
    si (   a->duces.praeterierunt && a->duces.numerus > ZEPHYRUM
        && a->duces.aetas > 0.0f)
    {
        /* transeuntes semel clamant */
        si (!a->ducum_clamor)
        {
            a->vox         = VERUM;
            a->vox_loci.x  = a->duces.aves[ZEPHYRUM].x;
            a->vox_loci.z  = a->duces.aves[ZEPHYRUM].z;
        }
        a->ducum_clamor = VERUM;
    }
    alioquin
    {
        a->ducum_clamor = FALSUM;
    }
}

b32
ambulator_corvi_gradui (
                  AmbulatorCorvi* a,
    constans AmbulatorCorviMores* mores,
                             f32  x,
                             f32  z,
                             f32  hora,
                             f32  secundae)
{
    b32 nox     = hora >= 0.0f && (hora > NOX_AB || hora < NOX_AD);
    b32 adsunt  = FALSUM;
    i32 k;

    si (!a->valet || !a->regio)
    {
        redde FALSUM;
    }
    si (memcmp(&a->prior, &mores->grex, magnitudo(a->prior))
        != ZEPHYRUM)
    {
        a->prior = mores->grex;
        per (k = ZEPHYRUM; k < AMBULATOR_CORVI_GREGES; k++)
        {
            a->greges[k].vivit = FALSUM;
        }
    }
    _greges_curare(a, mores, x, z, nox);
    _duces_curare(a, mores, x, z, nox, secundae);
    per (k = ZEPHYRUM; k < AMBULATOR_CORVI_GREGES; k++)
    {
        si (a->greges[k].vivit && a->greges[k].corvi.numerus > ZEPHYRUM)
        {
            corvi_gradi(&a->greges[k].corvi, &mores->grex, secundae,
                nox, x, z);
            _gregem_avertere(a, &a->greges[k].corvi, secundae);
            adsunt = VERUM;
        }
    }
    redde adsunt;
}

vacuum
ambulator_corvi_oculum_ponere (
        AmbulatorCorvi* a,
    StereometriaVector  oculus)
{
    i32 k;

    a->oculus.x      = oculus.x;
    a->oculus.y      = oculus.y;
    a->oculus.z      = oculus.z;
    a->oculus_notus  = VERUM;
    per (k = ZEPHYRUM; k < AMBULATOR_CORVI_GREGES; k++)
    {
        si (a->greges[k].vivit)
        {
            _gregem_avertere(a, &a->greges[k].corvi, 0.0f);
        }
    }
    per (k = ZEPHYRUM; k < a->duces.numerus; k++)
    {
        corvi_oculum_vitare(&a->duces.aves[k], &a->oculus, 0.0f);
    }
}

vacuum
ambulator_corvi_locare (
          constans AmbulatorCorvi* a,
     constans AmbulatorCorviMores* mores,
               StereometriaVector  oculus,
                    StatuaLocatae* index)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; a->valet && k < AMBULATOR_CORVI_GREGES; k++)
    {
        constans Corvi* g = &a->greges[k].corvi;

        per (j = ZEPHYRUM; a->greges[k].vivit && j < g->numerus; j++)
        {
            constans Corvus* c = &g->aves[j];
                        f32  scala = corvi_scala(stereometria_longitudo(
                            stereometria_subtrahere(stereometria_vector(
                                c->x, c->y, c->z), oculus)),
                            AMPLIFICANDI, mores->amplificatio);

            si (c->status == CORVUS_SEDET && scala > SEDENTIS_SCALA)
            {
                scala = SEDENTIS_SCALA;
            }
            corvi_picturam_locare(&a->pictura, c, scala, index);
        }
    }
    per (j = ZEPHYRUM; a->valet && j < a->duces.numerus; j++)
    {
        constans Corvus* c = &a->duces.aves[j];
                    f32  scala = corvi_scala(stereometria_longitudo(
                        stereometria_subtrahere(stereometria_vector(
                            c->x, c->y, c->z), oculus)),
                        DUCUM_CRESCENDI, mores->amplificatio);

        si (a->duces.aetas < DUCUM_APPARITIO)
        {
            scala *= a->duces.aetas / DUCUM_APPARITIO + 0.02f;
        }
        corvi_picturam_locare(&a->pictura, c, scala, index);
    }
}

b32
ambulator_corvi_vocem_haurire (
    AmbulatorCorvi* a,
               f32* x,
               f32* z)
{
    i32 k;

    si (a->vox)
    {
        a->vox  = FALSUM;
        *x      = a->vox_loci.x;
        *z      = a->vox_loci.z;
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < AMBULATOR_CORVI_GREGES; k++)
    {
        si (   a->greges[k].vivit
            && corvi_vocem_haurire(&a->greges[k].corvi, x, z))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

i32
ambulator_corvi_greges (
    constans AmbulatorCorvi* a)
{
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < AMBULATOR_CORVI_GREGES; k++)
    {
        n += a->greges[k].vivit != FALSUM;
    }
    redde n;
}
