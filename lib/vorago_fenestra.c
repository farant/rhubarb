/* vorago_fenestra.c - vide vorago_fenestra.h */

#include "vorago_fenestra.h"
#include "eventus.h"
#include "fenestra.h"
#include "moderamen.h"
#include <string.h>

#define PICTIONES_MAXIMAE  4096u
#define LOCATAE_MAXIMAE    (VORAGO_RES_MAXIMAE + VIII)

hic_manens constans Ligamen LIGAMINA[] = {
    { VORAGO_ACTIO_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { VORAGO_ACTIO_DEXTRORSUM, LIGAMEN_RUNA, 'd' },
    { VORAGO_ACTIO_DEXTRORSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_DEXTRA },
    { VORAGO_ACTIO_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { VORAGO_ACTIO_SINISTRORSUM, LIGAMEN_RUNA, 'a' },
    { VORAGO_ACTIO_SINISTRORSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_SINISTRA },
    { VORAGO_ACTIO_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { VORAGO_ACTIO_SURSUM, LIGAMEN_RUNA, 'w' },
    { VORAGO_ACTIO_SURSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_SURSUM },
    { VORAGO_ACTIO_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { VORAGO_ACTIO_DEORSUM, LIGAMEN_RUNA, 's' },
    { VORAGO_ACTIO_DEORSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_DEORSUM },
    { VORAGO_ACTIO_PAUSA, LIGAMEN_CLAVIS, CLAVIS_EFFUGIUM },
    { VORAGO_ACTIO_PAUSA, LIGAMEN_RUNA, 'p' },
    { VORAGO_ACTIO_PAUSA, LIGAMEN_BULLA, MODERAMEN_BULLA_INITIUM },
    { VORAGO_ACTIO_ITERUM, LIGAMEN_RUNA, 'r' },
    { VORAGO_ACTIO_ITERUM, LIGAMEN_BULLA, MODERAMEN_BULLA_SELECTIO },
    { VORAGO_ACTIO_ELIGE, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { VORAGO_ACTIO_ELIGE, LIGAMEN_CLAVIS, CLAVIS_REDITUS },
    { VORAGO_ACTIO_ELIGE, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { VORAGO_ACTIO_EXI, LIGAMEN_RUNA, 'q' }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

b32
vorago_fenestra_aperire (
        VoragoFenestra* f,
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
            VORAGO_ACTIONES)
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
vorago_fenestra_curare (
    VoragoFenestra* f)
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

VoragoVoluntas
vorago_fenestra_voluntas (
    constans VoragoFenestra* f)
{
    ModeramenIntentum baculus = ligamina_baculus(&f->ligamina);
       VoragoVoluntas v;

    v.x = ligamina_axis(&f->ligamina, VORAGO_ACTIO_SINISTRORSUM,
        VORAGO_ACTIO_DEXTRORSUM, baculus.dextrorsum);
    v.z = ligamina_axis(&f->ligamina, VORAGO_ACTIO_SURSUM,
        VORAGO_ACTIO_DEORSUM, -baculus.sursum);
    v.iacit = FALSUM;
    redde v;
}
