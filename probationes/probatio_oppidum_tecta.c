/* probatio_oppidum_tecta.c - tecta oppidi: corpus in TEGULIS PICTIS
 * stat. Per semina CC cellae soli sub omni tecto cum pictura
 * conferuntur, et sub subgrundis viae patent */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "ambulator_vicani.h"
#include "mundus.h"
#include "mundus_lusor.h"
#include "mundus_solum.h"
#include "oppidum.h"
#include "oppidum_apparatus.h"
#include "oppidum_cedens.h"
#include "oppidum_clivus.h"
#include "oppidum_munia.h"
#include "oppidum_munia_statua.h"
#include "oppidum_rete.h"
#include "oppidum_statua.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SEMINA      CC
#define TOLERANTIA  0.02f
#define VACUUM_Y    -1.0e9f
/* ut terrenum_tesserae.c: centrum in ipsa sutura triangulorum */
#define SUTURA      -1.0e-4f

/* quattuor strata desuper: pictura summa, an tegula sit, solum plenum,
 * lamina */
nomen structura {
    f32  x0;
    f32  z0;
    s32  latitudo;
    s32  altitudo;
    f32* picta;
     i8* tegula;
    f32* plena;
    f32* lamina;
} Strata;

interior vacuum
_signare (
               Strata* t,
    constans f32*      a,
    constans f32*      b,
    constans f32*      c,
                  f32* summum,
                   i8* nota,
                   i8  valor)
{
    f32 area = (b[ZEPHYRUM] - a[ZEPHYRUM]) * (c[II] - a[II])
        - (c[ZEPHYRUM] - a[ZEPHYRUM]) * (b[II] - a[II]);
    f32 minimum_x = (f32)fmin(fmin(a[ZEPHYRUM], b[ZEPHYRUM]),
        c[ZEPHYRUM]);
    f32 maximum_x = (f32)fmax(fmax(a[ZEPHYRUM], b[ZEPHYRUM]),
        c[ZEPHYRUM]);
    f32 minimum_z = (f32)fmin(fmin(a[II], b[II]), c[II]);
    f32 maximum_z = (f32)fmax(fmax(a[II], b[II]), c[II]);
    s32 i;
    s32 j;

    si (area > -1.0e-6f && area < 1.0e-6f)
    {
        redde;
    }
    per (j = (s32)((minimum_z - t->z0) * 4.0f); j <= (s32)((maximum_z
        - t->z0) * 4.0f) && j < t->altitudo; j++)
    {
        per (i = (s32)((minimum_x - t->x0) * 4.0f); i
            <= (s32)((maximum_x - t->x0) * 4.0f) && i < t->latitudo;
            i++)
        {
            f32 x = t->x0 + ((f32)i + 0.5f) * 0.25f;
            f32 z = t->z0 + ((f32)j + 0.5f) * 0.25f;
            f32 u = ((b[ZEPHYRUM] - x) * (c[II] - z) - (c[ZEPHYRUM]
                - x) * (b[II] - z)) / area;
            f32 v = ((c[ZEPHYRUM] - x) * (a[II] - z) - (a[ZEPHYRUM]
                - x) * (c[II] - z)) / area;
            f32 w = 1.0f - u - v;
            f32 y;
            s32 k = j * t->latitudo + i;

            si (i < ZEPHYRUM || j < ZEPHYRUM || u < SUTURA || v < SUTURA
                || w < SUTURA)
            {
                perge;
            }
            y = u * a[I] + v * b[I] + w * c[I];
            si (y > summum[k])
            {
                summum[k] = y;
                si (nota)
                {
                    nota[k] = valor;
                }
            }
        }
    }
}

interior vacuum
_statuam_signare (
             Strata* t,
    constans Statua* s,
                b32  pictura)
{
    i32 n;
    i32 k;

    si (!s)
    {
        redde;
    }
    per (n = ZEPHYRUM; n < s->partium; n++)
    {
        constans StatuaPars* p = &s->partes[n];
                        b32  tegmen = p->materia >= ZEPHYRUM
                            && s->materiae[p->materia].tegmen;

        per (k = p->index_primus; k + II < p->index_primus + p->indicum;
            k += III)
        {
            _signare(t, &s->positiones[s->indices[k] * III],
                &s->positiones[s->indices[k + I] * III],
                &s->positiones[s->indices[k + II] * III], pictura
                ? t->picta : tegmen ? t->lamina : t->plena, pictura
                ? t->tegula : NIHIL, (i8)oppidum_materia_tegularum(
                p->materia));
        }
    }
}

interior b32
_strata_parare (
     Piscina* piscina,
      Strata* t,
     Oppidum* o)
{
    OppidumPars partes[OPPIDUM_PARTES_MAXIMAE];
            i32 numerus = oppidum_statuas_struere(piscina, o, NIHIL,
                NIHIL, OPPIDUM_GRADUS_MOENIA, partes);
            i32 k;
            s32 n;

    t->x0        = -80.0f;
    t->z0        = -80.0f;
    t->latitudo  = DCXL;
    t->altitudo  = DCXL;
    n            = t->latitudo * t->altitudo;
    t->picta     = (f32*)piscina_allocare(piscina, (memoriae_index)n
        * magnitudo(f32));
    t->plena     = (f32*)piscina_allocare(piscina, (memoriae_index)n
        * magnitudo(f32));
    t->lamina    = (f32*)piscina_allocare(piscina, (memoriae_index)n
        * magnitudo(f32));
    t->tegula    = (i8*)piscina_allocare(piscina, (memoriae_index)n);
    si (!numerus || !t->picta || !t->plena || !t->lamina || !t->tegula)
    {
        redde FALSUM;
    }
    per (n = ZEPHYRUM; n < t->latitudo * t->altitudo; n++)
    {
        t->picta[n]   = VACUUM_Y;
        t->plena[n]   = VACUUM_Y;
        t->lamina[n]  = VACUUM_Y;
        t->tegula[n]  = ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        _statuam_signare(t, partes[k].pictura, VERUM);
        _statuam_signare(t, partes[k].gressus, FALSUM);
    }
    redde VERUM;
}

/* cellae tegulatae: altitudo standi = pictura. Viae: lamina nulla intra
 * altitudinem corporis supra solum viae */
interior vacuum
_sectio_semina (
    CredoContextus* c)
{
    s32 cellae   = ZEPHYRUM;
    s32 malae    = ZEPHYRUM;
    s32 humiles  = ZEPHYRUM;
    s32 puncta   = ZEPHYRUM;
    f32 pessima  = 0.0f;
    f32 minima   = 99.0f;
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
               Piscina* piscina = piscina_generare_dynamicum("tecta",
                   I << XXII);
      OppidumPraecepta  praecepta = oppidum_praecepta_ordinaria();
         OppidumClivus  clivus;
               Oppidum* o;
           OppidumRete* r;
                Strata  t;
                   s32  k;

        praecepta.semen  = semen;
        clivus.semen     = semen;
        o = oppidum_struere(piscina, &praecepta, oppidum_clivi_altitudo,
            &clivus);
        r = o ? oppidum_rete_struere(piscina, o) : NIHIL;
        si (!r || !_strata_parare(piscina, &t, o))
        {
            CREDO_VERUM(FALSUM);
            piscina_destruere(piscina);
            redde;
        }
        per (k = ZEPHYRUM; k < t.latitudo * t.altitudo; k++)
        {
            f32 stat;
            f32 d;

            si (!t.tegula[k])
            {
                perge;
            }
            cellae++;
            stat = t.plena[k] > t.lamina[k] ? t.plena[k] : t.lamina[k];
            d = stat - t.picta[k];
            d = d < 0.0f ? -d : d;
            malae += d > TOLERANTIA;
            si (d > pessima)
            {
                pessima = d;
                imprimere("semen %u: %g, %g: picta %g plena %g lamina "
                    "%g\n", semen, (duplex)(t.x0 + 0.25f * (f32)(k
                    % t.latitudo)), (duplex)(t.z0 + 0.25f * (f32)(k
                    / t.latitudo)), (duplex)t.picta[k],
                    (duplex)t.plena[k], (duplex)t.lamina[k]);
            }
        }
        per (k = ZEPHYRUM; k < r->punctorum; k++)
        {
            f32 y  = (f32)r->puncta[k].y / (f32)OPPIDUM_UNITAS;
            s32 i  = (s32)(((f32)r->puncta[k].x / (f32)OPPIDUM_UNITAS
                - t.x0) * 4.0f);
            s32 j  = (s32)(((f32)r->puncta[k].z / (f32)OPPIDUM_UNITAS
                - t.z0) * 4.0f);
            f32 l;

            si (   i < ZEPHYRUM || j < ZEPHYRUM || i >= t.latitudo
                || j >= t.altitudo)
            {
                perge;
            }
            l = t.lamina[j * t.latitudo + i];
            puncta++;
            si (l > y + 0.3f)
            {
                minima   = l - y < minima ? l - y : minima;
                humiles  += l - y < MUNDUS_CORPORIS_ALTITUDO;
            }
        }
        piscina_destruere(piscina);
    }
    imprimere("tecta: %d cellae, %d malae, pessima %g; %d puncta viarum, "
        "sub lamina humili %d, minima %g\n", cellae, malae,
        (duplex)pessima, puncta, humiles, (duplex)minima);
    CREDO_VERUM(cellae > SEMINA * M);
    CREDO_AEQUALIS_S32(malae, ZEPHYRUM);
    CREDO_AEQUALIS_S32(humiles, ZEPHYRUM);
}


/* ==================================================
 * Oppidum iunctum: munia, res cotidianae, viae vicanorum
 * ================================================== */

#define LATUS_CORPORIS  0.3f
#define OBEX            0.6f
#define GRADUS_SCALARUM 0.55f

/* altitudo soli pleni in puncto; LONGE infra si extra */
interior f32
_plenum (
    constans Strata* t,
                f32  x,
                f32  z)
{
    s32 i = (s32)((x - t->x0) * 4.0f);
    s32 j = (s32)((z - t->z0) * 4.0f);

    redde i >= ZEPHYRUM && j >= ZEPHYRUM && i < t->latitudo
        && j < t->altitudo ? t->plena[j * t->latitudo + i] : -1.0e9f;
}

/* solum plenum in puncto altius quam pedes + OBEX? */
interior b32
_obstat (
    constans Strata* t,
                f32  x,
                f32  y,
                f32  z)
{
    s32 i = (s32)((x - t->x0) * 4.0f);
    s32 j = (s32)((z - t->z0) * 4.0f);

    redde i >= ZEPHYRUM && j >= ZEPHYRUM && i < t->latitudo
        && j < t->altitudo && t->plena[j * t->latitudo + i] > y + OBEX;
}

/* stans in re: plures cellae circa pedes altae (cella una in margine
 * rei rotundatio est) */
interior b32
_stans_obstat (
    constans Strata* t,
                f32  x,
                f32  y,
                f32  z)
{
    redde _obstat(t, x - 0.125f, y, z - 0.125f) + _obstat(t, x + 0.125f,
        y, z - 0.125f) + _obstat(t, x - 0.125f, y, z + 0.125f)
        + _obstat(t, x + 0.125f, y, z + 0.125f) > II;
}

