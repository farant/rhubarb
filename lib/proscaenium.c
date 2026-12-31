/* proscaenium.c - vide proscaenium.h */

#include "proscaenium.h"
#include "filum.h"
#include "insomnia.h"
#include "lectiones.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TEXTUS_MAXIMUS  DXII
#define VIA_MAXIMA      1024

/* numerus ex ambitu; ZEPHYRUM si deest aut numerus non est */
interior i32
_ambitum_legere (
    constans character* titulus)
{
    constans character* valor  = lectiones_ambitus(titulus);
                longus  n      = valor ? strtol(valor, NIHIL, X) : 0;

    redde n > 0 ? (i32)n : ZEPHYRUM;
}

b32
proscaenium_fenestram_aperire (
                      Proscaenium* p,
                          Piscina* piscina,
    constans FenestraConfiguratio* configuratio)
{
    moderamen_initiare(&p->moderamen);
    p->occulta = (configuratio->vexilla & FENESTRA_OCCULTA)
        != ZEPHYRUM;
    p->amissio   = PICTRIX_AMISSIO_NULLA;
    p->fronte    = ZEPHYRUM;
    p->fenestra  = fenestra_creare(piscina, configuratio);
    si (p->fenestra && p->occulta)
    {
        (vacuum)proscaenium_vigilare(p, configuratio->titulus, VERUM,
            ZEPHYRUM);
    }
    redde p->fenestra != NIHIL;
}

b32
proscaenium_pictricem_aperire (
                     Proscaenium* p,
                         Piscina* piscina,
    constans ProscaeniumOptiones* optiones)
{
    PictrixOptiones o = optiones->pictrix;

    si (!p->fenestra)
    {
        redde FALSUM;
    }
    si (_ambitum_legere(PROSCAENIUM_AMBITUS_MOLLIS) > ZEPHYRUM)
    {
        o.mollis = VERUM;
    }
    si (o.amissio_ficta == ZEPHYRUM)
    {
        o.amissio_ficta = _ambitum_legere(PROSCAENIUM_AMBITUS_AMISSIO);
    }
    p->pictrix = pictrix_creare(piscina, p->fenestra, &o);
    si (p->pictrix)
    {
        p->sp = statua_pictrix_creare(piscina, p->pictrix,
            optiones->pictiones);
    }
    si (p->sp)
    {
        p->index = statua_locatae_creare(piscina, optiones->locatae);
    }
    redde p->index != NIHIL;
}

b32
proscaenium_moderamen_aperire (
    Proscaenium* p,
        Piscina* piscina)
{
    p->fons = moderamen_fons_aperire(&p->moderamen, piscina, FALSUM);
    redde p->fons != NIHIL;
}

vacuum
proscaenium_moderamen_colligere (
    Proscaenium* p)
{
    si (p->fons)
    {
        moderamen_fons_colligere(p->fons);
    }
}

b32
proscaenium_notitiam_haurire (
         Proscaenium* p,
    ModeramenNotitia* notitia)
{
    redde moderamen_frons_haurire(&p->frons, &p->moderamen.anulus,
        p->fons && p->fenestra && fenestra_habet_focus(p->fenestra),
        notitia);
}

vacuum
proscaenium_moderamen_claudere (
    Proscaenium* p)
{
    si (p->fons)
    {
        moderamen_fons_claudere(p->fons);
        p->fons = NIHIL;
    }
}

b32
proscaenium_machina_amissa (
    Proscaenium* p)
{
    si (p->amissio == PICTRIX_AMISSIO_NULLA && p->pictrix)
    {
        p->amissio = pictrix_amissa(p->pictrix);
    }
    redde p->amissio != PICTRIX_AMISSIO_NULLA;
}

i32
proscaenii_vigilia (
    b32 occulta,
    b32 luditur,
    b32 visibilis,
    s64 tergum)
{
    si (occulta)
    {
        redde INSOMNIA_LUDUS;
    }
    redde luditur && visibilis && tergum < PROSCAENII_TERGUM
        ? INSOMNIA_SPECTACULUM : INSOMNIA_NULLA;
}

i32
proscaenium_vigilare (
           Proscaenium* p,
    constans character* ludus,
                   b32  luditur,
                   s64  nunc)
{
    i32 gradus = INSOMNIA_NULLA;

    si (   p->fenestra
        && _ambitum_legere(PROSCAENIUM_AMBITUS_SOPOR) == ZEPHYRUM)
    {
        si (p->fronte == ZEPHYRUM || fenestra_habet_focus(p->fenestra))
        {
            p->fronte = nunc;
        }
        gradus = proscaenii_vigilia(p->occulta, luditur,
            fenestra_est_visibilis(p->fenestra), nunc - p->fronte);
    }
    (vacuum)insomnia_ponere(ludus, gradus);
    redde gradus;
}

