/* probatio_oppidum_tecta.c - tecta oppidi: corpus in TEGULIS PICTIS
 * stat. Per semina CC cellae soli sub omni tecto cum pictura
 * conferuntur, et sub subgrundis viae patent */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "mundus.h"
#include "mundus_solum.h"
#include "oppidum.h"
#include "oppidum_apparatus.h"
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
#define GRADUS_SCALARUM 0.45f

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
                    f32 e = LATUS_CORPORIS * (f32)i / l;
                    f32 h = _plenum(&t, x - d_z * e, z + dx * e);
                    b32 scandit = h <= pes[i + I] + GRADUS_SCALARUM;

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

hic_manens constans CredoSectio SECTIONES[] = {
    { "semina", _sectio_semina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iunctum", _sectio_iunctum, NIHIL, NIHIL, NIHIL, NIHIL },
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
