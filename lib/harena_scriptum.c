/* harena_scriptum.c - molae per scriptum: vide harena_scriptum.h */

#include "harena_scriptum.h"
#include "scriptum_ludi.h"
#include "stereometria.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PI_DIMIDIUM  1.57079632679489661923

structura HarenaScriptum {
          HarenaMachinae* machinae;
                Scriptum* scriptum;
                     i32  structa;       /* solum cuius memoria est */
                     i32  ad_inspectionem;
                     i32  mora;          /* nuntii */
               character  nuntius[SCRIPTUM_CAUSA + XXXII];
                     i64  vocationes;
                     i64  instructiones;
    /* vocatio currens: quae porta petat */
       constans HarenaMola* mola;
     constans PugnaAthleta* lusor;       /* proximus */
                       f64  distantia;
                       f32  velocitas;
                       b32  data;
};

interior b32
_numerum_reddere (
      ScriptumValor* exitus,
                f64  numerus)
{
    exitus->genus    = SCRIPTUM_NUMERUS;
    exitus->numerus  = numerus;
    redde VERUM;
}

interior b32
_lusoris_distantia (
                    vacuum* contextus,
    constans ScriptumValor* argumenta,
                       i32  numerus,
             ScriptumValor* exitus)
{
    (vacuum)argumenta;
    redde numerus == ZEPHYRUM && _numerum_reddere(exitus,
        ((HarenaScriptum*)contextus)->distantia);
}

/* trabs utrimque eadem est: angulus ad lusorem modulo dimidio gyro */
interior b32
_lusoris_latus (
                    vacuum* contextus,
    constans ScriptumValor* argumenta,
                       i32  numerus,
             ScriptumValor* exitus)
{
     constans HarenaScriptum* hs = (HarenaScriptum*)contextus;
          StereometriaVector  d  = stereometria_quaternio_vertere(
              hs->mola->situs.versio, stereometria_vector(1.0f, 0.0f,
              0.0f));
    f64 x        = (f64)(hs->lusor->x - hs->mola->x);
    f64 z        = (f64)(hs->lusor->z - hs->mola->z);
    f64 angulus  = atan2(-z, x) - atan2((f64)-d.z, (f64)d.x);

    (vacuum)argumenta;
    dum (angulus > PI_DIMIDIUM)
    {
        angulus -= 2.0 * PI_DIMIDIUM;
    }
    dum (angulus < -PI_DIMIDIUM)
    {
        angulus += 2.0 * PI_DIMIDIUM;
    }
    redde numerus == ZEPHYRUM && _numerum_reddere(exitus,
        angulus < 0.0 ? -1.0 : 1.0);
}

interior b32
_molae_signum (
                    vacuum* contextus,
    constans ScriptumValor* argumenta,
                       i32  numerus,
             ScriptumValor* exitus)
{
    (vacuum)argumenta;
    redde numerus == ZEPHYRUM && _numerum_reddere(exitus,
        (f64)((HarenaScriptum*)contextus)->mola->signum);
}

interior b32
_molam_vertere (
                    vacuum* contextus,
    constans ScriptumValor* argumenta,
                       i32  numerus,
             ScriptumValor* exitus)
{
    HarenaScriptum* hs = (HarenaScriptum*)contextus;

    (vacuum)exitus;
    /* negatum etiam NaN recusat: corpora sana maneant */
    si (   numerus != I || argumenta[ZEPHYRUM].genus != SCRIPTUM_NUMERUS
        || !(fabs(argumenta[ZEPHYRUM].numerus) <= 20.0))
    {
        redde FALSUM;
    }
    hs->velocitas  = (f32)argumenta[ZEPHYRUM].numerus;
    hs->data       = VERUM;
    redde VERUM;
}

interior vacuum
_nuntiare (
        HarenaScriptum* hs,
    constans character* initium,
    constans character* causa,
                   i32  mora)
{
    sprintf(hs->nuntius, "%.30s%.250s", initium, causa);
    hs->mora = mora;
    fprintf(stderr, "harena: %s\n", hs->nuntius);
}

