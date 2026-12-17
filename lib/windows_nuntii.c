/* windows_nuntii.c - vide windows_nuntii.h */

#include "windows_nuntii.h"
#include "claves_physicae.h"
#include "utf8.h"
#include <math.h>
#include <string.h>

/* claves virtuales (WinUser.h VK_*) */
#define VIRTUALIS_REDITUS            0x0D
#define VIRTUALIS_MAIUSCULA          0x10
#define VIRTUALIS_IMPERIUM           0x11
#define VIRTUALIS_ALTERUM            0x12
#define VIRTUALIS_SERA               0x14
#define VIRTUALIS_PAGINA_SURSUM      0x21
#define VIRTUALIS_PAGINA_DEORSUM     0x22
#define VIRTUALIS_FINIS              0x23
#define VIRTUALIS_DOMUS              0x24
#define VIRTUALIS_SINISTER           0x25
#define VIRTUALIS_SURSUM             0x26
#define VIRTUALIS_DEXTER             0x27
#define VIRTUALIS_DEORSUM            0x28
#define VIRTUALIS_INSERERE           0x2D
#define VIRTUALIS_DELERE             0x2E
#define VIRTUALIS_SUPER_SINISTRUM    0x5B
#define VIRTUALIS_SUPER_DEXTRUM      0x5C
#define VIRTUALIS_NUMERI             0x90
#define VIRTUALIS_MAIUSCULA_SINISTRA 0xA0
#define VIRTUALIS_MAIUSCULA_DEXTRA   0xA1
#define VIRTUALIS_IMPERIUM_SINISTRUM 0xA2
#define VIRTUALIS_IMPERIUM_DEXTRUM   0xA3
#define VIRTUALIS_ALTERUM_SINISTRUM  0xA4
#define VIRTUALIS_ALTERUM_DEXTRUM    0xA5

#define STATUS_DEPRESSA   0x80
#define STATUS_COMMUTATA  0x01

/* lParam nuntii clavis */
#define PARAMETRUM_EXTENSA   0x01000000u
#define PARAMETRUM_PRIOR     0x40000000u   /* iam ante depressa */

#define DENSITAS_BASIS  XCVI     /* puncta per unciam */
#define AETAS_MAXIMA    60000u   /* ms */

nomen structura {
    i32 virtualis;
    i32 vexilla;
} ModusWindows;

interior constans ModusWindows MODI[] = {
    { VIRTUALIS_MAIUSCULA_SINISTRA, MOD_SHIFT | MOD_SHIFT_SINISTER },
    { VIRTUALIS_MAIUSCULA_DEXTRA, MOD_SHIFT | MOD_SHIFT_DEXTER },
    { VIRTUALIS_IMPERIUM_SINISTRUM,
        MOD_IMPERIUM | MOD_IMPERIUM_SINISTER },
    { VIRTUALIS_IMPERIUM_DEXTRUM, MOD_IMPERIUM | MOD_IMPERIUM_DEXTER },
    { VIRTUALIS_ALTERUM_SINISTRUM, MOD_ALT | MOD_ALT_SINISTER },
    { VIRTUALIS_ALTERUM_DEXTRUM, MOD_ALT | MOD_ALT_DEXTER },
    { VIRTUALIS_SUPER_SINISTRUM, MOD_SUPER | MOD_SUPER_SINISTER },
    { VIRTUALIS_SUPER_DEXTRUM, MOD_SUPER | MOD_SUPER_DEXTER }
};

#define MODORUM_NUMERUS ((i32)(magnitudo(MODI) / magnitudo(MODI[0])))

i32
windows_modificantes (
    constans i8* status)
{
    i32 modi = ZEPHYRUM;
    i32 k;

    si (status == NIHIL)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < MODORUM_NUMERUS; k++)
    {
        si (status[MODI[k].virtualis] & STATUS_DEPRESSA)
        {
            modi |= MODI[k].vexilla;
        }
    }
    si (status[VIRTUALIS_SERA] & STATUS_COMMUTATA)
    {
        modi |= (i32)MOD_CAPS_LOCK;
    }
    redde modi;
}

b32
windows_est_modificans (
    s32 virtualis)
{
    redde virtualis == VIRTUALIS_MAIUSCULA
        || virtualis == VIRTUALIS_IMPERIUM
        || virtualis == VIRTUALIS_ALTERUM
        || virtualis == VIRTUALIS_SERA
        || virtualis == VIRTUALIS_SUPER_SINISTRUM
        || virtualis == VIRTUALIS_SUPER_DEXTRUM
        || (virtualis >= VIRTUALIS_MAIUSCULA_SINISTRA
            && virtualis <= VIRTUALIS_ALTERUM_DEXTRUM);
}

