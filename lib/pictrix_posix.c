/* pictrix_posix.c - pictrix sine suggestu (vide include/pictrix.h)
 *
 * Suggestus sine corpore nostro (Linux; macOS corpus suum habet,
 * lib/pictrix_macos.m): creare NIHIL - vocans pictore vetere pergit,
 * numquam fractum.
 */
#include "pictrix.h"
#include <string.h>

Pictrix*
pictrix_creare (
                     Piscina* piscina,
                    Fenestra* fenestra,
    constans PictrixOptiones* optiones)
{
    (vacuum)piscina;
    (vacuum)fenestra;
    (vacuum)optiones;
    redde NIHIL;
}

i32
pictrix_destruere (
    Pictrix* pictrix)
{
    (vacuum)pictrix;
    redde ZEPHYRUM;
}

b32
pictrix_restituere (
    Pictrix* pictrix)
{
    (vacuum)pictrix;
    redde FALSUM;
}

b32
pictrix_vigilat (
    constans Pictrix* pictrix)
{
    (vacuum)pictrix;
    redde FALSUM;
}

i32
pictrix_monita (
    Pictrix* pictrix)
{
    (vacuum)pictrix;
    redde ZEPHYRUM;
}

i32
pictrix_monitum_legere (
      Pictrix* pictrix,
          i32  index,
    character* meta,
          i32  capacitas)
{
    (vacuum)pictrix;
    (vacuum)index;
    (vacuum)meta;
    (vacuum)capacitas;
    redde ZEPHYRUM;
}

i32
pictrix_amissa (
    constans Pictrix* pictrix)
{
    (vacuum)pictrix;
    redde PICTRIX_AMISSIO_NULLA;
}

b32
pictrix_quadrum_incipere (
    Pictrix* pictrix,
        i32  color)
{
    (vacuum)pictrix;
    (vacuum)color;
    redde FALSUM;
}

b32
pictrix_tabulam_pingere (
                     Pictrix* pictrix,
    constans TabulaPixelorum* tabula,
                         b32  miscere)
{
    (vacuum)pictrix;
    (vacuum)tabula;
    (vacuum)miscere;
    redde FALSUM;
}

b32
pictrix_praesentare (
    Pictrix* pictrix)
{
    (vacuum)pictrix;
    redde FALSUM;
}

vacuum
pictrix_magnitudo (
    constans Pictrix* pictrix,
                 i32* latitudo,
                 i32* altitudo)
{
    (vacuum)pictrix;
    si (latitudo)
    {
        *latitudo = ZEPHYRUM;
    }
    si (altitudo)
    {
        *altitudo = ZEPHYRUM;
    }
}

b32
pictrix_quadrum_legere (
    Pictrix* pictrix,
        i32* pixela,
        i32  capacitas,
        i32* latitudo,
        i32* altitudo)
{
    (vacuum)pictrix;
    (vacuum)pixela;
    (vacuum)capacitas;
    (vacuum)latitudo;
    (vacuum)altitudo;
    redde FALSUM;
}

PictrixCopia
pictrix_copiam_creare (
               Pictrix* pictrix,
    constans character* titulus,
                   i32  genus,
       constans vacuum* octeti,
                   i32  mensura,
                   b32  mutabilis)
{
    PictrixCopia copia;

    (vacuum)pictrix;
    (vacuum)titulus;
    (vacuum)genus;
    (vacuum)octeti;
    (vacuum)mensura;
    (vacuum)mutabilis;
    copia.ansa = ZEPHYRUM;
    redde copia;
}

b32
pictrix_copiam_renovare (
            Pictrix* pictrix,
       PictrixCopia  copia,
    constans vacuum* octeti,
                i32  mensura)
{
    (vacuum)pictrix;
    (vacuum)copia;
    (vacuum)octeti;
    (vacuum)mensura;
    redde FALSUM;
}

vacuum
pictrix_copiam_solvere (
         Pictrix* pictrix,
    PictrixCopia  copia)
{
    (vacuum)pictrix;
    (vacuum)copia;
}

PictrixTextura
pictrix_texturam_creare (
               Pictrix* pictrix,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo,
                   i32  forma,
                   b32  gradus,
          constans i32* pixela)
{
    PictrixTextura textura;

    (vacuum)pictrix;
    (vacuum)titulus;
    (vacuum)latitudo;
    (vacuum)altitudo;
    (vacuum)forma;
    (vacuum)gradus;
    (vacuum)pixela;
    textura.ansa = ZEPHYRUM;
    redde textura;
}

vacuum
pictrix_texturam_solvere (
           Pictrix* pictrix,
    PictrixTextura  textura)
{
    (vacuum)pictrix;
    (vacuum)textura;
}

PictrixApparatus
pictrix_apparatum_creare (
                                Pictrix* pictrix,
    constans PictrixApparatusDescriptio* descriptio)
{
    PictrixApparatus apparatus;

    (vacuum)pictrix;
    (vacuum)descriptio;
    apparatus.ansa = ZEPHYRUM;
    redde apparatus;
}

