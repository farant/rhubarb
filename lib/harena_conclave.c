/* harena_conclave.c - vide harena_conclave.h */

#include "harena_conclave.h"

hic_manens constans HarenaColumna COLUMNAE[] = {
    { -4.5f, -3.5f, 1.2f },
    { 4.5f, 3.5f, 1.2f }
};

constans HarenaColumna*
harena_conclavis_columnae (
    i32* numerus)
{
    *numerus = (i32)(magnitudo(COLUMNAE) / magnitudo(COLUMNAE[
        ZEPHYRUM]));
    redde COLUMNAE;
}

vacuum
harena_conclave_incipere (
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i32  athletarum,
                    i64  semen)
{
                       i32  numerus;
    constans HarenaColumna* c = harena_conclavis_columnae(&numerus);
                       i32  k;

    pugna_incipere(pugna, mores, HARENAE_LATITUDO, HARENAE_PROFUNDITAS,
        athletarum, semen);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        (vacuum)pugna_capsam_addere(pugna, c[k].x, c[k].z, c[k].latus,
            c[k].latus);
    }
}
