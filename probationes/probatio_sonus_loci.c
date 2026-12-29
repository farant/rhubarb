/* probatio_sonus_loci.c - Sonus loci: lucra stratorum ex tempore
 * anni, hora et loco.
 *
 * PROPRIETATES probat (numeri tabulae ordinariae cum auditione
 * mutabuntur): clivi, fenestra horarum, tempora anni, lenitio, voces
 * singulae, aula, limites. */

#include "latina.h"
#include "credo.h"
#include "sonus_loci.h"
#include "piscina.h"
#include <math.h>
#include <string.h>

interior b32
_prope (
    f32 a,
    f32 b,
    f32 tolerantia)
{
    redde fabs((f64)(a - b)) <= (f64)tolerantia;
}

/* locus: aestas, meridies, omnes factores 0 */
interior SonusLociLocus
_locus (
    vacuum)
{
    SonusLociLocus l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.tempus_anni  = I;
    l.hora         = 12.0f;
    redde l;
}

interior constans SonusLociStratum*
_stratum (
    constans character* titulus)
{
                          i32  n;
    constans SonusLociStratum* t = sonus_loci_strata_ordinaria(&n);
                          i32  k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        si (strcmp(t[k].titulus, titulus) == ZEPHYRUM)
        {
            redde &t[k];
        }
    }
    redde NIHIL;
}

interior i32
_index (
    constans character* titulus)
{
                          i32  n;
    constans SonusLociStratum* t = sonus_loci_strata_ordinaria(&n);
                          i32  k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        si (strcmp(t[k].titulus, titulus) == ZEPHYRUM)
        {
            redde k;
        }
    }
    redde n;
}

/* stratum probationis: unus clivus, cetera neglecta */
interior SonusLociStratum
_fictum (
    i32 genus)
{
    SonusLociStratum st;

    memset(&st, ZEPHYRUM, magnitudo(st));
    st.titulus       = "fictum";
    st.fons          = "fictum";
    st.genus         = genus;
    st.lucrum        = 1.0f;
    st.tempora[0]    = 1.0f;
    st.tempora[I]    = 1.0f;
    st.tempora[II]   = 1.0f;
    st.tempora[III]  = 1.0f;
    st.mora_minima   = 2.0f;
    st.mora_maxima   = 4.0f;
    redde st;
}

interior vacuum
_sectio_tabula (
    CredoContextus* c)
{
                          i32  n = ZEPHYRUM;
    constans SonusLociStratum* t = sonus_loci_strata_ordinaria(&n);
                          i32  j;
                          i32  k;

    (vacuum)c;
    CREDO_GRADUS ("tabula ordinaria: tituli proprii, fontes, lucra");
    CREDO_NECESSE (t != NIHIL);
    CREDO_VERUM (n > ZEPHYRUM && n <= SONUS_LOCI_STRATA_MAXIMA);
    CREDO_VERUM (sonus_loci_strata_ordinaria(NIHIL) == t);
    per (k = ZEPHYRUM; k < n; k++)
    {
        CREDO_VERUM (t[k].titulus != NIHIL && t[k].fons != NIHIL);
        CREDO_VERUM (t[k].lucrum > 0.0f && t[k].lucrum <= 1.0f);
        CREDO_VERUM (   t[k].genus == SONUS_LOCI_CONTINUUM
                     || t[k].genus == SONUS_LOCI_VOX);
        si (t[k].genus == SONUS_LOCI_VOX)
        {
            CREDO_VERUM (t[k].mora_minima > 0.0f);
            CREDO_VERUM (t[k].mora_maxima >= t[k].mora_minima);
        }
        per (j = k + I; j < n; j++)
        {
            CREDO_VERUM (strcmp(t[k].titulus, t[j].titulus)
                != ZEPHYRUM);
        }
    }
    CREDO_VERUM (_stratum("ventus_apertus") != NIHIL);
    CREDO_VERUM (_stratum("ventus_silvae") != NIHIL);
    CREDO_VERUM (_stratum("rivus") != NIHIL);
}

interior vacuum
_sectio_clivi (
    CredoContextus* c)
{
    SonusLociStratum st  = _fictum(SONUS_LOCI_CONTINUUM);
      SonusLociLocus l   = _locus();

    (vacuum)c;
    CREDO_GRADUS ("sine clivis et fenestra: lucrum plenum");
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 1.0f, 0.0001f));
    st.lucrum = 0.4f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 0.4f, 0.0001f));
    st.lucrum = -2.0f;
    CREDO_VERUM (sonus_loci_meta(&st, &l) == 0.0f);
    st.lucrum = 1.0f;
    CREDO_VERUM (sonus_loci_meta(NIHIL, &l) == 0.0f);
    CREDO_VERUM (sonus_loci_meta(&st, NIHIL) == 0.0f);

    CREDO_GRADUS ("clivus ascendens: 0 in a, 1 in b, medium inter");
    st.limina[SONUS_LOCI_SILVA][0]  = 0.2f;
    st.limina[SONUS_LOCI_SILVA][I]  = 0.6f;
    l.factores[SONUS_LOCI_SILVA]    = 0.1f;
    CREDO_VERUM (sonus_loci_meta(&st, &l) == 0.0f);
    l.factores[SONUS_LOCI_SILVA]   = 0.4f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 0.5f, 0.0001f));
    l.factores[SONUS_LOCI_SILVA]   = 0.9f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 1.0f, 0.0001f));

    CREDO_GRADUS ("clivus cadens (a > b)");
    st.limina[SONUS_LOCI_SILVA][0]  = 0.6f;
    st.limina[SONUS_LOCI_SILVA][I]  = 0.2f;
    l.factores[SONUS_LOCI_SILVA]    = 0.1f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 1.0f, 0.0001f));
    l.factores[SONUS_LOCI_SILVA]   = 0.5f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 0.25f, 0.0001f));
    l.factores[SONUS_LOCI_SILVA]   = 0.9f;
    CREDO_VERUM (sonus_loci_meta(&st, &l) == 0.0f);

    CREDO_GRADUS ("clivi multiplicantur; factor alius neglegitur");
    l.factores[SONUS_LOCI_SILVA]    = 0.5f;
    l.factores[SONUS_LOCI_SAXETUM]  = 1.0f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 0.25f, 0.0001f));
    st.limina[SONUS_LOCI_AQUA][0]  = 0.0f;
    st.limina[SONUS_LOCI_AQUA][I]  = 1.0f;
    l.factores[SONUS_LOCI_AQUA]    = 0.5f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 0.125f, 0.0001f));

    CREDO_GRADUS ("factores extra [0, 1] coguntur");
    l.factores[SONUS_LOCI_AQUA]    = 7.0f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 0.25f, 0.0001f));
    l.factores[SONUS_LOCI_AQUA]    = -3.0f;
    CREDO_VERUM (sonus_loci_meta(&st, &l) == 0.0f);
}

