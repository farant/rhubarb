/* cantus_virgae.h - CANTUS VIRGAE: instrumentum aetherium quod virga una
 * luditur, vivum
 *
 * Virga sursum et deorsum altitudinem ducit (octava utrimque a medio),
 * dextrorsum tremorem et vim auget, sinistrorsum minuit. Altitudo
 * LABITUR, numquam salit, et leniter ad notas scalae pentatonicae
 * inclinat: qui temere ludit, bene sonat.
 *
 * DUAE PARTES: MANUS pura est (gradus LX per secundam, sine sono:
 * pictori quoque, qui altitudinem ostendit); VOX eam per exitum
 * sonat quem sonus_ambiens iam tenet. Ludus qui moderari desinit
 * (pausa, locus relictus) vocem sine ullo iussu tacet.
 *
 * USUS:
 *   cantus_virgae_parare(&a, &ambiens);
 *   quoque gradu:  cantus_virgae_moderari(&a, tenta, x, y);
 *   quoque quadro: cantus_virgae_curare(&a, ms);
 */
#ifndef CANTUS_VIRGAE_H
#define CANTUS_VIRGAE_H

/* <aedilis corpus="lib/cantus_virgae.c"/> */

#include "latina.h"
#include "mixtura.h"
#include "sonus_ambiens.h"
#include "tibia.h"

#define CANTUS_VIRGAE_MEDIUM     72.0f   /* nota MIDI virgae quietae */
#define CANTUS_VIRGAE_AMBITUS    12.0f   /* semitonia utrimque */
#define CANTUS_VIRGAE_ALIMENTUM  CXX     /* ms sine moderari: tacet */

nomen structura {
    b32 sonat;
    f32 nota;      /* MIDI, fracta, sine tremore */
    f32 vis;       /* 0 .. 1 */
    f32 tremor;    /* semitonia */
    i32 phasis;    /* gradus tremoris */
} VirgaeManus;

nomen structura {
         SonusAmbiens* ambiens;
          VirgaeManus  manus;
          MixturaAnsa  ansa;
                  b32  aperta;       /* vox incepta, porta aperta */
                  f32  missa_nota;
                  f32  missa_vis;
                  s64  alimentum;    /* ms restantia */
} CantusVirgae;

/* nota scalae (C D E G A) proxima */
f32
cantus_virgae_nota_proxima (
    f32 nota);

/* gradus unus. @dextrorsum, @sursum -1 .. 1. Cantus novus statim ab
 * altitudine virgae incipit */
vacuum
cantus_virgae_manum_movere (
          VirgaeManus* m,
                  b32  sonat,
                  f32  dextrorsum,
                  f32  sursum);

/* altitudo quae nunc auditur, cum tremore */
f32
cantus_virgae_nota_audita (
    constans VirgaeManus* m);

/* vox instrumenti: sinus cum harmonicis paucis */
TibiaParametra
cantus_virgae_tibia (
    vacuum);

vacuum
cantus_virgae_parare (
     CantusVirgae* a,
     SonusAmbiens* ambiens);

vacuum
cantus_virgae_moderari (
     CantusVirgae* a,
              b32  sonat,
              f32  dextrorsum,
              f32  sursum);

/* quoque quadro, etiam in pausa */
vacuum
cantus_virgae_curare (
     CantusVirgae* a,
              s64  ms);

#endif /* CANTUS_VIRGAE_H */
