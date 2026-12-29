/* harena_fenestra.c - vide harena_fenestra.h */

#include "harena_fenestra.h"
#include "eventus.h"
#include "fenestra.h"
#include "moderamen.h"
#include <string.h>

#define PICTIONES_MAXIMAE  4096u
#define LOCATAE_MAXIMAE    2048u

hic_manens constans Ligamen LIGAMINA[] = {
    { HARENA_ACTIO_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { HARENA_ACTIO_DEXTRORSUM, LIGAMEN_RUNA, 'd' },
    { HARENA_ACTIO_DEXTRORSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_DEXTRA },
    { HARENA_ACTIO_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { HARENA_ACTIO_SINISTRORSUM, LIGAMEN_RUNA, 'a' },
    { HARENA_ACTIO_SINISTRORSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_SINISTRA },
    { HARENA_ACTIO_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { HARENA_ACTIO_SURSUM, LIGAMEN_RUNA, 'w' },
    { HARENA_ACTIO_SURSUM, LIGAMEN_BULLA, MODERAMEN_BULLA_CRUX_SURSUM },
    { HARENA_ACTIO_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { HARENA_ACTIO_DEORSUM, LIGAMEN_RUNA, 's' },
    { HARENA_ACTIO_DEORSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_DEORSUM },
    { HARENA_ACTIO_ICTUS, LIGAMEN_RUNA, 'j' },
    { HARENA_ACTIO_ICTUS, LIGAMEN_RUNA, 'x' },
    { HARENA_ACTIO_ICTUS, LIGAMEN_BULLA, MODERAMEN_BULLA_SINISTRA },
    { HARENA_ACTIO_SALTUS, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { HARENA_ACTIO_SALTUS, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { HARENA_ACTIO_FUGA, LIGAMEN_RUNA, 'k' },
    { HARENA_ACTIO_FUGA, LIGAMEN_RUNA, 'c' },
    { HARENA_ACTIO_FUGA, LIGAMEN_BULLA, MODERAMEN_BULLA_DEXTRA },
    { HARENA_ACTIO_PAUSA, LIGAMEN_CLAVIS, CLAVIS_EFFUGIUM },
    { HARENA_ACTIO_PAUSA, LIGAMEN_RUNA, 'p' },
    { HARENA_ACTIO_PAUSA, LIGAMEN_BULLA, MODERAMEN_BULLA_INITIUM },
    { HARENA_ACTIO_ITERUM, LIGAMEN_RUNA, 'r' },
    { HARENA_ACTIO_ITERUM, LIGAMEN_CLAVIS, CLAVIS_REDITUS },
    { HARENA_ACTIO_PERSONA, LIGAMEN_RUNA, 'f' },
    { HARENA_ACTIO_PERSONA, LIGAMEN_BULLA, MODERAMEN_BULLA_SUPERA },
    { HARENA_ACTIO_PERSONA, LIGAMEN_BULLA,
      MODERAMEN_BULLA_UMERUS_DEXTER },
    { HARENA_ACTIO_PERSONA_PRIOR, LIGAMEN_BULLA,
      MODERAMEN_BULLA_UMERUS_SINISTER },
    { HARENA_ACTIO_PERSONA_I, LIGAMEN_RUNA, '1' },
    { HARENA_ACTIO_PERSONA_I + I, LIGAMEN_RUNA, '2' },
    { HARENA_ACTIO_PERSONA_I + II, LIGAMEN_RUNA, '3' },
    { HARENA_ACTIO_PERSONA_I + III, LIGAMEN_RUNA, '4' },
    { HARENA_ACTIO_PERSONA_I + IV, LIGAMEN_RUNA, '5' },
    { HARENA_ACTIO_PERSONA_I + V, LIGAMEN_RUNA, '6' },
    { HARENA_ACTIO_PERSONA_I + VI, LIGAMEN_RUNA, '7' },
    { HARENA_ACTIO_TABELLA, LIGAMEN_CLAVIS, CLAVIS_TABULA },
    { HARENA_ACTIO_TABELLA, LIGAMEN_BULLA, MODERAMEN_BULLA_SELECTIO },
    { HARENA_ACTIO_ORDINARIUS, LIGAMEN_RUNA, 'o' },
    { HARENA_ACTIO_EXI, LIGAMEN_RUNA, 'q' }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

b32
harena_fenestra_aperire (
        HarenaFenestra* f,
               Piscina* piscina,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo,
                   b32  occulta,
                   b32  initus)
{
    FenestraConfiguratio configuratio;
     ProscaeniumOptiones optiones;

    memset(f, ZEPHYRUM, magnitudo(*f));
    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = titulus;
    configuratio.latitudo  = latitudo;
    configuratio.altitudo  = altitudo;
    configuratio.vexilla   = occulta ? FENESTRA_OCCULTA
        : (FENESTRA_ORDINARIA | FENESTRA_CENTRATA);
    optiones.pictrix.umbratorum_sedes  = PROSCAENII_UMBRATORES;
    optiones.pictiones                 = PICTIONES_MAXIMAE;
    optiones.locatae                   = LOCATAE_MAXIMAE;
    si (occulta)
    {
        optiones.pictrix.latitudo = latitudo;
        optiones.pictrix.altitudo = altitudo;
    }
    si (   !ligamina_initiare(&f->ligamina, LIGAMINA, LIGAMINUM,
            HARENA_ACTIONES)
        || !proscaenium_fenestram_aperire(&f->pro, piscina,
            &configuratio)
        || !proscaenium_pictricem_aperire(&f->pro, piscina, &optiones))
    {
        (vacuum)proscaenium_claudere(&f->pro);
        redde FALSUM;
    }
    f->initus = initus;
    si (initus)
    {
        (vacuum)proscaenium_moderamen_aperire(&f->pro, piscina);
    }
    si (!occulta)
    {
        fenestra_monstrare(f->pro.fenestra);
        fenestra_focus(f->pro.fenestra);
    }
    redde VERUM;
}

b32
harena_fenestra_curare (
    HarenaFenestra* f)
{
             Eventus e;
    ModeramenNotitia notitia;
                 b32 manet = VERUM;

    fenestra_perscrutari_eventus(f->pro.fenestra);
    dum (fenestra_obtinere_eventus(f->pro.fenestra, &e))
    {
        si (e.genus == EVENTUS_CLAUDERE)
        {
            manet = FALSUM;
        }
        si (e.genus == EVENTUS_DEFOCUS)
        {
            f->focus_amissus = VERUM;
        }
        si (f->initus)
        {
            (vacuum)ligamina_eventum_accipere(&f->ligamina, &e);
        }
    }
    proscaenium_moderamen_colligere(&f->pro);
    dum (proscaenium_notitiam_haurire(&f->pro, &notitia))
    {
        ligamina_notitiam_accipere(&f->ligamina, &notitia);
    }
    redde manet && !fenestra_debet_claudere(f->pro.fenestra);
}

vacuum
harena_fenestra_directio (
    constans HarenaFenestra* f,
                        f32* dextrorsum,
                        f32* sursum)
{
    *dextrorsum = ligamina_axis(&f->ligamina,
        HARENA_ACTIO_SINISTRORSUM, HARENA_ACTIO_DEXTRORSUM,
        ligamina_baculus(&f->ligamina).dextrorsum);
    *sursum = ligamina_axis(&f->ligamina, HARENA_ACTIO_DEORSUM,
        HARENA_ACTIO_SURSUM, ligamina_baculus(&f->ligamina).sursum);
}