/* ut ludus: munia facies occupant, deinde statuae et rete vicanorum.
 * Vicanus latus LATUS_CORPORIS in nulla re neque pariete ambulat; in
 * statione nemo in re stat */
interior vacuum
_sectio_iunctum (
    CredoContextus* c)
{
    s32 obices   = ZEPHYRUM;
    s32 clausae  = ZEPHYRUM;
    s32 passus   = ZEPHYRUM;
    s32 vitia    = ZEPHYRUM;
    s32 loci     = ZEPHYRUM;
    s32 putei    = ZEPHYRUM;
    s32 ablatae  = ZEPHYRUM;
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
                   Piscina* piscina = piscina_generare_dynamicum(
                       "iunctum", I << XXII);
          OppidumPraecepta  praecepta = oppidum_praecepta_ordinaria();
             OppidumClivus  clivus;
      OppidumRetisIudicium  iudicium;
               OppidumPars  partes[II];
                   Oppidum* o;
               OppidumRete* r;
              OppidumMunia* m;
                    Strata  t;
                       s32  k;
                       s32  q;

        praecepta.semen  = semen;
        clivus.semen     = semen;
        o = oppidum_struere(piscina, &praecepta, oppidum_clivi_altitudo,
            &clivus);
        r = o ? oppidum_rete_nudum_struere(piscina, o) : NIHIL;
        m = r ? oppidum_munia_struere(piscina, o, r,
            oppidum_munia_formae()) : NIHIL;
        si (m)
        {
            oppidum_munia_occupare(o, m);
            r        = oppidum_rete_struere(piscina, o);
            ablatae  += oppidum_munia_stationes_liberare(r, m);
        }
        si (   !m || !r || !_strata_parare(piscina, &t, o)
            || !oppidum_munia_statuas_struere(piscina, m, NIHIL, NIHIL,
                   &partes[ZEPHYRUM], &partes[I])
            || !oppidum_rete_iudicare(piscina, o, r, &iudicium))
        {
            CREDO_VERUM(FALSUM);
            piscina_destruere(piscina);
            redde;
        }
        _statuam_signare(&t, partes[ZEPHYRUM].gressus, FALSUM);
        vitia  += oppidum_munia_iudicare(o, r, m);
        vitia  += iudicium.disiuncta + iudicium.in_muro;
        loci   += m->munia->locorum;
        per (k = ZEPHYRUM; k < r->iterum; k++)
        {
            constans OppidumRetisPunctum* a
                = &r->puncta[r->itinera[k].a];
            constans OppidumRetisPunctum* b
                = &r->puncta[r->itinera[k].b];
            f32 x_a  = (f32)a->x / (f32)OPPIDUM_UNITAS;
            f32 a_z  = (f32)a->z / (f32)OPPIDUM_UNITAS;
            f32 dx   = (f32)b->x / (f32)OPPIDUM_UNITAS - x_a;
            f32 d_z  = (f32)b->z / (f32)OPPIDUM_UNITAS - a_z;
            f32 l    = (f32)sqrt((f64)(dx * dx + d_z * d_z)) + 0.001f;
            s32 n    = (s32)(l * 4.0f) + I;
            f32 pes[III];

            pes[ZEPHYRUM]  = (f32)a->y / (f32)OPPIDUM_UNITAS;
            pes[I]         = pes[ZEPHYRUM];
            pes[II]        = pes[ZEPHYRUM];

            per (q = ZEPHYRUM; q <= n; q++)
            {
                f32 u = (f32)q / (f32)n;
                f32 y = ((f32)a->y + (f32)(b->y - a->y) * u)
                    / (f32)OPPIDUM_UNITAS;
                f32 x = x_a + dx * u;
                f32 z = a_z + d_z * u;
                s32 i;

                passus++;
                per (i = -I; i <= I; i++)
                {
                    f32 e        = LATUS_CORPORIS * (f32)i / l;
                    f32 h        = _plenum(&t, x - d_z * e, z + dx * e);
                    b32 scandit  = h <= pes[i + I] + GRADUS_SCALARUM;

                    /* scalas gradatim scandit, etsi linea retis
                     * eas secat */
                    pes[i + I] = h > y - 2.0f ? h : y;
                    si (   !scandit
                        && _obstat(&t, x - d_z * e, y, z + dx * e))
                    {
                        si (obices < XX)
                        {
                            imprimere("semen %u iter %d: %g %g %g\n",
                                semen, k, (duplex)x, (duplex)y,
                                (duplex)z);
                        }
                        obices++;
                        frange;
                    }
                }
            }
        }
        per (k = ZEPHYRUM; k < r->stationum; k++)
        {
            si (_stans_obstat(&t, (f32)r->stationes[k].x
                / (f32)OPPIDUM_UNITAS, (f32)r->stationes[k].y
                / (f32)OPPIDUM_UNITAS, (f32)r->stationes[k].z
                / (f32)OPPIDUM_UNITAS))
            {
                imprimere("semen %u statio %d genus %d\n", semen, k,
                    r->stationes[k].genus);
                clausae++;
            }
        }
        per (k = ZEPHYRUM; k < m->stationum; k++)
        {
            /* sedens in sella est, quae in mole mensulae numeratur */
            si (m->stationes[k].statio.actio == MUNIA_ACTIO_SEDET)
            {
                perge;
            }
            si (_stans_obstat(&t, (f32)m->stationes[k].statio.x
                / (f32)OPPIDUM_UNITAS, (f32)m->stationes[k].statio.y
                / (f32)OPPIDUM_UNITAS, (f32)m->stationes[k].statio.z
                / (f32)OPPIDUM_UNITAS))
            {
                imprimere("semen %u opus %d actio %d\n", semen, k,
                    m->stationes[k].statio.actio);
                clausae++;
            }
        }
        {
            /* puteus unus: aut munium aut apparatus */
            ApparatusPositiones* p = oppidum_apparatum_struere(piscina,
                o, r, NIHIL);

            per (k = ZEPHYRUM; k < m->rerum; k++)
            {
                putei += m->res[k].positura.genus
                    == MUNIA_PARS_CAPUT_PUTEI;
            }
            per (k = ZEPHYRUM; p && k < p->numerus; k++)
            {
                putei += p->res[k].usus == APPARATUS_PUTEUS;
            }
        }
        piscina_destruere(piscina);
    }
    imprimere("iunctum: %d loci, %d putei; %d passus viarum, %d obices, "
        "%d stationes clausae, %d ablatae, %d vitia\n", loci, putei,
        passus, obices,
        clausae, ablatae, vitia);
    CREDO_AEQUALIS_S32(obices, ZEPHYRUM);
    CREDO_AEQUALIS_S32(clausae, ZEPHYRUM);
    CREDO_AEQUALIS_S32(vitia, ZEPHYRUM);
    CREDO_AEQUALIS_S32(putei, SEMINA);
}


/* ==================================================
 * Corpus: tectum parvum supra solum planum
 * ================================================== */

#define LATUS  LXIV

nomen structura {
     MundusSolum solum;
    MundusCorpus corpus;
          Mundus mundus;
              i8 genera[LATUS * LATUS];
             f32 altitudines[LATUS * LATUS];
             f32 tegmina[LATUS * LATUS];
} Locellus;

/* tectum gable: paries x 4..12, culmen x = 8 altum 6, clivus 0.5;
 * subgrunda 0.75 ultra (y ad parietem 4) */
interior f32
_tegula (
    f32 x)
{
    f32 d = x < 8.0f ? 8.0f - x : x - 8.0f;

    redde 6.0f - 0.5f * d;
}

interior vacuum
_locellum_parare (
    Locellus* l,
         f32  x,
         f32  z)
{
    s32 i;
    s32 j;

    memset(l, ZEPHYRUM, magnitudo(*l));
    per (j = ZEPHYRUM; j < LATUS; j++)
    {
        per (i = ZEPHYRUM; i < LATUS; i++)
        {
            f32 q = ((f32)i + 0.5f) * 0.25f;
            s32 k = j * LATUS + i;

            l->genera[k]       = (i8)MUNDUS_SOLUM_GRESSIBILE;
            l->altitudines[k]  = q > 4.0f && q < 12.0f ? _tegula(q)
                : 0.0f;
            l->tegmina[k]      = q > 3.25f && q < 12.75f ? _tegula(q)
                : MUNDUS_TEGMEN_NULLUM;
        }
    }
    l->solum.latitudo     = LATUS;
    l->solum.altitudo     = LATUS;
    l->solum.genera       = l->genera;
    l->solum.altitudines  = l->altitudines;
    l->solum.tegmina      = l->tegmina;
    l->corpus.radius      = MUNDUS_CORPORIS_RADIUS;
    l->mundus.solum       = &l->solum;
    l->mundus.corpora     = &l->corpus;
    l->mundus.corporum    = I;
    CREDO_VERUM(mundus_corpus_ponere(&l->mundus, &l->corpus, x, z));
}

interior vacuum
_ire (
    Locellus* l,
         f32  directio_x,
         s32  gradus)
{
    s32 k;

    per (k = ZEPHYRUM; k < gradus; k++)
    {
        l->corpus.intendit    = directio_x != 0.0f;
        l->corpus.intentum_x  = directio_x;
        l->corpus.intentum_z  = 0.0f;
        mundus_gradi(&l->mundus, 1.0f / 60.0f);
    }
}

/* clivo sursum, per culmen, deorsum, per subgrundam in viam */
interior vacuum
_sectio_per_culmen (
    CredoContextus* c)
{
    Locellus l;
         s32 k;
         f32 maxima        = 0.0f;
         b32 in_subgrunda  = FALSUM;

    (vacuum)c;
    _locellum_parare(&l, 5.0f, 8.0f);
    per (k = ZEPHYRUM; k < CC && l.corpus.y > 3.0f; k++)
    {
        f32 d;

        _ire(&l, 1.0f, I);
        si (l.corpus.x > 12.75f)
        {
            frange;
        }
        d             = l.corpus.y - _tegula(l.corpus.x);
        d             = d < 0.0f ? -d : d;
        maxima        = d > maxima ? d : maxima;
        in_subgrunda  = in_subgrunda || l.corpus.x > 12.3f;
    }
    CREDO_VERUM(maxima < 0.13f);
    CREDO_VERUM(in_subgrunda);
    CREDO_VERUM(l.corpus.x > 12.5f);
    _ire(&l, 0.0f, LX);
    CREDO_FALSUM(l.corpus.in_aere);
    CREDO_VERUM(l.corpus.y == 0.0f);
}

