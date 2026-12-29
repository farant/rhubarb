/*
 * corpora_index.h - corpora rigida: quae capsae se tangant
 *
 * Arbor capsarum: ex multis corporibus paria vicina cito invenit, ut
 * tactus (corpora_tactus.h) de paucis tantum rogetur. Quodque folium
 * capsam latam tenet - datam et marginem - ergo corpus parum motum
 * arborem non mutat.
 *
 * Tota arbor UNUM memoriae frustum capacitatis certae est, indicibus
 * numeratis, sine locis memoriae: corpora_index_magnitudo octeti
 * copiati eandem arborem in eodem statu dant (servare, iterare).
 *
 * ORDO CERTUS: fructus omnis secundum SIGNA vocantis ordinatur,
 * numquam secundum figuram arboris. Signa inter se diversa esse
 * debent.
 *
 * USUS:
 *   index = corpora_index_creare(piscina, M, 0.1f);
 *   folium = corpora_index_inserere(index, capsa, corpus);
 *   quoque gradu:
 *     corpora_index_movere(index, folium, capsa, motus);
 *     n = corpora_index_paria(index, paria, PARIA_MAXIMA);
 */

#ifndef CORPORA_INDEX_H
#define CORPORA_INDEX_H

/* <aedilis corpus="lib/corpora_index.c"/> */

#include "latina.h"
#include "corpora_forma.h"
#include "piscina.h"
#include "stereometria.h"

#define CORPORA_FOLIUM_NULLUM            (-I)
#define CORPORA_INDEX_CAPACITAS_MAXIMA   1000000

nomen structura CorporaIndex CorporaIndex;

/* minor < maior: signa vocantis */
nomen structura {
    i32 minor;
    i32 maior;
} CorporaPar;

/* octeti quos index @foliorum tot occupat; 0 si extra I ..
 * CORPORA_INDEX_CAPACITAS_MAXIMA */
memoriae_index
corpora_index_magnitudo (
    i32 foliorum);

/*
 * corpora_index_creare - index vacuus
 *
 * @margo: quantum capsae foliorum undique augeantur, >= ZEPHYRUM
 *
 * Redde: NIHIL si argumenta prava aut memoria deficit
 */
CorporaIndex*
corpora_index_creare (
    Piscina* piscina,
        i32  foliorum,
        f32  margo);

/* omnia folia tollere */
vacuum
corpora_index_vacare (
    CorporaIndex* index);

/*
 * corpora_index_inserere - capsam addere
 *
 * Redde: folium (manet donec tollitur), aut CORPORA_FOLIUM_NULLUM si
 * index plenus, capsa non finita aut inversa
 */
s32
corpora_index_inserere (
    CorporaIndex* index,
    CorporaCapsa  capsa,
             i32  signum);

/* FALSUM si folium non est */
b32
corpora_index_tollere (
    CorporaIndex* index,
             s32  folium);

/*
 * corpora_index_movere - capsam folii mutare
 *
 * @motus: quo corpus ire videatur; capsa lata eo versus extenditur
 *
 * Redde: VERUM si arbor mutata est; FALSUM si capsa intra latam
 * manet, aut folium non est aut capsa prava (nihil mutatur)
 */
b32
corpora_index_movere (
          CorporaIndex* index,
                   s32  folium,
          CorporaCapsa  capsa,
    StereometriaVector  motus);

/* capsa lata; nullata si folium non est */
CorporaCapsa
corpora_index_capsa (
    constans CorporaIndex* index,
                      s32  folium);

/* folia nunc in arbore */
i32
corpora_index_numerus (
    constans CorporaIndex* index);

/* gradus a radice ad folium remotissimum; 0: vacua aut unum */
i32
corpora_index_altitudo (
    constans CorporaIndex* index);

/* arbor sana est? (parentes, capsae, numeri): probationibus */
b32
corpora_index_sanus (
    constans CorporaIndex* index);

/*
 * corpora_index_quaerere - quorum capsa lata @capsam tangit
 *
 * Signa crescentia scribit, @capacitate summa.
 *
 * Redde: numerus omnium; si capacitatem excedit, signa minima
 * scripta sunt
 */
i32
corpora_index_quaerere (
    constans CorporaIndex* index,
             CorporaCapsa  capsa,
                      i32* signa,
                      i32  capacitas);

/*
 * corpora_index_radius - quorum capsam latam segmentum tangit
 *
 * Segmentum ab @origine ad @origine + @directione. Signa ordine
 * introitus scribit (paribus: signum minus prius).
 *
 * @introitus: NIHIL licet; [0, 1] secundum segmentum
 *
 * Redde: numerus omnium; si capacitatem excedit, proxima scripta sunt
 */
i32
corpora_index_radius (
    constans CorporaIndex* index,
       StereometriaVector  origo,
       StereometriaVector  directio,
                      i32* signa,
                      f32* introitus,
                      i32  capacitas);

/*
 * corpora_index_paria - omnia paria quorum capsae latae se tangunt
 *
 * Ordo: minor, deinde maior.
 *
 * Redde: numerus omnium; si capacitatem excedit, paria scripta
 * MANCA sunt: cum tabula maiore iterandum
 */
i32
corpora_index_paria (
    constans CorporaIndex* index,
               CorporaPar* paria,
                      i32  capacitas);

#endif /* CORPORA_INDEX_H */