interior vacuum
_sectio_horae (
    CredoContextus* c)
{
    SonusLociStratum st  = _fictum(SONUS_LOCI_CONTINUUM);
      SonusLociLocus l   = _locus();

    (vacuum)c;
    CREDO_GRADUS ("fenestra diurna 6 .. 10, ora 2");
    st.hora_prima   = 6.0f;
    st.hora_ultima  = 10.0f;
    st.horae_ora    = 2.0f;
    l.hora          = 6.0f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 1.0f, 0.0001f));
    l.hora = 8.0f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 1.0f, 0.0001f));
    l.hora = 10.0f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 1.0f, 0.0001f));
    l.hora = 5.0f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 0.5f, 0.0001f));
    l.hora = 11.5f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 0.25f, 0.0001f));
    l.hora = 4.0f;
    CREDO_VERUM (sonus_loci_meta(&st, &l) == 0.0f);
    l.hora = 20.0f;
    CREDO_VERUM (sonus_loci_meta(&st, &l) == 0.0f);

    CREDO_GRADUS ("fenestra per mediam noctem 22 .. 3");
    st.hora_prima   = 22.0f;
    st.hora_ultima  = 3.0f;
    st.horae_ora    = 1.0f;
    l.hora          = 23.0f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 1.0f, 0.0001f));
    l.hora = 0.0f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 1.0f, 0.0001f));
    l.hora = 2.5f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 1.0f, 0.0001f));
    l.hora = 21.5f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 0.5f, 0.0001f));
    l.hora = 3.75f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 0.25f, 0.0001f));
    l.hora = 12.0f;
    CREDO_VERUM (sonus_loci_meta(&st, &l) == 0.0f);

    CREDO_GRADUS ("ora nulla: margo durus; hora reducitur");
    st.horae_ora  = 0.0f;
    l.hora        = 21.9f;
    CREDO_VERUM (sonus_loci_meta(&st, &l) == 0.0f);
    l.hora = 22.0f + 48.0f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 1.0f, 0.0001f));
    l.hora = -1.0f;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 1.0f, 0.0001f));

    CREDO_GRADUS ("tempora anni: pondus per tempus, index modulo IV");
    st.hora_prima    = 0.0f;
    st.hora_ultima   = 0.0f;
    st.tempora[III]  = 0.25f;
    st.tempora[0]    = 0.0f;
    l.tempus_anni    = III;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 0.25f, 0.0001f));
    l.tempus_anni   = VII;
    CREDO_VERUM (_prope(sonus_loci_meta(&st, &l), 0.25f, 0.0001f));
    l.tempus_anni   = ZEPHYRUM;
    CREDO_VERUM (sonus_loci_meta(&st, &l) == 0.0f);
}

interior vacuum
_sectio_ordinaria (
    CredoContextus* c)
{
    SonusLociLocus pratum  = _locus();
    SonusLociLocus silva   = _locus();
    SonusLociLocus l       = _locus();

    (vacuum)c;
    pratum.factores[SONUS_LOCI_VENTUS]  = 0.6f;
    silva.factores[SONUS_LOCI_VENTUS]   = 0.6f;
    silva.factores[SONUS_LOCI_SILVA]    = 0.9f;

    CREDO_GRADUS ("ventus: in prato apertus, in silva silvestris");
    CREDO_VERUM (sonus_loci_meta(_stratum("ventus_apertus"), &pratum)
        > 0.2f);
    CREDO_VERUM (sonus_loci_meta(_stratum("ventus_silvae"), &pratum)
        == 0.0f);
    CREDO_VERUM (sonus_loci_meta(_stratum("ventus_silvae"), &silva)
        > 0.2f);
    CREDO_VERUM (sonus_loci_meta(_stratum("ventus_apertus"), &silva)
        == 0.0f);
    /* vento crescente crescit; sine vento non omnino tacet */
    l                              = pratum;
    l.factores[SONUS_LOCI_VENTUS]  = 1.0f;
    CREDO_VERUM (sonus_loci_meta(_stratum("ventus_apertus"), &l)
        > sonus_loci_meta(_stratum("ventus_apertus"), &pratum));
    l.factores[SONUS_LOCI_VENTUS] = 0.0f;
    CREDO_VERUM (sonus_loci_meta(_stratum("ventus_apertus"), &l)
        > 0.0f);
    CREDO_VERUM (sonus_loci_meta(_stratum("ventus_apertus"), &l)
        < sonus_loci_meta(_stratum("ventus_apertus"), &pratum));

    CREDO_GRADUS ("pluvia: sine pluvia tacet, cum ea crescit; imber"
        " solum in pluvia gravi; hieme neutra");
    l              = pratum;
    l.tempus_anni  = I;
    CREDO_VERUM (sonus_loci_meta(_stratum("pluvia"), &l) == 0.0f);
    CREDO_VERUM (sonus_loci_meta(_stratum("imber"), &l) == 0.0f);
    l.factores[SONUS_LOCI_PLUVIA] = 0.45f;
    CREDO_VERUM (sonus_loci_meta(_stratum("pluvia"), &l) > 0.3f);
    CREDO_VERUM (sonus_loci_meta(_stratum("imber"), &l) == 0.0f);
    {
        f32 lenis = sonus_loci_meta(_stratum("pluvia"), &l);

        l.factores[SONUS_LOCI_PLUVIA] = 0.2f;
        CREDO_VERUM (sonus_loci_meta(_stratum("pluvia"), &l) > 0.0f);
        CREDO_VERUM (sonus_loci_meta(_stratum("pluvia"), &l) < lenis);
    }
    l.factores[SONUS_LOCI_PLUVIA] = 1.0f;
    CREDO_VERUM (sonus_loci_meta(_stratum("pluvia"), &l) > 0.5f);
    CREDO_VERUM (sonus_loci_meta(_stratum("imber"), &l) > 0.5f);
    l.tempus_anni = III;
    CREDO_VERUM (sonus_loci_meta(_stratum("pluvia"), &l) == 0.0f);
    CREDO_VERUM (sonus_loci_meta(_stratum("imber"), &l) == 0.0f);

    CREDO_GRADUS ("aves in pluvia tacent; ventus non mutatur");
    l              = silva;
    l.tempus_anni  = I;
    l.hora         = 6.0f;
    CREDO_VERUM (sonus_loci_meta(_stratum("aves_mane"), &l) > 0.1f);
    CREDO_VERUM (sonus_loci_meta(_stratum("avis"), &l) > 0.1f);
    CREDO_VERUM (sonus_loci_meta(_stratum("turdus_mane"), &l) > 0.1f);
    {
        f32 ventus  = sonus_loci_meta(_stratum("ventus_silvae"), &l);
        f32 aves    = sonus_loci_meta(_stratum("aves_mane"), &l);

        l.factores[SONUS_LOCI_PLUVIA] = 0.15f;
        CREDO_VERUM (sonus_loci_meta(_stratum("aves_mane"), &l) > 0.0f);
        CREDO_VERUM (sonus_loci_meta(_stratum("aves_mane"), &l) < aves);
        l.factores[SONUS_LOCI_PLUVIA] = 0.45f;
        CREDO_VERUM (sonus_loci_meta(_stratum("aves_mane"), &l)
            == 0.0f);
        CREDO_VERUM (sonus_loci_meta(_stratum("avis"), &l) == 0.0f);
        CREDO_VERUM (sonus_loci_meta(_stratum("turdus_mane"), &l)
            == 0.0f);
        CREDO_VERUM (sonus_loci_meta(_stratum("ventus_silvae"), &l)
            == ventus);
    }

    CREDO_GRADUS ("rivus: procul nullus, prope sonat, hieme lenior");
    CREDO_VERUM (sonus_loci_meta(_stratum("rivus"), &pratum) == 0.0f);
    l                            = pratum;
    l.factores[SONUS_LOCI_AQUA]  = 0.8f;
    CREDO_VERUM (sonus_loci_meta(_stratum("rivus"), &l) > 0.2f);
    {
        f32 aestate = sonus_loci_meta(_stratum("rivus"), &l);

        l.tempus_anni = III;
        CREDO_VERUM (sonus_loci_meta(_stratum("rivus"), &l) < aestate);
        CREDO_VERUM (sonus_loci_meta(_stratum("rivus"), &l) > 0.0f);
    }

    CREDO_GRADUS ("aves mane in silva; meridie et hieme nullae");
    l       = silva;
    l.hora  = 6.0f;
    CREDO_VERUM (sonus_loci_meta(_stratum("aves_mane"), &l) > 0.2f);
    l.hora = 12.0f;
    CREDO_VERUM (sonus_loci_meta(_stratum("aves_mane"), &l) == 0.0f);
    l.hora         = 6.0f;
    l.tempus_anni  = III;
    CREDO_VERUM (sonus_loci_meta(_stratum("aves_mane"), &l) == 0.0f);

    CREDO_GRADUS ("grylli nocte aestiva in prato; die et hieme nulli");
    l       = pratum;
    l.hora  = 23.0f;
    CREDO_VERUM (sonus_loci_meta(_stratum("grylli"), &l) > 0.2f);
    l.hora = 2.0f;
    CREDO_VERUM (sonus_loci_meta(_stratum("grylli"), &l) > 0.2f);
    l.hora = 12.0f;
    CREDO_VERUM (sonus_loci_meta(_stratum("grylli"), &l) == 0.0f);
    l.hora         = 23.0f;
    l.tempus_anni  = III;
    CREDO_VERUM (sonus_loci_meta(_stratum("grylli"), &l) == 0.0f);
}

