/* probatio_harena_bellum.c - solum belli: campus patens, automaton ad
 * scalam pervenit, casus et socius */

#include "latina.h"
#include "credo.h"
#include "harena_bellum.h"
#include "harena_saltus.h"
#include "harena_vorago.h"
#include "piscina.h"
#include "pugna.h"
#include <stdio.h>
#include <string.h>

#define SEMINA         VI
#define GRADUS_MAXIMI  24000u

nomen structura {
     HarenaBellum bellum;
            Pugna pugna;
       PugnaMores mores;
    PugnaVoluntas v[PUGNA_ATHLETAE];
} Res;

interior Res*
_parare (
    CredoContextus* c,
               i64  semen,
               i32  athletarum)
{
    Res* r = (Res*)piscina_allocare_ordinatum(c->piscina, magnitudo(*r),
        VIII);

    memset(r, ZEPHYRUM, magnitudo(*r));
    r->mores = pugna_mores_ordinarii();
    pugna_incipere(&r->pugna, &r->mores, 16.0f, 12.0f, athletarum, XI);
    r->pugna.athletae[ZEPHYRUM].vita = II;
    harena_bellum_incipere(&r->bellum, &r->pugna, &r->mores, semen,
        VII);
    redde r;
}

interior vacuum
_gradus (
    Res* r)
{
    harena_bellum_gradi(&r->bellum, &r->pugna, &r->mores, r->v);
}

/* viae a rupibus et turribus in solo stantibus liberae sunt */
interior vacuum
_sectio_campus (
    CredoContextus* c)
{
    HarenaBellumCampus a;
    HarenaBellumCampus b;
                   i32 s;
                   i32 k;
                   i32 j;

    (vacuum)c;
    per (s = ZEPHYRUM; s < C; s++)
    {
        harena_bellum_campum_generare((i64)s, VII, &a);
        harena_bellum_campum_generare((i64)s, VII, &b);
        CREDO_VERUM(memcmp(&a, &b, magnitudo(a)) == ZEPHYRUM);
        per (k = ZEPHYRUM; k < HARENA_BELLI_TRAMITES; k++)
        {
            f32 iter;

            per (iter = 0.0f; iter < trames_longitudo(&a.tramites[k]);
                iter += 0.5f)
            {
                f32 x;
                f32 z;

                trames_locus(&a.tramites[k], iter, 0.0f, &x, &z);
                CREDO_VERUM(z < HARENA_BELLI_LATUM - 1.0f
                    && z > 1.0f - HARENA_BELLI_LATUM);
                per (j = ZEPHYRUM; j < HARENA_BELLI_RUPES; j++)
                {
                    f32 d_x = x - a.rupes[j].x;
                    f32 d_z = z - a.rupes[j].z;

                    CREDO_FALSUM(d_x < 3.6f && d_x > -3.6f
                        && d_z < 1.7f && d_z > -1.7f);
                }
            }
        }
    }
}

/* automaton solum perficit, vitam habet; idem cursus idem status */
interior i32
_perficere (
    CredoContextus* c,
               i64  semen,
               i32  athletarum,
               i32* casuum)
{
    Res* r = _parare(c, semen, athletarum);
    i32 n;
    i32 k;

    *casuum = ZEPHYRUM;
    per (n = ZEPHYRUM; n < GRADUS_MAXIMI
        && !harena_bellum_peractum(&r->bellum); n++)
    {
        per (k = ZEPHYRUM; k < athletarum; k++)
        {
            r->v[k] = harena_bellum_automaton(&r->bellum, &r->pugna, k);
        }
        _gradus(r);
        si (r->pugna.exitus == PUGNA_PERDITA)
        {
            harena_bellum_resurgere(&r->bellum, &r->pugna, &r->mores);
            (*casuum)++;
        }
        CREDO_VERUM(pugna_vivae(&r->pugna) < PUGNA_CREATURAE);
    }
    printf("  semen %u: gradus %u, casus %u, signi %u, emissae %u, "
        "transierunt %u, phasis %u, x %.1f\n", (i32)semen, n, *casuum,
        r->bellum.signum.casuum, r->bellum.caterva.emissae,
        r->bellum.caterva.transierunt, (i32)r->bellum.signum.phasis,
        (f64)r->pugna.athletae[ZEPHYRUM].x);
    CREDO_VERUM(harena_bellum_peractum(&r->bellum));
    redde harena_bellum_signatura(&r->bellum);
}

