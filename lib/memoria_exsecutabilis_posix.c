/* memoria_exsecutabilis_posix.c - memoria exsecutabilis per mprotect
 *
 * Varians extra macOS (vide memoria_exsecutabilis.h). W^X sine
 * MAP_JIT: regio numquam simul scribi et exsequi potest - aperire
 * paginas in lectionem + scripturam vertit, sigillare in lectionem +
 * exsecutionem et icache invalidat. Status paginarum processus est,
 * non fili: fork eum ut est hereditat, manipulus furcae nullus.
 *
 * LIMES: haec plagula memoriam solam praebet. Tergum nativum
 * officinae arm64 emittit; in hospite x86-64 codex ille exsequi
 * nequit, et machinula_nativum_compilare ibi recusat. Probatio
 * verba manu pro utroque hospite fert (arm64, x86-64).
 */
#include "postulata_posix.h"
#include "memoria_exsecutabilis.h"
#ifndef _WIN32
#include <sys/mman.h>

/* multiplex XVI KiB ut in macOS (pactum capitis); paginae IV KiB
 * Linux id dividunt */
#define MEMORIA_EXSECUTABILIS_PAGINA 0x4000

structura MemoriaExsecutabilis {
            vacuum* basis;
    memoriae_index  mensura;
};

interior vacuum
_memoriae_causam_ponere (
                chorda* causa_out,
               Piscina* piscina,
    constans character* textus)
{
    si (causa_out != NIHIL)
    {
        *causa_out = chorda_ex_literis(textus, piscina);
    }
}

MemoriaExsecutabilis*
memoria_exsecutabilis_reservare (
           Piscina* piscina,
    memoriae_index  inscriptio_optata,
    memoriae_index  mensura_octetorum,
            chorda* causa_out)
{
    MemoriaExsecutabilis* m;
                  vacuum* locus;

    si (piscina == NIHIL)
    {
        redde NIHIL;
    }
    si (   mensura_octetorum == ZEPHYRUM
        || (mensura_octetorum % MEMORIA_EXSECUTABILIS_PAGINA)
           != ZEPHYRUM)
    {
        _memoriae_causam_ponere(causa_out, piscina,
            "mensura non multiplex paginae (XVI KiB)");
        redde NIHIL;
    }
    si ((inscriptio_optata % MEMORIA_EXSECUTABILIS_PAGINA)
        != ZEPHYRUM)
    {
        _memoriae_causam_ponere(causa_out, piscina,
            "inscriptio optata non in initio paginae");
        redde NIHIL;
    }
    /* sigillata nascitur (lectio + exsecutio), ut regio MAP_JIT cuius
     * scriptura per filum clausa incipit */
    locus = mmap((vacuum*)inscriptio_optata, mensura_octetorum,
        PROT_READ | PROT_EXEC, MAP_PRIVATE | MAP_ANON, -I, ZEPHYRUM);
    si (locus == MAP_FAILED)
    {
        _memoriae_causam_ponere(causa_out, piscina, "mmap defecit");
        redde NIHIL;
    }
    si (   inscriptio_optata     != ZEPHYRUM
        && (memoriae_index)locus != inscriptio_optata)
    {
        (vacuum)munmap(locus, mensura_octetorum);
        _memoriae_causam_ponere(causa_out, piscina,
            "systema sedem aliam dedit (inscriptio optata occupata)");
        redde NIHIL;
    }
    m = (MemoriaExsecutabilis*)piscina_allocare(piscina,
        magnitudo(MemoriaExsecutabilis));
    si (m == NIHIL)
    {
        (vacuum)munmap(locus, mensura_octetorum);
        _memoriae_causam_ponere(causa_out, piscina, "piscina defecit");
        redde NIHIL;
    }
    m->basis    = locus;
    m->mensura  = mensura_octetorum;
    redde m;
}

vacuum*
memoria_exsecutabilis_basis (
    constans MemoriaExsecutabilis* m)
{
    redde (m == NIHIL) ? NIHIL : m->basis;
}

memoriae_index
memoria_exsecutabilis_mensura (
    constans MemoriaExsecutabilis* m)
{
    redde (m == NIHIL) ? ZEPHYRUM : m->mensura;
}

/* si mprotect deficit (systema W^X strictum), regio sigillata manet
 * et scriptura sequens vitium paginae dat - nihil tacite scribitur */
vacuum
memoria_exsecutabilis_aperire (
    MemoriaExsecutabilis* m)
{
    si (m != NIHIL && m->basis != NIHIL)
    {
        (vacuum)mprotect(m->basis, m->mensura, PROT_READ | PROT_WRITE);
    }
}

b32
memoria_exsecutabilis_sigillare (
    MemoriaExsecutabilis* m,
          memoriae_index  offset,
          memoriae_index  mensura)
{
    si (m == NIHIL || m->basis == NIHIL)
    {
        redde FALSUM;
    }
    si (mprotect(m->basis, m->mensura, PROT_READ | PROT_EXEC)
        != ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (offset > m->mensura || mensura > m->mensura - offset)
    {
        redde FALSUM;
    }
#if defined(__GNUC__)
    /* arm64: instructiones recens scriptae ex cache pellendae; in
     * x86-64 vacuum */
    __builtin___clear_cache((character*)m->basis + offset,
        (character*)m->basis + offset + mensura);
#endif
    redde VERUM;
}

vacuum
memoria_exsecutabilis_liberare (
    MemoriaExsecutabilis* m)
{
    si (m == NIHIL || m->basis == NIHIL)
    {
        redde;
    }
    (vacuum)munmap(m->basis, m->mensura);
    m->basis    = NIHIL;
    m->mensura  = ZEPHYRUM;
}

#else
nomen integer memoria_exsecutabilis_posix_vacuum;
#endif
