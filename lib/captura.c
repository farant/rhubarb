/* captura.c - vide include/captura.h et lib/captura.worklog.md */
#include "captura.h"
#include "filum.h"
#include "imago_png.h"
#include <stdio.h>
#include <string.h>

#define VIA_MAXIMA   M

b32
captura_quadrum_scribere (
               Captura* captura,
               Pictrix* pictrix,
               Piscina* piscina,
    constans character* via)
{
    Imago imago;
      i32 latitudo = ZEPHYRUM;
      i32 altitudo = ZEPHYRUM;
      i32 capacitas;

    si (!captura || !pictrix || !piscina || !via)
    {
        redde FALSUM;
    }
    pictrix_magnitudo(pictrix, &latitudo, &altitudo);
    capacitas = latitudo * altitudo;
    memset(&imago, ZEPHYRUM, magnitudo(imago));
    si (capacitas > captura->relecti_capacitas)
    {
        /* semel (aut cum fenestra crescit): in piscina manet */
        captura->relectum = (i8*)piscina_allocare_ordinatum(piscina,
            (memoriae_index)capacitas * magnitudo(i32), VIII);
        captura->relecti_capacitas = captura->relectum ? capacitas
            : ZEPHYRUM;
    }
    imago.pixela = captura->relectum;
    si (   !imago.pixela
        || !pictrix_quadrum_legere(pictrix,
               (i32*)(vacuum*)imago.pixela, capacitas, &latitudo,
               &altitudo))
    {
        redde FALSUM;
    }
    imago.latitudo = latitudo;
    imago.altitudo = altitudo;
    redde imago_png_scribere(&imago, via, piscina).successus;
}

/* @via: capacitas VIA_MAXIMA. FALSUM si directorium deest aut via
 * nimis longa */
interior b32
_viam_componere (
      constans Captura* captura,
    constans character* titulus,
             character* via)
{
    si (   !captura || !captura->directorium || !titulus
        || strlen(captura->directorium) + strlen(titulus) + II
               > VIA_MAXIMA)
    {
        redde FALSUM;
    }
    sprintf(via, "%s/%s", captura->directorium, titulus);
    redde VERUM;
}

b32
captura_petita (
    constans Captura* captura)
{
    character petitio[VIA_MAXIMA];

    redde _viam_componere(captura, "petitio", petitio)
        && filum_existit(petitio);
}

CapturaEventus
captura_petitioni_respondere (
    constans Captura* captura,
     CapturaScriptor  scriptor,
              vacuum* ctx)
{
         character petitio[VIA_MAXIMA];
         character via[VIA_MAXIMA];
    CapturaEventus eventus;

    si (   !scriptor || !captura_petita(captura)
        || !_viam_componere(captura, "petitio", petitio)
        || !_viam_componere(captura, captura->titulus, via))
    {
        redde CAPTURA_NULLA;
    }
    eventus = scriptor(ctx, via) ? CAPTURA_SCRIPTA : CAPTURA_FRACTA;
    /* post imaginem: qui petitionem deletam videt imaginem habet */
    (vacuum)filum_delere(petitio);
    redde eventus;
}

CapturaEventus
captura_indicis_curare (
              Captura* captura,
 constans PassusFixus* passus,
      CapturaScriptor  scriptor,
               vacuum* ctx)
{
    character via[VIA_MAXIMA];

    si (   !captura || !passus || !scriptor
        || !passus_fixus_capiendum(passus))
    {
        redde CAPTURA_NULLA;
    }
    si (   !captura->basis
        || !passus_fixus_viam_scribere(passus, captura->basis, via,
               magnitudo(via))
        || !scriptor(ctx, via))
    {
        redde CAPTURA_FRACTA;
    }
    captura->scriptae++;
    redde CAPTURA_SCRIPTA;
}

b32
captura_titulus_valet (
    constans character* titulus)
{
    memoriae_index n;
    memoriae_index k;

    si (!titulus)
    {
        redde FALSUM;
    }
    n = strlen(titulus);
    si (   n < V || n > CAPTURA_TITULUS_MAXIMUS
        || strcmp(titulus + n - IV, ".png") != ZEPHYRUM
        || titulus[ZEPHYRUM]                == '.')
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        character c = titulus[k];

        si (   !(c >= 'a' && c <= 'z') && !(c >= 'A' && c <= 'Z')
            && !(c >= '0' && c <= '9') && c != '_' && c != '-'
            && c != '.')
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}