interior vacuum
_sectio_iter (
    CredoContextus* c)
{
    i32 casuum;
    i32 s;

    per (s = I; s <= SEMINA; s++)
    {
        i32 a = _perficere(c, (i64)s, I + s % II, &casuum);

        si (s == I)
        {
            CREDO_AEQUALIS_I32(a, _perficere(c, (i64)s, I + s % II,
                &casuum));
        }
    }
}

/* repagulum lusorem sistit donec signum defensum est */
interior vacuum
_sectio_repagulum (
    CredoContextus* c)
{
    Res* r = _parare(c, III, I);
    i32 n;

    r->pugna.athletae[ZEPHYRUM].x  = 7.0f;
    r->pugna.athletae[ZEPHYRUM].z  = 12.0f;
    r->v[ZEPHYRUM].x               = 1.0f;
    per (n = ZEPHYRUM; n < CC; n++)
    {
        r->pugna.athletae[ZEPHYRUM].vita = V;
        _gradus(r);
        CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].x
            < HARENA_BELLI_REPAGULUM);
    }
    r->bellum.signum.phasis = PROPOSITUM_PERACTUM;
    per (n = ZEPHYRUM; n < CCC; n++)
    {
        r->pugna.athletae[ZEPHYRUM].vita = V;
        _gradus(r);
    }
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].x
        > HARENA_BELLI_REPAGULUM + 2.0f);
}

/* turris dormiens lusore adeunte expergiscitur */
interior vacuum
_sectio_turris (
    CredoContextus* c)
{
    Res* r = _parare(c, III, I);
    i32 k  = r->bellum.turres.numerus - I;

    CREDO_FALSUM(r->bellum.turres.singulae[k].vigil);
    _gradus(r);
    CREDO_FALSUM(r->bellum.turres.singulae[k].vigil);
    r->pugna.athletae[ZEPHYRUM].x = r->bellum.turres.singulae[k].x
        - 1.5f;
    r->pugna.athletae[ZEPHYRUM].z = r->bellum.turres.singulae[k].z;
    _gradus(r);
    CREDO_VERUM(r->bellum.turres.singulae[k].vigil);
    CREDO_VERUM(r->bellum.excitata);
}

interior vacuum
_sectio_duo (
    CredoContextus* c)
{
    Res* r = _parare(c, III, I);
    i32 n;

    CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita, II);
    harena_bellum_socium_ponere(&r->bellum, &r->pugna, &r->mores,
        VERUM);
    CREDO_AEQUALIS_I32(r->pugna.athletarum, II);
    r->pugna.athletae[I].actus = PUGNA_IACET;
    r->pugna.athletae[I].vita  = ZEPHYRUM;
    _gradus(r);
    CREDO_VERUM(r->pugna.exitus != PUGNA_PERDITA);
    per (n = ZEPHYRUM; n < CC; n++)
    {
        r->pugna.athletae[ZEPHYRUM].vita = V;
        _gradus(r);
    }
    CREDO_VERUM(r->pugna.athletae[I].actus != PUGNA_IACET);
    r->pugna.athletae[ZEPHYRUM].actus  = PUGNA_IACET;
    r->pugna.athletae[I].actus         = PUGNA_IACET;
    r->pugna.athletae[ZEPHYRUM].vita   = ZEPHYRUM;
    r->pugna.athletae[I].vita          = ZEPHYRUM;
    _gradus(r);
    CREDO_VERUM(r->pugna.exitus == PUGNA_PERDITA);
    harena_bellum_resurgere(&r->bellum, &r->pugna, &r->mores);
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].actus != PUGNA_IACET);
    harena_bellum_socium_ponere(&r->bellum, &r->pugna, &r->mores,
        FALSUM);
    CREDO_AEQUALIS_I32(r->pugna.athletarum, I);
}

