/* cursus_ludi.c - vide cursus_ludi.h */

#include "cursus_ludi.h"
#include "fenestra.h"
#include "filum.h"
#include "lectiones.h"
#include "passus_fixus.h"
#include "pictrix.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-magnitudo", OPTIO_MAGNITUDO, offsetof(CursusLudi, latera), "90",
      "7680", "1280x720", "WxH", "window size" },
    { "-occulta", OPTIO_VEXILLUM, offsetof(CursusLudi, occulta), NIHIL,
      NIHIL, NIHIL, NIHIL,
      "hidden window: no sound, no saves, no settings" },
    { "-fixus", OPTIO_VEXILLUM, offsetof(CursusLudi, fixus), NIHIL,
      NIHIL, NIHIL, NIHIL, "fixed steps: the same frames every run" },
    { "-quadra", OPTIO_NUMERUS, offsetof(CursusLudi, quadra), "0",
      "1000000", "0", "N", "stop after N frames; 0 = never" },
    { "-capturae", OPTIO_TEXTUS, offsetof(CursusLudi, capturae), NIHIL,
      NIHIL, "", "A,B,..", "save these frames as PNG, needs -fixus" },
    { "-basis", OPTIO_TEXTUS, offsetof(CursusLudi, basis), NIHIL, NIHIL,
      "", "PATH", "where the PNGs go: PATH_000030.png" },
    { "-inscribe", OPTIO_TEXTUS, offsetof(CursusLudi, inscribe), NIHIL,
      NIHIL, "", "FILE", "record the controls" },
    { "-acta", OPTIO_TEXTUS, offsetof(CursusLudi, acta), NIHIL, NIHIL,
      "", "FILE", "play recorded controls back" },
    { "-domus", OPTIO_TEXTUS, offsetof(CursusLudi, domus), NIHIL, NIHIL,
      "", "DIR", "keep saves and settings here, also in test runs" },
    { "-elige", OPTIO_SERIES, offsetof(CursusLudi, electiones), NIHIL,
      NIHIL, NIHIL, "TEXT",
      "press the menu line that starts so; may repeat, in order" }
};

vacuum
cursus_ludi_initiare (
            CursusLudi* c,
    constans character* ludus)
{
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->ludus = ludus;
}

OptionesPars
cursus_ludi_pars (
    CursusLudi* c)
{
    OptionesPars pars;

    pars.titulus  = "Window and tests";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = c;
    redde pars;
}

/* textus optionis datus? */
interior b32
_datum (
    constans character* textus)
{
    redde textus && textus[ZEPHYRUM];
}

b32
cursus_ludi_homo (
    constans CursusLudi* c)
{
    redde !c->occulta && !c->fixus && c->quadra == 0 && !_datum(c->acta)
        && !_datum(c->inscribe) && c->electiones.numerus == ZEPHYRUM;
}

b32
cursus_ludi_domus (
     constans CursusLudi* c,
      constans character* pars,
               character  via[CURSUS_LUDI_VIA])
{
    constans character* domus  = c->domus;
                   b32  data   = _datum(domus);

    via[ZEPHYRUM] = '\0';
    si (!data && !cursus_ludi_homo(c))
    {
        redde FALSUM;
    }
    si (!data)
    {
        domus = lectiones_ambitus("HOME");
    }
    si (!_datum(domus))
    {
        domus = lectiones_ambitus("USERPROFILE");
    }
    si (   !_datum(domus) || strlen(domus) + strlen(pars) + XVI
        > CURSUS_LUDI_VIA)
    {
        redde FALSUM;
    }
    sprintf(via, data ? "%s/%s" : "%s/.rhubarb/%s", domus, pars);
    redde VERUM;
}

/* directorium in quo capturae iacebunt */
interior b32
_sedem_capturarum_creare (
    constans character* basis)
{
             character  sedes[CURSUS_LUDI_VIA];
    constans character* finis = strrchr(basis, '/');

    si (!finis || finis == basis)
    {
        redde VERUM;
    }
    memcpy(sedes, basis, (memoriae_index)(finis - basis));
    sedes[finis - basis] = '\0';
    redde filum_directorium_creare_cum_parentibus(sedes);
}