interior vacuum
_sectio_lenire (
    CredoContextus* c)
{
                    SonusLoci  s;
               SonusLociLocus  pratum  = _locus();
               SonusLociLocus  silva   = _locus();
                          i32  n;
    constans SonusLociStratum* t = sonus_loci_strata_ordinaria(&n);
                          i32  apertus = _index("ventus_apertus");
                          i32  silvae = _index("ventus_silvae");
                          f32  meta_aperti;
                          f32  meta_silvae;
                          f32  prius;
                          i32  k;

    (vacuum)c;
    pratum.factores[SONUS_LOCI_VENTUS] = 0.6f;
    silva.factores[SONUS_LOCI_VENTUS] = 0.6f;
    silva.factores[SONUS_LOCI_SILVA] = 0.9f;
    meta_aperti = sonus_loci_meta(&t[apertus], &pratum);
    meta_silvae = sonus_loci_meta(&t[silvae], &silva);

    CREDO_GRADUS ("argumenta prava");
    memset(&s, ZEPHYRUM, magnitudo(s));
    CREDO_FALSUM (sonus_loci_parare(NIHIL, t, n, I));
    CREDO_FALSUM (sonus_loci_parare(&s, NIHIL, n, I));
    CREDO_FALSUM (sonus_loci_parare(&s, t, ZEPHYRUM, I));
    CREDO_FALSUM (sonus_loci_parare(&s, t,
        SONUS_LOCI_STRATA_MAXIMA + I, I));
    CREDO_VERUM (s.strata == NIHIL);
    /* non parata: nihil fit, nihil ruit */
    sonus_loci_promovere(&s, &pratum, 1.0f);
    sonus_loci_statim(&s, &pratum);
    CREDO_VERUM (sonus_loci_lucrum(&s, apertus) == 0.0f);
    CREDO_VERUM (sonus_loci_lucrum(NIHIL, ZEPHYRUM) == 0.0f);

    CREDO_GRADUS ("parata: lucra 0; promotio prima metas statim sumit");
    CREDO_VERUM (sonus_loci_parare(&s, t, n, I));
    CREDO_VERUM (sonus_loci_lucrum(&s, apertus) == 0.0f);
    sonus_loci_promovere(&s, &pratum, 0.016f);
    CREDO_VERUM (_prope(sonus_loci_lucrum(&s, apertus), meta_aperti,
        0.0001f));
    CREDO_VERUM (sonus_loci_lucrum(&s, silvae) == 0.0f);
    CREDO_VERUM (sonus_loci_lucrum(&s, n) == 0.0f);

    CREDO_GRADUS ("in silvam: leniter, numquam ultra metam");
    sonus_loci_promovere(&s, &silva, 0.016f);
    CREDO_VERUM (sonus_loci_lucrum(&s, apertus) < meta_aperti);
    CREDO_VERUM (sonus_loci_lucrum(&s, apertus) > meta_aperti * 0.9f);
    CREDO_VERUM (sonus_loci_lucrum(&s, silvae) > 0.0f);
    CREDO_VERUM (sonus_loci_lucrum(&s, silvae) < meta_silvae * 0.1f);
    prius = sonus_loci_lucrum(&s, silvae);
    per (k = ZEPHYRUM; k < M; k++)
    {
        f32 nunc;

        sonus_loci_promovere(&s, &silva, 0.016f);
        nunc = sonus_loci_lucrum(&s, silvae);
        CREDO_VERUM (nunc >= prius && nunc <= meta_silvae + 0.0001f);
        prius = nunc;
    }
    CREDO_VERUM (_prope(sonus_loci_lucrum(&s, silvae), meta_silvae,
        0.002f));
    CREDO_VERUM (sonus_loci_lucrum(&s, apertus) < 0.002f);

    CREDO_GRADUS ("post LENITATEM 63 centesimae; tempus non positivum");
    CREDO_VERUM (sonus_loci_parare(&s, t, n, I));
    sonus_loci_statim(&s, &pratum);
    sonus_loci_promovere(&s, &silva, SONUS_LOCI_LENITAS);
    CREDO_VERUM (_prope(sonus_loci_lucrum(&s, silvae),
        meta_silvae * 0.632f, 0.01f));
    prius = sonus_loci_lucrum(&s, silvae);
    sonus_loci_promovere(&s, &silva, 0.0f);
    sonus_loci_promovere(&s, &silva, -5.0f);
    sonus_loci_promovere(&s, NIHIL, 1.0f);
    CREDO_VERUM (sonus_loci_lucrum(&s, silvae) == prius);

    CREDO_GRADUS ("statim: metae sine lenitione");
    sonus_loci_statim(&s, &silva);
    CREDO_VERUM (_prope(sonus_loci_lucrum(&s, silvae), meta_silvae,
        0.0001f));
    CREDO_VERUM (sonus_loci_lucrum(&s, apertus) == 0.0f);
}

