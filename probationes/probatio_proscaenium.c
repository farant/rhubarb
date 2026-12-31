/* probatio_proscaenium.c - fenestra, pictrix, moderamen ludi */
#include "latina.h"
#include "fenestra.h"
#include "insomnia.h"
#include "piscina.h"
#include "pictrix.h"
#include "proscaenium.h"
#include "credo.h"
#include <string.h>

interior vacuum
_configurare (
    FenestraConfiguratio* f,
     ProscaeniumOptiones* o)
{
    memset(f, ZEPHYRUM, magnitudo(*f));
    memset(o, ZEPHYRUM, magnitudo(*o));
    f->titulus            = "probatio_proscaenium";
    f->latitudo           = CCCXX;
    f->altitudo           = CC;
    f->vexilla            = FENESTRA_RETRO | FENESTRA_OCCULTA;
    o->pictrix.mollis     = VERUM;
    o->pictrix.sine_mora  = VERUM;
    o->pictrix.latitudo   = CCCXX;
    o->pictrix.altitudo   = CC;
    o->pictiones          = C;
    o->locatae            = X;
}

interior vacuum
_sectio_vacuum (
    CredoContextus* c)
{
            Proscaenium p;
    ProscaeniumOptiones o;
   FenestraConfiguratio f;
       ModeramenNotitia n;

    _configurare(&f, &o);
    memset(&p, ZEPHYRUM, magnitudo(p));
    CREDO_GRADUS("nihil apertum: omnia tacent, claudere licet");
    CREDO_FALSUM(proscaenium_pictricem_aperire(&p, c->piscina, &o));
    CREDO_FALSUM(proscaenium_notitiam_haurire(&p, &n));
    proscaenium_moderamen_colligere(&p);
    CREDO_AEQUALIS_I32(proscaenium_claudere(&p), ZEPHYRUM);
}

interior vacuum
_sectio_gradus (
    CredoContextus* c)
{
            Proscaenium p;
    ProscaeniumOptiones o;
   FenestraConfiguratio f;
       ModeramenNotitia n;
                    i32 cursus;

    _configurare(&f, &o);
    per (cursus = ZEPHYRUM; cursus < II; cursus++)
    {
        memset(&p, ZEPHYRUM, magnitudo(p));
        si (!proscaenium_fenestram_aperire(&p, c->piscina, &f))
        {
            /* suggestus sine fenestra (Linux nudus) */
            CREDO_NIHIL(p.fenestra);
            redde;
        }
        CREDO_GRADUS("fenestra sola: claudere licet inter gradus");
        CREDO_NIHIL(p.pictrix);
        si (!proscaenium_pictricem_aperire(&p, c->piscina, &o))
        {
#if defined(_WIN32) || defined(__APPLE__)
            CREDO_CULPA("pictrix hic creari debet");
#endif
            CREDO_AEQUALIS_I32(proscaenium_claudere(&p), ZEPHYRUM);
            redde;
        }
        CREDO_VERUM(p.sp != NIHIL && p.index != NIHIL);
        CREDO_VERUM(pictrix_quadrum_incipere(p.pictrix, ZEPHYRUM));
        CREDO_VERUM(pictrix_praesentare(p.pictrix));

        CREDO_GRADUS("moderamen; fenestra occulta numquam in fronte");
        (vacuum)proscaenium_moderamen_aperire(&p, c->piscina);
        proscaenium_moderamen_colligere(&p);
        dum (proscaenium_notitiam_haurire(&p, &n))
        {
            CREDO_AEQUALIS_I32(n.lectio.bullae, ZEPHYRUM);
        }

        CREDO_GRADUS("omnia clauduntur, bis; iterum aperire licet");
        CREDO_AEQUALIS_I32(proscaenium_claudere(&p), ZEPHYRUM);
        CREDO_NIHIL(p.fenestra);
        CREDO_NIHIL(p.fons);
        CREDO_AEQUALIS_I32(proscaenium_claudere(&p), ZEPHYRUM);
    }
}

interior vacuum
_sectio_relicta (
    CredoContextus* c)
{
            Proscaenium p;
    ProscaeniumOptiones o;
   FenestraConfiguratio f;
                    i32 pixela[IV];

    _configurare(&f, &o);
    memset(&p, ZEPHYRUM, magnitudo(p));
    memset(pixela, ZEPHYRUM, magnitudo(pixela));
    si (   !proscaenium_fenestram_aperire(&p, c->piscina, &f)
        || !proscaenium_pictricem_aperire(&p, c->piscina, &o))
    {
        CREDO_AEQUALIS_I32(proscaenium_claudere(&p), ZEPHYRUM);
        redde;
    }
    CREDO_GRADUS("res a ludo relicta numeratur");
    CREDO_VERUM(pictrix_texturam_creare(p.pictrix, "relicta", II, II,
        PICTRIX_TEXTURA_RGBA8, FALSUM, pixela).ansa != ZEPHYRUM);
    CREDO_AEQUALIS_I32(proscaenium_claudere(&p), I);
}

