/*
 * charta_viva.h - charta insulae quae itinere impletur, post ludum picta
 *
 * Omnia tarda in operariis fiunt (opifices.h): fundus et consilium
 * semel, silva semel per tesseram, tessera quotiens notitia prope eam
 * mutatur. OPUS UNUM simul currit dum homo ambulat, plura dum chartam
 * spectat (charta_vivam_aperire); dominus ordinis in quoque quadro
 * interrogat, metit, proximum mittit: nihil exspectat, nihil pingit.
 *
 * Tessera proxima viatori prima pingitur. Tessera quae iam picta est
 * manet donec nova parata sit.
 *
 * STRATA: 0 charta tota gradu dato, semper; 1 PROPIOR, gradu
 * CHARTA_VIVAE_PROPIOR, cuius tesserae in fenestra petita solae
 * pinguntur et diu non visae dimittuntur.
 *
 * USUS:
 *   v = charta_vivam_creare(piscina, opifices, &fons, I);
 *   quoque quadro: charta_vivam_curare(v, x, z);
 *   imago = charta_vivae_tessera(v, 0, tx, ty, &aetas);   NIHIL: nondum
 *   charta_vivam_destruere(v);                   ANTE opifices
 */
#ifndef CHARTA_VIVA_H
#define CHARTA_VIVA_H

/* <aedilis corpus="lib/charta_viva.c"/> */

#include "latina.h"
#include "charta_insulae.h"
#include "imago.h"
#include "opifices.h"
#include "piscina.h"

#define CHARTA_VIVAE_PROPIOR  III

nomen structura ChartaViva ChartaViva;

nomen structura {
    b32 parata;           /* consilium adest */
    i32 silvarum;         /* messae */
    i32 tesserarum;       /* pictae, iteratis numeratis */
    i32 debitae;          /* tesserae strati 0 adhuc pingendae */
    i32 defecerunt;       /* opera sine exitu */
} ChartaVivaNumeri;

/* @fons: regio TRANSCRIBITUR; orbis et data regionis vivant donec
 * @opifices destruitur (fundus abiectus adhuc currere potest). @opifices: idem filum quod ea creavit; 0 operarii: opera in
 * charta_vivam_curare ipso currunt. NIHIL si argumentum pravum aut
 * memoria deest */
ChartaViva*
charta_vivam_creare (
                Piscina* piscina,
               Opifices* opifices,
    constans ChartaFons* fons,
                    s32  gradus);

/* opus currens abicitur (paulum exspectat opifices_destruere) */
vacuum
charta_vivam_destruere (
    ChartaViva* v);

/* viator in (x, z). Redde: tessera nova parata est */
b32
charta_vivam_curare (
    ChartaViva* v,
           f32  x,
           f32  z);

/* charta spectatur (@aperta) et tesserae propiores x0 <= x < x1, y0 <= y
 * < y1 petuntur; fines vacui: stratum 0 solum */
vacuum
charta_vivam_aperire (
    ChartaViva* v,
           b32  aperta,
           s32  x0,
           s32  y0,
           s32  x1,
           s32  y1);

/* tesserae per latus, etiam antequam parata est */
s32
charta_vivae_latus (
    constans ChartaViva* v,
                    s32  stratum);

/* valet usque ad charta_vivam_curare proximum. @aetas (NIHIL licet):
 * crescit quotiens tessera denuo picta est */
constans Imago*
charta_vivae_tessera (
    constans ChartaViva* v,
                    s32  stratum,
                    s32  tx,
                    s32  ty,
                    i32* aetas);

/* locus mundi in charta: partes lateris 0 .. 1. FALSUM: nondum parata */
b32
charta_vivae_locus (
    constans ChartaViva* v,
                    f32  x,
                    f32  z,
                    f32* u,
                    f32* w);

/* nihil currit et nihil debetur (si aperta: nec in fenestra) */
b32
charta_viva_quieta (
    constans ChartaViva* v);

vacuum
charta_vivae_numeri (
    constans ChartaViva* v,
       ChartaVivaNumeri* numeri);

/* ad servandum; ponere: quae iam picta sunt et mutantur iterum
 * pinguntur. Notitia ex eadem insula sit */
constans ChartaNotitia*
charta_vivae_notitia (
    constans ChartaViva* v);

vacuum
charta_vivae_notitiam_ponere (
                ChartaViva* v,
    constans ChartaNotitia* notitia);

#endif /* CHARTA_VIVA_H */