interior vacuum
_sectio_frequentia (
    CredoContextus* c)
{
    s32 p;

    (vacuum)c;
    CREDO_VERUM(harena_bellum_solum_est(VI, VII));
    CREDO_VERUM(harena_bellum_solum_est(VI, XIII));
    CREDO_FALSUM(harena_bellum_solum_est(VI, I));
    per (p = I; p <= LX; p++)
    {
        CREDO_FALSUM(harena_bellum_solum_est(ZEPHYRUM, p));
        CREDO_FALSUM(harena_bellum_solum_est(VI, p)
            && (harena_saltus_solum_est(III, p)
            || harena_vorago_solum_est(VI, p) || p % III == ZEPHYRUM));
    }
}

/* bellum altum cum commilitone (aut duobus): decem duces cadunt,
 * repagulum cadit, scala; idem semen idem status */
interior i32
_altum_perficere (
    CredoContextus* c,
               i64  semen,
               i32  athletarum)
{
          Res* r        = _parare(c, semen, athletarum);
    GigasMores lapidei  = gigas_mores_ordinarii();
    GigasMores truces   = trux_mores_ordinarii();
           i32 casuum   = ZEPHYRUM;
           i32 simul    = ZEPHYRUM;
           i32 patuit   = ZEPHYRUM;
           i32 victus   = ZEPHYRUM;      /* gradus ducis ultimi victi */
           i32 summa    = ZEPHYRUM;      /* gradus sine duce viso */
           i32 numerus  = ZEPHYRUM;
           i32 maxima   = ZEPHYRUM;
           i32 missi    = ZEPHYRUM;
           i32 n;
           i32 k;

    harena_bellum_altum_facere(&r->bellum, &lapidei, &truces);
    CREDO_VERUM(r->bellum.catervae.summa > 60u);

    harena_bellum_commilitonem_vocare(&r->bellum, &r->pugna, &r->mores,
        VII, III);
    CREDO_AEQUALIS_I32(r->pugna.athletarum, II);
    CREDO_VERUM(r->bellum.commilito.adest == (athletarum < II));
    CREDO_VERUM(r->bellum.commilito.persona != III);
    per (n = ZEPHYRUM; n < GRADUS_MAXIMI
        && harena_bellum_scaena_agitur(&r->bellum); n++)
    {
        harena_bellum_scaenam_gradi(&r->bellum, &r->pugna, &r->mores,
            harena_bellum_automaton(&r->bellum, &r->pugna, ZEPHYRUM)
            .ictus, FALSUM);
    }
    CREDO_VERUM(n < GRADUS_MAXIMI);
    per (n = ZEPHYRUM; n < II * GRADUS_MAXIMI
        && !harena_bellum_peractum(&r->bellum); n++)
    {
        IactusVoluntas iactus;
                   i32 praesentes = ZEPHYRUM;
                   i32 lapideorum = ZEPHYRUM;

        /* sine iactibus artibusque pauciores ferunt; turba plena in
         * probatio_harena_descensus et in ludo ipso */
        r->bellum.catervae.summa  = 40u;
        r->bellum.catervae.mora   = 1.0f;
        r->v[ZEPHYRUM] = harena_bellum_automaton(&r->bellum, &r->pugna,
            ZEPHYRUM);
        r->v[I] = harena_bellum_automaton(&r->bellum, &r->pugna, I);
        si (r->bellum.commilito.adest)
        {
            harena_bellum_commilito_velle(&r->bellum, &r->pugna,
                &r->v[I], &iactus);
        }
        /* vires quas iactus darent hic absunt */
        per (k = ZEPHYRUM; k < HARENA_BELLI_DUCES; k++)
        {
            Gigas* g = &r->bellum.duces[k];

            praesentes  += g->adest ? I : ZEPHYRUM;
            lapideorum  += g->adest && g->genus == GIGAS_LAPIDEUS ? I
                : ZEPHYRUM;
            si (g->adest && !g->ducitur && g->actus == GIGAS_AMBULAT
                && n % VIII == ZEPHYRUM)
            {
                g->vita -= I;
            }
        }
        simul = praesentes > simul ? praesentes : simul;
        CREDO_VERUM(lapideorum <= I);
        _gradus(r);
        victus = r->bellum.victus ? n : victus;
        per (k = ZEPHYRUM; k < HARENA_BELLI_DUCES; k++)
        {
            constans Gigas* g = &r->bellum.duces[k];
                       b32  celatur;

            si (!g->adest || g->actus == GIGAS_MORITUR)
            {
                perge;
            }
            celatur = harena_bellum_extra_visum(&r->bellum, &r->pugna,
                r->pugna.creaturae[g->index].x,
                r->pugna.creaturae[g->index].z, r->bellum
                .ducum_mores[g->genus].altitudo);
            si (r->bellum.missi > missi
                && g->tempus < GIGAS_DORMIT_TEMPUS + 0.05f
                && g->actus == GIGAS_DORMIT)
            {
                /* dux novus numquam in schirmo nascitur */
                CREDO_VERUM(celatur);
            }
            si (!celatur && victus)
            {
                numerus++;
                summa   += n - victus;
                maxima  = n - victus > maxima ? n - victus : maxima;
                victus  = ZEPHYRUM;
            }
        }
        missi = r->bellum.missi;
        CREDO_VERUM(!r->bellum.patet || r->bellum.victi
            == HARENA_BELLI_VINCENDI);
        patuit = r->bellum.patet && !patuit ? n : patuit;
        si (r->pugna.exitus == PUGNA_PERDITA)
        {
            CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].actus
                == PUGNA_IACET);
            CREDO_VERUM(r->pugna.athletae[I].actus == PUGNA_IACET);
            harena_bellum_resurgere(&r->bellum, &r->pugna, &r->mores);
            casuum++;
        }
        CREDO_VERUM(pugna_vivae(&r->pugna) < PUGNA_CREATURAE);
    }
    printf("\n  altum semen %u lusores %u: gradus %u, patuit %u, casus"
        " %u, victi %u, missi %u\n", (i32)semen, athletarum, n, patuit,
        casuum, r->bellum.victi, r->bellum.missi);
    printf("  a duce victo ad proximum visum: gradus medii %u, summi %u"
        " (%u)\n", numerus ? summa / numerus : ZEPHYRUM, maxima,
        numerus);
    CREDO_VERUM(harena_bellum_peractum(&r->bellum));
    CREDO_AEQUALIS_I32(r->bellum.missi, HARENA_BELLI_VINCENDI);
    CREDO_AEQUALIS_I32(simul, HARENA_BELLI_DUCES);
    redde harena_bellum_signatura(&r->bellum);
}

