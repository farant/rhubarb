/* probatio_oppidum.c - oppidum in clivo (oppidum.h): idem semen idem
 * oppidum, nulla vitia per plura semina, statuae integrae
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "oppidum.h"
#include "oppidum_clivus.h"
#include "oppidum_iudicium.h"
#include "oppidum_locus.h"
#include "oppidum_statua.h"
#include "statua_concursus.h"
#include <string.h>

#define SEMINA  XII
#define CONCURSUUM_MAXIMUM  32768

interior Oppidum*
_struere (
          Piscina* piscina,
    OppidumClivus* clivus,
              i32  semen)
{
    OppidumPraecepta q = oppidum_praecepta_ordinaria();

    q.semen        = semen;
    clivus->semen  = semen;
    redde oppidum_struere(piscina, &q, oppidum_clivi_altitudo, clivus);
}

interior vacuum
_sectio_argumenta (
    CredoContextus* c)
{
    Piscina* piscina      = piscina_generare_dynamicum("oppidum",
        M * M);
    OppidumPraecepta q    = oppidum_praecepta_ordinaria();
       OppidumClivus clivus;

    (vacuum)c;
    clivus.semen = I;
    CREDO_NIHIL (oppidum_struere(NIHIL, &q, oppidum_clivi_altitudo,
        &clivus));
    CREDO_NIHIL (oppidum_struere(piscina, NIHIL, oppidum_clivi_altitudo,
        &clivus));
    CREDO_NIHIL (oppidum_struere(piscina, &q, NIHIL, &clivus));
    q.viae = V;
    CREDO_NIHIL (oppidum_struere(piscina, &q, oppidum_clivi_altitudo,
        &clivus));
    piscina_destruere(piscina);
}

/* clivus cui ultra RUPIS_LATUS solum utrimque cadit */
#define RUPIS_LATUS  (100 * LXIV)

interior s32
_rupes_altitudo (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    s32 y      = oppidum_clivi_altitudo(datum, x, z);
    s32 ultra  = (x < ZEPHYRUM ? -x : x) - RUPIS_LATUS;

    redde ultra <= ZEPHYRUM ? y
        : y - (ultra * III > XL * LXIV ? XL * LXIV : ultra * III);
}

/* sacellum super rupem non pendet: semita ante eam desinit */
interior vacuum
_sectio_sacellum (
    CredoContextus* c)
{
             Piscina* piscina = piscina_generare_dynamicum("oppidum",
                 M * M);
    OppidumPraecepta q        = oppidum_praecepta_ordinaria();
       OppidumClivus clivus;
                 i32 semen;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
        PiscinaNotatio  ante     = piscina_notare(piscina);
               Oppidum* o;
                   s32  k;
                   s32  i;
                   s32  inventa  = ZEPHYRUM;

        q.semen = semen;
        clivus.semen = semen;
        o = oppidum_struere(piscina, &q, _rupes_altitudo, &clivus);
        CREDO_NECESSE (o != NIHIL);
        per (k = ZEPHYRUM; k < o->aedificiorum; k++)
        {
            constans OppidumAedificium* a = &o->aedificia[k];

            si (a->genus != OPPIDUM_SACELLUM)
            {
                perge;
            }
            inventa++;
            per (i = ZEPHYRUM; i < IV; i++)
            {
                CREDO_VERUM (_rupes_altitudo(&clivus, a->x[i], a->z[i])
                    >= a->limen_inferum - V * LXIV);
            }
        }
        CREDO_AEQUALIS_S32 (inventa, I);
        piscina_reficere(piscina, ante);
    }
    piscina_destruere(piscina);
}