b32
windows_est_extensa (
    s32 virtualis)
{
    redde (virtualis >= VIRTUALIS_PAGINA_SURSUM
            && virtualis <= VIRTUALIS_DEORSUM)
        || virtualis == VIRTUALIS_INSERERE
        || virtualis == VIRTUALIS_DELERE
        || virtualis == VIRTUALIS_SUPER_SINISTRUM
        || virtualis == VIRTUALIS_SUPER_DEXTRUM
        || virtualis == VIRTUALIS_IMPERIUM_DEXTRUM
        || virtualis == VIRTUALIS_ALTERUM_DEXTRUM;
}

/* clavis nominata ex positione; ignota -> CLAVIS_IGNOTA */
interior clavis_t
_clavis_ex_codice (
    EventusCodex codex)
{
    s32 littera;

    commutatio (codex)
    {
        casus EVENTUS_CODEX_SPATIUM:          redde CLAVIS_SPATIUM;
        casus EVENTUS_CODEX_REDITUS:          redde CLAVIS_REDITUS;
        casus EVENTUS_CODEX_TABULA:           redde CLAVIS_TABULA;
        casus EVENTUS_CODEX_RETRORSUM:        redde CLAVIS_RETRORSUM;
        casus EVENTUS_CODEX_EFFUGIUM:         redde CLAVIS_EFFUGIUM;
        casus EVENTUS_CODEX_SAGITTA_SINISTRA: redde CLAVIS_SINISTER;
        casus EVENTUS_CODEX_SAGITTA_DEXTRA:   redde CLAVIS_DEXTER;
        casus EVENTUS_CODEX_SAGITTA_SURSUM:   redde CLAVIS_SURSUM;
        casus EVENTUS_CODEX_SAGITTA_DEORSUM:  redde CLAVIS_DEORSUM;
        casus EVENTUS_CODEX_DOMUS:            redde CLAVIS_DOMUS;
        casus EVENTUS_CODEX_FINIS:            redde CLAVIS_FINIS;
        casus EVENTUS_CODEX_PAGINA_SURSUM:
            redde CLAVIS_PAGINA_SURSUM;
        casus EVENTUS_CODEX_PAGINA_DEORSUM:
            redde CLAVIS_PAGINA_DEORSUM;
        casus EVENTUS_CODEX_DELERE:           redde CLAVIS_DELERE;
        ordinarius:
            frange;
    }
    si (   codex >= EVENTUS_CODEX_FUNCTIONES
        && codex < EVENTUS_CODEX_FUNCTIONES + XII)
    {
        redde (clavis_t)(CLAVIS_F1 + (codex
            - EVENTUS_CODEX_FUNCTIONES));
    }
    littera = claves_littera_ex_codex(codex);
    si (littera >= 'a' && littera <= 'z')
    {
        littera -= 'a' - 'A';
    }
    redde (clavis_t)littera;
}

/* tabula numerica: positio in vocabulario nulla, sed significatio est
 * (Enter; sagittae sine Num Lock) */
interior clavis_t
_clavis_ex_virtuali (
    s32 virtualis)
{
    commutatio (virtualis)
    {
        casus VIRTUALIS_REDITUS:        redde CLAVIS_REDITUS;
        casus VIRTUALIS_PAGINA_SURSUM:  redde CLAVIS_PAGINA_SURSUM;
        casus VIRTUALIS_PAGINA_DEORSUM: redde CLAVIS_PAGINA_DEORSUM;
        casus VIRTUALIS_FINIS:          redde CLAVIS_FINIS;
        casus VIRTUALIS_DOMUS:          redde CLAVIS_DOMUS;
        casus VIRTUALIS_SINISTER:       redde CLAVIS_SINISTER;
        casus VIRTUALIS_SURSUM:         redde CLAVIS_SURSUM;
        casus VIRTUALIS_DEXTER:         redde CLAVIS_DEXTER;
        casus VIRTUALIS_DEORSUM:        redde CLAVIS_DEORSUM;
        casus VIRTUALIS_DELERE:         redde CLAVIS_DELERE;
        casus VIRTUALIS_NUMERI:         redde CLAVIS_NUM_LOCK;
        ordinarius:                redde CLAVIS_IGNOTA;
    }
}

