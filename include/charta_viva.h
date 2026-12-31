/*
 * charta_viva.h - charta insulae quae itinere impletur, post ludum picta
 *
 * Omnia tarda in operariis fiunt (opifices.h): fundus et consilium
 * semel, silva semel per tesseram, tessera quotiens notitia prope eam
 * mutatur. OPUS UNUM simul currit; dominus ordinis in quoque quadro
 * interrogat, metit, proximum mittit: nihil exspectat, nihil pingit.
 *
 * Tessera proxima viatori prima pingitur. Tessera quae iam picta est
 * manet donec nova parata sit.
 *
 * USUS:
 *   v = charta_vivam_creare(piscina, opifices, &fons, I);
 *   quoque quadro: charta_vivam_curare(v, x, z);
 *   imago = charta_vivae_tessera(v, tx, ty);     NIHIL: nondum aut
 *                                                nihil ibi notum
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

nomen structura ChartaViva ChartaViva;

nomen structura {
    b32 parata;           /* consilium adest */
    i32 silvarum;         /* messae */
    i32 tesserarum;       /* pictae, iteratis numeratis */
    i32 debitae;          /* tesserae adhuc pingendae */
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

/* tesserae per latus, etiam antequam parata est */
s32
charta_vivae_latus (
    constans ChartaViva* v);

/* valet usque ad charta_vivam_curare proximum */
constans Imago*
charta_vivae_tessera (
    constans ChartaViva* v,
                    s32  tx,
                    s32  ty);

/* nihil currit et nihil debetur */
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
