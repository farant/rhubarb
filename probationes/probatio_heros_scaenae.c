/* probatio_heros_scaenae.c - scaenae heroum et iudex vestis */

#include "credo.h"
#include "heros.h"
#include "heros_motus.h"
#include "heros_scaenae.h"
#include "heros_vulpes.h"
#include "sceletus.h"
#include "vestis_iudex.h"
#include <string.h>

nomen structura {
      Statua* vulpes;
      chorda* tituli;
    Sceletus  sceletus;
} Fixura;

/* vulpes probata, sectioni cuique sua */
interior vacuum
_parare (
    CredoContextus* c)
{
    Fixura* f = (Fixura*)piscina_allocare(c->piscina,
        magnitudo(Fixura));
       i32 k;

    f->vulpes  = heros_vulpes(c->piscina);
    CREDO_VERUM(heros_motus_addere(f->vulpes, c->piscina));
    f->tituli  = (chorda*)piscina_allocare(c->piscina,
        (memoriae_index)HEROIS_ARTICULI * magnitudo(chorda));
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        f->tituli[k] = chorda_ex_literis(heros_articuli_titulus(k),
            c->piscina);
    }
    CREDO_VERUM(sceletus_legere(&f->sceletus, f->vulpes, f->tituli,
        c->piscina));
    c->datum = f;
}

/* planum verticale ad @z, in rete vacuum */
interior vacuum
_velum (
    VestisRete* r,
           f32  z)
{
    StereometriaVector* p = r->puncta;

    p[ZEPHYRUM]      = stereometria_vector(-50.0f, -50.0f, z);
    p[I]             = stereometria_vector(50.0f, -50.0f, z);
    p[II]            = stereometria_vector(0.0f, 80.0f, z);
    r->triangulorum  = I;
}

interior vacuum
_sectio_vestis (
    CredoContextus* c)
{
       constans Fixura* f = (constans Fixura*)c->datum;
            VestisRete  rete;
          VestisVitium  vitia[VESTIS_MEMBRA];
    StereometriaMatrix  sedes = stereometria_identitas();
                   i32  k;
                   i32  exstant = ZEPHYRUM;

    CREDO_VERUM(vestis_rete_parare(&rete, VIII, c->piscina));

    /* pannus longe ante crura: nihil exstat */
    _velum(&rete, 40.0f);
    vestis_iudicare(&f->sceletus, f->sceletus.quies, &sedes, &rete,
        vitia);
    per (k = ZEPHYRUM; k < VESTIS_MEMBRA; k++)
    {
        CREDO_VERUM(vitia[k].altum == 0.0f);
        CREDO_FALSUM(vitia[k].transit);
    }

    /* pannus paulum ante ossa: cutis anterior exstat */
    _velum(&rete, 0.05f);
    vestis_iudicare(&f->sceletus, f->sceletus.quies, &sedes, &rete,
        vitia);
    per (k = ZEPHYRUM; k < VESTIS_MEMBRA; k++)
    {
        exstant += vitia[k].altum > 0.0f ? I : ZEPHYRUM;
    }
    CREDO_VERUM(exstant != ZEPHYRUM);
}

/* FALSUM: scaena deest */
interior b32
_scaenam_agere (
          HerosScaenae* s,
    constans character* titulus,
    HerosScaenaeVitium* vitia,
                   i32* gradus,
                   i32* numerus)
{
    i32 k;

    *gradus = ZEPHYRUM;
    per (k = ZEPHYRUM; k < heros_scaenarum_numerus(s); k++)
    {
        StatuaLocata locata;
        StatuaLocata velum;

        si (strcmp(heros_scaena(s, k)->titulus, titulus) != ZEPHYRUM)
        {
            perge;
        }
        CREDO_VERUM(heros_scaenam_incipere(s, k));
        dum (heros_scaenam_gradi(s, &locata, &velum))
        {
            (*gradus)++;
        }
        *numerus = heros_scaenam_iudicare(s, vitia,
            HEROS_SCAENAE_VITIA);
        redde VERUM;
    }
    redde FALSUM;
}

interior vacuum
_sectio_scaenae (
    CredoContextus* c)
{
    constans Fixura* f = (constans Fixura*)c->datum;
    hic_manens constans character* constans OMNES[] = {
        "walk", "walk_uphill", "walk_up_stairs", "running_jump",
        "surfing", "riding_cart", "bow"
    };
    HerosScaenaeVitium  vitia[HEROS_SCAENAE_VITIA];
          HerosScaenae* s;
                   i32  gradus;
                   i32  k;

    s = heros_scaenas_creare(f->vulpes, f->tituli, c->piscina);
    CREDO_NON_NIHIL(s);
    si (!s)
    {
        redde;
    }
    CREDO_VERUM(heros_scaenarum_numerus(s) > XXX);
    CREDO_VERUM(heros_scaenarum_altitudo(s) > 0.0f);
    per (k = ZEPHYRUM; k < VII; k++)
    {
        i32 n = ZEPHYRUM;
        i32 j;

        CREDO_VERUM(_scaenam_agere(s, OMNES[k], vitia, &gradus, &n));
        CREDO_VERUM(gradus > X);
        per (j = ZEPHYRUM; j < n; j++)
        {
            /* vulpes probata: vestis et metae semper bonae */
            CREDO_VERUM(strcmp(vitia[j].genus, "clothes") != ZEPHYRUM);
            CREDO_VERUM(strcmp(vitia[j].genus, "reach") != ZEPHYRUM);
        }
    }
    heros_scaenas_claudere(s);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "vestis", _sectio_vestis, _parare, NIHIL, NIHIL, NIHIL },
    { "scaenae", _sectio_scaenae, _parare, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("heros_scaenae", SECTIONES);
}
