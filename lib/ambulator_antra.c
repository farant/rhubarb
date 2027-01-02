/* ambulator_antra.c - vide ambulator_antra.h */

#include "ambulator_antra.h"
#include "antrum_statua.h"
#include <string.h>

#define LIMINIS_RADIUS   2.4f
#define LIMINIS_ALTUM    2.0f
#define TRANSITUS_INTUS  0.35f     /* a limine foras: corpus portae fundum
                                   * ad 0 tangit, hic iam nigro proximum */
#define TRANSITUS_LATUS  1.3f      /* inter postes */
#define PUNCTA_QUADRI    VIII      /* cellae examinandae per quadrum */

b32
ambulator_antra_incipere (
    AmbulatorAntra* a,
           Piscina* piscina,
               i64  semen)
{
    i32 k;

    memset(a, ZEPHYRUM, magnitudo(*a));
    antra_incipere(&a->antra, semen);
    per (k = ZEPHYRUM; k < AMBULATOR_ANTRA_FORMAE; k++)
    {
        AntrumStatuae s;

        si (!antrum_statuas_struere(&s, piscina, k + I))
        {
            redde FALSUM;
        }
        a->formae[k] = s.pictura;
        a->solida[k] = s.gressus;
        a->matrices[k]  = (StereometriaMatrix*)piscina_allocare(piscina,
            (memoriae_index)s.pictura->nodorum
                * magnitudo(StereometriaMatrix));
        a->sphaerae[k]  = statua_sphaerae_partium(s.pictura, piscina);
        si (!a->matrices[k] || !a->sphaerae[k])
        {
            redde FALSUM;
        }
        statua_positura(s.pictura, -I, 0.0f, a->matrices[k]);
    }
    a->valet = VERUM;
    redde VERUM;
}

/* ora patentia in statuas locatas; VERUM si copia alia est */
interior b32
_colligere (
    AmbulatorAntra* a)
{
    i32 prior   = a->numerus;
    b32 mutata  = FALSUM;
    i32 k;

    a->numerus = ZEPHYRUM;
    per (k = ZEPHYRUM; k < ANTRA_VICINA; k++)
    {
        constans AntrumCella* c = &a->antra.cellae[k];
                StatuaLocata* l = &a->picturae[a->numerus];
          StereometriaMatrix  locatio;
                         i32  f;

        si (!c->patet)
        {
            perge;
        }
        f        = (i32)((c->os.semen >> VIII)
            % AMBULATOR_ANTRA_FORMAE);
        locatio  = antrum_locatio(&c->os);
        si (   a->numerus >= prior || l->statua != a->formae[f]
            || memcmp(&l->locatio, &locatio, magnitudo(locatio))
                != ZEPHYRUM)
        {
            mutata = VERUM;
        }
        l->statua               = a->formae[f];
        l->matrices             = a->matrices[f];
        l->sphaerae             = a->sphaerae[f];
        l->locatio              = locatio;
        a->gressus[a->numerus]  = a->solida[f];
        a->numerus++;
    }
    redde mutata || a->numerus != prior;
}

/* cellam unam examinare, si castella eius iam nota sunt */
interior vacuum
_cellam_curare (
            AmbulatorAntra* a,
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    s32 c_x;
    s32 c_z;

    si (!antra_cellam_petere(&a->antra, x, z, &c_x, &c_z))
    {
        redde;
    }
    regio = castella_loca_cellae(a->sedes, regio, ANTRUM_CELLA, c_x,
        c_z);
    si (regio)
    {
        (vacuum)antra_curare(&a->antra, regio, x, z);
    }
}

vacuum
ambulator_antra_omnia (
            AmbulatorAntra* a,
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    i32 k;

    /* cella una per vocatum, aut castellum unum ante eam */
    per (k = ZEPHYRUM; a->valet && k < ANTRA_VICINA * V
        && !antra_quieta(&a->antra); k++)
    {
        _cellam_curare(a, regio, x, z);
    }
    (vacuum)_colligere(a);
}

/* idem per gradus: cella pars parva quadro quoque examinatur, ne unum
 * quadrum totam ferat. Responsum idem est ac _cellam_curare */
interior vacuum
_cellam_gradui (
            AmbulatorAntra* a,
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    Opifices* opifices;
         s32  c_x;
         s32  c_z;

    si (!antra_cellam_petere(&a->antra, x, z, &c_x, &c_z))
    {
        a->quaeritur = FALSUM;
        redde;
    }
    regio = castella_loca_cellae(a->sedes, regio, ANTRUM_CELLA, c_x,
        c_z);
    si (!regio)
    {
        redde;               /* castellum unum lectum est: satis */
    }
    si (   !a->quaeritur || a->quaestio.cella_x != c_x
        || a->quaestio.cella_z != c_z)
    {
        antrum_quaestionem_incipere(&a->quaestio, a->antra.semen,
            a->antra.pars, c_x, c_z);
        a->quaeritur = VERUM;
    }
    opifices = castella_loca_opifices(a->sedes);
    si (opifices || quaestio_operis_currit(&a->opus)
        ? quaestio_operis_gradui(&a->opus, opifices, a->sedes,
            antrum_quaestionem_finire, &a->quaestio,
            magnitudo(a->quaestio), regio)
        : antrum_quaestionem_gradui(&a->quaestio, regio, PUNCTA_QUADRI))
    {
        (vacuum)antra_responsum_ponere(&a->antra, &a->quaestio);
        a->quaeritur = FALSUM;
    }
}

b32
ambulator_antra_curare (
            AmbulatorAntra* a,
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    si (!a->valet)
    {
        redde FALSUM;
    }
    _cellam_gradui(a, regio, x, z);
    redde _colligere(a);
}

i32
ambulator_antra_aperturae (
    constans AmbulatorAntra* a,
           TerrenumApertura* aperturae,
                        i32  capacitas)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; a->valet && k < ANTRA_VICINA
        && numerus < capacitas; k++)
    {
        si (a->antra.cellae[k].patet)
        {
            antrum_apertura(&a->antra.cellae[k].os,
                &aperturae[numerus++]);
        }
    }
    redde numerus;
}

constans Antrum*
ambulator_antra_propinquum (
    constans AmbulatorAntra* a,
                        f32  x,
                        f32  y,
                        f32  z)
{
    constans Antrum* os;
                f32  d_x;
                f32  d_y;
                f32  d_z;

    si (!a->valet)
    {
        redde NIHIL;
    }
    os = antra_proximum(&a->antra, x, z);
    si (!os)
    {
        redde NIHIL;
    }
    d_x = x - os->x;
    d_y = y - os->y;
    d_z = z - os->z;
    si (   d_x * d_x + d_z * d_z > LIMINIS_RADIUS * LIMINIS_RADIUS
        || d_y > LIMINIS_ALTUM || d_y < -LIMINIS_ALTUM)
    {
        redde NIHIL;
    }
    redde os;
}

constans Antrum*
ambulator_antra_transitum (
    constans AmbulatorAntra* a,
                        f32  x,
                        f32  y,
                        f32  z)
{
    constans Antrum* os = ambulator_antra_propinquum(a, x, y, z);
                f32  foras;
                f32  latus;

    si (!os)
    {
        redde NIHIL;
    }
    foras = (x - os->x) * os->foras_x + (z - os->z) * os->foras_z;
    latus = (x - os->x) * os->foras_z - (z - os->z) * os->foras_x;
    redde foras < TRANSITUS_INTUS && latus < TRANSITUS_LATUS
        && latus > -TRANSITUS_LATUS ? os : NIHIL;
}
