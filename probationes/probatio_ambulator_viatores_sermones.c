/* probatio_ambulator_viatores_sermones.c - viator ad viam salutat, de
 * itinere suo loquitur, de oppido vicanorum tacet */
#include "latina.h"
#include "ambulator_viatores_sermones.h"
#include "piscina.h"
#include "credo.h"
#include <string.h>

#define NUMERUS  XX
#define SEMEN    III
#define QUADRUM  L        /* ms */
#define PROCUL   1000.0f  /* a vicanis */

nomen structura {
     AmbulatorSermones  a;
     AmbulatorViatores  v;
              Viatores  tabula;
              Eruditio  e;
            IncolaVita* vita;
} Scaena;

interior Scaena*
_scaenam_parare (
    CredoContextus* c)
{
      Scaena* s = (Scaena*)piscina_allocare_ordinatum(c->piscina,
          magnitudo(Scaena), VIII);
    VitaRete rete;

    si (!s || !incola_vitae_exemplar(c->piscina, &rete))
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->vita = incola_vitam_creare(c->piscina, &rete, SEMEN, NUMERUS);
    si (   !s->vita || !ambulator_sermones_parare(&s->a, s->vita, SEMEN,
        NIHIL, NIHIL, c->piscina))
    {
        redde NIHIL;
    }
    eruditio_incipere(&s->e);
    s->tabula.viatorum           = II;
    s->v.viatores                = &s->tabula;
    s->v.formae[ZEPHYRUM].scala  = 1.0f;
    s->v.formae[I].scala         = 1.0f;
    s->v.formae[I].corvus        = VERUM;
    s->v.visus[ZEPHYRUM].forma   = ZEPHYRUM;
    s->v.visus[I].forma          = I;
    s->v.visus[ZEPHYRUM].x       = PROCUL + 3.0f;
    s->v.visus[I].x              = PROCUL + 3.0f;
    s->v.visus[ZEPHYRUM].z       = PROCUL;
    s->v.visus[I].z              = PROCUL;
    redde s;
}

/* unus gradus; linea quam viator @k dicit */
interior constans character*
_gradus (
     Scaena* s,
        s32  k,
        b32  audiuntur)
{
    i32 i;
    i32 j;

    ambulator_viatores_sermoni_dare(&s->v, &s->a, audiuntur);
    (vacuum)ambulator_sermones_gradui(&s->a, s->vita, NIHIL, PROCUL,
        0.0f, PROCUL, &s->e, SERMO_TEMPUS_DIES, FALSUM, QUADRUM);
    per (i = ZEPHYRUM; i < s->a.sermo.linguarum; i++)
    {
        per (j = ZEPHYRUM; j < SERMO_VOCES; j++)
        {
            SermoLinguae* l = &s->a.sermo.linguae[i];
                SermoVox* x = &l->voces[j];

            si (x->bulla.componenda)
            {
                (vacuum)sermo_bullam_componere(&x->bulla,
                    l->dicta.verba, l->dicta.verborum, 1280, 720);
            }
        }
    }
    redde sermo_vicani_textus(&s->a.sermo, (s32)s->a.numerus + k);
}

/* per duo minuta: quotiens linea @pars continens dicta sit; @alia:
 * lineae ceterae praeter salutes */
interior i32
_audire (
                 Scaena* s,
                    s32  k,
     constans character* pars,
     constans character* salus,
                    i32* alia)
{
    constans character* prior  = "";
                   i32  n      = ZEPHYRUM;
                   i32  t;

    *alia = ZEPHYRUM;
    per (t = ZEPHYRUM; t < 2400; t++)
    {
        constans character* hic = _gradus(s, k, VERUM);

        si (hic[ZEPHYRUM] && hic != prior && !strstr(hic, salus))
        {
            n      += strstr(hic, pars) ? I : ZEPHYRUM;
            *alia  += strstr(hic, pars) ? ZEPHYRUM : I;
        }
        prior = hic[ZEPHYRUM] ? hic : "";
    }
    redde n;
}