/* sub subgrunda ambulatur et salitur: corpus numquam in eam tollitur */
interior vacuum
_sectio_sub_subgrunda (
    CredoContextus* c)
{
    Locellus l;
         f32 maxima = 0.0f;
         s32 k;

    (vacuum)c;
    _locellum_parare(&l, 14.0f, 8.0f);
    _ire(&l, -1.0f, LX);
    CREDO_VERUM(l.corpus.x < 12.75f);
    CREDO_VERUM(l.corpus.y == 0.0f);
    l.corpus.salire_vult = VERUM;
    per (k = ZEPHYRUM; k < XC; k++)
    {
        _ire(&l, 0.0f, I);
        maxima = l.corpus.y > maxima ? l.corpus.y : maxima;
    }
    CREDO_VERUM(maxima > 1.0f);
    CREDO_FALSUM(l.corpus.in_aere);
    CREDO_VERUM(l.corpus.y == 0.0f);
}

/* ex alto in clivum et in subgrundam: in tegula stat */
interior vacuum
_sectio_descensus (
    CredoContextus* c)
{
    hic_manens constans f32 LOCA[] = { 5.1f, 8.0f, 12.4f, 3.6f };
                   Locellus l;
                        s32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 d;

        _locellum_parare(&l, 14.0f, 8.0f);
        mundus_corpus_ferre(&l.corpus, LOCA[k], 20.0f, 8.0f, 0.0f,
            MUNDUS_STATUS_CADIT, 0.01f);
        mundus_corpus_dimittere(&l.corpus);
        _ire(&l, 0.0f, CXX);
        CREDO_FALSUM(l.corpus.in_aere);
        d = l.corpus.y - _tegula(LOCA[k]);
        CREDO_VERUM(d < 0.13f && d > -0.13f);
    }
}


/* ==================================================
 * Nemo clausus: persona per vias ambulat dum vicani vivunt
 * ================================================== */

#define OPPIDA_AMBULATA   X
#define VICANORUM         XX
#define QUADRA_AMBULATA   21600      /* minuta sex */
#define MORA_MAXIMA       900        /* quadra XV secundarum */

nomen structura {
          Strata  t;
     MundusSolum  solum;
    OppidumLocus* locus;
     OppidumRete* rete;
    OppidumMunia* munia;
} OppidumPlenum;

/* oppidum cum muniis ut in ludo: solum, muri, laminae in unitatibus
 * mundi */
interior b32
_plenum_parare (
          Piscina* piscina,
              i32  semen,
    OppidumPlenum* s)
{
    OppidumPraecepta  praecepta = oppidum_praecepta_ordinaria();
         OppidumPars  partes[II];
              Strata* t = &s->t;
                 s32  k;

    memset(s, ZEPHYRUM, magnitudo(*s));
    s->locus = (OppidumLocus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*s->locus), VIII);
    memset(s->locus, ZEPHYRUM, magnitudo(*s->locus));
    praecepta.semen         = semen;
    s->locus->clivus.semen  = semen;
    s->locus->locatio       = oppidum_locatio((s32)OPPIDUM_LOCUS_X,
        (s32)OPPIDUM_LOCUS_Z, ZEPHYRUM, ZEPHYRUM);
    s->locus->oppidum       = oppidum_struere(piscina, &praecepta,
        oppidum_clivi_altitudo, &s->locus->clivus);
    s->rete = oppidum_rete_nudum_struere(piscina, s->locus->oppidum);
    s->munia = s->rete ? oppidum_munia_struere(piscina,
        s->locus->oppidum, s->rete, oppidum_munia_formae()) : NIHIL;
    si (s->munia)
    {
        oppidum_munia_occupare(s->locus->oppidum, s->munia);
    }
    si (   !s->munia || !_strata_parare(piscina, t, s->locus->oppidum)
        || !oppidum_munia_statuas_struere(piscina, s->munia, NIHIL,
               NIHIL, &partes[ZEPHYRUM], &partes[I]))
    {
        redde FALSUM;
    }
    _statuam_signare(t, partes[ZEPHYRUM].gressus, FALSUM);
    per (k = ZEPHYRUM; k < t->latitudo * t->altitudo; k++)
    {
        si (t->plena[k] == VACUUM_Y)
        {
            t->plena[k] = (f32)oppidum_solum(s->locus->oppidum,
                (s32)((t->x0 + 0.25f * (f32)(k % t->latitudo))
                    * (f32)OPPIDUM_UNITAS),
                (s32)((t->z0 + 0.25f * (f32)(k / t->latitudo))
                    * (f32)OPPIDUM_UNITAS)) / (f32)OPPIDUM_UNITAS;
        }
        t->lamina[k] = t->lamina[k] == VACUUM_Y
            ? MUNDUS_TEGMEN_NULLUM : t->lamina[k] + s->locus->libra;
        t->plena[k]   += s->locus->libra;
        t->tegula[k]  = (i8)MUNDUS_SOLUM_GRESSIBILE;
    }
    s->solum.origo_x      = t->x0 + OPPIDUM_LOCUS_X;
    s->solum.origo_z      = t->z0 + OPPIDUM_LOCUS_Z;
    s->solum.latitudo     = (i32)t->latitudo;
    s->solum.altitudo     = (i32)t->altitudo;
    s->solum.genera       = t->tegula;
    s->solum.altitudines  = t->plena;
    s->solum.tegmina      = t->lamina;
    redde VERUM;
}

/* Persona recta ad finem itineris tendit, ut homo stulte clavem premens;
 * post moram ad finem alterum redit. CLAUSA est si nec hic nec illic
 * pervenit. */
interior vacuum
_sectio_nemo_clausus (
    CredoContextus* c)
{
    s32 pervenit  = ZEPHYRUM;
    s32 tardata   = ZEPHYRUM;
    s32 clausa    = ZEPHYRUM;
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= OPPIDA_AMBULATA; semen++)
    {
                 Piscina* piscina = piscina_generare_dynamicum(
                     "clausus", I << XXII);
           OppidumPlenum plenum;
         AmbulatorVicani v;
           VitaSpectator spectator;
            MundusCorpus corpus;
                  Mundus mundus;
                     s32 hic     = ZEPHYRUM;
                     s32 illic   = -I;
                     s32 mora    = ZEPHYRUM;
                     b32 rediit  = FALSUM;
                     i32 sors    = semen * 7919;
                     s32 k;

        memset(&v, ZEPHYRUM, magnitudo(v));
        memset(&corpus, ZEPHYRUM, magnitudo(corpus));
        memset(&mundus, ZEPHYRUM, magnitudo(mundus));
        memset(&spectator, ZEPHYRUM, magnitudo(spectator));
        si (   !_plenum_parare(piscina, semen, &plenum)
            || !ambulator_vicanos_parare(&v, piscina, plenum.locus,
                   plenum.munia, semen, VICANORUM))
        {
            CREDO_VERUM(FALSUM);
            piscina_destruere(piscina);
            redde;
        }
        corpus.radius    = MUNDUS_CORPORIS_RADIUS;
        mundus.solum     = &plenum.solum;
        mundus.corpora   = &corpus;
        mundus.corporum  = I;
        (vacuum)mundus_corpus_ponere(&mundus, &corpus,
            v.vita->rete.puncta[hic].x, v.vita->rete.puncta[hic].z);
        per (k = ZEPHYRUM; k < QUADRA_AMBULATA; k++)
        {
            constans VitaPunctum* p;
                             f32  dx;
                             f32  d_z;
                             f32  d;

            si (illic < ZEPHYRUM)
            {
                constans VitaIter* e;

                p = &v.vita->rete.puncta[hic];
                si (p->numerus <= ZEPHYRUM)
                {
                    frange;
                }
                sors    = sors * 1103515245u + 12345u;
                e       = &v.vita->rete.itinera[v.vita->rete.vicini[
                    p->primus + (s32)((sors >> XVI)
                    % (i32)p->numerus)]];
                illic   = e->a == hic ? e->b : e->a;
                mora    = ZEPHYRUM;
                rediit  = FALSUM;
            }
            p    = &v.vita->rete.puncta[illic];
            dx   = p->x - corpus.x;
            d_z  = p->z - corpus.z;
            d    = (f32)sqrt((f64)(dx * dx + d_z * d_z)) + 0.0001f;
            si (d < 0.75f)
            {
                pervenit++;
                hic    = illic;
                illic  = -I;
                perge;
            }
            si (++mora > MORA_MAXIMA)
            {
                s32 alter = hic;

                imprimere("semen %u: %s %d -> %d ad %.2f %.2f %.2f, "
                    "restat %.2f\n", semen, rediit ? "CLAUSA" : "tarda",
                    hic, illic, (duplex)corpus.x, (duplex)corpus.y,
                    (duplex)corpus.z, (duplex)d);
                si (rediit)
                {
                    clausa++;
                    (vacuum)mundus_corpus_ponere(&mundus, &corpus, p->x,
                        p->z);
                }
                alioquin
                {
                    tardata++;
                }
                hic     = illic;
                illic   = alter;
                rediit  = !rediit;
                mora    = ZEPHYRUM;
                perge;
            }
            corpus.intendit    = VERUM;
            corpus.intentum_x  = dx / d;
            corpus.intentum_z  = d_z / d;
            spectator.adest    = VERUM;
            spectator.x        = corpus.x;
            spectator.y        = corpus.y;
            spectator.z        = corpus.z;
            incola_vitam_agere(v.vita, 1.0f / 60.0f, &spectator);
            mundus_gradi(&mundus, 1.0f / 60.0f);
            (vacuum)ambulator_vicanis_cedere(&v, &plenum.solum,
                &corpus);
        }
        piscina_destruere(piscina);
    }
    imprimere("nemo_clausus: %d itinera confecta, %d tardata, %d "
        "clausa\n", pervenit, tardata, clausa);
    CREDO_VERUM(pervenit > M);
    CREDO_AEQUALIS_S32(clausa, ZEPHYRUM);
}


/* ==================================================
 * Oculus in vicis: sine manu se liberat, neque in muro neque sub tecto
 * ================================================== */

#define OPPIDA_VISA      V
#define GYRI             VIII
#define ALTITUDO_LUSORIS 1.9f
#define CELERITAS        4.0f

nomen structura {
    s32 loci;
    s32 caeci;        /* post secundam corpus non videtur */
    s32 mersi;        /* oculus in mole aut in lamina */
    s32 tremuli;      /* stante persona oculus movetur */
    s32 vetera;       /* ubi via vetus corpus celaret */
    s32 quadra;
    s32 mersa;
    s32 saltus;       /* quadra quibus oculus ultra I salit */
    f32 longissime;   /* secundae quibus corpus continue latet */
} OculiCensus;

