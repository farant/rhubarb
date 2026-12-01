/* moderamen.c - lectio et anulus moderaminum (moderamen.h)
 *
 * Anulus: notitiae[(caput + k) % CAPACITAS] est notitia k-esima a
 * vetustissima. solae[] iuxta: notitia axium sola fuit cum addita
 * est (regulae anuli pleni in capite).
 */
#include "latina.h"
#include "moderamen.h"
#include <string.h>

/* index verus notitiae k-esimae a vetustissima */
interior i32
_locus (
    constans ModeramenAnulus* anulus,
                         i32  k)
{
    redde (anulus->caput + k) % MODERAMEN_ANULI_CAPACITAS;
}

/* notitiam k-esimam tollere; posteriores locum unum descendunt */
interior vacuum
_removere (
    ModeramenAnulus* anulus,
                i32  k)
{
    i32 j;

    per (j = k; j + I < anulus->numerus; j++)
    {
        i32 hic   = _locus(anulus, j);
        i32 post  = _locus(anulus, j + I);

        anulus->notitiae[hic]  = anulus->notitiae[post];
        anulus->solae[hic]     = anulus->solae[post];
    }
    anulus->numerus--;
}

interior vacuum
_in_fine_ponere (
              ModeramenAnulus* anulus,
    constans ModeramenNotitia* notitia,
                          b32  sola)
{
    i32 locus = _locus(anulus, anulus->numerus);

    anulus->notitiae[locus]  = *notitia;
    anulus->solae[locus]     = (i8)(sola ? I : ZEPHYRUM);
    anulus->numerus++;
}

/* Anulus plenus: locum novae facere aut eam substituere.
 * Redde: VERUM si nova in anulo est */
interior b32
_in_plenum_ponere (
              ModeramenAnulus* anulus,
    constans ModeramenNotitia* notitia,
                          b32  sola)
{
    i32 k;

    si (sola)
    {
        /* novissima sedis eiusdem */
        per (k = anulus->numerus; k > ZEPHYRUM; k--)
        {
            i32 locus = _locus(anulus, k - I);

            si (anulus->notitiae[locus].sedes != notitia->sedes)
            {
                perge;
            }
            si (anulus->solae[locus])
            {
                anulus->notitiae[locus] = *notitia;
                anulus->confusae++;
                redde VERUM;
            }
            frange;
        }
    }
    /* vetustissima axium sola cedit */
    per (k = ZEPHYRUM; k < anulus->numerus; k++)
    {
        si (anulus->solae[_locus(anulus, k)])
        {
            _removere(anulus, k);
            _in_fine_ponere(anulus, notitia, sola);
            anulus->remotae++;
            redde VERUM;
        }
    }
    si (sola)
    {
        anulus->remotae++;
    } alioquin
    {
        anulus->amissae++;
    }
    redde FALSUM;
}

vacuum
moderamen_anulus_initiare (
    ModeramenAnulus* anulus)
{
    si (anulus == NIHIL)
    {
        redde;
    }
    memset(anulus, ZEPHYRUM, magnitudo(*anulus));
}

b32
moderamen_anulus_addere (
              ModeramenAnulus* anulus,
    constans ModeramenNotitia* notitia)
{
     ModeramenStatus* status;
    ModeramenNotitia  nova;
                 b32  sola;

    si (   anulus         == NIHIL || notitia == NIHIL
        || notitia->sedes >= MODERAMEN_SEDES_MAXIMAE)
    {
        redde FALSUM;
    }
    si (   notitia->genus != MODERAMEN_NOTITIA_CONEXA
        && notitia->genus != MODERAMEN_NOTITIA_SEIUNCTA
        && notitia->genus != MODERAMEN_NOTITIA_MUTATA)
    {
        redde FALSUM;
    }
    nova    = *notitia;
    status  = &anulus->status[nova.sedes];
    sola    = nova.genus == MODERAMEN_NOTITIA_MUTATA
        && nova.lectio.bullae == status->lectio.bullae;
    si (nova.genus == MODERAMEN_NOTITIA_SEIUNCTA)
    {
        memset(&nova.lectio, ZEPHYRUM, magnitudo(nova.lectio));
        status->conexa = FALSUM;
    } alioquin si (nova.genus == MODERAMEN_NOTITIA_CONEXA)
    {
        status->conexa = VERUM;
    }
    status->lectio = nova.lectio;
    si (anulus->numerus < MODERAMEN_ANULI_CAPACITAS)
    {
        _in_fine_ponere(anulus, &nova, sola);
        redde VERUM;
    }
    redde _in_plenum_ponere(anulus, &nova, sola);
}

b32
moderamen_anulus_haurire (
     ModeramenAnulus* anulus,
    ModeramenNotitia* exitus)
{
    si (   anulus          == NIHIL || exitus == NIHIL
        || anulus->numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    *exitus        = anulus->notitiae[anulus->caput];
    anulus->caput  = _locus(anulus, I);
    anulus->numerus--;
    redde VERUM;
}

i32
moderamen_anulus_numerus (
    constans ModeramenAnulus* anulus)
{
    redde anulus == NIHIL ? ZEPHYRUM : anulus->numerus;
}

constans ModeramenLectio*
moderamen_anulus_lectio (
    constans ModeramenAnulus* anulus,
                         i32  sedes)
{
    si (   anulus == NIHIL || sedes >= MODERAMEN_SEDES_MAXIMAE
        || !anulus->status[sedes].conexa)
    {
        redde NIHIL;
    }
    redde &anulus->status[sedes].lectio;
}

b32
moderamen_lectio_bulla (
    constans ModeramenLectio* lectio,
                         i32  bulla)
{
    si (lectio == NIHIL || bulla >= (i32)MODERAMEN_BULLAE_OMNES)
    {
        redde FALSUM;
    }
    redde ((lectio->bullae >> bulla) & I) != ZEPHYRUM;
}