/* voces per 'secundas' in loco numerare; lucra et positiones probare */
interior i32
_voces_numerare (
                 CredoContextus* c,
                      SonusLoci* s,
        constans SonusLociLocus* l,
                            i32  quadra,
                            i32* strati)
{
    SonusLociVox v;
             i32 summa = ZEPHYRUM;
             i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < quadra; k++)
    {
        sonus_loci_promovere(s, l, 0.05f);
        dum (sonus_loci_vocem_haurire(s, &v))
        {
            CREDO_VERUM (v.stratum < s->numerus);
            CREDO_VERUM (s->strata[v.stratum].genus == SONUS_LOCI_VOX);
            CREDO_VERUM (v.lucrum > 0.0f);
            CREDO_VERUM (v.lucrum <= s->strata[v.stratum].lucrum);
            CREDO_VERUM (v.positio >= -1.0f && v.positio <= 1.0f);
            si (strati)
            {
                strati[v.stratum]++;
            }
            summa++;
        }
    }
    redde summa;
}

interior vacuum
_sectio_voces (
    CredoContextus* c)
{
           SonusLoci s;
           SonusLoci alter;
    SonusLociStratum st[II];
      SonusLociLocus l = _locus();
        SonusLociVox v;
                 i32 strati[SONUS_LOCI_STRATA_MAXIMA];
                 i32 numerus;
                 i32 k;

    st[0] = _fictum(SONUS_LOCI_VOX);
    st[I] = _fictum(SONUS_LOCI_CONTINUUM);
    memset(strati, ZEPHYRUM, magnitudo(strati));

    CREDO_GRADUS ("voces intervallis inter moras; continuum numquam");
    CREDO_VERUM (sonus_loci_parare(&s, st, II, VII));
    CREDO_FALSUM (sonus_loci_vocem_haurire(&s, &v));
    CREDO_FALSUM (sonus_loci_vocem_haurire(NIHIL, &v));
    CREDO_FALSUM (sonus_loci_vocem_haurire(&s, NIHIL));
    /* CC secundae, morae 2 .. 4: inter L et C voces (prima citius) */
    numerus = _voces_numerare(c, &s, &l, IV * M, strati);
    CREDO_VERUM (numerus >= L && numerus <= C + I);
    CREDO_AEQUALIS_I32 (strati[0], numerus);
    CREDO_AEQUALIS_I32 (strati[I], ZEPHYRUM);

    CREDO_GRADUS ("semen idem: voces eaedem; aliud: aliae");
    CREDO_VERUM (sonus_loci_parare(&s, st, II, XI));
    CREDO_VERUM (sonus_loci_parare(&alter, st, II, XI));
    per (k = ZEPHYRUM; k < M; k++)
    {
        SonusLociVox a;
        SonusLociVox b;
                 b32 habet_a;
                 b32 habet_b;

        sonus_loci_promovere(&s, &l, 0.05f);
        sonus_loci_promovere(&alter, &l, 0.05f);
        habet_a = sonus_loci_vocem_haurire(&s, &a);
        habet_b = sonus_loci_vocem_haurire(&alter, &b);
        CREDO_VERUM (habet_a == habet_b);
        si (habet_a && habet_b)
        {
            CREDO_VERUM (a.lucrum == b.lucrum);
            CREDO_VERUM (a.positio == b.positio);
        }
    }
    CREDO_VERUM (sonus_loci_parare(&s, st, II, XI));
    CREDO_VERUM (sonus_loci_parare(&alter, st, II, XII));
    CREDO_VERUM (alter.morae[0] != s.morae[0]);

    CREDO_GRADUS ("stratum tacens voces non emittit nec moram "
        "consumit");
    st[0].tempora[I] = 0.0f;
    CREDO_VERUM (sonus_loci_parare(&s, st, II, VII));
    {
        f32 mora = s.morae[0];

        CREDO_AEQUALIS_I32 (_voces_numerare(c, &s, &l, M, NIHIL),
            ZEPHYRUM);
        CREDO_VERUM (s.morae[0] == mora);
    }
    st[0].tempora[I] = 1.0f;

    CREDO_GRADUS ("agmen plenum: voces ultra VIII omittuntur, nihil "
        "ruit; statim agmen delet");
    CREDO_VERUM (sonus_loci_parare(&s, st, II, VII));
    per (k = ZEPHYRUM; k < M; k++)
    {
        sonus_loci_promovere(&s, &l, 0.5f);
    }
    CREDO_AEQUALIS_I32 (s.vocum, SONUS_LOCI_VOCES_MAXIMAE);
    sonus_loci_statim(&s, &l);
    CREDO_AEQUALIS_I32 (s.vocum, ZEPHYRUM);
    CREDO_FALSUM (sonus_loci_vocem_haurire(&s, &v));

    CREDO_GRADUS ("tabula ordinaria: avis die, bubo nocte");
    {
                              i32  n;
        constans SonusLociStratum* t = sonus_loci_strata_ordinaria(&n);

        l                             = _locus();
        l.factores[SONUS_LOCI_SILVA]  = 0.8f;
        memset(strati, ZEPHYRUM, magnitudo(strati));
        CREDO_VERUM (sonus_loci_parare(&s, t, n, III));
        (vacuum)_voces_numerare(c, &s, &l, XII * M, strati);
        CREDO_VERUM (strati[_index("avis")] > V);
        CREDO_AEQUALIS_I32 (strati[_index("bubo")], ZEPHYRUM);
        l.hora = 0.0f;
        memset(strati, ZEPHYRUM, magnitudo(strati));
        CREDO_VERUM (sonus_loci_parare(&s, t, n, III));
        (vacuum)_voces_numerare(c, &s, &l, XII * M, strati);
        CREDO_AEQUALIS_I32 (strati[_index("avis")], ZEPHYRUM);
        CREDO_VERUM (strati[_index("bubo")] > II);
    }
}

