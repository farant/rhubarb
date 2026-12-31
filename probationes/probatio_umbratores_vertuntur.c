/* probatio_umbratores_vertuntur.c - umbratores VERI ludi per
 * compilatorem Direct3D, ut pictrix_windows.c eos vertit: iidem gradus,
 * monita ut errores. Chartam graphicam non poscit, ergo ante omnem
 * cursum in Windows currere potest. Metal multa tacet quae hic errores
 * sunt (269a4c6d3: reditus medius, nihil pingebatur). Extra Windows
 * sola praesentia textuum probatur */
#include "umbrator_systema_d3d.h"   /* ANTE latina.h */
#include "latina.h"
#include "credo.h"
#include "imagines_schirmi_umbratores.h"
#include "lamina_umbratores.h"
#include "lux_resultans_umbratores.h"
#include "pictrix_ordo_umbratores.h"
#include "statua_pictrix_umbratores.h"
#include <stdio.h>
#include <string.h>

nomen structura {
    constans character* titulus;
    constans character* fons;
} Umbrator;

#ifdef _WIN32
interior b32
_vertitur (
    constans Umbrator* u,
    constans character* introitus,
    constans character* scopus)
{
    ID3DBlob* codex   = NIHIL;
    ID3DBlob* errores = NIHIL;

    (vacuum)D3DCompile(u->fons, strlen(u->fons), u->titulus, NIHIL,
        NIHIL, introitus, scopus, D3DCOMPILE_WARNINGS_ARE_ERRORS,
        ZEPHYRUM, &codex, &errores);
    si (errores)
    {
        fprintf(stderr, "%s, %s: %s\n", u->titulus, introitus,
            (constans character*)ID3D10Blob_GetBufferPointer(errores));
        (vacuum)ID3D10Blob_Release(errores);
    }
    si (!codex)
    {
        redde FALSUM;
    }
    (vacuum)ID3D10Blob_Release(codex);
    redde VERUM;
}
#endif

interior vacuum
_sectio_omnes (
    CredoContextus* c)
{
    Umbrator u[XXIII];
         i32 k;
         i32 n = ZEPHYRUM;

    (vacuum)c;
#define ADDE(t, f) u[n].titulus = t; u[n].fons = f; n++
    ADDE("planus", UMBRATOR_PLANUS_HLSL);
    ADDE("umbrosus", UMBRATOR_UMBROSUS_HLSL);
    ADDE("purgator", UMBRATOR_PURGATOR_HLSL);
    ADDE("lucidus", UMBRATOR_LUCIDUS_HLSL);
    ADDE("apertus", UMBRATOR_APERTUS_HLSL);
    ADDE("antrum", UMBRATOR_ANTRUM_HLSL);
    ADDE("simplex", UMBRATOR_SIMPLEX_HLSL);
    ADDE("herbosus", UMBRATOR_HERBOSUS_HLSL);
    ADDE("herba_focorum", UMBRATOR_HERBA_FOCORUM_HLSL);
    ADDE("caelum", UMBRATOR_CAELUM_HLSL);
    ADDE("nebula", UMBRATOR_NEBULA_HLSL);
    ADDE("aqua", UMBRATOR_AQUA_HLSL);
    ADDE("flumen", UMBRATOR_FLUMEN_HLSL);
    ADDE("vapor", UMBRATOR_VAPOR_HLSL);
    ADDE("scintilla", UMBRATOR_SCINTILLA_HLSL);
    ADDE("acies", UMBRATOR_ACIES_HLSL);
    ADDE("tonus", UMBRATOR_TONUS_HLSL);
    ADDE("facies", UMBRATOR_FACIES_HLSL);
    ADDE("radii", UMBRATOR_RADII_HLSL);
    ADDE("summa", UMBRATOR_SUMMA_HLSL);
    ADDE("reticulum", UMBRATOR_RETICULUM_HLSL);
    ADDE("imago_schirmi", UMBRATOR_IMAGO_SCHIRMI_HLSL);
    ADDE("lamina", UMBRATOR_LAMINA_HLSL);
#undef ADDE
    CREDO_AEQUALIS_I32(n, XXIII);
    per (k = ZEPHYRUM; k < n; k++)
    {
        CREDO_GRADUS(u[k].titulus);
        CREDO_VERUM(u[k].fons != NIHIL && u[k].fons[0] != '\0');
#ifdef _WIN32
        CREDO_VERUM(_vertitur(&u[k], "vertices", "vs_4_0"));
        CREDO_VERUM(_vertitur(&u[k], "pixela", "ps_4_0"));
#endif
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "omnes", _sectio_omnes, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("umbratores_vertuntur", SECTIONES);
}