interior vacuum
_sectio_amissa (
    CredoContextus* c)
{
            Proscaenium p;
    ProscaeniumOptiones o;
   FenestraConfiguratio f;
              character textus[M];
              character curtus[X];

    _configurare(&f, &o);
    memset(&p, ZEPHYRUM, magnitudo(p));
    CREDO_GRADUS("nihil amissum: nihil nuntiatur");
    CREDO_FALSUM(proscaenium_machina_amissa(&p));
    CREDO_FALSUM(proscaenium_amissionem_nuntiare(&p, "Probatio",
        PROSCAENIUM_SERVATA_BENE));

    CREDO_GRADUS("textus verum de servatis dicit");
    (vacuum)proscaenium_amissionis_textus(PICTRIX_AMISSIO_SUBLATA,
        PROSCAENIUM_SERVATA_BENE, textus, magnitudo(textus));
    CREDO_VERUM(strstr(textus, "progress is saved") != NIHIL);
    CREDO_VERUM(strstr(textus, "driver was restarted") != NIHIL);
    (vacuum)proscaenium_amissionis_textus(PICTRIX_AMISSIO_IGNOTA,
        PROSCAENIUM_SERVATA_FRACTA, textus, magnitudo(textus));
    CREDO_VERUM(strstr(textus, "could not be saved") != NIHIL);
    CREDO_VERUM(strstr(textus, "progress is saved") == NIHIL);
    (vacuum)proscaenium_amissionis_textus(PICTRIX_AMISSIO_IGNOTA,
        PROSCAENIUM_SERVATA_NULLA, textus, magnitudo(textus));
    CREDO_VERUM(strstr(textus, "save") == NIHIL);
    CREDO_AEQUALIS_I32(proscaenium_amissionis_textus(
        PICTRIX_AMISSIO_FICTA, PROSCAENIUM_SERVATA_NULLA, curtus,
        magnitudo(curtus)), IX);
    CREDO_AEQUALIS_I32((i32)strlen(curtus), IX);

    o.pictrix.amissio_ficta = I;
    si (   !proscaenium_fenestram_aperire(&p, c->piscina, &f)
        || !proscaenium_pictricem_aperire(&p, c->piscina, &o))
    {
        CREDO_AEQUALIS_I32(proscaenium_claudere(&p), ZEPHYRUM);
        redde;
    }
    CREDO_GRADUS("amissio post quadrum videtur, et clausis omnibus"
        " manet; fenestra occulta: nemo exspectatur");
    CREDO_FALSUM(proscaenium_machina_amissa(&p));
    CREDO_VERUM(pictrix_quadrum_incipere(p.pictrix, ZEPHYRUM));
    CREDO_FALSUM(pictrix_praesentare(p.pictrix));
    CREDO_VERUM(proscaenium_machina_amissa(&p));
    CREDO_AEQUALIS_I32(proscaenium_claudere(&p), ZEPHYRUM);
    CREDO_VERUM(proscaenium_machina_amissa(&p));
    CREDO_VERUM(p.occulta);
    CREDO_VERUM(proscaenium_amissionem_nuntiare(&p, "Probatio",
        PROSCAENIUM_SERVATA_NULLA));

    CREDO_GRADUS("fenestra nova: amissio vetus oblita");
    o.pictrix.amissio_ficta = ZEPHYRUM;
    CREDO_VERUM(proscaenium_fenestram_aperire(&p, c->piscina, &f));
    CREDO_FALSUM(proscaenium_machina_amissa(&p));
    CREDO_AEQUALIS_I32(proscaenium_claudere(&p), ZEPHYRUM);
}

interior vacuum
_sectio_vigilia (
    CredoContextus* c)
{
            Proscaenium p;
    ProscaeniumOptiones o;
   FenestraConfiguratio f;

    CREDO_GRADUS("occulta semper vigilat, etiam in quiete");
    CREDO_AEQUALIS_I32(proscaenii_vigilia(VERUM, VERUM, FALSUM,
        ZEPHYRUM), INSOMNIA_LUDUS);
    CREDO_AEQUALIS_I32(proscaenii_vigilia(VERUM, FALSUM, FALSUM,
        PROSCAENII_TERGUM * II), INSOMNIA_LUDUS);
    CREDO_GRADUS("visa: dum luditur schirmus accensus");
    CREDO_AEQUALIS_I32(proscaenii_vigilia(FALSUM, VERUM, VERUM,
        ZEPHYRUM), INSOMNIA_SPECTACULUM);
    CREDO_AEQUALIS_I32(proscaenii_vigilia(FALSUM, VERUM, VERUM,
        PROSCAENII_TERGUM - I), INSOMNIA_SPECTACULUM);
    CREDO_GRADUS("in quiete, minuta, diu a tergo: dormire licet");
    CREDO_AEQUALIS_I32(proscaenii_vigilia(FALSUM, FALSUM, VERUM,
        ZEPHYRUM), INSOMNIA_NULLA);
    CREDO_AEQUALIS_I32(proscaenii_vigilia(FALSUM, VERUM, FALSUM,
        ZEPHYRUM), INSOMNIA_NULLA);
    CREDO_AEQUALIS_I32(proscaenii_vigilia(FALSUM, VERUM, VERUM,
        PROSCAENII_TERGUM), INSOMNIA_NULLA);

    CREDO_GRADUS("sine fenestra nihil");
    _configurare(&f, &o);
    memset(&p, ZEPHYRUM, magnitudo(p));
    CREDO_AEQUALIS_I32(proscaenium_vigilare(&p, "Probatio", VERUM, I),
        INSOMNIA_NULLA);
    si (!proscaenium_fenestram_aperire(&p, c->piscina, &f))
    {
        redde;
    }
    CREDO_GRADUS("fenestra occulta: tenetur, clausa solvitur");
    CREDO_AEQUALIS_I32(proscaenium_vigilare(&p, "Probatio", FALSUM,
        CM), INSOMNIA_LUDUS);
    (vacuum)proscaenium_claudere(&p);
    CREDO_AEQUALIS_I32(proscaenium_vigilare(&p, "Probatio", VERUM, M),
        INSOMNIA_NULLA);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "vacuum", _sectio_vacuum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gradus", _sectio_gradus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "relicta", _sectio_relicta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "amissa", _sectio_amissa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vigilia", _sectio_vigilia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("proscaenium", SECTIONES);
}