/* 0 videt, I latet, II oculus mersus est */
interior s32
_oculum_iudicare (
     constans MundusLusor* l,
    constans StatuaOculus* o)
{
    constans MundusSolum* solum  = l->mundus.solum;
                     f32  y      = 0.0f;
                     f32  x_s    = l->corpus.x;
                     f32  y_s   = l->corpus.y + l->forma.altitudo
                         * MUNDUS_OCULI_SCOPUS;
                     f32 z_s    = l->corpus.z;
                     f32 prior  = y_s;
                     f32 tecta  = 0.0f;
                     f32 longa;
                     s32 k;

    si (   (mundus_solum_summum(solum, o->locus.x, o->locus.z, &y)
               && o->locus.y < y)
        || (mundus_solum_lamina(solum, o->locus.x, o->locus.z, &y)
            && o->locus.y > y - 0.2f && o->locus.y < y + 0.2f))
    {
        redde II;
    }
    longa = (f32)sqrt((f64)((o->locus.x - x_s) * (o->locus.x - x_s)
        + (o->locus.y - y_s) * (o->locus.y - y_s) + (o->locus.z - z_s)
        * (o->locus.z - z_s)));
    per (k = I; k < LXIV; k++)
    {
        f32 u = (f32)k / 64.0f;
        f32 q = y_s + (o->locus.y - y_s) * u;

        x_s = l->corpus.x + (o->locus.x - l->corpus.x) * u;
        z_s = l->corpus.z + (o->locus.z - l->corpus.z) * u;
        /* angulum cellae radere non est latere */
        si (mundus_solum_summum(solum, x_s, z_s, &y) && q < y)
        {
            tecta += longa / 64.0f;
        }
        si (   tecta > 0.35f
            || (mundus_solum_lamina(solum, x_s, z_s, &y)
                && (prior < y) != (q < y)))
        {
            redde I;
        }
        prior = q;
    }
    redde ZEPHYRUM;
}

interior f32
_oculi_motus (
    constans StatuaOculus* a,
    constans StatuaOculus* b,
                      f32  dx,
                      f32  d_z)
{
    f32 x = a->locus.x - b->locus.x - dx;
    f32 y = a->locus.y - b->locus.y;
    f32 z = a->locus.z - b->locus.z - d_z;

    redde (f32)sqrt((f64)(x * x + y * y + z * z));
}

interior vacuum
_stans_videat (
    MundusLusor* l,
            i32  semen,
            f32  x,
            f32  z,
    OculiCensus* e)
{
    s32 g;

    per (g = ZEPHYRUM; g < GYRI; g++)
    {
        StatuaOculus o;
        StatuaOculus p;
                 f32 maximus = 0.0f;
                 s32 iudicium;
                 s32 k;

        si (!mundus_lusor_ponere(l, x, z))
        {
            redde;
        }
        l->oculi_gyrus      = 360.0f / (f32)GYRI * (f32)g;
        l->oculi_distantia  = 0.0f;
        l->oculi_elatio     = 0.0f;
        per (k = ZEPHYRUM; k < LX; k++)
        {
            mundus_lusor_oculum_curare(l, 1.0f / 60.0f);
        }
        (vacuum)mundus_lusor_oculum_ponere(l, &o);
        per (k = ZEPHYRUM; k < CXX; k++)
        {
            f32 d;

            p = o;
            mundus_lusor_oculum_curare(l, 1.0f / 60.0f);
            (vacuum)mundus_lusor_oculum_ponere(l, &o);
            d        = _oculi_motus(&o, &p, 0.0f, 0.0f);
            maximus  = d > maximus ? d : maximus;
        }
        iudicium = _oculum_iudicare(l, &o);
        e->loci++;
        e->caeci    += iudicium == I;
        e->mersi    += iudicium == II;
        e->tremuli  += maximus > 0.3f;
        si (maximus > 0.3f)
        {
            imprimere("oculus tremit: semen %u ad %.2f %.2f %.2f gyrus "
                "%d, motus %.2f\n", semen, (duplex)l->corpus.x,
                (duplex)l->corpus.y, (duplex)l->corpus.z, g * 45,
                (duplex)maximus);
        }
        e->vetera   += l->oculi_elatio > 2.0f;
        si (iudicium && e->caeci + e->mersi < XX)
        {
            imprimere("oculus: semen %u ad %.2f %.2f %.2f gyrus %d: %s, "
                "oculus %.2f %.2f %.2f elatio %.0f\n", semen,
                (duplex)l->corpus.x, (duplex)l->corpus.y,
                (duplex)l->corpus.z, g * 45, iudicium == I ? "latet"
                : "mersus", (duplex)o.locus.x, (duplex)o.locus.y,
                (duplex)o.locus.z, (duplex)l->oculi_elatio);
        }
    }
}

interior vacuum
_sectio_oculus (
    CredoContextus* c)
{
    OculiCensus e;
            i32 semen;

    (vacuum)c;
    memset(&e, ZEPHYRUM, magnitudo(e));
    per (semen = I; semen <= OPPIDA_VISA; semen++)
    {
              Piscina* piscina = piscina_generare_dynamicum("oculus",
                  I << XXII);
        OppidumPlenum plenum;
          MundusLusor l;
                  s32 k;
                  s32 g;

        si (!_plenum_parare(piscina, semen, &plenum))
        {
            CREDO_VERUM(FALSUM);
            piscina_destruere(piscina);
            redde;
        }
        mundus_lusor_initiare(&l, NIHIL);
        l.forma.altitudo   = ALTITUDO_LUSORIS;
        l.corpus.radius    = MUNDUS_CORPORIS_RADIUS;
        l.mundus.solum     = &plenum.solum;
        l.mundus.corpora   = &l.corpus;
        l.mundus.corporum  = I;
        l.oculus_liber     = VERUM;
        per (k = ZEPHYRUM; k < plenum.rete->ianuarum; k++)
        {
            constans OppidumRetisIanua* q = &plenum.rete->ianuae[k];
                                   f32  p[III];

            oppidum_retis_locus(plenum.locus, q->x, q->y, q->z, p);
            _stans_videat(&l, semen, p[ZEPHYRUM] + 0.8f * (f32)q->d_x
                / (f32)OPPIDUM_RETIS_DIRECTIO, p[II] + 0.8f
                * (f32)q->d_z / (f32)OPPIDUM_RETIS_DIRECTIO, &e);
        }
        per (k = ZEPHYRUM; k < plenum.rete->iterum; k++)
        {
            constans OppidumRetisIter* i = &plenum.rete->itinera[k];
                                  f32  a[III];
                                  f32  b[III];
                                  f32  longa;

            oppidum_retis_locus(plenum.locus,
                plenum.rete->puncta[i->a].x,
                plenum.rete->puncta[i->a].y,
                plenum.rete->puncta[i->a].z, a);
            oppidum_retis_locus(plenum.locus,
                plenum.rete->puncta[i->b].x,
                plenum.rete->puncta[i->b].y,
                plenum.rete->puncta[i->b].z, b);
            si (   a[ZEPHYRUM] < plenum.solum.origo_x + 10.0f
                || a[ZEPHYRUM] > plenum.solum.origo_x + 150.0f)
            {
                perge;
            }
            longa = (f32)sqrt((f64)((b[ZEPHYRUM] - a[ZEPHYRUM])
                * (b[ZEPHYRUM] - a[ZEPHYRUM]) + (b[II] - a[II])
                * (b[II] - a[II]))) + 0.001f;
            _stans_videat(&l, semen, a[ZEPHYRUM], a[II], &e);
            per (g = ZEPHYRUM; g < GYRI; g++)
            {
                StatuaOculus o;
                         f32 u;
                         f32 latet    = 0.0f;
                         f32 prior_x  = 0.0f;
                         f32 prior_z  = 0.0f;
                         b32 prima    = VERUM;

                memset(&o, ZEPHYRUM, magnitudo(o));
                l.oculi_gyrus      = 45.0f * (f32)g;
                l.oculi_distantia  = 0.0f;
                l.oculi_elatio     = 0.0f;
                per (u = 0.0f; u < longa; u += CELERITAS / 60.0f)
                {
                    StatuaOculus p = o;
                             s32 iudicium;

                    si (!mundus_lusor_ponere(&l, a[ZEPHYRUM]
                        + (b[ZEPHYRUM] - a[ZEPHYRUM]) * u / longa, a[II]
                        + (b[II] - a[II]) * u / longa))
                    {
                        perge;
                    }
                    mundus_lusor_oculum_curare(&l, 1.0f / 60.0f);
                    (vacuum)mundus_lusor_oculum_ponere(&l, &o);
                    iudicium       = _oculum_iudicare(&l, &o);
                    latet          = iudicium ? latet + 1.0f / 60.0f
                        : 0.0f;
                    e.longissime   = latet > e.longissime ? latet
                        : e.longissime;
                    e.mersa        += iudicium == II;
                    e.quadra++;
                    e.saltus += !prima && _oculi_motus(&o, &p,
                        l.corpus.x - prior_x, l.corpus.z - prior_z)
                        > 1.0f;
                    prima    = FALSUM;
                    prior_x  = l.corpus.x;
                    prior_z  = l.corpus.z;
                }
            }
        }
        piscina_destruere(piscina);
    }
    imprimere("oculus: %d stantes (%d super corpus): %d latent, %d "
        "mersi, %d tremuli; ambulans: %d quadra, %d mersa, %d saltus, "
        "latet ad summum %.2f s\n", e.loci, e.vetera, e.caeci, e.mersi,
        e.tremuli, e.quadra, e.mersa, e.saltus, (duplex)e.longissime);
    CREDO_VERUM(e.loci > M);
    CREDO_AEQUALIS_S32(e.caeci, ZEPHYRUM);
    CREDO_AEQUALIS_S32(e.mersi, ZEPHYRUM);
    CREDO_AEQUALIS_S32(e.tremuli, ZEPHYRUM);
    CREDO_AEQUALIS_S32(e.mersa, ZEPHYRUM);
    CREDO_VERUM(e.longissime < 0.5f);
}


/* ==================================================
 * Oculus vicorum: ab omni ianua nec nimis prope nec nimis praeruptus
 * ================================================== */

nomen structura {
    s32 loci;
    s32 propiores;     /* infra 3.8 unitates */
    s32 praerupti;     /* supra 48 gradus */
    s32 mersi;
    s32 tecti;         /* pictor excidit */
    s32 celati;        /* tegitur, nec velum plenum est */
    s32 saltus;        /* ultra 0.6 unitatis relative ad personam */
    f32 propissimus;
    f32 praeruptissimus;
    f32 summa_distantiae;
    f32 summa_anguli;
    f32 maximus;
} VicusCensus;

interior vacuum
_vicum_metiri (
              MundusLusor* l,
    constans StatuaOculus* o,
              VicusCensus* v)
{
    f32 x      = o->locus.x - l->corpus.x;
    f32 y      = o->locus.y - l->corpus.y - l->forma.altitudo
        * MUNDUS_OCULI_SCOPUS;
    f32 z      = o->locus.z - l->corpus.z;
    f32 longa  = (f32)sqrt((f64)(x * x + y * y + z * z));
    f32 angulus = (f32)(atan2((f64)y, sqrt((f64)(x * x + z * z)))
        * 57.29577951308232);

    v->loci++;
    v->propiores += longa < 3.8f;
    v->praerupti += angulus > 48.0f;
    v->propissimus      = longa < v->propissimus ? longa
        : v->propissimus;
    v->praeruptissimus  = angulus > v->praeruptissimus ? angulus
        : v->praeruptissimus;
    v->summa_distantiae  += longa;
    v->summa_anguli      += angulus;
    v->mersi             += _oculum_iudicare(l, o) == II;
    v->tecti             += l->oculi_velum > 0.0f;
    v->celati           += _oculum_iudicare(l, o) == I
        && l->oculi_velum < 1.0f;
}