b32
cursus_ludi_horologium (
    CursusLudi* c,
           s64  mora,
HorologiumLudi* tempus,
       Captura* captura)
{
    PassusFixus passus;

    memset(&passus, ZEPHYRUM, magnitudo(passus));
    memset(captura, ZEPHYRUM, magnitudo(*captura));
    si (   strlen(c->basis) >= CURSUS_LUDI_VIA
        || (_datum(c->capturae) && !c->fixus))
    {
        redde FALSUM;
    }
    si (_datum(c->basis))
    {
        strcpy(c->via_basis, c->basis);
    }
    alioquin
    {
        sprintf(c->via_basis, "build/%.64s/quadrum", c->ludus);
    }
    si (   c->fixus && (!passus_fixus_initiare(&passus,
        PASSUS_FIXUS_ORDINARIUS) || (_datum(c->capturae)
        && (!passus_fixus_capturas_legere(&passus, c->capturae)
            || !_sedem_capturarum_creare(c->via_basis)))))
    {
        redde FALSUM;
    }
    captura->basis = c->via_basis;
    horologium_ludi_initiare(tempus, &passus, mora, NIHIL);
    redde VERUM;
}

b32
cursus_ludi_fenestram_aperire (
     constans CursusLudi* c,
      constans character* titulus,
                     i32  pictiones,
                     i32  locatae,
                 Piscina* piscina,
             Proscaenium* p)
{
    FenestraConfiguratio configuratio;
     ProscaeniumOptiones optiones;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = titulus;
    configuratio.latitudo  = c->latera[ZEPHYRUM];
    configuratio.altitudo  = c->latera[I];
    configuratio.vexilla   = c->occulta ? FENESTRA_OCCULTA
        : (FENESTRA_ORDINARIA | FENESTRA_CENTRATA);
    optiones.pictrix.umbratorum_sedes  = PROSCAENII_UMBRATORES;
    optiones.pictiones                 = pictiones;
    optiones.locatae                   = locatae;
    si (c->occulta)
    {
        optiones.pictrix.latitudo = c->latera[ZEPHYRUM];
        optiones.pictrix.altitudo = c->latera[I];
    }
    si (   !proscaenium_fenestram_aperire(p, piscina, &configuratio)
        || !proscaenium_pictricem_aperire(p, piscina, &optiones))
    {
        redde FALSUM;
    }
    /* sine moderamine claves manent */
    (vacuum)proscaenium_moderamen_aperire(p, piscina);
    si (!c->occulta)
    {
        fenestra_monstrare(p->fenestra);
        fenestra_focus(p->fenestra);
    }
    redde VERUM;
}

b32
cursus_ludi_punctum_tabulae (
                 Proscaenium* p,
    constans TabulaPixelorum* tabula,
                         s32  x,
                         s32  y,
                         s32* tabulae_x,
                         s32* tabulae_y)
{
    i32 fenestrae[II];
    i32 metae[II];
    i32 locus[IV];
    f32 mx;
    f32 my;

    fenestra_obtinere_magnitudinem(p->fenestra, &fenestrae[ZEPHYRUM],
        &fenestrae[I]);
    pictrix_magnitudo(p->pictrix, &metae[ZEPHYRUM], &metae[I]);
    si (   fenestrae[ZEPHYRUM] == ZEPHYRUM || fenestrae[I] == ZEPHYRUM
        || !pictrix_tabulae_locus(p->pictrix, tabula, ZEPHYRUM,
            ZEPHYRUM, tabula->latitudo, tabula->altitudo,
            &locus[ZEPHYRUM], &locus[I], &locus[II], &locus[III])
        || locus[II]           == ZEPHYRUM || locus[III] == ZEPHYRUM)
    {
        redde FALSUM;
    }
    /* fenestra -> meta -> tabula; extra tabulam ad -1 pavimentum */
    mx = (f32)x * (f32)metae[ZEPHYRUM] / (f32)fenestrae[ZEPHYRUM]
        - (f32)locus[ZEPHYRUM];
    my = (f32)y * (f32)metae[I] / (f32)fenestrae[I] - (f32)locus[I];
    *tabulae_x = mx < 0.0f ? -1 : (s32)(mx * (f32)tabula->latitudo
        / (f32)locus[II]);
    *tabulae_y = my < 0.0f ? -1 : (s32)(my * (f32)tabula->altitudo
        / (f32)locus[III]);
    redde VERUM;
}