interior constans character*
_causa (
    i32 amissio)
{
    commutatio (amissio)
    {
        casus PICTRIX_AMISSIO_SUSPENSA:
            redde "the card stopped answering while drawing this game";
        casus PICTRIX_AMISSIO_SUBLATA:
            redde "the graphics driver was restarted or updated";
        casus PICTRIX_AMISSIO_RESTITUTA:
            redde "the card was reset, perhaps because of another"
                " program";
        casus PICTRIX_AMISSIO_RECTORIS:
            redde "an error inside the graphics driver";
        casus PICTRIX_AMISSIO_FICTA:
            redde "a test";
        ordinarius:
            redde "unknown";
    }
}

i32
proscaenium_amissionis_textus (
          i32  amissio,
          i32  servata,
    character* meta,
          i32  capacitas)
{
    character textus[TEXTUS_MAXIMUS];
          i32 longitudo;

    si (!meta || capacitas == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    sprintf(textus, "The connection to the graphics card was lost, so"
        " the game had to close.\n\n%sYou can start the game again"
        " now.\n\nReason: %s.",
        servata == PROSCAENIUM_SERVATA_BENE
        ? "Your progress is saved.\n\n"
        : servata == PROSCAENIUM_SERVATA_FRACTA
        ? "The latest progress could not be saved. Your earlier save"
          " is unchanged.\n\n" : "", _causa(amissio));
    longitudo = (i32)strlen(textus);
    si (longitudo > capacitas - I)
    {
        longitudo = capacitas - I;
    }
    memcpy(meta, textus, longitudo);
    meta[longitudo] = '\0';
    redde longitudo;
}

/* tempus locale, ut cum actis systematis conferatur */
interior vacuum
_amissionem_inscribere (
    constans character* ludus,
                   i32  amissio)
{
    constans character* domus = lectiones_ambitus("HOME");
             character  via[VIA_MAXIMA];
             character  linea[TEXTUS_MAXIMUS];
             character  hora[XXXII];
                time_t  nunc = time(NIHIL);
                chorda  c;

    domus = domus && domus[ZEPHYRUM] ? domus
        : lectiones_ambitus("USERPROFILE");
    si (   !domus || !domus[ZEPHYRUM]
        || strlen(domus) + magnitudo(PROSCAENIUM_AMISSIONES) + I
            > VIA_MAXIMA)
    {
        redde;
    }
    sprintf(via, "%s/%s", domus, PROSCAENIUM_AMISSIONES);
    strftime(hora, magnitudo(hora), "%Y-%m-%d %H:%M:%S",
        localtime(&nunc));
    sprintf(linea, "%s %.64s: %s\n", hora, ludus, _causa(amissio));
    c.datum    = (i8*)linea;
    c.mensura  = (i32)strlen(linea);
    (vacuum)filum_appendere(via, c);
}

b32
proscaenium_amissionem_nuntiare (
    constans Proscaenium* p,
      constans character* ludus,
                     i32  servata)
{
    character textus[TEXTUS_MAXIMUS];

    si (p->amissio == PICTRIX_AMISSIO_NULLA)
    {
        redde FALSUM;
    }
    (vacuum)proscaenium_amissionis_textus(p->amissio, servata, textus,
        magnitudo(textus));
    fprintf(stderr, "%s: graphics device lost: %s\n%s\n", ludus,
        _causa(p->amissio), textus);
    si (!p->occulta)
    {
        _amissionem_inscribere(ludus, p->amissio);
        fenestra_nuntium_monstrare(ludus, textus);
    }
    redde VERUM;
}

i32
proscaenium_pictricem_claudere (
    Proscaenium* p)
{
    i32 relictae = ZEPHYRUM;

    (vacuum)proscaenium_machina_amissa(p);
    si (p->sp)
    {
        statua_pictrix_destruere(p->sp);
        p->sp = NIHIL;
    }
    si (p->pictrix)
    {
        relictae    = pictrix_destruere(p->pictrix);
        p->pictrix  = NIHIL;
    }
    p->index = NIHIL;       /* piscinae est */
    redde relictae;
}

i32
proscaenium_claudere (
    Proscaenium* p)
{
    i32 relictae;

    proscaenium_moderamen_claudere(p);
    relictae = proscaenium_pictricem_claudere(p);
    si (p->fenestra)
    {
        (vacuum)insomnia_ponere(NIHIL, INSOMNIA_NULLA);
        fenestra_destruere(p->fenestra);
        p->fenestra = NIHIL;
    }
    redde relictae;
}
