/* atomus.c - ordo memoriae (vide include/atomus.h)
 *
 * Plagula UNA domus quae __atomic tangit; postulata_atomica.h PRIMUM
 * (silva sectionem lexici ex inclusionibus huius plagulae ipsius
 * derivat). Compilatori sine __atomic hic clamat - numquam via
 * 'volatile' tacita (sonus spec X.7). Vide lib/circulus.worklog.md.
 */
#ifdef _MSC_VER
#include "systema_windows.h"   /* ANTE latina.h */
#endif
#include "postulata_atomica.h"
#include "atomus.h"

#ifdef _MSC_VER

/* MSVC __atomic non habet: functiones Interlocked (saeptum plenum,
 * fortius quam opus est; in x64 et arm64 rectum). Lectio per
 * comparationem et commutationem quae nihil mutat (0 pro 0 ponit). */
vacuum
atomus_publicare (
    volatilis i32* locus,
              i32  valor)
{
    (vacuum)InterlockedExchange((volatile LONG*)locus, (LONG)valor);
}

i32
atomus_legere (
    constans volatilis i32* locus)
{
    redde (i32)InterlockedCompareExchange((volatile LONG*)locus,
        ZEPHYRUM, ZEPHYRUM);
}

#else

vacuum
atomus_publicare (
    volatilis i32* locus,
              i32  valor)
{
    __atomic_store_n(locus, valor, __ATOMIC_RELEASE);
}

i32
atomus_legere (
    constans volatilis i32* locus)
{
    redde __atomic_load_n(locus, __ATOMIC_ACQUIRE);
}

#endif /* _MSC_VER */