vacuum
windows_clavem_implere (
        Eventus* eventus,
            s32  virtualis,
            i32  parametrum,
            b32  depressa,
    constans i8* status,
            s32  runa,
            s32  producta)
{
         s32 crudus;
         b32 extensa;
    clavis_t clavis;

    memset(eventus, ZEPHYRUM, magnitudo(Eventus));
    crudus   = (s32)((parametrum >> XVI) & 0xFFu);
    extensa  = (parametrum & PARAMETRUM_EXTENSA) != ZEPHYRUM;
    eventus->genus = depressa ? EVENTUS_CLAVIS_DEPRESSUS
                              : EVENTUS_CLAVIS_LIBERATUS;
    eventus->datum.clavis.codex = claves_codex_ex_windows(crudus,
        extensa);
    clavis = _clavis_ex_codice(eventus->datum.clavis.codex);
    si (clavis == CLAVIS_IGNOTA)
    {
        clavis = _clavis_ex_virtuali(virtualis);
    }
    si (clavis == CLAVIS_IGNOTA)
    {
        /* ut macOS: codex crudus + M, ne cum nominata confundatur */
        clavis = (clavis_t)(M + crudus
            + (extensa ? CCLVI : ZEPHYRUM));
    }
    eventus->datum.clavis.clavis        = clavis;
    eventus->datum.clavis.modificantes  = windows_modificantes(status);
    eventus->datum.clavis.runa          = runa;
    eventus->datum.clavis.producta      = producta;
    eventus->datum.clavis.actio = !depressa ? EVENTUS_ACTIO_SOLUTA
        : ((parametrum & PARAMETRUM_PRIOR) ? EVENTUS_ACTIO_ITERATA
                                           : EVENTUS_ACTIO_PRESSA);
}

i32
windows_scriptum (
    s32  unitas,
    s32* pendens,
     i8* octeti)
{
    s32 altum;
    s32 runa;

    altum     = *pendens;
    *pendens  = ZEPHYRUM;
    runa      = unitas;
    si (unitas >= 0xD800 && unitas <= 0xDBFF)
    {
        *pendens = unitas;
        redde ZEPHYRUM;
    }
    si (unitas >= 0xDC00 && unitas <= 0xDFFF)
    {
        si (altum == ZEPHYRUM)
        {
            redde ZEPHYRUM;   /* pars posterior sola: abicitur */
        }
        runa = 0x10000 + ((altum - 0xD800) << X) + (unitas - 0xDC00);
    }
    si (runa < 0x20 || (runa >= 0x7F && runa < 0xA0))
    {
        redde ZEPHYRUM;
    }
    redde (i32)utf8_codere(runa, octeti);
}

i32
windows_unitas (
    i32 densitas)
{
    redde densitas < II * DENSITAS_BASIS ? I
        : densitas / DENSITAS_BASIS;
}

vacuum
windows_metam_computare (
     i32  area_latitudo,
     i32  area_altitudo,
     i32  tabula_latitudo,
     i32  tabula_altitudo,
     i32* meta_latitudo,
     i32* meta_altitudo)
{
    i32 quotiens;

    *meta_latitudo = area_latitudo;
    *meta_altitudo = area_altitudo;
    si (tabula_latitudo == ZEPHYRUM || tabula_altitudo == ZEPHYRUM)
    {
        redde;
    }
    quotiens = area_altitudo / tabula_altitudo;
    si (   quotiens                                   == ZEPHYRUM
        || tabula_latitudo * quotiens > area_latitudo
        || area_latitudo - tabula_latitudo * quotiens >= quotiens
        || area_altitudo - tabula_altitudo * quotiens >= quotiens)
    {
        redde;
    }
    *meta_latitudo = tabula_latitudo * quotiens;
    *meta_altitudo = tabula_altitudo * quotiens;
}

s32
windows_pixelum (
    s32 punctum,
    i32 tabula,
    i32 meta)
{
    si (meta == ZEPHYRUM)
    {
        redde punctum;
    }
    redde (s32)floor((f64)punctum * (f64)tabula / (f64)meta);
}

vacuum
windows_pixela_vertere (
    constans i32* fons,
             i32* meta,
             i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        i32 p = fons[k];

        meta[k] = (p & 0xFF00FF00u) | ((p & 0xFFu) << XVI)
            | ((p >> XVI) & 0xFFu);
    }
}

s64
windows_tempus (
    s64 nunc,
    i32 pulsus_nunc,
    i32 pulsus_nuntii)
{
    i32 aetas = pulsus_nunc - pulsus_nuntii;   /* modulo 2^32 */

    /* 'futurus' (granum horologii) aut incredibilis (nuntius nondum
     * ullus: ZEPHYRUM): nunc */
    redde aetas > AETAS_MAXIMA ? nunc : nunc - (s64)aetas;
}