interior vacuum
_vicum_scribere (
       constans character* titulus,
     constans VicusCensus* v)
{
    f32 n = (f32)(v->loci ? v->loci : I);

    imprimere("vicus %s: %d; distantia media %.2f minima %.2f (%d "
        "infra 3.8); angulus medius %.0f summus %.0f (%d supra 48); %d "
        "mersi; %d excisi, %d quadra celata; %d saltus, maximus %.2f\n",
        titulus, v->loci, (duplex)(v->summa_distantiae / n),
        (duplex)v->propissimus, v->propiores,
        (duplex)(v->summa_anguli / n), (duplex)v->praeruptissimus,
        v->praerupti, v->mersi, v->tecti, v->celati, v->saltus,
        (duplex)v->maximus);
}

interior vacuum
_sectio_vicus (
    CredoContextus* c)
{
    VicusCensus foris;      /* post ianuam, gyro secundum viam */
    VicusCensus stans;      /* ante ianuam, omnes gyri */
    VicusCensus ambulans;
    VicusCensus vertens;    /* oculus manu circumductus */
            i32 semen;

    (vacuum)c;
    memset(&foris, ZEPHYRUM, magnitudo(foris));
    foris.propissimus  = 1000.0f;
    stans              = ambulans = vertens = foris;
    per (semen = I; semen <= OPPIDA_VISA; semen++)
    {
              Piscina* piscina = piscina_generare_dynamicum("vicus",
                  I << XXII);
        OppidumPlenum plenum;
          MundusLusor l;
         StatuaOculus o;
         StatuaOculus p;
                  s32 k;
                  s32 g;
                  s32 n;

        si (!_plenum_parare(piscina, semen, &plenum))
        {
            CREDO_VERUM(FALSUM);
            piscina_destruere(piscina);
            redde;
        }
        mundus_lusor_initiare(&l, NIHIL);
        l.forma.altitudo        = ALTITUDO_LUSORIS;
        l.corpus.radius         = MUNDUS_CORPORIS_RADIUS;
        l.mundus.solum          = &plenum.solum;
        l.mundus.corpora        = &l.corpus;
        l.mundus.corporum       = I;
        l.oculus_liber          = VERUM;
        l.mores.oculus_vicorum  = VERUM;
        per (k = ZEPHYRUM; k < plenum.rete->ianuarum; k++)
        {
            constans OppidumRetisIanua* q = &plenum.rete->ianuae[k];
                      MundusOculiSitus  situs;
                                   f32  d_x = (f32)q->d_x
                                       / (f32)OPPIDUM_RETIS_DIRECTIO;
                                   f32 d_z = (f32)q->d_z
                                       / (f32)OPPIDUM_RETIS_DIRECTIO;
                                   f32 a[III];

            oppidum_retis_locus(plenum.locus, q->x, q->y, q->z, a);
            si (   !mundus_corpus_ponere(&l.mundus, &l.corpus,
                       a[ZEPHYRUM] + d_x * 1.5f, a[II] + d_z * 1.5f)
                && !mundus_corpus_ponere(&l.mundus, &l.corpus,
                       a[ZEPHYRUM] + d_x * 0.8f, a[II] + d_z * 0.8f))
            {
                perge;
            }
            situs = mundus_oculi_situs((f32)(atan2(-(f64)d_x, (f64)d_z)
                * 57.29577951308232));
            situs.gyrus    += situs.gyrus < 0.0f ? 360.0f : 0.0f;
            l.oculi_gyrus  = mundus_oculi_gyrus_liber(&l.mundus,
                ZEPHYRUM, l.forma.altitudo, &situs);
            l.oculi_locatus = FALSUM;
            per (n = ZEPHYRUM; n < XXX; n++)
            {
                mundus_lusor_oculum_curare(&l, 1.0f / 60.0f);
            }
            (vacuum)mundus_lusor_oculum_ponere(&l, &o);
            _vicum_metiri(&l, &o, &foris);
            per (g = ZEPHYRUM; g < GYRI; g++)
            {
                l.oculi_gyrus    = 45.0f * (f32)g;
                l.oculi_locatus  = FALSUM;
                /* ubi QUIESCIT: arcus circum personam ad III s durat */
                per (n = ZEPHYRUM; n < CCC; n++)
                {
                    mundus_lusor_oculum_curare(&l, 1.0f / 60.0f);
                }
                (vacuum)mundus_lusor_oculum_ponere(&l, &o);
                n = stans.praerupti;
                _vicum_metiri(&l, &o, &stans);
                si (stans.praerupti != n)
                {
                    imprimere("vicus PRAECEPS semen %u ad %.2f %.2f "
                        "%.2f gyrus %.0f (petitus %.0f): oculus %.1f "
                        "%.1f %.1f, electio %d elatio %.0f distantia "
                        "%.1f, arcus %d s %d p %.2f, impedita %.2f\n",
                        semen, (duplex)l.corpus.x, (duplex)l.corpus.y,
                        (duplex)l.corpus.z, (duplex)l.oculi_gyrus,
                        45.0 * (f64)g, (duplex)(o.locus.x
                            - l.corpus.x), (duplex)(o.locus.y
                            - l.corpus.y), (duplex)(o.locus.z
                            - l.corpus.z),
                        l.oculi_electio.valet ? I : ZEPHYRUM,
                        (duplex)l.oculi_electio.elatio,
                        (duplex)l.oculi_electio.distantia,
                        l.oculi_arcus.valet ? I : ZEPHYRUM,
                        l.oculi_arcus.segmentum,
                        (duplex)l.oculi_arcus.pars,
                        (duplex)l.oculi_impedita);
                }
            }
            /* circumductus: 120 gradus per secundam */
            per (n = ZEPHYRUM; n < CLXXX; n++)
            {
                f32 motus;

                p              = o;
                l.oculi_gyrus  = 315.0f + 2.0f * (f32)n;
                l.oculi_gyrus -= l.oculi_gyrus >= 360.0f ? 360.0f
                    : 0.0f;
                mundus_lusor_oculum_curare(&l, 1.0f / 60.0f);
                (vacuum)mundus_lusor_oculum_ponere(&l, &o);
                _vicum_metiri(&l, &o, &vertens);
                motus           = _oculi_motus(&o, &p, 0.0f, 0.0f);
                vertens.saltus  += motus > 0.6f;
                vertens.maximus  = motus > vertens.maximus ? motus
                    : vertens.maximus;
            }
        }
        per (k = ZEPHYRUM; k < plenum.rete->iterum; k++)
        {
            constans OppidumRetisIter* i = &plenum.rete->itinera[k];
                                  f32  a[III];
                                  f32  b[III];
                                  f32  longa;

            oppidum_retis_locus(plenum.locus,
                plenum.rete->puncta[i->a].x,
                plenum.rete->puncta[i->a].y,
                plenum.rete->puncta[i->a].z, a);
            oppidum_retis_locus(plenum.locus,
                plenum.rete->puncta[i->b].x,
                plenum.rete->puncta[i->b].y,
                plenum.rete->puncta[i->b].z, b);
            si (   a[ZEPHYRUM] < plenum.solum.origo_x + 10.0f
                || a[ZEPHYRUM] > plenum.solum.origo_x + 150.0f)
            {
                perge;
            }
            longa = (f32)sqrt((f64)((b[ZEPHYRUM] - a[ZEPHYRUM])
                * (b[ZEPHYRUM] - a[ZEPHYRUM]) + (b[II] - a[II])
                * (b[II] - a[II]))) + 0.001f;
            per (g = ZEPHYRUM; g < GYRI; g++)
            {
                f32 u;
                f32 prior_x  = 0.0f;
                f32 prior_z  = 0.0f;
                b32 prima    = VERUM;

                l.oculi_gyrus    = 45.0f * (f32)g;
                l.oculi_locatus  = FALSUM;
                per (u = 0.0f; u < longa; u += CELERITAS / 60.0f)
                {
                    f32 motus;

                    si (!mundus_lusor_ponere(&l, a[ZEPHYRUM]
                        + (b[ZEPHYRUM] - a[ZEPHYRUM]) * u / longa, a[II]
                        + (b[II] - a[II]) * u / longa))
                    {
                        perge;
                    }
                    p = o;
                    mundus_lusor_oculum_curare(&l, 1.0f / 60.0f);
                    (vacuum)mundus_lusor_oculum_ponere(&l, &o);
                    _vicum_metiri(&l, &o, &ambulans);
                    motus = prima ? 0.0f : _oculi_motus(&o, &p,
                        l.corpus.x - prior_x, l.corpus.z - prior_z);
                    ambulans.saltus  += motus > 0.6f;
                    ambulans.maximus  = motus > ambulans.maximus
                        ? motus : ambulans.maximus;
                    prima    = FALSUM;
                    prior_x  = l.corpus.x;
                    prior_z  = l.corpus.z;
                }
            }
        }
        piscina_destruere(piscina);
    }
    _vicum_scribere("foris", &foris);
    _vicum_scribere("stans", &stans);
    _vicum_scribere("vertens", &vertens);
    _vicum_scribere("ambulans", &ambulans);
    CREDO_VERUM(foris.loci > C);
    CREDO_AEQUALIS_S32(foris.mersi + stans.mersi + vertens.mersi
        + ambulans.mersi, ZEPHYRUM);
    CREDO_AEQUALIS_S32(foris.propiores, ZEPHYRUM);
    CREDO_AEQUALIS_S32(foris.praerupti, ZEPHYRUM);
    CREDO_AEQUALIS_S32(stans.propiores, ZEPHYRUM);
    CREDO_AEQUALIS_S32(stans.praerupti, ZEPHYRUM);
}


/* ==================================================
 * Motus oculi: a quadro ad quadrum. Persona metas MUNDI petit (non
 * baculum fixum), ergo eo pervenit quocumque oculus spectet
 * ================================================== */

#define MOTUS_CELERITATIS    30.0f    /* unitates per s, ad personam */
#define MOTUS_VERSIONIS      260.0f   /* gradus per s */
#define MOTUS_METAE          0.6f
#define MOTUS_PROPIOR        2.5f
#define PICTURAE_LATITUDO    XII
#define PICTURAE_ALTITUDO    VII
#define PICTURAE_GRADUS      0.3f
/* paries schirmam tegens: quantum parti schirmae in LX parte secundae
 * addi licet */
#define PICTURAE_SALTUS      0.2f
#define PICTURAE_RARI        XV
#define PICTURAE_MAXIMUM     0.4f

nomen enumeratio {
    ITINERUM_VIAE = ZEPHYRUM,
    ITINERUM_IANUAE,
    ITINERUM_TECTA,
    ITINERUM_BACULI,
    ITINERUM_GENERA
} ItinerumGenus;

nomen structura {
    s32 quadra;
    s32 saltus;
    s32 torsiones;
    s32 mersi;
    s32 celati;         /* persona tegitur, velo non pleno */
    s32 sectiones;      /* sub caligine */
    s32 arcus;
    f32 celerrima;
    f32 torta;
    f32 locus[IV];      /* pessimi: x z gyrus semen */
    s32 propiores;
    f32 propissimus;    /* a scopo */
    f32 propissimi[III];
    s32 insilientes;    /* paries uno quadro schirmam implet */
    f32 insiliens;      /* maximus, pars schirmae */
    f32 insilientis[III];
    f64 tecta;          /* summa partium */
} MotusCensus;