/* via carraria ubi iussum est desinit; pars prior non mutatur */
interior vacuum
_sectio_via_ultima (
    CredoContextus* c)
{
    hic_manens constans s32 FINES[III] = { 70, 90, 120 };
             Piscina* piscina = piscina_generare_dynamicum("oppidum",
                 M * M);
    OppidumPraecepta q        = oppidum_praecepta_ordinaria();
       OppidumClivus clivus;
                 s32 n;

    (vacuum)c;
    clivus.semen = I;
    per (n = ZEPHYRUM; n < III; n++)
    {
         Oppidum* o;
             s32  k;
             s32  inventae = ZEPHYRUM;

        q.via_ultima = FINES[n];
        o = oppidum_struere(piscina, &q, oppidum_clivi_altitudo,
            &clivus);
        CREDO_NECESSE (o != NIHIL);
        per (k = ZEPHYRUM; k < o->taeniarum; k++)
        {
            constans OppidumTaenia* t = &o->taeniae[k];
                               s32  x;

            si (t->genus != OPPIDUM_VIA_PORTAE)
            {
                perge;
            }
            inventae++;
            CREDO_VERUM (t->puncta >= III);
            x = (t->a_x[t->puncta - I] + t->b_x[t->puncta - I]) / II;
            x = x < ZEPHYRUM ? -x : x;
            CREDO_VERUM (x <= FINES[n] * LXIV + II);
            CREDO_VERUM (x > (FINES[n] - III) * LXIV);
        }
        CREDO_AEQUALIS_S32 (inventae, I);
    }
    q.via_ultima = 40;
    CREDO_NIHIL (oppidum_struere(piscina, &q, oppidum_clivi_altitudo,
        &clivus));
    piscina_destruere(piscina);
}

interior vacuum
_sectio_idem_semen (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("oppidum",
        M * M);
     OppidumClivus  clivus;
           Oppidum* a = _struere(piscina, &clivus, III);
           Oppidum* b = _struere(piscina, &clivus, III);
           Oppidum* d = _struere(piscina, &clivus, IV);
    memoriae_index  n = (memoriae_index)(OPPIDUM_SOLI_LATITUDO
        * OPPIDUM_SOLI_LONGITUDO) * magnitudo(s32);

    (vacuum)c;
    CREDO_NON_NIHIL (a);
    CREDO_NON_NIHIL (b);
    CREDO_NON_NIHIL (d);
    CREDO_AEQUALIS_S32 (a->aedificiorum, b->aedificiorum);
    CREDO_VERUM (memcmp(a->aedificia, b->aedificia,
        magnitudo(a->aedificia)) == ZEPHYRUM);
    CREDO_VERUM (memcmp(a->altitudines, b->altitudines, n)
        == ZEPHYRUM);
    CREDO_VERUM (memcmp(a->aedificia, d->aedificia,
        magnitudo(a->aedificia)) != ZEPHYRUM);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_semina (
    CredoContextus* c)
{
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
        Piscina* piscina = piscina_generare_dynamicum("oppidum", M * M);
        OppidumClivus clivus;
        OppidumIudicium iudicium;
        Oppidum* o = _struere(piscina, &clivus, semen);
        s32 k;

        CREDO_NON_NIHIL (o);
        CREDO_VERUM (oppidum_iudicare(piscina, o, &iudicium));
        CREDO_VERUM (iudicium.domus >= XXX);
        CREDO_VERUM (iudicium.domus <= XLV);
        CREDO_AEQUALIS_S32 (oppidum_iudicii_vitia(&iudicium), ZEPHYRUM);

        /* turris una, manifeste altissima */
        per (k = I; k < o->aedificiorum; k++)
        {
            CREDO_AEQUALIS_I32 (o->aedificia[ZEPHYRUM].genus,
                OPPIDUM_TURRIS);
            CREDO_VERUM (o->aedificia[k].cornix
                + o->aedificia[k].fastigium + X * OPPIDUM_UNITAS
                    < o->aedificia[ZEPHYRUM].cornix);
        }
        piscina_destruere(piscina);
    }
}