interior vacuum
_sectio_altum (
    CredoContextus* c)
{
    i32 a = _altum_perficere(c, I, I);

    CREDO_AEQUALIS_I32(a, _altum_perficere(c, I, I));
    (vacuum)_altum_perficere(c, II, I);
    (vacuum)_altum_perficere(c, III, II);

}

/* quae in schirmo sunt non celantur; quae longe, celantur */
interior vacuum
_sectio_visus (
    CredoContextus* c)
{
    Res* r = _parare(c, III, I);
    f32  x;
    f32  z;

    r->pugna.athletae[ZEPHYRUM].x  = 0.0f;
    r->pugna.athletae[ZEPHYRUM].z  = 0.0f;
    per (x = -6.0f; x <= 6.0f; x += 1.0f)
    {
        per (z = -6.0f; z <= 6.0f; z += 1.0f)
        {
            CREDO_FALSUM(harena_bellum_extra_visum(&r->bellum,
                &r->pugna, x, z, 3.6f));
        }
    }
    CREDO_VERUM(harena_bellum_extra_visum(&r->bellum, &r->pugna, 26.0f,
        0.0f, 3.6f));
    CREDO_VERUM(harena_bellum_extra_visum(&r->bellum, &r->pugna,
        -26.0f, 0.0f, 3.6f));
    /* duo: medium spectatur, et oculus recedit */
    r->pugna.athletarum = II;
    r->pugna.athletae[I] = r->pugna.athletae[ZEPHYRUM];
    r->pugna.athletae[I].x = 20.0f;
    CREDO_FALSUM(harena_bellum_extra_visum(&r->bellum, &r->pugna,
        24.0f, 0.0f, 3.6f));
}