nomen structura {
              MundusLusor  l;
             StatuaOculus  o;
                      i32  sors;
                      b32  inaequale;
    b32 quies;           /* murus IUXTA oculum solus: latera viae
                          * procul stanti legitima sunt */
                      b32  primum;
              MotusCensus* census;
                      i32  semen;
                      s32  prolata;
                      s32  sectae;
                      s32  genus;
    constans OppidumLocus* locus;
          OppidumCedentes  cedentes;
                      f32  tecta;      /* quadri prioris */
                      s32  picta;
                      s32  itinera;
} MotusCursus;

interior f32
_angulus_brevis (
    f32 d)
{
    d -= d > 180.0f ? 360.0f : 0.0f;
    d += d < -180.0f ? 360.0f : 0.0f;
    redde d < 0.0f ? -d : d;
}

/* PICTURA: pars schirmae (0 .. 1) quam paries inter oculum et personam
 * tegit, domo cedente deducta quantum evanuit. Radii per schirmam
 * sparguntur; eadem geometria qua umbrator domos excidit */
#define IUXTA_OCULUM  2.5f

interior f32
_pars_tecta (
           constans MundusLusor* l,
          constans StatuaOculus* o,
          constans OppidumLocus* locus,
       constans OppidumCedentes* c,
                            f32  longissime)
{
    constans MundusSolum* solum = l->mundus.solum;
    f32 anguli[OPPIDUM_CEDENTES][VIII];
    f32 plana[OPPIDUM_CEDENTES][III];
    b32 adsunt[OPPIDUM_CEDENTES];
    f32 g      = o->gyrus * STEREOMETRIA_PI / 180.0f;
    f32 i      = o->inclinatio * STEREOMETRIA_PI / 180.0f;
    f32 s_g    = (f32)sin((f64)g);
    f32 c_g    = (f32)cos((f64)g);
    f32 s_i    = (f32)sin((f64)i);
    f32 c_i    = (f32)cos((f64)i);
    f32 semi   = (f32)tan((f64)(o->campus * STEREOMETRIA_PI / 360.0f));
    f32 d_x    = l->corpus.x - o->locus.x;
    f32 d_y    = l->corpus.y - o->locus.y;
    f32 d_z    = l->corpus.z - o->locus.z;
    f32 summa  = 0.0f;
    f32 finis;
    s32 a;
    s32 b;
    s32 n;
    i32 k;

    finis = (f32)sqrt((f64)(d_x * d_x + d_y * d_y + d_z * d_z))
        * 0.75f;
    finis = finis > longissime ? longissime : finis;
    per (k = ZEPHYRUM; k < OPPIDUM_CEDENTES; k++)
    {
        adsunt[k] = oppidum_cedentem_describere(c, locus, k, anguli[k],
            plana[k]);
    }
    per (a = ZEPHYRUM; a < PICTURAE_LATITUDO; a++)
    {
        per (b = ZEPHYRUM; b < PICTURAE_ALTITUDO; b++)
        {
            f32 u = (((f32)a + 0.5f) / (f32)PICTURAE_LATITUDO * 2.0f
                - 1.0f) * semi * 16.0f / 9.0f;
            f32 v = (((f32)b + 0.5f) / (f32)PICTURAE_ALTITUDO * 2.0f
                - 1.0f) * semi;
            /* ante, dextrorsum, sursum; inclinatio deorsum */
            f32 ante   = c_i + v * s_i;
            f32 r_x    = s_g * ante + c_g * u;
            f32 r_z    = -c_g * ante + s_g * u;
            f32 r_y    = v * c_i - s_i;
            f32 prior  = o->locus.y;
            f32 tegit  = 0.0f;

            per (n = I; (f32)n * PICTURAE_GRADUS < finis
                && tegit < 0.999f; n++)
            {
                f32 t      = (f32)n * PICTURAE_GRADUS;
                f32 x      = o->locus.x + r_x * t;
                f32 y      = o->locus.y + r_y * t;
                f32 z      = o->locus.z + r_z * t;
                f32 h      = 0.0f;
                f32 manet  = 1.0f;

                si (   !(mundus_solum_summum(solum, x, z, &h)
                           && y < h)
                    && !(mundus_solum_lamina(solum, x, z, &h)
                        && (prior < h) != (y < h)))
                {
                    prior = y;
                    perge;
                }
                prior = y;
                per (k = ZEPHYRUM; k < OPPIDUM_CEDENTES; k++)
                {
                    b32 intus = adsunt[k] && y > plana[k][ZEPHYRUM] * x
                        + plana[k][I] * z + plana[k][II];
                    s32 m;

                    per (m = ZEPHYRUM; intus && m < IV; m++)
                    {
                        constans f32* p = &anguli[k][m * II];
                        constans f32* q = &anguli[k][((m + I) & III)
                            * II];

                        intus = (q[ZEPHYRUM] - p[ZEPHYRUM]) * (z - p[I])
                            - (q[I] - p[I]) * (x - p[ZEPHYRUM])
                            >= 0.0f;
                    }
                    si (intus)
                    {
                        manet = 1.0f - c->vires[k];
                    }
                }
                tegit = manet > tegit ? manet : tegit;
            }
            summa += tegit;
        }
    }
    redde summa / (f32)(PICTURAE_LATITUDO * PICTURAE_ALTITUDO);
}

/* quadrum unum; meta NIHIL: baculus ut est */
interior vacuum
_motum_gradi (
      MotusCursus* m,
     constans f32* meta)
{
     MotusCensus* q          = m->census;
    StatuaOculus  p          = m->o;
             f32  x          = m->l.corpus.x;
             f32  y          = m->l.corpus.y;
             f32  z          = m->l.corpus.z;
             f32  secundae   = 1.0f / 60.0f;
             i32  sectiones  = m->l.oculi_sectiones;
             i32  arcus      = m->l.oculi_arcuum;
             s32  iudicium;
             f32  celeritas;
             f32  versio;
             f32  tecta;
             f32  crevit;
             f32  d_x;
             f32  d_y;
             f32  d_z;

    si (m->inaequale)
    {
        /* VIII .. XXXIX ms, ut in ludo vero */
        m->sors   = m->sors * 1103515245u + 12345u;
        secundae  = (f32)(8u + ((m->sors >> XVI) & XXXI)) / 1000.0f;
    }
    si (meta)
    {
        f32 a        = m->l.oculi_gyrus * STEREOMETRIA_PI / 180.0f;
        f32 cosinus  = (f32)cos((f64)a);
        f32 sinus    = (f32)sin((f64)a);
        f32 longa;

        d_x = meta[ZEPHYRUM] - x;
        d_z = meta[I] - z;
        longa = (f32)sqrt((f64)(d_x * d_x + d_z * d_z)) + 0.001f;
        m->l.manus_dextrorsum = (d_x * cosinus + d_z * sinus) / longa;
        m->l.manus_sursum = (d_x * sinus - d_z * cosinus) / longa;
    }
    mundus_lusor_gradi(&m->l, secundae);
    mundus_lusor_oculum_curare(&m->l, secundae);
    (vacuum)mundus_lusor_oculum_ponere(&m->l, &m->o);
    oppidum_cedentes_curare(&m->cedentes, m->locus, m->l.mundus.solum,
        m->o.locus, &m->l.corpus, m->l.forma.altitudo, secundae);
    tecta         = _pars_tecta(&m->l, &m->o, m->locus, &m->cedentes,
        m->quies ? IUXTA_OCULUM : 1000.0f);
    crevit        = tecta - m->tecta;
    m->tecta      = tecta;
    q->sectiones  += (s32)(m->l.oculi_sectiones - sectiones);
    q->arcus      += (s32)(m->l.oculi_arcuum - arcus);
    si (m->l.oculi_sectiones != sectiones && m->sectae < X)
    {
        m->sectae++;
        imprimere("motus: SECTIO semen %u ad %.2f %.2f %.2f genus %d: "
            "oculus %.1f %.1f %.1f <- %.1f %.1f %.1f gyrus %.0f elatio "
            "%.0f distantia %.1f\n", m->semen, (duplex)x, (duplex)y,
            (duplex)z, m->genus, (duplex)(m->o.locus.x
                - m->l.corpus.x), (duplex)(m->o.locus.y
                - m->l.corpus.y), (duplex)(m->o.locus.z
                - m->l.corpus.z), (duplex)(p.locus.x - x),
            (duplex)(p.locus.y - y), (duplex)(p.locus.z - z),
            (duplex)m->l.oculi_gyrus,
            (duplex)m->l.oculi_electio.elatio,
            (duplex)m->l.oculi_electio.distantia);
    }
    si (m->primum || m->l.oculi_sectiones != sectiones)
    {
        m->primum = FALSUM;
        redde;
    }
    d_x = m->o.locus.x - p.locus.x - (m->l.corpus.x - x);
    d_y = m->o.locus.y - p.locus.y - (m->l.corpus.y - y);
    d_z = m->o.locus.z - p.locus.z - (m->l.corpus.z - z);
    celeritas  = (f32)sqrt((f64)(d_x * d_x + d_y * d_y + d_z * d_z))
        / secundae;
    /* persona cadit, oculus supra tectum manet: motus personae est */
    d_x = m->o.locus.x - p.locus.x;
    d_y = m->o.locus.y - p.locus.y;
    d_z = m->o.locus.z - p.locus.z;
    versio     = (f32)sqrt((f64)(d_x * d_x + d_y * d_y + d_z * d_z))
        / secundae;
    celeritas  = versio < celeritas ? versio : celeritas;
    d_x        = _angulus_brevis(m->o.gyrus - p.gyrus);
    d_y        = m->o.inclinatio - p.inclinatio;
    versio     = (f32)sqrt((f64)(d_x * d_x + d_y * d_y)) / secundae;
    iudicium   = _oculum_iudicare(&m->l, &m->o);
    q->quadra++;
    q->tecta        += (f64)tecta;
    crevit          /= secundae * 60.0f > 1.0f ? secundae * 60.0f
        : 1.0f;
    q->insilientes  += crevit > PICTURAE_SALTUS;
    si (crevit > PICTURAE_SALTUS && m->picta < VI)
    {
        m->picta++;
        imprimere("motus: PARIES semen %u ad %.2f %.2f %.2f genus %d: "
            "%.2f + %.2f; oculus %.1f %.1f %.1f gyrus %.0f incl %.0f "
            "vires %.2f %.2f %.2f\n", m->semen, (duplex)x, (duplex)y,
            (duplex)z, m->genus, (duplex)(tecta - crevit),
            (duplex)crevit, (duplex)(m->o.locus.x - m->l.corpus.x),
            (duplex)(m->o.locus.y - m->l.corpus.y),
            (duplex)(m->o.locus.z - m->l.corpus.z),
            (duplex)m->o.gyrus, (duplex)m->o.inclinatio,
            (duplex)m->cedentes.vires[ZEPHYRUM],
            (duplex)m->cedentes.vires[I],
            (duplex)m->cedentes.vires[II]);
    }
    si (crevit > q->insiliens)
    {
        q->insiliens              = crevit;
        q->insilientis[ZEPHYRUM]  = x;
        q->insilientis[I]         = z;
        q->insilientis[II]        = (f32)m->semen;
    }
    d_x        = m->o.locus.x - m->l.corpus.x;
    d_y        = m->o.locus.y - m->l.corpus.y - m->l.forma.altitudo
        * MUNDUS_OCULI_SCOPUS;
    d_z           = m->o.locus.z - m->l.corpus.z;
    d_x           = (f32)sqrt((f64)(d_x * d_x + d_y * d_y + d_z * d_z));
    q->propiores  += d_x < MOTUS_PROPIOR;
    si (q->quadra == I || d_x < q->propissimus)
    {
        q->propissimus           = d_x;
        q->propissimi[ZEPHYRUM]  = x;
        q->propissimi[I]         = z;
        q->propissimi[II]        = (f32)m->semen;
    }
    q->saltus     += celeritas > MOTUS_CELERITATIS;
    q->torsiones  += versio > MOTUS_VERSIONIS;
    q->mersi      += iudicium == II;
    q->celati     += iudicium == I && m->l.oculi_velum < 1.0f;
    si (   (celeritas > MOTUS_CELERITATIS || versio > MOTUS_VERSIONIS)
        && m->prolata < IV)
    {
        m->prolata++;
        imprimere("motus: semen %u ad %.2f %.2f %.2f: %.0f u/s, %.0f "
            "gradus/s; oculus %.1f %.1f %.1f <- %.1f %.1f %.1f; "
            "distantia %.1f arcus %d valet %d s %d p %.2f g %.0f %.0f "
            "e %.0f %.0f %.0f d %.1f %.1f %.1f motus %.2f %.2f %.2f\n",
            m->semen, (duplex)x,
            (duplex)y, (duplex)z, (duplex)celeritas, (duplex)versio,
            (duplex)(m->o.locus.x - m->l.corpus.x),
            (duplex)(m->o.locus.y - m->l.corpus.y),
            (duplex)(m->o.locus.z - m->l.corpus.z),
            (duplex)(p.locus.x - x), (duplex)(p.locus.y - y),
            (duplex)(p.locus.z - z), (duplex)m->l.oculi_distantia,
            m->l.oculi_arcus.valet ? I : ZEPHYRUM,
            m->l.oculi_electio.valet ? I : ZEPHYRUM,
            m->l.oculi_arcus.segmentum, (duplex)m->l.oculi_arcus.pars,
            (duplex)m->l.oculi_arcus.gyri[ZEPHYRUM],
            (duplex)m->l.oculi_arcus.gyri[III],
            (duplex)m->l.oculi_arcus.anguli[ZEPHYRUM],
            (duplex)m->l.oculi_arcus.anguli[I],
            (duplex)m->l.oculi_arcus.anguli[III],
            (duplex)m->l.oculi_arcus.distantiae[ZEPHYRUM],
            (duplex)m->l.oculi_arcus.distantiae[I],
            (duplex)m->l.oculi_arcus.distantiae[III],
            (duplex)(m->l.corpus.x - x), (duplex)(m->l.corpus.y - y),
            (duplex)(m->l.corpus.z - z));
    }
    q->torta = versio > q->torta ? versio : q->torta;
    si (celeritas > q->celerrima)
    {
        q->celerrima        = celeritas;
        q->locus[ZEPHYRUM]  = x;
        q->locus[I]         = z;
        q->locus[II]        = m->l.oculi_gyrus;
        q->locus[III]       = (f32)m->semen;
    }
}