/* iudex ipse probatur: oppidum de industria corrumpitur */
interior vacuum
_sectio_iudex (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("oppidum", M * M);
    OppidumClivus clivus;
    OppidumIudicium i;
    Oppidum* o;
    s32 domus = ZEPHYRUM;
    s32 k;

    (vacuum)c;
    o = _struere(piscina, &clivus, I);
    CREDO_NON_NIHIL (o);
    dum (o->aedificia[domus].genus != OPPIDUM_DOMUS)
    {
        domus++;
    }

    /* portae ambae clausae: nemo intrat */
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        si (o->aedificia[k].genus == OPPIDUM_PORTA)
        {
            o->aedificia[k].hiatus = ZEPHYRUM;
        }
    }
    CREDO_VERUM (oppidum_iudicare(piscina, o, &i));
    CREDO_AEQUALIS_S32 (i.portae_clausae, II);
    CREDO_VERUM (i.viae_clausae > C);
    CREDO_VERUM (i.inattingibiles > XX);

    /* domus sublata pendet */
    o = _struere(piscina, &clivus, I);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        o->aedificia[domus].pes[k] += X * OPPIDUM_UNITAS;
    }
    CREDO_VERUM (oppidum_iudicare(piscina, o, &i));
    CREDO_AEQUALIS_S32 (i.pendentes, I);

    /* domus in vicinam mota */
    o = _struere(piscina, &clivus, I);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        o->aedificia[domus].x[k] = o->aedificia[domus + I].x[k];
        o->aedificia[domus].z[k] = o->aedificia[domus + I].z[k];
    }
    CREDO_VERUM (oppidum_iudicare(piscina, o, &i));
    CREDO_VERUM (i.secantes > ZEPHYRUM);

    /* terra super omnia */
    o = _struere(piscina, &clivus, I);
    per (k = ZEPHYRUM; k < OPPIDUM_SOLI_LATITUDO
         * OPPIDUM_SOLI_LONGITUDO; k++)
    {
        o->altitudines[k] += XL * OPPIDUM_UNITAS;
    }
    CREDO_VERUM (oppidum_iudicare(piscina, o, &i));
    CREDO_VERUM (i.sepultae > XX);
    CREDO_VERUM (i.viae_obrutae > C);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_statuae (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("oppidum",
        M * M);
      OppidumPars  partes[OPPIDUM_PARTES_MAXIMAE];
    OppidumClivus  clivus;
          Oppidum* o      = _struere(piscina, &clivus, I);
              i32  prior  = ZEPHYRUM;
              i32  gradus;

    (vacuum)c;
    /* oppidum crescit: quisque gradus plus triangulorum */
    per (gradus = OPPIDUM_GRADUS_TURRIS; gradus < OPPIDUM_GRADUUM;
         gradus++)
    {
        i32 n = oppidum_statuas_struere(piscina, o, NIHIL, NIHIL,
            gradus, partes);
        i32 summa = ZEPHYRUM;
        i32 k;

        CREDO_VERUM (n > ZEPHYRUM);
        CREDO_VERUM (n <= OPPIDUM_PARTES_MAXIMAE);
        per (k = ZEPHYRUM; k < n; k++)
        {
            CREDO_NON_NIHIL (partes[k].pictura);
            summa += partes[k].triangula;
        }
        CREDO_VERUM (summa > prior);
        prior = summa;
    }
    CREDO_VERUM (prior < 80000);   /* cum taeniis lapideis */
    CREDO_AEQUALIS_I32 (oppidum_statuas_struere(piscina, NIHIL,
        NIHIL, NIHIL, OPPIDUM_GRADUUM, partes), ZEPHYRUM);
    piscina_destruere(piscina);
}

/* color medius imaginis: rubrum minus caeruleum (calor), et an margines
 * congruant (tegula repetit) */
interior s32
_calor (
    constans Imago* imago)
{
    i32 n      = imago->latitudo * imago->altitudo;
    s64 summa  = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        summa += (s64)imago->pixela[k * IV]
            - (s64)imago->pixela[k * IV + II];
    }
    redde (s32)(summa / (s64)n);
}

