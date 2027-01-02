/* saltator_fenestra.c - vide saltator_fenestra.h */

#include "saltator_fenestra.h"
#include "eventus.h"
#include "fenestra.h"
#include "moderamen.h"
#include <string.h>

#define PICTIONES_MAXIMAE  4096u
#define LOCATAE_MAXIMAE    1024u

/* baculus deorsum: plus quam oblique, ne currens descendat */
#define BACULUS_DEORSUM    LXXV

hic_manens constans Ligamen LIGAMINA[] = {
    { SALTATOR_ACTIO_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { SALTATOR_ACTIO_DEXTRORSUM, LIGAMEN_RUNA, 'd' },
    { SALTATOR_ACTIO_DEXTRORSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_DEXTRA },
    { SALTATOR_ACTIO_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { SALTATOR_ACTIO_SINISTRORSUM, LIGAMEN_RUNA, 'a' },
    { SALTATOR_ACTIO_SINISTRORSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_SINISTRA },
    { SALTATOR_ACTIO_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { SALTATOR_ACTIO_DEORSUM, LIGAMEN_RUNA, 's' },
    { SALTATOR_ACTIO_DEORSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_DEORSUM },
    { SALTATOR_ACTIO_DEORSUM, LIGAMEN_BACULUS_DEORSUM,
      BACULUS_DEORSUM },
    { SALTATOR_ACTIO_SALTUS, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { SALTATOR_ACTIO_SALTUS, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { SALTATOR_ACTIO_SALTUS, LIGAMEN_RUNA, 'w' },
    { SALTATOR_ACTIO_SALTUS, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { SALTATOR_ACTIO_PAUSA, LIGAMEN_CLAVIS, CLAVIS_EFFUGIUM },
    { SALTATOR_ACTIO_PAUSA, LIGAMEN_RUNA, 'p' },
    { SALTATOR_ACTIO_PAUSA, LIGAMEN_BULLA, MODERAMEN_BULLA_INITIUM },
    { SALTATOR_ACTIO_ITERUM, LIGAMEN_RUNA, 'r' },
    { SALTATOR_ACTIO_ITERUM, LIGAMEN_BULLA, MODERAMEN_BULLA_SELECTIO },
    { SALTATOR_ACTIO_EXI, LIGAMEN_RUNA, 'q' },
    { SALTATOR_ACTIO_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { SALTATOR_ACTIO_SURSUM, LIGAMEN_RUNA, 'w' },
    { SALTATOR_ACTIO_SURSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_SURSUM },
    { SALTATOR_ACTIO_ELIGE, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { SALTATOR_ACTIO_ELIGE, LIGAMEN_CLAVIS, CLAVIS_REDITUS },
    { SALTATOR_ACTIO_ELIGE, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { SALTATOR_ACTIO_NEGA, LIGAMEN_CLAVIS, CLAVIS_EFFUGIUM },
    { SALTATOR_ACTIO_NEGA, LIGAMEN_BULLA, MODERAMEN_BULLA_DEXTRA },
    { SALTATOR_ACTIO_LOCULUS_I, LIGAMEN_RUNA, '1' },
    { SALTATOR_ACTIO_LOCULUS_II, LIGAMEN_RUNA, '2' },
    { SALTATOR_ACTIO_LOCULUS_III, LIGAMEN_RUNA, '3' }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

b32
saltator_fenestra_aperire (
      SaltatorFenestra* f,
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
            SALTATOR_ACTIONES)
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
saltator_fenestra_curare (
    SaltatorFenestra* f)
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

f32
saltator_fenestra_directio (
    constans SaltatorFenestra* f)
{
    redde ligamina_axis(&f->ligamina, SALTATOR_ACTIO_SINISTRORSUM,
        SALTATOR_ACTIO_DEXTRORSUM,
        ligamina_baculus(&f->ligamina).dextrorsum);
}