/* ad metam ire; FALSUM si non pervenit (haeret) */
interior b32
_ad_metam (
    MotusCursus* m,
            f32  x,
            f32  z,
            s32  quadra)
{
    f32 meta[II];
    s32 k;

    meta[ZEPHYRUM]  = x;
    meta[I]         = z;
    per (k = ZEPHYRUM; k < quadra; k++)
    {
        f32 d_x = m->l.corpus.x - x;
        f32 d_z = m->l.corpus.z - z;

        si (d_x * d_x + d_z * d_z < MOTUS_METAE * MOTUS_METAE)
        {
            redde VERUM;
        }
        _motum_gradi(m, meta);
    }
    redde FALSUM;
}

interior b32
_motum_locare (
    MotusCursus* m,
            f32  x,
            f32  z,
            f32  gyrus)
{
    m->l.oculi_gyrus       = gyrus < 0.0f ? gyrus + 360.0f : gyrus;
    m->l.oculi_locatus     = FALSUM;
    m->l.oculi_elatio      = 0.0f;
    m->primum              = VERUM;
    m->l.manus_dextrorsum  = 0.0f;
    m->l.manus_sursum      = 0.0f;
    redde mundus_corpus_ponere(&m->l.mundus, &m->l.corpus, x, z);
}

/* baculus fixus, ut -ficta: rem ipsam laptop invenit */
interior vacuum
_baculos_agere (
       MotusCursus* m,
      constans f32* partes,     /* x y secundae */
               s32  numerus)
{
    s32 k;
    s32 n;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        m->l.manus_dextrorsum  = partes[k * III];
        m->l.manus_sursum      = partes[k * III + I];
        per (n = ZEPHYRUM; n < (s32)(partes[k * III + II] * 60.0f); n++)
        {
            _motum_gradi(m, NIHIL);
        }
    }
}

interior vacuum
_retis_metam (
    constans OppidumPlenum* plenum,
                       s32  punctum,
                       f32* p)
{
    oppidum_retis_locus(plenum->locus, plenum->rete->puncta[punctum].x,
        plenum->rete->puncta[punctum].y,
        plenum->rete->puncta[punctum].z, p);
}

interior vacuum
_motus_viarum (
               MotusCursus* m,
    constans OppidumPlenum* plenum,
                        s8* vices,
                       s32* haesit)
{
    constans OppidumRete* r = plenum->rete;
                     f32  p[III];
                     s32  hic   = ZEPHYRUM;
                     s32  restat;
                     s32  k;

    /* itinera omnia utroque sensu: minime trita praeferuntur */
    memset(vices, ZEPHYRUM, (memoriae_index)(r->iterum * II));
    /* itinera quae extra solum probationis exeunt praetereuntur */
    per (k = ZEPHYRUM; k < r->iterum; k++)
    {
        f32 y;
        f32 b[III];

        _retis_metam(plenum, r->itinera[k].a, p);
        _retis_metam(plenum, r->itinera[k].b, b);
        si (   !mundus_solum_summum(&plenum->solum, p[ZEPHYRUM], p[II],
                   &y)
            || !mundus_solum_summum(&plenum->solum, b[ZEPHYRUM], b[II],
                   &y))
        {
            vices[k * II]      = I;
            vices[k * II + I]  = I;
        }
        alioquin
        {
            m->itinera += II;
        }
    }
    _retis_metam(plenum, hic, p);
    (vacuum)_motum_locare(m, p[ZEPHYRUM], p[II], 90.0f);
    per (restat = r->iterum * VIII; restat > ZEPHYRUM; restat--)
    {
        constans OppidumRetisPunctum* v        = &r->puncta[hic];
                                 s32  optimum  = -I;
                                 s32  minimum  = CXXVII;
                                 s32  illic;

        per (k = ZEPHYRUM; k < v->numerus; k++)
        {
            s32 i = r->vicini[v->primus + k];
            s32 sensus = i * II + (r->itinera[i].a
                == hic ? ZEPHYRUM : I);

            si ((s32)vices[sensus] < minimum)
            {
                minimum = (s32)vices[sensus];
                optimum = sensus;
            }
        }
        si (optimum < ZEPHYRUM || minimum > ZEPHYRUM)
        {
            /* hic nihil novi: ad iter nondum tritum transfertur */
            per (k = ZEPHYRUM; k < r->iterum * II && vices[k]; k++)
            {
            }
            si (k >= r->iterum * II)
            {
                frange;
            }
            optimum  = k;
            hic      = (k & I) ? r->itinera[k / II].b
                : r->itinera[k / II].a;
            _retis_metam(plenum, hic, p);
            (vacuum)_motum_locare(m, p[ZEPHYRUM], p[II],
                45.0f * (f32)(k % VIII));
        }
        vices[optimum]++;
        illic = (optimum & I) ? r->itinera[optimum / II].a
            : r->itinera[optimum / II].b;
        _retis_metam(plenum, illic, p);
        /* una ex tribus cursu */
        m->l.cursus_manus = restat % III == ZEPHYRUM;
        si (!_ad_metam(m, p[ZEPHYRUM], p[II], CD))
        {
            (*haesit)++;
            si (*haesit <= XVI)
            {
                imprimere("motus: HAERET semen %u iter %d ad %.2f %.2f "
                    "%.2f, meta %.2f %.2f %.2f\n", m->semen,
                    optimum / II, (duplex)m->l.corpus.x,
                    (duplex)m->l.corpus.y, (duplex)m->l.corpus.z,
                    (duplex)p[ZEPHYRUM], (duplex)p[I], (duplex)p[II]);
            }
            (vacuum)_motum_locare(m, p[ZEPHYRUM], p[II],
                m->l.oculi_gyrus);
        }
        hic = illic;
    }
    m->l.cursus_manus = FALSUM;
}