interior vacuum
_sectio_materia (
    CredoContextus* c)
{
           Piscina* piscina = piscina_generare_dynamicum("materia",
               M * M);
     OppidumClivus  clivus;
           Oppidum* o       = _struere(piscina, &clivus, I);
    OppidumMateria  m;
    OppidumMateria  iterum;
       OppidumPars  nudae[OPPIDUM_PARTES_MAXIMAE];
       OppidumPars  vestitae[OPPIDUM_PARTES_MAXIMAE];
               i32  n;
               i32  k;

    (vacuum)c;
    CREDO_VERUM (oppidum_materiam_generare(piscina, NIHIL, VII,
        &m));
    CREDO_VERUM (oppidum_materiam_generare(piscina, NIHIL, VII,
        &iterum));
    CREDO_FALSUM (oppidum_materiam_generare(NIHIL, NIHIL, VII,
        &m));
    per (k = ZEPHYRUM; k < OPPIDUM_TECTORII_COLORES; k++)
    {
        CREDO_AEQUALIS_I32 (m.tectorium[k].latitudo,
            OPPIDUM_TECTORII_LATITUDO);
        CREDO_VERUM (_calor(&m.tectorium[k]) > XX);
        CREDO_VERUM (memcmp(m.tectorium[k].pixela,
            iterum.tectorium[k].pixela, (memoriae_index)IV
                * OPPIDUM_TECTORII_LATITUDO
                * OPPIDUM_TECTORII_ALTITUDO)
                    == ZEPHYRUM);
    }
    CREDO_VERUM (_calor(&m.tegulae.color) > XL);
    CREDO_AEQUALIS_I32 (m.semen, VII);
    /* lapis inventus: ordo quisque satis latum habet, fines in
     * iuncturis (obscuris), medius clarior */
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        f32 s0;
        f32 s1;
        i32 j;
        i32 lumen[II];

        oppidum_operis_lapidem(m.semen, (s32)k - VIII, 0.985f, k, &s0,
            &s1);
        CREDO_VERUM ((s1 - s0) * OPPIDUM_OPERIS_TEGULA_S > 0.98f);
        CREDO_VERUM ((s1 - s0) * OPPIDUM_OPERIS_TEGULA_S < 1.45f);
        per (j = ZEPHYRUM; j < II; j++)
        {
            f32 s    = j ? (s0 + s1) * 0.5f : s0;
            i32 x    = (i32)((s + 1.0f) * (f32)OPPIDUM_MATERIA_LATUS
                + 0.5f) % OPPIDUM_MATERIA_LATUS;
            i32 y    = (k % VIII) * LXIV + XXXII;
            i32 v;

            lumen[j] = ZEPHYRUM;
            per (v = ZEPHYRUM; v < XVI; v++)
            {
                lumen[j] += m.opus.color.pixela[((y + v)
                    * OPPIDUM_MATERIA_LATUS + x) * IV];
            }
        }
        CREDO_VERUM (lumen[ZEPHYRUM] + CC < lumen[I]);
    }
    /* eadem forma cum materiis et sine eis */
    n = oppidum_statuas_struere(piscina, o, NIHIL, NIHIL,
        OPPIDUM_GRADUUM, nudae);
    CREDO_AEQUALIS_I32 (oppidum_statuas_struere(piscina, o, &m,
        &m.opus, OPPIDUM_GRADUUM, vestitae), n);
    per (k = ZEPHYRUM; k < n; k++)
    {
        CREDO_AEQUALIS_I32 (vestitae[k].triangula, nudae[k].triangula);
    }
    piscina_destruere(piscina);
}

