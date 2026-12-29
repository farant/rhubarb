/* praeda_pictura.c - vide praeda_pictura.h */

#include "praeda_pictura.h"
#include "mercator_pictura.h"
#include "statua_structor.h"

#define SUPRA_SOLUM  0.28f
#define GYRUS        3.0f

b32
praedae_picturam_struere (
    PraedaPictura* p,
          Piscina* piscina)
{
    StatuaStructor* s = statua_structor_creare(piscina);

    mercator_glandem_addere(s, 0.0f, 1.0f);
    redde forma_locanda_finire(piscina, s, &p->nummus);
}

vacuum
praedam_locare (
    constans PraedaPictura* p,
             StatuaLocatae* index,
           constans Praeda* prior,
           constans Praeda* praeda,
                       f32  pars,
                       f32  mundi)
{
    i32 k;

    per (k = ZEPHYRUM; k < PRAEDA_NUMMI; k++)
    {
        constans PraedaNummus* n = &praeda->nummi[k];
        constans PraedaNummus* a = prior ? &prior->nummi[k] : n;
                          f32  q = pars;

        si (!n->adest)
        {
            perge;
        }
        si (!a->adest || a->tempus > n->tempus)
        {
            a = n;               /* locus novo nummo datus */
        }
        si (a == n)
        {
            q = 0.0f;
        }
        forma_locanda_addere(index, &p->nummus,
            a->x + (n->x - a->x) * q,
            a->y + (n->y - a->y) * q + SUPRA_SOLUM,
            a->z + (n->z - a->z) * q, mundi * GYRUS + (f32)k);
    }
}
