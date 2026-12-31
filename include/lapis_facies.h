/* lapis_facies.h - FACIES LAPIDIS SCRIPTI: saxum levigatum sub musco,
 * in quo littera inciditur
 *
 * Stratis constat: saxum ipsum, umbra litterae totius (adumbratio),
 * sulci firmi (tractus perfecti, pallido impleti), sulcus currens,
 * muscus. Ex eis pixela RGBA fiunt, luce a sinistra superiore iam
 * impressa.
 *
 * TEGULAE: facies in LAPIS_TEGULAE x LAPIS_TEGULAE imagines divisa est.
 * Quod mutatur tegulas suas solas notat, et lapis_faciem_renovare eas
 * solas repingit: manus unum quadrum movens unam aut duas tangit.
 *
 * Coordinatae: UNITATES ductus (ductus.h). Littera in medio stat;
 * facies tota paulum ultra eam patet.
 *
 * Nihil de mundo, fenestra, tempore scit.
 */

#ifndef LAPIS_FACIES_H
#define LAPIS_FACIES_H

/* <aedilis corpus="lib/lapis_facies.c"/> */

#include "latina.h"
#include "ductus.h"
#include "imago_typus.h"
#include "piscina.h"

#define LAPIS_LATUS          1024     /* pixela faciei */
#define LAPIS_TEGULAE        8        /* per latus */
#define LAPIS_TEGULARUM      64
#define LAPIS_TEGULAE_LATUS  128
#define LAPIS_CELLAE         16       /* muscus numeratur: per latus */
#define LAPIS_CELLARUM       256

/* pixela per unitatem ductus, et ubi unitas ZEPHYRUM iaceat */
#define LAPIS_SCALA          8.8f
#define LAPIS_ORIGO_X        32.0f
#define LAPIS_ORIGO_Y        22.0f

/* imago lucis: tractus perfecti lucentes, alpha sola */
#define LAPIS_LUCIS_LATUS    256

nomen structura LapisFacies LapisFacies;

/* NIHIL si memoria deest. @semen: saxum et muscus */
LapisFacies*
lapis_faciem_creare (
    Piscina* piscina,
        i32  semen);

/* Ornamentum quod cum quaque littera nova caelatur (lapis_faciem_
 * caelare vocet), sub musco. Functio NIHIL: nullum, ut initio */
vacuum
lapis_faciei_ornamentum_ponere (
    LapisFacies* f,
         vacuum (*ornare)(vacuum* datum,
                     LapisFacies* f,
          constans DuctusLittera* littera),
         vacuum* datum);

/* littera nova sub musco pleno. @littera NIHIL: saxum sine littera */
vacuum
lapis_faciei_litteram (
               LapisFacies* f,
    constans DuctusLittera* littera);

/* Muscum tergere a (ax, ay) ad (bx, by), radius in unitatibus.
 * Redde: quantum ablatum sit, in cellis (LAPIS_CELLARUM = facies) */
f32
lapis_faciem_tergere (
    LapisFacies* f,
            f32  ax,
            f32  ay,
            f32  bx,
            f32  by,
            f32  radius);

/* pars areae LITTERAE iam nuda, 0 .. 1 */
f32
lapis_faciei_nudum (
    constans LapisFacies* f);

/* cella quaevis musco adhuc tecta (totius faciei), centrum eius in
 * unitatibus; FALSUM: nulla. @sors quam eligat */
b32
lapis_faciei_tectum (
    constans LapisFacies* f,
                     i32  sors,
                     f32* x,
                     f32* y);

/* sulcum currentem addere */
vacuum
lapis_faciem_incidere (
    LapisFacies* f,
            f32  ax,
            f32  ay,
            f32  bx,
            f32  by);

/* Ornamentum vetus circa litteram: sulcus tenuis et humilis, sine
 * pallido et sine luce. @radius unitatum, @profunditas 0 .. 1. Ex
 * functione ornandi vocandum, aut post lapis_faciei_litteram et
 * lapis_faciei_perficere: illae sulcos omnes tollunt */
vacuum
lapis_faciem_caelare (
    LapisFacies* f,
            f32  ax,
            f32  ay,
            f32  bx,
            f32  by,
            f32  radius,
            f32  profunditas);

/* sulcus currens evanescit: profunditas per partem CCLVI-esimam
 * minuitur; ZEPHYRUM delet */
vacuum
lapis_faciei_sulcum_minuere (
    LapisFacies* f,
            i32  pars);

/* sulcus currens firmus fit, pallido impletus */
vacuum
lapis_faciei_sulcum_firmare (
    LapisFacies* f);

/* I .. III notae sub littera */
vacuum
lapis_faciei_notas (
    LapisFacies* f,
            i32  notae);

/* muscus totus abest, sine nuntio: lapis iam inventus */
vacuum
lapis_faciei_muscum_tollere (
    LapisFacies* f);

/* littera quae iam didicta est: omnes tractus firmi, sine musco. Lux
 * eorum quoque adest */
vacuum
lapis_faciei_perficere (
               LapisFacies* f,
    constans DuctusLittera* littera);

/* facies tota minuta, quadrata @latus (LAPIS_LATUS per potentiam II
 * divisum), pro lapidibus longinquis. Post
 * lapis_faciem_renovare(f, LAPIS_TEGULARUM, ...). @pixela: a vocante,
 * latus * latus * IV octeti */
vacuum
lapis_faciem_minuere (
    constans LapisFacies* f,
                     i32  latus,
                      i8* pixela);

/* littera sola e longinquo legenda: pixela lucis sulcorum firmorum
 * ultra @limen (0 .. 255; minus: tractus latiores) auro implentur,
 * cetera pellucida. LAPIS_LUCIS_LATUS quadrata, IV octeti */
vacuum
lapis_faciei_signum_lucens (
    constans LapisFacies* f,
                     i32  limen,
                      i8* pixela);

/* Tegulas mutatas repingere, ad summum @maxima (ceterae quadro
 * proximo). mutatae[II]: bitus tegulae (ordo * LAPIS_TEGULAE +
 * columna). Redde: quot repictae */
i32
lapis_faciem_renovare (
    LapisFacies* f,
            i32  maxima,
            i32* mutatae);

/* pixela RGBA tegulae; locus per vitam faciei idem */
constans Imago*
lapis_faciei_tegula (
    constans LapisFacies* f,
                     i32  index);

/* Imago lucis sulcorum firmorum, LAPIS_LUCIS_LATUS quadrata: alba,
 * alpha vis. @mutata NIHIL licet: VERUM si ab ultima lectione
 * mutata */
constans i32*
lapis_faciei_lux (
    LapisFacies* f,
            b32* mutata);

/* unitates in partem faciei 0 .. 1 (x dextrorsum, y deorsum), et
 * contra */
vacuum
lapis_unitates_in_faciem (
    f32  x,
    f32  y,
    f32* u,
    f32* v);

vacuum
lapis_faciem_in_unitates (
    f32  u,
    f32  v,
    f32* x,
    f32* y);

#endif /* LAPIS_FACIES_H */