interior b32
_stratum_est (
    s32 materia)
{
    constans character* t = oppidum_statua_coloris_titulus(materia
        - OPPIDUM_STATUA_FONTES);

    redde strcmp(t, "lane") == ZEPHYRUM
        || strcmp(t, "stairs") == ZEPHYRUM
        || strcmp(t, "square") == ZEPHYRUM
        || strcmp(t, "townwall") == ZEPHYRUM;
}

/* pavimenta neque inter se neque cum solo contendunt (pixela
 * vacillantia) */
interior vacuum
_sectio_pavimenta (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("pavimenta",
        M * M);
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
         PiscinaNotatio  ante = piscina_notare(piscina);
          OppidumClivus  clivus;
                Oppidum* o = _struere(piscina, &clivus, semen);
            OppidumPars  partes[OPPIDUM_PARTES_MAXIMAE];
        constans Statua* statuae[OPPIDUM_PARTES_MAXIMAE + I];
        StatuaConcursus* r;
                    f32  strata   = 0.0f;
                    f32  terrena  = 0.0f;
                    b32  memoria;
                    i32  n;
                    i32  numerus;
                    i32  k;

        r = (StatuaConcursus*)piscina_allocare(piscina,
            CONCURSUUM_MAXIMUM * magnitudo(StatuaConcursus));
        n = oppidum_statuas_struere(piscina, o, NIHIL, NIHIL,
            OPPIDUM_GRADUUM, partes);
        CREDO_VERUM (n > ZEPHYRUM);
        per (k = ZEPHYRUM; k < n; k++)
        {
            statuae[k] = partes[k].pictura;
        }
        statuae[n]  = oppidum_solum_statua(piscina, o);
        numerus     = statua_concursus_quaerere(piscina, statuae,
            n + I, 0.04f, 0.02f, r, CONCURSUUM_MAXIMUM, &memoria);
        CREDO_VERUM (memoria);
        CREDO_VERUM (numerus <= CONCURSUUM_MAXIMUM);
        per (k = ZEPHYRUM; k < numerus && k < CONCURSUUM_MAXIMUM; k++)
        {
            b32 solum_i   = r[k].statuae[ZEPHYRUM] == n;
            b32 solum_ii  = r[k].statuae[I] == n;

            si (   r[k].tectus || r[k].axis != I
                || (!solum_i && !_stratum_est(r[k].materiae[ZEPHYRUM]))
                || (!solum_ii && !_stratum_est(r[k].materiae[I])))
            {
                perge;
            }
            si (solum_i || solum_ii)
            {
                terrena += r[k].area;
            }
            alioquin
            {
                strata += r[k].area;
            }
        }
        CREDO_VERUM (strata < 0.5f);
        CREDO_VERUM (terrena < 0.5f);
        piscina_reficere(piscina, ante);
    }
    piscina_destruere(piscina);
}

interior vacuum
_sectio_locus (
    CredoContextus* c)
{
    Piscina* piscina    = piscina_generare_dynamicum("oppidum",
        M * M);
    OppidumPraecepta q   = oppidum_praecepta_ordinaria();
    TerrenumRegio regio  = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
    OppidumLocus l;
    s32 k;

    (vacuum)c;
    CREDO_VERUM (oppidum_locum_ponere(piscina, &q, I, ZEPHYRUM, &regio,
        &l));
    /* regio solum incisum ipsum dat */
    per (k = ZEPHYRUM; k < LX; k++)
    {
        f32 x = OPPIDUM_LOCUS_X - 45.0f + 1.5f * (f32)k;
        f32 z = OPPIDUM_LOCUS_Z + 5.0f + 1.3f * (f32)k;
        f32 d = terrenum_altitudo(&regio, x, z) - oppidum_loci_solum(&l,
            x, z);

        CREDO_VERUM (d < 0.05f && d > -0.05f);
    }
    piscina_destruere(piscina);
}