vacuum
pictrix_apparatum_solvere (
             Pictrix* pictrix,
    PictrixApparatus  apparatus)
{
    (vacuum)pictrix;
    (vacuum)apparatus;
}

i32
pictrix_pingere (
                   Pictrix* pictrix,
    constans PictrixPictio* pictiones,
                       i32  numerus)
{
    (vacuum)pictrix;
    (vacuum)pictiones;
    (vacuum)numerus;
    redde ZEPHYRUM;
}

PictrixTextura
pictrix_metam_creare (
               Pictrix* pictrix,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo,
                   i32  forma)
{
    PictrixTextura textura;

    (vacuum)pictrix;
    (vacuum)titulus;
    (vacuum)latitudo;
    (vacuum)altitudo;
    (vacuum)forma;
    textura.ansa = ZEPHYRUM;
    redde textura;
}

b32
pictrix_metam_ponere (
           Pictrix* pictrix,
    PictrixTextura  color,
    PictrixTextura  profunditas,
      constans f32* purgatio,
               b32  profunditatem_purgare)
{
    (vacuum)pictrix;
    (vacuum)color;
    (vacuum)profunditas;
    (vacuum)purgatio;
    (vacuum)profunditatem_purgare;
    redde FALSUM;
}

i32
pictrix_solvendae (
    constans Pictrix* pictrix)
{
    (vacuum)pictrix;
    redde ZEPHYRUM;
}

vacuum
pictrix_visum_ponere (
    Pictrix* pictrix,
        i32  x,
        i32  y,
        i32  latitudo,
        i32  altitudo)
{
    (vacuum)pictrix;
    (vacuum)x;
    (vacuum)y;
    (vacuum)latitudo;
    (vacuum)altitudo;
}

b32
pictrix_tabulae_locus (
            constans Pictrix* pictrix,
    constans TabulaPixelorum* tabula,
                         i32  x,
                         i32  y,
                         i32  latitudo,
                         i32  altitudo,
                         i32* metae_x,
                         i32* metae_y,
                         i32* metae_latitudo,
                         i32* metae_altitudo)
{
    (vacuum)pictrix;
    (vacuum)tabula;
    (vacuum)x;
    (vacuum)y;
    (vacuum)latitudo;
    (vacuum)altitudo;
    (vacuum)metae_x;
    (vacuum)metae_y;
    (vacuum)metae_latitudo;
    (vacuum)metae_altitudo;
    redde FALSUM;
}

i32
pictrix_umbratores_versi (
    constans Pictrix* pictrix)
{
    (vacuum)pictrix;
    redde ZEPHYRUM;
}

i32
pictrix_errores (
    constans Pictrix* pictrix)
{
    (vacuum)pictrix;
    redde ZEPHYRUM;
}

vacuum
pictrix_memoria (
    constans Pictrix* pictrix,
      PictrixMemoria* memoria)
{
    (vacuum)pictrix;
    si (memoria)
    {
        memset(memoria, ZEPHYRUM, magnitudo(*memoria));
    }
}

constans character*
pictrix_error_ultimus (
    constans Pictrix* pictrix)
{
    (vacuum)pictrix;
    redde "";
}

i32
pictrix_res_vivae (
    constans Pictrix* pictrix)
{
    (vacuum)pictrix;
    redde ZEPHYRUM;
}

i32
pictrix_rem_vivam_legere (
    constans Pictrix* pictrix,
                 i32  numerus,
           character* meta,
                 i32  capacitas)
{
    (vacuum)pictrix;
    (vacuum)numerus;
    (vacuum)meta;
    (vacuum)capacitas;
    redde ZEPHYRUM;
}

vacuum
pictrix_horologium_incipere (
    Pictrix* pictrix,
        i32  locus)
{
    (vacuum)pictrix;
    (vacuum)locus;
}

vacuum
pictrix_horologium_finire (
    Pictrix* pictrix,
        i32  locus)
{
    (vacuum)pictrix;
    (vacuum)locus;
}

vacuum
pictrix_horologium_nominare (
               Pictrix* p,
                   i32  locus,
    constans character* titulus)
{
    (vacuum)p;
    (vacuum)locus;
    (vacuum)titulus;
}

vacuum
pictrix_commentarium_ponere (
         Pictrix* p,
    Commentarius* commentarius)
{
    (vacuum)p;
    (vacuum)commentarius;
}

CommentariiLinea*
pictrix_commentarii_linea (
    constans Pictrix* p)
{
    (vacuum)p;
    redde NIHIL;
}

f64
pictrix_horologium_ms (
    constans Pictrix* pictrix,
                 i32  locus)
{
    (vacuum)pictrix;
    (vacuum)locus;
    redde -1.0;
}