interior vacuum
_sectio_corvus (
    CredoContextus* c)
{
    Scaena* s = _scaenam_parare(c);
       i32  alia;
       i32  n;

    CREDO_NECESSE(s != NIHIL);
    s->v.visus[I].videtur  = VERUM;
    s->v.visus[I].actio    = VIATORIS_TABERNA;
    CREDO_GRADUS("primum salutat, et dum loquitur consistit");
    CREDO_VERUM(_gradus(s, I, VERUM)[ZEPHYRUM] != '\0');
    CREDO_VERUM(strstr(_gradus(s, I, VERUM), "[ave|")
        || strstr(_gradus(s, I, VERUM), "[pax|"));
    CREDO_VERUM(s->v.visus[I].loquitur);
    CREDO_FALSUM(s->v.visus[ZEPHYRUM].loquitur);

    CREDO_GRADUS("in taberna: de taberna loquitur, non de oppido");
    n = _audire(s, I, "tab\303\251rna", "[ave|", &alia);
    CREDO_MAIOR_I32(n, ZEPHYRUM);

    CREDO_GRADUS("nihil quod vicani soli dicunt");
    s->v.visus[I].actio = VIATORIS_FINIS;
    (vacuum)_audire(s, I, "iter!", "[ave|", &alia);
    n = _audire(s, I, "iter!", "[ave|", &alia);
    CREDO_MAIOR_I32(n, ZEPHYRUM);
    CREDO_AEQUALIS_I32(alia, ZEPHYRUM);

    CREDO_GRADUS("in antro lusor: viatores tacent");
    (vacuum)_gradus(s, I, FALSUM);
    (vacuum)_gradus(s, I, FALSUM);
    CREDO_VERUM(_gradus(s, I, FALSUM)[ZEPHYRUM] == '\0');
    CREDO_FALSUM(s->v.visus[I].loquitur);
    ambulator_sermones_claudere(&s->a);
}

/* meles: salutat, statim de itinere narrat, interea non abit */
interior vacuum
_sectio_narrat (
    CredoContextus* c)
{
    Scaena* s         = _scaenam_parare(c);
       b32  manet     = VERUM;
       b32  siluit    = FALSUM;
       b32  narravit  = FALSUM;
       i32  t;

    CREDO_NECESSE(s != NIHIL);
    s->v.visus[ZEPHYRUM].videtur  = VERUM;
    s->v.visus[ZEPHYRUM].actio    = VIATORIS_AD_OPPIDUM;
    (vacuum)_gradus(s, ZEPHYRUM, VERUM);
    per (t = ZEPHYRUM; t < 300 && !narravit; t++)
    {
        constans character* hic = _gradus(s, ZEPHYRUM, VERUM);

        manet     = manet && s->v.visus[ZEPHYRUM].loquitur;
        siluit    = siluit || hic[ZEPHYRUM] == '\0';
        narravit  = siluit && hic[ZEPHYRUM] != '\0';
    }
    CREDO_GRADUS("intra XV secundas alteram lineam dicit, non abit");
    CREDO_VERUM(narravit);
    CREDO_VERUM(manet);
    CREDO_GRADUS("deinde abit");
    per (t = ZEPHYRUM; t < 300 && s->v.visus[ZEPHYRUM].loquitur; t++)
    {
        (vacuum)_gradus(s, ZEPHYRUM, VERUM);
    }
    CREDO_MINOR_I32(t, 300);
    ambulator_sermones_claudere(&s->a);
}

interior vacuum
_sectio_lineae (
    CredoContextus* c)
{
    Scaena* s = _scaenam_parare(c);
       s32  a;
       i32  g;
       i32  k;

    CREDO_NECESSE(s != NIHIL);
    CREDO_GRADUS("cuique actioni ambae linguae lineam habent");
    per (a = ZEPHYRUM; a < (s32)VIATORIS_ACTIONES; a++)
    {
        constans character* ars = ambulator_viatoris_ars(a);

        per (g = ZEPHYRUM; g < s->a.sermo.linguarum; g++)
        {
            SermoLinguae* l = &s->a.sermo.linguae[g];
                     i32  n = ZEPHYRUM;

            per (k = ZEPHYRUM; k < l->regularum; k++)
            {
                chorda r = l->regulae[k].ars;

                n += l->regulae[k].genus == SERMO_GENUS_SOLUS
                    && r.mensura >= VI && r.mensura <= strlen(ars)
                    && memcmp(r.datum, ars,
                        (memoriae_index)r.mensura) == ZEPHYRUM
                    ? I : ZEPHYRUM;
            }
            CREDO_MAIOR_I32(n, ZEPHYRUM);
        }
    }
    CREDO_LITERAE_AEQUALES(ambulator_viatoris_ars(-I), "viator");
    ambulator_sermones_claudere(&s->a);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "corvus", _sectio_corvus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "narrat", _sectio_narrat, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lineae", _sectio_lineae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_viatores_sermones",
        SECTIONES);
}