interior vacuum
_sectio_aula (
    CredoContextus* c)
{
                    SonusLoci  s;
               SonusLociLocus  pratum  = _locus();
               SonusLociLocus  silva   = _locus();
               SonusLociLocus  saxa    = _locus();
                SonusLociAula  a;
                SonusLociAula  b;
                SonusLociAula  d;
                          i32  n;
    constans SonusLociStratum* t = sonus_loci_strata_ordinaria(&n);

    (vacuum)c;
    silva.factores[SONUS_LOCI_SILVA]   = 1.0f;
    saxa.factores[SONUS_LOCI_SAXETUM]  = 1.0f;
    a                                  = sonus_loci_aula_loci(&pratum);
    b                                  = sonus_loci_aula_loci(&silva);
    d                                  = sonus_loci_aula_loci(&saxa);

    CREDO_GRADUS ("pratum siccum; silva mollior; saxa longa et clara");
    CREDO_VERUM (a.aula < b.aula && b.aula < d.aula);
    CREDO_VERUM (a.missio < b.missio && b.missio < d.missio);
    CREDO_VERUM (b.mollities > a.mollities);
    CREDO_VERUM (d.mollities < a.mollities);
    CREDO_VERUM (a.missio < 0.1f);

    CREDO_GRADUS ("omnia inter 0 et 1, etiam factoribus pravis");
    saxa.factores[SONUS_LOCI_SILVA]    = 9.0f;
    saxa.factores[SONUS_LOCI_SAXETUM]  = 9.0f;
    d                                  = sonus_loci_aula_loci(&saxa);
    CREDO_VERUM (d.aula >= 0.0f && d.aula <= 1.0f);
    CREDO_VERUM (d.mollities >= 0.0f && d.mollities <= 1.0f);
    CREDO_VERUM (d.missio >= 0.0f && d.missio <= 1.0f);
    d = sonus_loci_aula_loci(NIHIL);
    CREDO_VERUM (d.aula == 0.0f && d.missio == 0.0f);

    CREDO_GRADUS ("aula status leniter sequitur; statim salit");
    CREDO_VERUM (sonus_loci_parare(&s, t, n, I));
    sonus_loci_promovere(&s, &pratum, 0.016f);
    CREDO_VERUM (_prope(s.aula.aula, a.aula, 0.0001f));
    sonus_loci_promovere(&s, &silva, 0.016f);
    CREDO_VERUM (s.aula.aula > a.aula && s.aula.aula < b.aula);
    CREDO_VERUM (s.aula.aula < a.aula + (b.aula - a.aula) * 0.1f);
    sonus_loci_statim(&s, &silva);
    CREDO_VERUM (_prope(s.aula.aula, b.aula, 0.0001f));
    CREDO_VERUM (_prope(s.aula.missio, b.missio, 0.0001f));
}

/* strata plagularum (folia, coniferae, noctes, turdus, bubo magnus) */
interior vacuum
_sectio_plagulae (
    CredoContextus* c)
{
    SonusLociLocus lata   = _locus();
    SonusLociLocus acuta  = _locus();
    SonusLociLocus l;

    (vacuum)c;
    lata.factores[SONUS_LOCI_VENTUS]    = 0.6f;
    lata.factores[SONUS_LOCI_SILVA]     = 0.9f;
    lata.factores[SONUS_LOCI_FRONDES]   = 0.9f;
    acuta                               = lata;
    acuta.factores[SONUS_LOCI_FRONDES]  = 0.05f;

    CREDO_GRADUS ("frondes: in latifoliis aestate, in coniferis et"
        " hieme nullae, vento crescunt");
    CREDO_VERUM (sonus_loci_meta(_stratum("frondes"), &lata) > 0.15f);
    CREDO_VERUM (sonus_loci_meta(_stratum("frondes"), &acuta) == 0.0f);
    l              = lata;
    l.tempus_anni  = III;
    CREDO_VERUM (sonus_loci_meta(_stratum("frondes"), &l) == 0.0f);
    l                              = lata;
    l.factores[SONUS_LOCI_VENTUS]  = 1.0f;
    CREDO_VERUM (sonus_loci_meta(_stratum("frondes"), &l)
        > sonus_loci_meta(_stratum("frondes"), &lata));

    CREDO_GRADUS ("folia cadentia et arida: autumno solo, sub"
        " latifoliis");
    CREDO_VERUM (sonus_loci_meta(_stratum("folia_cadentia"), &lata)
        == 0.0f);
    CREDO_VERUM (sonus_loci_meta(_stratum("folia_arida"), &lata)
        == 0.0f);
    l              = lata;
    l.tempus_anni  = II;
    CREDO_VERUM (sonus_loci_meta(_stratum("folia_cadentia"), &l)
        > 0.15f);
    CREDO_VERUM (sonus_loci_meta(_stratum("folia_arida"), &l) > 0.1f);
    l.factores[SONUS_LOCI_VENTUS] = 0.2f;
    CREDO_VERUM (sonus_loci_meta(_stratum("folia_arida"), &l) == 0.0f);
    CREDO_VERUM (sonus_loci_meta(_stratum("folia_cadentia"), &l)
        > 0.15f);
    l              = acuta;
    l.tempus_anni  = II;
    CREDO_VERUM (sonus_loci_meta(_stratum("folia_cadentia"), &l)
        == 0.0f);

    CREDO_GRADUS ("ventus coniferarum: hieme in coniferis, in"
        " latifoliis nullus, aestate nullus");
    l              = acuta;
    l.tempus_anni  = III;
    CREDO_VERUM (sonus_loci_meta(_stratum("ventus_coniferarum"), &l)
        > 0.2f);
    CREDO_VERUM (sonus_loci_meta(_stratum("ventus_coniferarum"),
        &acuta) == 0.0f);
    l              = lata;
    l.tempus_anni  = III;
    CREDO_VERUM (sonus_loci_meta(_stratum("ventus_coniferarum"), &l)
        == 0.0f);
    CREDO_VERUM (sonus_loci_meta(_stratum("glacies_ramorum"), &l)
        > 0.05f);
    CREDO_VERUM (sonus_loci_meta(_stratum("glacies_ramorum"), &lata)
        == 0.0f);

    CREDO_GRADUS ("nox hiemis: hieme nocte ubique; die et aestate"
        " nulla");
    l              = _locus();
    l.tempus_anni  = III;
    l.hora         = 23.0f;
    CREDO_VERUM (_prope(sonus_loci_meta(_stratum("nox_hiemis"), &l),
        0.3f, 0.0001f));
    l.hora = 12.0f;
    CREDO_VERUM (sonus_loci_meta(_stratum("nox_hiemis"), &l) == 0.0f);
    l.hora         = 23.0f;
    l.tempus_anni  = I;
    CREDO_VERUM (sonus_loci_meta(_stratum("nox_hiemis"), &l) == 0.0f);

    CREDO_GRADUS ("grylli vesperi et locustae: nocte aestiva;"
        " locustae in latifoliis solis");
    l       = lata;
    l.hora  = 22.0f;
    CREDO_VERUM (sonus_loci_meta(_stratum("grylli_vesperi"), &l)
        > 0.15f);
    CREDO_VERUM (sonus_loci_meta(_stratum("locustae"), &l) > 0.15f);
    l       = acuta;
    l.hora  = 22.0f;
    CREDO_VERUM (sonus_loci_meta(_stratum("locustae"), &l) == 0.0f);
    l.hora = 12.0f;
    CREDO_VERUM (sonus_loci_meta(_stratum("grylli_vesperi"), &l)
        == 0.0f);

    CREDO_GRADUS ("turdus mane et vesperi fontem unum habent, voces"
        " sunt; meridie neuter");
    CREDO_VERUM (strcmp(_stratum("turdus_mane")->fons,
        _stratum("turdus_vesperi")->fons) == ZEPHYRUM);
    CREDO_VERUM (_stratum("turdus_mane")->genus == SONUS_LOCI_VOX);
    l       = lata;
    l.hora  = 6.0f;
    CREDO_VERUM (sonus_loci_meta(_stratum("turdus_mane"), &l) > 0.2f);
    CREDO_VERUM (sonus_loci_meta(_stratum("turdus_vesperi"), &l)
        == 0.0f);
    l.hora = 19.5f;
    CREDO_VERUM (sonus_loci_meta(_stratum("turdus_vesperi"), &l)
        > 0.2f);
    CREDO_VERUM (sonus_loci_meta(_stratum("turdus_mane"), &l) == 0.0f);
    l.hora = 12.0f;
    CREDO_VERUM (sonus_loci_meta(_stratum("turdus_mane"), &l) == 0.0f);

    CREDO_GRADUS ("bubo magnus: nocte hiemis in coniferis; aestate"
        " et in latifoliis nullus");
    l              = acuta;
    l.hora         = 23.0f;
    l.tempus_anni  = III;
    CREDO_VERUM (sonus_loci_meta(_stratum("bubo_magnus"), &l) > 0.2f);
    l.tempus_anni = I;
    CREDO_VERUM (sonus_loci_meta(_stratum("bubo_magnus"), &l) == 0.0f);
    l              = lata;
    l.hora         = 23.0f;
    l.tempus_anni  = III;
    CREDO_VERUM (sonus_loci_meta(_stratum("bubo_magnus"), &l) == 0.0f);
}