/* commilito e longinquo accurrit, iuxta stans loquitur; campus interim
 * integer manet; bulla quae finivit nihil ferit */
interior vacuum
_sectio_scaena (
    CredoContextus* c)
{
          Res* r       = _parare(c, III, I);
    GigasMores lapidei = gigas_mores_ordinarii();
           f32 x;
           f32 d;
           i32 vivae;
           i32 n;

    harena_bellum_altum_facere(&r->bellum, &lapidei, NIHIL);
    harena_bellum_commilitonem_vocare(&r->bellum, &r->pugna, &r->mores,
        VII, ZEPHYRUM);
    CREDO_VERUM(harena_bellum_scaena_agitur(&r->bellum));
    x      = r->pugna.athletae[ZEPHYRUM].x;
    vivae  = pugna_vivae(&r->pugna);
    CREDO_VERUM(r->pugna.athletae[I].z
        - r->pugna.athletae[ZEPHYRUM].z > 5.0f);
    per (n = ZEPHYRUM; n < CC && r->bellum.scaena.phasis
        == SCAENA_SERMONIS_INTRAT; n++)
    {
        harena_bellum_scaenam_gradi(&r->bellum, &r->pugna, &r->mores,
            FALSUM, FALSUM);
    }
    CREDO_VERUM(n < CL);
    d = r->pugna.athletae[I].z - r->pugna.athletae[ZEPHYRUM].z;
    CREDO_VERUM(d > 0.5f && d < 2.5f);
    harena_bellum_scaenam_gradi(&r->bellum, &r->pugna, &r->mores,
        FALSUM, VERUM);
    per (n = ZEPHYRUM; n < CC
        && harena_bellum_scaena_agitur(&r->bellum); n++)
    {
        harena_bellum_scaenam_gradi(&r->bellum, &r->pugna, &r->mores,
            VERUM, VERUM);
    }
    CREDO_FALSUM(harena_bellum_scaena_agitur(&r->bellum));
    CREDO_AEQUALIS_I32(pugna_vivae(&r->pugna), vivae);
    CREDO_AEQUALIS_I32(r->bellum.missi, ZEPHYRUM);
    d = r->pugna.athletae[ZEPHYRUM].x - x;
    CREDO_VERUM(d > -0.1f && d < 0.1f);
    r->v[ZEPHYRUM].ictus = VERUM;
    _gradus(r);
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].actus != PUGNA_FERIT);
}

/* lusor secundus locum commilitonis capit et reddit */
interior vacuum
_sectio_commilito (
    CredoContextus* c)
{
          Res* r       = _parare(c, III, I);
    GigasMores lapidei = gigas_mores_ordinarii();

    harena_bellum_altum_facere(&r->bellum, &lapidei, NIHIL);
    harena_bellum_commilitonem_vocare(&r->bellum, &r->pugna, &r->mores,
        VII, ZEPHYRUM);
    CREDO_VERUM(r->bellum.commilito.adest);
    CREDO_AEQUALIS_I32(r->pugna.athletarum, II);
    harena_bellum_socium_ponere(&r->bellum, &r->pugna, &r->mores,
        VERUM);
    CREDO_FALSUM(r->bellum.commilito.adest);
    CREDO_AEQUALIS_I32(r->pugna.athletarum, II);
    harena_bellum_socium_ponere(&r->bellum, &r->pugna, &r->mores,
        FALSUM);
    CREDO_VERUM(r->bellum.commilito.adest);
    CREDO_AEQUALIS_I32(r->pugna.athletarum, II);
    /* scaena semel tantum */
    CREDO_FALSUM(harena_bellum_scaena_agitur(&r->bellum));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "campus", _sectio_campus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iter", _sectio_iter, NIHIL, NIHIL, NIHIL, NIHIL },
    { "repagulum", _sectio_repagulum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "turris", _sectio_turris, NIHIL, NIHIL, NIHIL, NIHIL },
    { "duo", _sectio_duo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "frequentia", _sectio_frequentia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "altum", _sectio_altum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "visus", _sectio_visus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "scaena", _sectio_scaena, NIHIL, NIHIL, NIHIL, NIHIL },
    { "commilito", _sectio_commilito, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_bellum", SECTIONES);
}