interior b32
_molam_regere (
                     vacuum* contextus,
    constans HarenaMachinae* m,
                        i32  mola,
             constans Pugna* pugna,
                        f32* velocitas)
{
    HarenaScriptum* hs = (HarenaScriptum*)contextus;
               i32  k;

    si (hs->structa != m->structa)
    {
        hs->structa = m->structa;
        scriptum_memoriam_vacare(hs->scriptum);
    }
    hs->mola   = &m->molae[mola];
    hs->data   = FALSUM;
    hs->lusor  = NIHIL;
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        constans PugnaAthleta* a  = &pugna->athletae[k];
                          f64  x   = (f64)(a->x
                              - hs->mola->x);
                          f64 z   = (f64)(a->z
                              - hs->mola->z);
                          f64 d   = sqrt(x * x
                              + z * z);

        si (!hs->lusor || d < hs->distantia)
        {
            hs->lusor      = a;
            hs->distantia  = d;
        }
    }
    si (!hs->lusor)
    {
        redde FALSUM;
    }
    si (!scriptum_vocare(hs->scriptum, mola))
    {
        si (*scriptum_causa(hs->scriptum) && hs->mora != (i32)-I)
        {
            _nuntiare(hs, "script stopped: ",
                scriptum_causa(hs->scriptum), (i32)-I);
        }
        redde FALSUM;
    }
    hs->vocationes++;
    hs->instructiones += scriptum_instructiones(hs->scriptum);
    si (hs->data)
    {
        *velocitas = hs->velocitas;
    }
    redde hs->data;
}

HarenaScriptum*
harena_scriptum_creare (
               Piscina* piscina,
        HarenaMachinae* machinae,
    constans character* via)
{
    HarenaScriptum* hs = (HarenaScriptum*)piscina_allocare_ordinatum(
        piscina, magnitudo(HarenaScriptum), VIII);

    si (!hs)
    {
        redde NIHIL;
    }
    memset(hs, ZEPHYRUM, magnitudo(*hs));
    hs->machinae = machinae;
    hs->scriptum = scriptum_creare(piscina, "gradus");
    si (   !hs->scriptum
        || !scriptum_functionem_addere(hs->scriptum, "lusor.distantia",
               _lusoris_distantia, hs)
        || !scriptum_functionem_addere(hs->scriptum, "lusor.latus",
               _lusoris_latus, hs)
        || !scriptum_functionem_addere(hs->scriptum, "mola.signum",
               _molae_signum, hs)
        || !scriptum_functionem_addere(hs->scriptum, "mola.vertere",
               _molam_vertere, hs))
    {
        redde NIHIL;
    }
    si (scriptum_onerare(hs->scriptum, via))
    {
        _nuntiare(hs, "script loaded", "", HARENA_SCRIPTUM_NUNTIUS);
    }
    alioquin
    {
        _nuntiare(hs, "script refused: ", scriptum_causa(hs->scriptum),
            (i32)-I);
    }
    harena_machinae_regimen_ponere(machinae, _molam_regere, hs);
    redde hs;
}

vacuum
harena_scriptum_destruere (
    HarenaScriptum* hs)
{
    si (hs)
    {
        harena_machinae_regimen_ponere(hs->machinae, NIHIL, NIHIL);
        scriptum_destruere(hs->scriptum);
    }
}

vacuum
harena_scriptum_curare (
    HarenaScriptum* hs)
{
    ScriptumEventus eventus;

    si (hs->mora != (i32)-I && hs->mora > ZEPHYRUM)
    {
        hs->mora--;
    }
    si (++hs->ad_inspectionem < HARENA_SCRIPTUM_INSPECTIO)
    {
        redde;
    }
    hs->ad_inspectionem  = ZEPHYRUM;
    eventus              = scriptum_renovare(hs->scriptum);
    si (eventus == SCRIPTUM_NOVUM)
    {
        _nuntiare(hs, "script reloaded", "", HARENA_SCRIPTUM_NUNTIUS);
    }
    alioquin si (eventus == SCRIPTUM_RECUSATUM)
    {
        _nuntiare(hs, "script refused: ", scriptum_causa(hs->scriptum),
            (i32)-I);
    }
}

constans character*
harena_scriptum_nuntius (
    constans HarenaScriptum* hs)
{
    redde hs->mora ? hs->nuntius : "";
}

vacuum
harena_scriptum_census (
    constans HarenaScriptum* hs,
                        i64* vocationes,
                        i64* instructiones)
{
    *vocationes     = hs->vocationes;
    *instructiones  = hs->instructiones;
}