/* oppidum idem quocumque versum; terra, sol, puncta cum eo vertuntur */
interior vacuum
_sectio_directio (
    CredoContextus* c)
{
    hic_manens constans s32 DIRECTIONES[V] = { 0, 3, 4, 8, 12 };
    Piscina* piscina    = piscina_generare_dynamicum("oppidum",
        M * M);
    OppidumPraecepta q  = oppidum_praecepta_ordinaria();
        OppidumLocus prior;
                 s32 n;
                 s32 k;

    (vacuum)c;
    memset(&prior, ZEPHYRUM, magnitudo(prior));
    per (n = ZEPHYRUM; n < V; n++)
    {
        TerrenumRegio regio = terrenum_regio(VII,
            TERRENUM_PLAGA_PINETUM);
        OppidumLocus* l = (OppidumLocus*)piscina_allocare_ordinatum(
            piscina, magnitudo(OppidumLocus), VIII);

        CREDO_NECESSE (l != NIHIL);
        CREDO_NECESSE (oppidum_locum_ponere(piscina, &q, I,
            DIRECTIONES[n], &regio, l));
        si (n == ZEPHYRUM)
        {
            prior = *l;
        }
        CREDO_AEQUALIS_S32 (l->oppidum->aedificiorum,
            prior.oppidum->aedificiorum);
        CREDO_VERUM (memcmp(l->oppidum->aedificia,
            prior.oppidum->aedificia,
            magnitudo(prior.oppidum->aedificia)) == ZEPHYRUM);
        per (k = ZEPHYRUM; k < OPPIDUM_SOLES; k++)
        {
            s32 d_x = l->oppidum->soles[k][ZEPHYRUM];
            s32 d_z = l->oppidum->soles[k][II];

            oppidum_loci_directionem(l, &d_x, &d_z);
            CREDO_VERUM (d_x - prior.oppidum->soles[k][ZEPHYRUM] <= I
                && prior.oppidum->soles[k][ZEPHYRUM] - d_x <= I);
            CREDO_VERUM (d_z - prior.oppidum->soles[k][II] <= I
                && prior.oppidum->soles[k][II] - d_z <= I);
        }
        per (k = ZEPHYRUM; k < LX; k++)
        {
            StereometriaVector p = stereometria_vector(-45.0f + 1.5f
                * (f32)k, 0.0f, 5.0f + 1.3f * (f32)k);
            StereometriaVector m = oppidum_loci_in_mundum(l, p);
                           f32 d = terrenum_altitudo(&regio, m.x, m.z)
                               - oppidum_loci_solum(l, m.x, m.z);

            CREDO_VERUM (d < 0.05f && d > -0.05f);
            d = oppidum_loci_solum(l, m.x, m.z) - oppidum_loci_solum(
                &prior, p.x + OPPIDUM_LOCUS_X, p.z + OPPIDUM_LOCUS_Z);
            CREDO_VERUM (d < 0.1f && d > -0.1f);
        }
    }
    piscina_destruere(piscina);
}

/* IN TERRA VERA: clivus probationis sine forma sua terra naturalis est;
 * oppidum in eo per oppidum_in_terra_ponere idem fit */