/* plagula probationis: solum lene (0.01 alternans), tum soni vis 0.5
 * inter secundas datas */
#define SECTIO_FREQUENTIA  M
#define SECTIO_SECUNDAE    XX

interior vacuum
_sonum_scribere (
    f32* x,
    f32  a,
    f32  b,
    f32  vis)
{
    i32 k;

    per (k = (i32)(a * (f32)SECTIO_FREQUENTIA);
        k < (i32)(b * (f32)SECTIO_FREQUENTIA); k++)
    {
        x[k] = (k % II) ? vis : -vis;
    }
}

interior vacuum
_sectio_secare (
    CredoContextus* c)
{
                   f32* x;
    SonusLociSegmentum  s[VIII];
                   i32  quadra = SECTIO_SECUNDAE * SECTIO_FREQUENTIA;
                   i32  n;

    x = (f32*)piscina_allocare(c->piscina, (memoriae_index)quadra
        * magnitudo(f32));
    CREDO_NECESSE (x != NIHIL);
    CREDO_GRADUS ("argumenta prava et plagula sine vocibus: nihil");
    _sonum_scribere(x, 0.0f, (f32)SECTIO_SECUNDAE, 0.01f);
    CREDO_AEQUALIS_I32 (sonus_loci_voces_secare(NIHIL, quadra,
        SECTIO_FREQUENTIA, s, VIII), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (sonus_loci_voces_secare(x, quadra,
        SECTIO_FREQUENTIA, NIHIL, VIII), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (sonus_loci_voces_secare(x, quadra,
        SECTIO_FREQUENTIA, s, ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (sonus_loci_voces_secare(x, quadra, V, s,
        VIII), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (sonus_loci_voces_secare(x, L,
        SECTIO_FREQUENTIA, s, VIII), ZEPHYRUM);
    /* solum constans: nihil eminet */
    CREDO_AEQUALIS_I32 (sonus_loci_voces_secare(x, quadra,
        SECTIO_FREQUENTIA, s, VIII), ZEPHYRUM);

    CREDO_GRADUS ("tres voces: una simplex, una cum hiatu brevi"
        " iuncta, una ad finem; sonus brevis neglegitur");
    _sonum_scribere(x, 2.0f, 4.0f, 0.5f);
    _sonum_scribere(x, 7.0f, 8.0f, 0.5f);
    _sonum_scribere(x, 8.5f, 10.0f, 0.5f);     /* hiatus 0.5 s */
    _sonum_scribere(x, 13.0f, 13.3f, 0.5f);    /* brevior minima */
    _sonum_scribere(x, 18.0f, 20.0f, 0.5f);    /* ad finem ipsum */
    n = sonus_loci_voces_secare(x, quadra, SECTIO_FREQUENTIA, s,
        VIII);
    CREDO_AEQUALIS_I32 (n, III);
    /* margo 0.3 s utrimque */
    CREDO_AEQUALIS_I32 (s[0].initium, MDCC);
    CREDO_AEQUALIS_I32 (s[0].longitudo, MMDC);
    CREDO_AEQUALIS_I32 (s[1].initium, 6700);
    CREDO_AEQUALIS_I32 (s[1].longitudo, 3600);
    /* margo ultra finem plagulae non exit */
    CREDO_AEQUALIS_I32 (s[2].initium, 17700);
    CREDO_AEQUALIS_I32 (s[2].initium + s[2].longitudo, quadra);

    CREDO_GRADUS ("hiatus longior quam limen voces separat");
    _sonum_scribere(x, 8.0f, 8.5f, 0.01f);
    _sonum_scribere(x, 8.5f, 9.2f, 0.01f);     /* hiatus 1.2 s */
    n = sonus_loci_voces_secare(x, quadra, SECTIO_FREQUENTIA, s,
        VIII);
    CREDO_AEQUALIS_I32 (n, IV);
    CREDO_AEQUALIS_I32 (s[1].initium + s[1].longitudo, 8300);
    CREDO_AEQUALIS_I32 (s[2].initium, 8900);

    CREDO_GRADUS ("maxima numerum cohibet; plagula non mutatur");
    n = sonus_loci_voces_secare(x, quadra, SECTIO_FREQUENTIA, s, II);
    CREDO_AEQUALIS_I32 (n, II);
    CREDO_AEQUALIS_I32 (s[1].initium, 6700);
    CREDO_VERUM (x[MMM] == -0.5f && x[ZEPHYRUM] == -0.01f);
}

#define AEQUARE_FREQUENTIA  48000
#define AEQUARE_QUADRA      48000

/* sinus frequentiae et amplitudinis datae */
interior vacuum
_sinum_scribere (
    f32* x,
    f32  frequentia,
    f32  amplitudo)
{
    i32 k;

    per (k = ZEPHYRUM; k < AEQUARE_QUADRA; k++)
    {
        x[k] = amplitudo * (f32)sin(6.283185307179586 * (f64)frequentia
            * (f64)k / (f64)AEQUARE_FREQUENTIA);
    }
}

interior f32
_vis_plana (
    constans f32* x)
{
    f64 summa = 0.0;
    i32 k;

    per (k = ZEPHYRUM; k < AEQUARE_QUADRA; k++)
    {
        summa += (f64)x[k] * (f64)x[k];
    }
    redde (f32)sqrt(summa / (f64)AEQUARE_QUADRA);
}

interior vacuum
_sectio_aequare (
    CredoContextus* c)
{
    memoriae_index mensura = (memoriae_index)AEQUARE_QUADRA
        * magnitudo(f32);
               f32* x;
               f32  media;
               f32  gravis;
               f32  acuta;
               f32  ante;
               f32  factor;
               f32  apex;
               i32  k;

    x = (f32*)piscina_allocare(c->piscina, mensura);
    CREDO_NECESSE (x != NIHIL);
    CREDO_GRADUS ("vis: silentium et argumenta prava 0; sonus medius"
        " plene, gravis et acutissimus parum");
    memset(x, ZEPHYRUM, mensura);
    CREDO_VERUM (sonus_loci_vis(x, AEQUARE_QUADRA, AEQUARE_FREQUENTIA)
        == 0.0f);
    _sinum_scribere(x, 1500.0f, 0.5f);
    CREDO_VERUM (sonus_loci_vis(NIHIL, AEQUARE_QUADRA,
        AEQUARE_FREQUENTIA) == 0.0f);
    CREDO_VERUM (sonus_loci_vis(x, ZEPHYRUM, AEQUARE_FREQUENTIA)
        == 0.0f);
    CREDO_VERUM (sonus_loci_vis(x, AEQUARE_QUADRA, ZEPHYRUM) == 0.0f);
    media = sonus_loci_vis(x, AEQUARE_QUADRA, AEQUARE_FREQUENTIA);
    CREDO_VERUM (media > 0.28f && media < 0.36f);
    _sinum_scribere(x, 50.0f, 0.5f);
    gravis = sonus_loci_vis(x, AEQUARE_QUADRA, AEQUARE_FREQUENTIA);
    CREDO_VERUM (gravis < media * 0.15f);
    _sinum_scribere(x, 18000.0f, 0.5f);
    acuta = sonus_loci_vis(x, AEQUARE_QUADRA, AEQUARE_FREQUENTIA);
    CREDO_VERUM (acuta < media * 0.5f);

    CREDO_GRADUS ("aequare: sonus medius lenis ad metam ducitur");
    _sinum_scribere(x, 1500.0f, 0.01f);
    ante    = sonus_loci_vis(x, AEQUARE_QUADRA, AEQUARE_FREQUENTIA);
    factor  = sonus_loci_aequare(x, AEQUARE_QUADRA, AEQUARE_FREQUENTIA,
        0.09f);
    CREDO_VERUM (_prope(factor, 0.09f / ante, 0.01f));
    CREDO_VERUM (_prope(sonus_loci_vis(x, AEQUARE_QUADRA,
        AEQUARE_FREQUENTIA), 0.09f, 0.001f));
    (vacuum)sonus_loci_aequare(x, AEQUARE_QUADRA, AEQUARE_FREQUENTIA,
        0.045f);
    CREDO_VERUM (_prope(sonus_loci_vis(x, AEQUARE_QUADRA,
        AEQUARE_FREQUENTIA), 0.045f, 0.001f));
    (vacuum)sonus_loci_aequare(x, AEQUARE_QUADRA, AEQUARE_FREQUENTIA,
        0.09f);

    CREDO_GRADUS ("meta non positiva et silentium: 0, plagula intacta");
    CREDO_VERUM (sonus_loci_aequare(x, AEQUARE_QUADRA,
        AEQUARE_FREQUENTIA, 0.0f) == 0.0f);
    CREDO_VERUM (_prope(sonus_loci_vis(x, AEQUARE_QUADRA,
        AEQUARE_FREQUENTIA), 0.09f, 0.001f));
    memset(x, ZEPHYRUM, mensura);
    CREDO_VERUM (sonus_loci_aequare(x, AEQUARE_QUADRA,
        AEQUARE_FREQUENTIA, 0.09f) == 0.0f);

    CREDO_GRADUS ("plagula fere tacens: lucrum cohibetur, tacens"
        " manet");
    _sinum_scribere(x, 1500.0f, 0.00001f);
    factor = sonus_loci_aequare(x, AEQUARE_QUADRA, AEQUARE_FREQUENTIA,
        0.09f);
    CREDO_VERUM (_prope(factor, SONUS_LOCI_AEQUARE_LUCRUM, 0.001f));
    CREDO_VERUM (sonus_loci_vis(x, AEQUARE_QUADRA, AEQUARE_FREQUENTIA)
        < 0.001f);

    CREDO_GRADUS ("murmur grave: vis plana cohibetur");
    _sinum_scribere(x, 50.0f, 0.05f);
    ante    = sonus_loci_vis(x, AEQUARE_QUADRA, AEQUARE_FREQUENTIA);
    factor  = sonus_loci_aequare(x, AEQUARE_QUADRA, AEQUARE_FREQUENTIA,
        0.09f);
    CREDO_VERUM (factor > 0.0f && factor < 0.09f / ante * 0.5f);
    CREDO_VERUM (_prope(_vis_plana(x), SONUS_LOCI_AEQUARE_VIS, 0.01f));

    CREDO_GRADUS ("crepitus rari: plagula non deprimitur, apices"
        " rotundantur, signum servatur");
    _sinum_scribere(x, 1500.0f, 0.002f);
    per (k = 2400; k < AEQUARE_QUADRA; k += 4800)
    {
        x[k] = (k / 4800) % II ? -1.0f : 1.0f;
    }
    factor = sonus_loci_aequare(x, AEQUARE_QUADRA, AEQUARE_FREQUENTIA,
        0.09f);
    /* apex solus factorem 0.9 daret */
    CREDO_VERUM (_prope(factor, SONUS_LOCI_AEQUARE_SUPRA
        * SONUS_LOCI_AEQUARE_APEX, 0.001f));
    apex = 0.0f;
    per (k = ZEPHYRUM; k < AEQUARE_QUADRA; k++)
    {
        f32 a = x[k] < 0.0f ? -x[k] : x[k];

        si (a > apex)
        {
            apex = a;
        }
    }
    CREDO_VERUM (apex <= SONUS_LOCI_AEQUARE_APEX && apex > 0.85f);
    CREDO_VERUM (x[2400] > 0.85f && x[7200] < -0.85f);
    /* pars lenis recta manet */
    CREDO_VERUM (_prope(x[VIII], 0.002f * factor * (f32)sin(
        6.283185307179586 * 1500.0 * 8.0 / 48000.0), 0.0001f));
}

interior vacuum
_sectio_fontes (
    CredoContextus* c)
{
    f32 lucrum   = -1.0f;
    f32 positio  = -1.0f;
    f32 alterum  = 0.0f;
    f32 prius;
    f32 d;

    (vacuum)c;
    CREDO_GRADUS ("intra 'prope' plenum; ultra cadit; a 'procul'"
        " nullum");
    sonus_loci_fontem_locare(0.0f, 4.0f, 0.0f, 1.0f, 8.0f, 60.0f,
        &lucrum, &positio);
    CREDO_VERUM (lucrum == 1.0f && _prope(positio, 0.0f, 0.0001f));
    sonus_loci_fontem_locare(0.0f, 16.0f, 0.0f, 1.0f, 8.0f, 60.0f,
        &lucrum, NIHIL);
    CREDO_VERUM (_prope(lucrum, 0.5f, 0.0001f));
    prius = 1.0f;
    per (d = 8.0f; d < 60.0f; d += 2.0f)
    {
        sonus_loci_fontem_locare(d, 0.0f, 0.0f, 1.0f, 8.0f, 60.0f,
            &lucrum, NIHIL);
        CREDO_VERUM (lucrum <= prius && lucrum > 0.0f);
        prius = lucrum;
    }
    CREDO_VERUM (prius < 0.02f);
    sonus_loci_fontem_locare(60.0f, 0.0f, 0.0f, 1.0f, 8.0f, 60.0f,
        &lucrum, NIHIL);
    CREDO_VERUM (lucrum == 0.0f);
    sonus_loci_fontem_locare(0.0f, -500.0f, 0.0f, 1.0f, 8.0f, 60.0f,
        &lucrum, NIHIL);
    CREDO_VERUM (lucrum == 0.0f);

    CREDO_GRADUS ("positio: dextrum est (-ante_z, ante_x); ante et"
        " post in medio; longitudo 'ante' nihil mutat");
    sonus_loci_fontem_locare(-20.0f, 0.0f, 0.0f, 1.0f, 8.0f, 60.0f,
        NIHIL, &positio);
    CREDO_VERUM (_prope(positio, SONUS_LOCI_FONTIS_LATITUDO, 0.0001f));
    sonus_loci_fontem_locare(20.0f, 0.0f, 0.0f, 1.0f, 8.0f, 60.0f,
        NIHIL, &positio);
    CREDO_VERUM (_prope(positio, -SONUS_LOCI_FONTIS_LATITUDO,
        0.0001f));
    sonus_loci_fontem_locare(0.0f, -20.0f, 0.0f, 1.0f, 8.0f, 60.0f,
        NIHIL, &positio);
    CREDO_VERUM (_prope(positio, 0.0f, 0.0001f));
    /* auditor ad +x spectans: dextrum est +z */
    sonus_loci_fontem_locare(0.0f, 20.0f, 1.0f, 0.0f, 8.0f, 60.0f,
        NIHIL, &positio);
    CREDO_VERUM (positio > 0.7f);
    sonus_loci_fontem_locare(-20.0f, 20.0f, 0.0f, 1.0f, 8.0f, 60.0f,
        NIHIL, &positio);
    sonus_loci_fontem_locare(-20.0f, 20.0f, 0.0f, 7.5f, 8.0f, 60.0f,
        NIHIL, &alterum);
    CREDO_VERUM (positio > 0.3f && positio < 0.7f);
    CREDO_VERUM (_prope(positio, alterum, 0.0001f));

    CREDO_GRADUS ("fons proximus ad medium trahitur; sine directione"
        " medius");
    sonus_loci_fontem_locare(-0.8f, 0.0f, 0.0f, 1.0f, 8.0f, 60.0f,
        &lucrum, &positio);
    CREDO_VERUM (lucrum == 1.0f && positio > 0.0f && positio < 0.1f);
    sonus_loci_fontem_locare(-20.0f, 0.0f, 0.0f, 0.0f, 8.0f, 60.0f,
        &lucrum, &positio);
    CREDO_VERUM (lucrum > 0.0f && positio == 0.0f);

    CREDO_GRADUS ("argumenta prava: utrumque 0");
    lucrum   = 1.0f;
    positio  = 1.0f;
    sonus_loci_fontem_locare(-2.0f, 0.0f, 0.0f, 1.0f, 0.0f, 60.0f,
        &lucrum, &positio);
    CREDO_VERUM (lucrum == 0.0f && positio == 0.0f);
    lucrum   = 1.0f;
    positio  = 1.0f;
    sonus_loci_fontem_locare(-2.0f, 0.0f, 0.0f, 1.0f, 8.0f, 8.0f,
        &lucrum, &positio);
    CREDO_VERUM (lucrum == 0.0f && positio == 0.0f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "tabula", _sectio_tabula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "clivi", _sectio_clivi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "horae", _sectio_horae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ordinaria", _sectio_ordinaria, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lenitio", _sectio_lenire, NIHIL, NIHIL, NIHIL, NIHIL },
    { "voces", _sectio_voces, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aula", _sectio_aula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plagulae", _sectio_plagulae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "secare", _sectio_secare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aequare", _sectio_aequare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fontes", _sectio_fontes, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("sonus_loci", SECTIONES);
}