interior vacuum
_sectio_motus (
    CredoContextus* c)
{
    hic_manens constans character* constans TITULI[ITINERUM_GENERA] = {
        "viae", "ianuae", "tecta", "baculi" };
    hic_manens constans f32 VIA[] = { 0.0f, 0.0f, 3.0f, 0.0f, 1.0f,
        14.0f };
    hic_manens constans f32 DOMUS[] = { 0.0f, 0.0f, 5.0f, -1.0f, 0.0f,
        2.5f, 0.0f, 0.0f, 2.0f, 0.0f, -1.0f, 5.0f };
    MotusCensus census[II][ITINERUM_GENERA];
            s32 haesit   = ZEPHYRUM;
            s32 itinera  = ZEPHYRUM;
            i32 semen;
            s32 modus;
            s32 g;

    (vacuum)c;
    memset(census, ZEPHYRUM, magnitudo(census));
    per (semen = I; semen <= OPPIDA_VISA; semen++)
    {
              Piscina* piscina = piscina_generare_dynamicum("motus",
                  I << XXII);
        OppidumPlenum  plenum;
          MotusCursus  m;
                   s8* vices;

        si (!_plenum_parare(piscina, semen, &plenum))
        {
            CREDO_VERUM(FALSUM);
            piscina_destruere(piscina);
            redde;
        }
        vices = (s8*)piscina_allocare(piscina,
            (memoriae_index)(plenum.rete->iterum * II + I));
        memset(&m, ZEPHYRUM, magnitudo(m));
        mundus_lusor_initiare(&m.l, NIHIL);
        m.semen                   = semen;
        m.sors                    = semen;
        m.l.forma.altitudo        = ALTITUDO_LUSORIS;
        m.l.corpus.radius         = MUNDUS_CORPORIS_RADIUS;
        m.l.mundus.solum          = &plenum.solum;
        m.l.mundus.corpora        = &m.l.corpus;
        m.l.mundus.corporum       = I;
        m.l.oculus_liber          = VERUM;
        m.l.mores.oculus_vicorum  = VERUM;
        m.locus                   = plenum.locus;
        per (modus = ZEPHYRUM; modus < II; modus++)
        {
            f32 p[III];
            f32 q[III];
            s32 k;

            m.inaequale  = modus == I;
            m.census     = &census[modus][ITINERUM_VIAE];
            m.genus      = (s32)ITINERUM_VIAE;
            _motus_viarum(&m, &plenum, vices, &haesit);
            /* e ianuis et in ianuas */
            m.census  = &census[modus][ITINERUM_IANUAE];
            m.genus   = (s32)ITINERUM_IANUAE;
            per (k = ZEPHYRUM; k < plenum.rete->ianuarum; k++)
            {
                constans OppidumRetisIanua* i =
                    &plenum.rete->ianuae[k];
                f32 d_x = (f32)i->d_x / (f32)OPPIDUM_RETIS_DIRECTIO;
                f32 d_z = (f32)i->d_z / (f32)OPPIDUM_RETIS_DIRECTIO;

                oppidum_retis_locus(plenum.locus, i->x, i->y, i->z, p);
                p[ZEPHYRUM]  += d_x * 0.8f;
                p[II]        += d_z * 0.8f;
                si (!_motum_locare(&m, p[ZEPHYRUM], p[II],
                    (f32)(atan2((f64)d_x, -(f64)d_z)
                        * 57.29577951308232)))
                {
                    perge;
                }
                _retis_metam(&plenum, i->punctum, q);
                (vacuum)_ad_metam(&m, q[ZEPHYRUM], q[II], CC);
                (vacuum)_ad_metam(&m, p[ZEPHYRUM], p[II], CC);
            }
            /* e tectis in viam proximam, et sub tecto quietus */
            m.census  = &census[modus][ITINERUM_TECTA];
            m.genus   = (s32)ITINERUM_TECTA;
            per (k = ZEPHYRUM; k < plenum.rete->ianuarum; k++)
            {
                constans OppidumRetisIanua* i =
                    &plenum.rete->ianuae[k];
                f32 d_x = (f32)i->d_x / (f32)OPPIDUM_RETIS_DIRECTIO;
                f32 d_z = (f32)i->d_z / (f32)OPPIDUM_RETIS_DIRECTIO;

                oppidum_retis_locus(plenum.locus, i->x, i->y, i->z, p);
                si (!_motum_locare(&m, p[ZEPHYRUM] - d_x * 3.0f, p[II]
                    - d_z * 3.0f, 45.0f * (f32)(k % VIII)))
                {
                    perge;
                }
                _retis_metam(&plenum, i->punctum, q);
                (vacuum)_ad_metam(&m, q[ZEPHYRUM], q[II], CCC);
            }
            si (semen == I)
            {
                m.census  = &census[modus][ITINERUM_BACULI];
            m.genus       = (s32)ITINERUM_BACULI;
                (vacuum)_motum_locare(&m, -34.0f, -117.0f, 95.0f);
                _baculos_agere(&m, VIA, II);
                (vacuum)_motum_locare(&m, 0.0f, -160.0f, 0.0f);
                _baculos_agere(&m, VIA, II);
                (vacuum)_motum_locare(&m, -18.0f, -114.0f, 166.0f);
                _baculos_agere(&m, DOMUS, IV);
            }
        }
        itinera += m.itinera;
        piscina_destruere(piscina);
    }
    per (modus = ZEPHYRUM; modus < II; modus++)
    {
        per (g = ZEPHYRUM; g < (s32)ITINERUM_GENERA; g++)
        {
            constans MotusCensus* q = &census[modus][g];

            imprimere("motus %s, %s: %d quadra; %d saltus (summa %.0f "
                "u/s ad %.1f %.1f gyrus %.0f semen %.0f), %d torsiones "
                "(%.0f gradus/s), %d arcus, %d sectiones; %d mersi, %d "
                "celati; %d propiores (%.1f ad %.1f %.1f semen %.0f)\n",
                TITULI[g], modus ? "tempora inaequalia"
                : "LX per s", q->quadra, q->saltus,
                (duplex)q->celerrima, (duplex)q->locus[ZEPHYRUM],
                (duplex)q->locus[I], (duplex)q->locus[II],
                (duplex)q->locus[III], q->torsiones, (duplex)q->torta,
                q->arcus, q->sectiones, q->mersi, q->celati,
                q->propiores, (duplex)q->propissimus,
                (duplex)q->propissimi[ZEPHYRUM],
                (duplex)q->propissimi[I], (duplex)q->propissimi[II]);
            imprimere("motus pictura %s: paries tegit %.3f; %d "
                "insiliunt, summa %.2f ad %.1f %.1f semen %.0f\n",
                TITULI[g], q->tecta / (f64)(q->quadra ? q->quadra : I),
                q->insilientes, (duplex)q->insiliens,
                (duplex)q->insilientis[ZEPHYRUM],
                (duplex)q->insilientis[I],
                (duplex)q->insilientis[II]);
            /* angulum proxime praeterire licet, sed raro nec multum */
            CREDO_VERUM(q->insilientes <= PICTURAE_RARI);
            CREDO_VERUM(q->insiliens < PICTURAE_MAXIMUM);
            CREDO_AEQUALIS_S32(q->saltus, ZEPHYRUM);
            CREDO_AEQUALIS_S32(q->torsiones, ZEPHYRUM);
            CREDO_AEQUALIS_S32(q->mersi, ZEPHYRUM);
        }
    }
    imprimere("motus: %d itinera non perfecta ex %d\n", haesit,
        itinera);
}

/* POST EXITUM: persona ex ianua egreditur et stat. Ubi oculus
 * quiescit, quantum picturae paries tegit? (Franus et laptop: post
 * domum IX angulus domus partem picturae et pileum tegebat) */
#define QUIETIS_TECTA    0.12f

interior vacuum
_sectio_quies (
    CredoContextus* c)
{
    MotusCensus census;
            s32 loci    = ZEPHYRUM;
            s32 tecti   = ZEPHYRUM;
            f64 summa   = 0.0;
            f32 maxima  = 0.0f;
            i32 semen;

    (vacuum)c;
    memset(&census, ZEPHYRUM, magnitudo(census));
    per (semen = I; semen <= OPPIDA_VISA; semen++)
    {
              Piscina* piscina = piscina_generare_dynamicum("quies",
                  I << XXII);
        OppidumPlenum plenum;
          MotusCursus m;
                  s32 k;

        si (!_plenum_parare(piscina, semen, &plenum))
        {
            CREDO_VERUM(FALSUM);
            piscina_destruere(piscina);
            redde;
        }
        memset(&m, ZEPHYRUM, magnitudo(m));
        mundus_lusor_initiare(&m.l, NIHIL);
        m.semen                   = semen;
        m.sors                    = semen;
        m.census                  = &census;
        m.quies                   = VERUM;
        m.l.forma.altitudo        = ALTITUDO_LUSORIS;
        m.l.corpus.radius         = MUNDUS_CORPORIS_RADIUS;
        m.l.mundus.solum          = &plenum.solum;
        m.l.mundus.corpora        = &m.l.corpus;
        m.l.mundus.corporum       = I;
        m.l.oculus_liber          = VERUM;
        m.l.mores.oculus_vicorum  = VERUM;
        m.locus                   = plenum.locus;
        per (k = ZEPHYRUM; k < plenum.rete->ianuarum * III; k++)
        {
            constans OppidumRetisIanua* i =
                &plenum.rete->ianuae[k / III];
            f32 d_x = (f32)i->d_x / (f32)OPPIDUM_RETIS_DIRECTIO;
            f32 d_z = (f32)i->d_z / (f32)OPPIDUM_RETIS_DIRECTIO;
            f32 p[III];
            f32 q[III];
            s32 n;

            oppidum_retis_locus(plenum.locus, i->x, i->y, i->z, p);
            _retis_metam(&plenum, i->punctum, q);
            /* ex ianua: gressus unus, tres, aut usque ad viam */
            si (!_motum_locare(&m, p[ZEPHYRUM] + d_x * 0.8f, p[II]
                + d_z * 0.8f, (f32)(atan2((f64)d_x, -(f64)d_z)
                    * 57.29577951308232)))
            {
                perge;
            }
            si (k % III == II)
            {
                (vacuum)_ad_metam(&m, q[ZEPHYRUM], q[II], CC);
            }
            alioquin
            {
                f32 longa = k % III == ZEPHYRUM ? 1.6f : 3.0f;

                (vacuum)_ad_metam(&m, p[ZEPHYRUM] + d_x * longa, p[II]
                    + d_z * longa, XL);
            }
            m.l.manus_dextrorsum  = 0.0f;
            m.l.manus_sursum      = 0.0f;
            per (n = ZEPHYRUM; n < CCXL; n++)
            {
                _motum_gradi(&m, NIHIL);
            }
            loci++;
            summa   += (f64)m.tecta;
            maxima  = m.tecta > maxima ? m.tecta : maxima;
            tecti   += m.tecta > QUIETIS_TECTA;
            si (m.tecta > QUIETIS_TECTA)
            {
                imprimere("quies: TEGITUR semen %u ianua %d (%d) ad "
                    "%.2f %.2f %.2f: %.2f; oculus %.1f %.1f %.1f gyrus "
                    "%.0f incl %.0f vires %.2f %.2f %.2f\n", semen,
                    k / III, k % III, (duplex)m.l.corpus.x,
                    (duplex)m.l.corpus.y, (duplex)m.l.corpus.z,
                    (duplex)m.tecta, (duplex)(m.o.locus.x
                        - m.l.corpus.x), (duplex)(m.o.locus.y
                        - m.l.corpus.y), (duplex)(m.o.locus.z
                        - m.l.corpus.z), (duplex)m.o.gyrus,
                    (duplex)m.o.inclinatio,
                    (duplex)m.cedentes.vires[ZEPHYRUM],
                    (duplex)m.cedentes.vires[I],
                    (duplex)m.cedentes.vires[II]);
            }
        }
        piscina_destruere(piscina);
    }
    imprimere("quies: %d loci, %d tecti ultra %.2f, media %.3f, maxima "
        "%.2f\n", loci, tecti, (duplex)QUIETIS_TECTA,
        summa / (f64)(loci ? loci : I), (duplex)maxima);
    CREDO_VERUM(loci > C);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "motus", _sectio_motus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quies", _sectio_quies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vicus", _sectio_vicus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "semina", _sectio_semina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iunctum", _sectio_iunctum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nemo_clausus", _sectio_nemo_clausus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "oculus", _sectio_oculus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "per_culmen", _sectio_per_culmen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sub_subgrunda", _sectio_sub_subgrunda, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "descensus", _sectio_descensus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("oppidum_tecta", SECTIONES);
}