interior vacuum
_sectio_terra (
    CredoContextus* c)
{
    Piscina* piscina     = piscina_generare_dynamicum("oppidum",
        M * M);
    OppidumPraecepta q   = oppidum_praecepta_ordinaria();
    TerrenumRegio regio  = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
    OppidumLocus prior;
    OppidumLocus l;
    f32 nudum = 0.0f;
    s32 k;

    (vacuum)c;
    CREDO_NECESSE (oppidum_locum_ponere(piscina, &q, I, III, &regio,
        &prior));
    CREDO_NIHIL (prior.natura);
    memset(regio.formae, ZEPHYRUM, magnitudo(regio.formae));
    CREDO_NECESSE (oppidum_in_terra_ponere(piscina, &q,
        (s32)OPPIDUM_LOCUS_X, (s32)OPPIDUM_LOCUS_Z, III, &regio, &l));
    CREDO_NECESSE_NON_NIHIL (l.natura);
    CREDO_VERUM (!l.natura->formae[ZEPHYRUM].altitudo);
    CREDO_VERUM (regio.formae[ZEPHYRUM].altitudo != NIHIL);
    CREDO_NON_NIHIL (l.substructio);
    CREDO_NON_NIHIL (l.ripa);
    CREDO_VERUM (l.oppidum->aedificiorum > ZEPHYRUM);
    per (k = ZEPHYRUM; k < LX; k++)
    {
        StereometriaVector m = oppidum_loci_in_mundum(&l,
            stereometria_vector(-45.0f + 1.5f * (f32)k, 0.0f, 5.0f
                + 1.3f * (f32)k));
        f32 d = terrenum_altitudo(&regio, m.x, m.z)
            - oppidum_loci_solum(&l, m.x, m.z);

        CREDO_VERUM (d < 0.05f && d > -0.05f);
    }
    /* viae tritae gramen non ferunt; extra oppidum terra ut erat */
    per (k = ZEPHYRUM; k < l.oppidum->taeniarum; k++)
    {
        constans OppidumTaenia* v = &l.oppidum->taeniae[k];
                           s32  j;

        per (j = ZEPHYRUM; v->genus == (i32)OPPIDUM_VIA_PORTAE && j
            < v->puncta; j++)
        {
            StereometriaVector m = oppidum_loci_in_mundum(&l,
                stereometria_vector((f32)(v->a_x[j] + v->b_x[j]) * 0.5f
                    / (f32)OPPIDUM_UNITAS, 0.0f, (f32)(v->a_z[j]
                    + v->b_z[j]) * 0.5f / (f32)OPPIDUM_UNITAS));
            f32 n = terrenum_nuditas(&regio, m.x, m.z);

            nudum = n > nudum ? n : nudum;
        }
    }
    CREDO_VERUM (nudum > 0.5f);
    CREDO_VERUM (terrenum_altitudo(&regio, OPPIDUM_LOCUS_X + 400.0f,
        OPPIDUM_LOCUS_Z) == terrenum_altitudo(l.natura, OPPIDUM_LOCUS_X
        + 400.0f, OPPIDUM_LOCUS_Z));
    /* castella in motu formas suas mutant; forma oppidi manet */
    regio.formae[II]           = regio.formae[ZEPHYRUM];
    regio.formae[II].perpetua  = FALSUM;
    CREDO_AEQUALIS_I32 (terrenum_formas_perpetuas_tenere(regio.formae,
        TERRENUM_FORMAE_MAXIMAE), I);
    CREDO_VERUM (regio.formae[ZEPHYRUM].datum == &l);
    CREDO_VERUM (!regio.formae[II].altitudo);
    /* formae plenae */
    per (k = ZEPHYRUM; k < (s32)TERRENUM_FORMAE_MAXIMAE; k++)
    {
        regio.formae[k] = regio.formae[ZEPHYRUM];
    }
    CREDO_FALSUM (oppidum_in_terra_ponere(piscina, &q, ZEPHYRUM,
        ZEPHYRUM, ZEPHYRUM, &regio, &l));
    CREDO_FALSUM (oppidum_in_terra_ponere(piscina, NIHIL, ZEPHYRUM,
        ZEPHYRUM, ZEPHYRUM, &regio, &l));
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "argumenta", _sectio_argumenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "via_ultima", _sectio_via_ultima, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sacellum", _sectio_sacellum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "idem_semen", _sectio_idem_semen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "semina", _sectio_semina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iudex", _sectio_iudex, NIHIL, NIHIL, NIHIL, NIHIL },
    { "statuae", _sectio_statuae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "materia", _sectio_materia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pavimenta", _sectio_pavimenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "locus", _sectio_locus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "directio", _sectio_directio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "terra", _sectio_terra, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("oppidum", SECTIONES);
}
