/* probatio_harena_semitae.c - via triplex: quies circa oculum versum,
 * impedimenta vitari possunt, motus lateris et demissionis */

#include "latina.h"
#include "credo.h"
#include "harena_semitae.h"
#include "sors.h"
#include <string.h>

#define CELERITAS 12.0f
#define PASSUS    (CELERITAS / 60.0f)
#define SEMINA    C

interior vacuum
_generare (
              i64  semen,
              i32  difficultas,
              b32  docet,
    HarenaSemitae* s)
{
    Sors sors;

    sors_seminare(&sors, semen, VII);
    harena_semitas_generare(&sors, 100.0f, 2.0f, CELERITAS, difficultas,
        docet, s);
}

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
    i32 semen;
    i32 inepti = ZEPHYRUM;
    i32 genera[HARENA_IMPEDIMENTORUM];
    i32 k;

    (vacuum)c;
    memset(genera, ZEPHYRUM, magnitudo(genera));
    per (semen = I; semen <= SEMINA; semen++)
    {
        HarenaSemitae s;
                  f32 modulus;

        _generare((i64)semen, semen % XIII, semen % II, &s);
        CREDO_VERUM(s.ordinum >= VIII);
        CREDO_VERUM(s.ordinum < HARENA_SEMITAE_ORDINES);
        CREDO_VERUM(s.impedimentorum < HARENA_SEMITAE_IMPEDIMENTA);
        CREDO_VERUM(s.glandium >= IX);
        /* oculus versus est et tempus restat antequam quid noceat */
        CREDO_VERUM(harena_semitarum_conversio(&s, s.ordines[ZEPHYRUM].x
            - HARENA_SEMITAE_QUIES * CELERITAS) >= 1.0f);
        CREDO_VERUM(harena_semitarum_apertura(&s, s.ordines[ZEPHYRUM].x
            - HARENA_SEMITAE_QUIES * CELERITAS) >= 1.0f);
        CREDO_VERUM(s.x_clausa - s.ordines[s.ordinum - I].x
            >= CELERITAS * 0.9f);
        CREDO_VERUM(harena_semitarum_conversio(&s, s.x_initii) == 0.0f);
        CREDO_VERUM(harena_semitarum_conversio(&s, s.x_finis) == 0.0f);
        CREDO_VERUM(harena_semitarum_conversio(&s, s.x_clausa) >= 1.0f);
        CREDO_VERUM(harena_semitarum_apertura(&s, s.x_finis - s.versio)
            == 0.0f);
        modulus = (s.x_clausa - s.x_aperta) / HARENA_SEMITAE_MODULUS;
        CREDO_VERUM(modulus == (f32)(i32)modulus);
        per (k = ZEPHYRUM; k < s.impedimentorum; k++)
        {
            genera[s.impedimenta[k].genus]++;
        }
        per (k = I; k < s.ordinum; k++)
        {
            s32 d = s.ordines[k].semita - s.ordines[k - I].semita;

            f32 spatium = s.ordines[k].x - s.ordines[k - I].x;

            /* semita una mutatur; ordines satis distant */
            inepti += d < -I || d > I || spatium <= 0.0f
                || (d && spatium < 0.6f * CELERITAS)
                || (s.ordines[k].actio != HARENA_ORDO_LIBER
                && s.ordines[k - I].actio != HARENA_ORDO_LIBER
                && spatium < 0.75f * CELERITAS);
        }
    }
    CREDO_AEQUALIS_I32(inepti, ZEPHYRUM);
    per (k = ZEPHYRUM; k < HARENA_IMPEDIMENTORUM; k++)
    {
        CREDO_VERUM(genera[k] > C);
    }
}

/* nulla semita sine actione tuta est: alioquin nihil agendum esset */
interior vacuum
_sectio_non_vacat (
    CredoContextus* c)
{
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
        HarenaSemitae s;
                  i32 tactae = ZEPHYRUM;
                  s32 semita;

        _generare((i64)semen, VI, FALSUM, &s);
        per (semita = -I; semita <= I; semita++)
        {
            HarenaSemitaeCorpus corpus;
                            f32 x;
                            i32 tacta = ZEPHYRUM;

            memset(&corpus, ZEPHYRUM, magnitudo(corpus));
            corpus.z = (f32)semita * HARENA_SEMITAE_LATITUDO;
            per (x = s.x_aperta; x < s.x_clausa; x += PASSUS)
            {
                tacta |= harena_semitas_tangere(&s, &corpus, x, s.y,
                    FALSUM) != HARENA_SEMITAE_NULLUM;
            }
            tactae += tacta;
        }
        CREDO_AEQUALIS_I32(tactae, III);
    }
}

interior vacuum
_sectio_latus (
    CredoContextus* c)
{
          HarenaSemitae s;
    HarenaSemitaeCorpus k;
     HarenaSemitaeMotus m;
                    i32 n;

    (vacuum)c;
    _generare(III, IV, VERUM, &s);
    memset(&k, ZEPHYRUM, magnitudo(k));
    memset(&m, ZEPHYRUM, magnitudo(m));

    CREDO_GRADUS("tenta semel mutat, iterum pressa iterum, ultra non it");
    m.latus = I;
    per (n = ZEPHYRUM; n < XXX; n++)
    {
        harena_semitae_corpus_gradi(&s, &k, s.x_aperta, &m);
    }
    CREDO_AEQUALIS_S32(k.semita, I);
    CREDO_VERUM(k.z == HARENA_SEMITAE_LATITUDO);
    m.latus = ZEPHYRUM;
    harena_semitae_corpus_gradi(&s, &k, s.x_aperta, &m);
    m.latus = I;
    harena_semitae_corpus_gradi(&s, &k, s.x_aperta, &m);
    CREDO_AEQUALIS_S32(k.semita, I);
    m.latus = -I;
    harena_semitae_corpus_gradi(&s, &k, s.x_aperta, &m);
    CREDO_AEQUALIS_S32(k.semita, ZEPHYRUM);

    CREDO_GRADUS("ferra coeunt: in medium redit; extra viam nihil mutat");
    k.semita  = I;
    k.latus   = 1.0f;
    m.latus   = ZEPHYRUM;
    harena_semitae_corpus_gradi(&s, &k, s.x_clausa
        + HARENA_SEMITAE_APERTURA * 0.5f, &m);
    CREDO_VERUM(k.z > 0.0f && k.z < HARENA_SEMITAE_LATITUDO);
    harena_semitae_corpus_gradi(&s, &k, s.x_finis, &m);
    CREDO_VERUM(k.z == 0.0f);
    m.latus = I;
    harena_semitae_corpus_gradi(NIHIL, &k, 0.0f, &m);
    CREDO_AEQUALIS_S32(k.semita, ZEPHYRUM);
}

interior vacuum
_sectio_impedimenta (
    CredoContextus* c)
{
          HarenaSemitae s;
    HarenaSemitaeCorpus k;
     HarenaSemitaeMotus m;
                    i32 n;

    (vacuum)c;
    memset(&s, ZEPHYRUM, magnitudo(s));
    memset(&k, ZEPHYRUM, magnitudo(k));
    memset(&m, ZEPHYRUM, magnitudo(m));
    s.impedimentorum    = I;
    s.x_clausa          = 90.0f;
    s.x_finis           = 100.0f;
    s.versio            = 1.0f;
    s.impedimenta[0].x  = 50.0f;

    CREDO_GRADUS("saxum: transilitur, non subitur");
    CREDO_AEQUALIS_I32(harena_semitas_tangere(&s, &k, 50.0f, 0.0f,
        FALSUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32(harena_semitas_tangere(&s, &k, 50.0f, 1.0f,
        FALSUM), HARENA_SEMITAE_NULLUM);
    CREDO_AEQUALIS_I32(harena_semitas_tangere(&s, &k, 47.0f, 0.0f,
        FALSUM), HARENA_SEMITAE_NULLUM);
    m.demittit = VERUM;
    harena_semitae_corpus_gradi(&s, &k, 50.0f, &m);
    CREDO_VERUM(k.demissus > ZEPHYRUM);
    CREDO_AEQUALIS_I32(harena_semitas_tangere(&s, &k, 50.0f, 0.0f,
        FALSUM), ZEPHYRUM);

    CREDO_GRADUS("trabs: subitur, non transilitur");
    s.impedimenta[0].genus = HARENA_IMPEDIMENTUM_TRABS;
    CREDO_AEQUALIS_I32(harena_semitas_tangere(&s, &k, 50.0f, 0.0f,
        FALSUM), HARENA_SEMITAE_NULLUM);
    CREDO_AEQUALIS_I32(harena_semitas_tangere(&s, &k, 50.0f, 1.5f,
        FALSUM), ZEPHYRUM);

    CREDO_GRADUS("breviter pressa paulum manet, tenta diu, tum surgit");
    m.demittit = FALSUM;
    per (n = ZEPHYRUM; n < XV; n++)
    {
        harena_semitae_corpus_gradi(&s, &k, 50.0f, &m);
    }
    CREDO_VERUM(k.demissus > ZEPHYRUM);
    per (n = ZEPHYRUM; n < XV; n++)
    {
        harena_semitae_corpus_gradi(&s, &k, 50.0f, &m);
    }
    CREDO_AEQUALIS_I32(k.demissus, ZEPHYRUM);
    m.demittit = VERUM;
    per (n = ZEPHYRUM; n < C; n++)
    {
        harena_semitae_corpus_gradi(&s, &k, 50.0f, &m);
    }
    CREDO_VERUM(k.demissus > ZEPHYRUM);

    CREDO_GRADUS("plaustrum: solum vitatur");
    s.impedimenta[0].genus = HARENA_IMPEDIMENTUM_PLAUSTRUM;
    CREDO_AEQUALIS_I32(harena_semitas_tangere(&s, &k, 50.0f, 0.0f,
        FALSUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32(harena_semitas_tangere(&s, &k, 50.0f, 1.8f,
        FALSUM), ZEPHYRUM);
    k.z = HARENA_SEMITAE_LATITUDO;
    CREDO_AEQUALIS_I32(harena_semitas_tangere(&s, &k, 50.0f, 0.0f,
        VERUM), HARENA_SEMITAE_NULLUM);
}

/* partes omnes adsunt, se excipiunt, quieta quaeque incipit */
interior vacuum
_sectio_partes (
    CredoContextus* c)
{
    i32 primae[HARENA_SEMITARUM_GENERA];
    i32 semen;
    i32 k;

    (vacuum)c;
    memset(primae, ZEPHYRUM, magnitudo(primae));
    per (semen = I; semen <= SEMINA; semen++)
    {
        HarenaSemitae s;
                  i32 adsunt     = ZEPHYRUM;
                  i32 inquietae  = ZEPHYRUM;

        /* tria genera ubique ab hoc gradu; supra duo ex tribus */
        _generare((i64)semen, semen % XIII, FALSUM, &s);
        CREDO_AEQUALIS_I32(s.partium, semen % XIII >= IV
            ? III : II);
        primae[s.partes[ZEPHYRUM].genus]++;
        per (k = ZEPHYRUM; k < s.partium; k++)
        {
            constans HarenaSemitarumPars* p = &s.partes[k];
                                     i32  j;

            adsunt |= (i32)I << (i32)p->genus;
            CREDO_VERUM(p->x_agendi - p->x_initii >= CELERITAS);
            CREDO_VERUM(p->x_finis > p->x_agendi);
            CREDO_VERUM(harena_semitarum_pars(&s, p->x_agendi) == p);
            si (k)
            {
                CREDO_VERUM(p->x_initii == s.partes[k - I].x_finis);
                CREDO_VERUM(p->genus != s.partes[k - I].genus);
            }
            per (j = ZEPHYRUM; j < s.impedimentorum; j++)
            {
                inquietae += s.impedimenta[j].x >= p->x_initii
                    && s.impedimenta[j].x < p->x_agendi;
            }
        }
        CREDO_AEQUALIS_I32(inquietae, ZEPHYRUM);
        CREDO_VERUM(s.x_clausa >= s.partes[s.partium - I].x_finis);
        si (s.partium >= III)
        {
            CREDO_AEQUALIS_I32(adsunt, XIV);
        }
    }
    per (k = I; k < HARENA_SEMITARUM_GENERA; k++)
    {
        CREDO_VERUM(primae[k] > X);
    }
}

interior i32
_praesentes (
    constans HarenaSemitae* s,
                       f32  x)
{
    i32 r = ZEPHYRUM;
    s32 k;

    per (k = -I; k <= I; k++)
    {
        r |= harena_semitam_deesse(s, k, x, 0.0f) ? ZEPHYRUM
            : (i32)I << (i32)(k + I);
    }
    redde r;
}

interior vacuum
_sectio_hiatus (
    CredoContextus* c)
{
    i32 semen;
    i32 solae = ZEPHYRUM;
    i32 binae = ZEPHYRUM;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
        HarenaSemitae s;
                  f32 x;
                  i32 vacuae     = ZEPHYRUM;
                  i32 breves     = ZEPHYRUM;
                  i32 in_quiete  = ZEPHYRUM;
                  i32 k;

        _generare((i64)semen, semen % XIII, FALSUM, &s);
        per (x = s.x_initii; x < s.x_finis; x += PASSUS)
        {
                                     i32  p    = _praesentes(&s, x);
            constans HarenaSemitarumPars* pars = harena_semitarum_pars(
                &s, x);

            vacuae  += p == ZEPHYRUM;
            solae   += p == I || p == II || p == IV;
            binae   += p == III || p == V || p == VI;
            in_quiete  += p != VII && (!pars || pars->genus
                != HARENA_SEMITAE_FRACTAE || x < pars->x_agendi);
        }
        /* ab hiatu incipiente semita alia iam diu pergit */
        per (k = ZEPHYRUM; k < s.hiatuum; k++)
        {
            i32 communes = _praesentes(&s, s.hiatus[k].x_initii + 0.01f)
                & _praesentes(&s, s.hiatus[k].x_initii - 0.7f
                * CELERITAS);

            breves += communes == ZEPHYRUM;
        }
        CREDO_AEQUALIS_I32(vacuae, ZEPHYRUM);
        CREDO_AEQUALIS_I32(breves, ZEPHYRUM);
        CREDO_AEQUALIS_I32(in_quiete, ZEPHYRUM);
    }
    CREDO_VERUM(solae > M);
    CREDO_VERUM(binae > M);

    CREDO_GRADUS("super hiatum: paulum manet, tum cadit; volans non");
    {
              HarenaSemitae s;
        HarenaSemitaeCorpus k;
                        i32 n;

        memset(&s, ZEPHYRUM, magnitudo(s));
        memset(&k, ZEPHYRUM, magnitudo(k));
        s.x_finis             = 100.0f;
        s.hiatuum             = I;
        s.hiatus[0].x_initii  = 40.0f;
        s.hiatus[0].x_finis   = 60.0f;
        CREDO_FALSUM(harena_semitae_corpus_cadere(&s, &k, 39.0f, VERUM,
            FALSUM));
        per (n = ZEPHYRUM; n < C; n++)
        {
            CREDO_FALSUM(harena_semitae_corpus_cadere(&s, &k, 50.0f,
                FALSUM, FALSUM));
        }
        per (n = ZEPHYRUM; !harena_semitae_corpus_cadere(&s, &k, 50.0f,
            VERUM, FALSUM); n++)
        {
        }
        CREDO_VERUM(n >= IV && n <= X);
        CREDO_VERUM(harena_semitae_corpus_cadere(&s, &k, 50.0f, VERUM,
            VERUM));
        k.suspensus  = ZEPHYRUM;
        k.semita     = I;
        k.latus      = 1.0f;
        CREDO_FALSUM(harena_semitae_corpus_cadere(&s, &k, 50.0f, VERUM,
            VERUM));
    }
}

/* via in mundo: extra partes recta, ubique continua, numquam nimis
 * flexa */
interior vacuum
_sectio_locus (
    CredoContextus* c)
{
    HarenaSemitaeLocus l = harena_semitarum_locus(NIHIL, 7.0f, 2.0f);
                   i32 semen;

    (vacuum)c;
    CREDO_VERUM(l.x == 7.0f && l.z == 2.0f && l.y == 0.0f);
    CREDO_VERUM(l.directio == 0.0f && l.devexitas == 0.0f);
    per (semen = I; semen <= XXX; semen++)
    {
        HarenaSemitae s;
                  s32 semita;
                  f32 latissima = 0.0f;

        _generare((i64)semen, XII, FALSUM, &s);
        per (semita = -I; semita <= I; semita++)
        {
                           f32 z = (f32)semita
                               * HARENA_SEMITAE_LATITUDO;
                           f32 x;
                           i32 rupti = ZEPHYRUM;
                           i32 retro = ZEPHYRUM;
            HarenaSemitaeLocus prior = harena_semitarum_locus(&s,
                s.x_aperta, z);

            CREDO_VERUM(prior.x == s.x_aperta && prior.z == z);
            l = harena_semitarum_locus(&s, s.x_clausa, z);
            CREDO_VERUM(l.x == s.x_clausa && l.z == z && l.y == 0.0f);
            per (x = s.x_aperta + PASSUS; x < s.x_clausa; x += PASSUS)
            {
                f32 dz;

                l          = harena_semitarum_locus(&s, x, z);
                dz         = l.z - prior.z;
                dz         = dz < 0.0f ? -dz : dz;
                rupti      += dz > PASSUS * 1.3f;
                retro      += l.x <= prior.x;
                latissima  = l.z > latissima ? l.z : latissima;
                prior      = l;
            }
            CREDO_AEQUALIS_I32(rupti, ZEPHYRUM);
            CREDO_AEQUALIS_I32(retro, ZEPHYRUM);
        }
        CREDO_VERUM(latissima > 5.0f);
    }
}

interior vacuum
_sectio_divisio (
    CredoContextus* c)
{
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
              HarenaSemitae s;
        HarenaSemitaeCorpus corpus;
         HarenaSemitaeMotus m;
                        i32 numeri[HARENA_SEMITARUM];
                        i32 glandes[HARENA_SEMITARUM];
                        f32 medium;
                        i32 k;

        _generare((i64)semen, VI, FALSUM, &s);
        memset(numeri, ZEPHYRUM, magnitudo(numeri));
        memset(glandes, ZEPHYRUM, magnitudo(glandes));
        CREDO_VERUM(s.divisio.x_finis > s.divisio.x_initii);
        medium = (s.divisio.x_initii + s.divisio.x_finis) * 0.5f;
        per (k = ZEPHYRUM; k < s.impedimentorum; k++)
        {
            si (harena_semitae_divisae(&s, s.impedimenta[k].x))
            {
                numeri[s.impedimenta[k].semita + I]++;
                /* plaustrum ibi vitari non posset */
                CREDO_VERUM(s.impedimenta[k].genus
                    != HARENA_IMPEDIMENTUM_PLAUSTRUM);
            }
        }
        per (k = ZEPHYRUM; k < s.glandium; k++)
        {
            si (harena_semitae_divisae(&s, s.glandes[k].x))
            {
                glandes[(i32)(s.glandes[k].z
                    / HARENA_SEMITAE_LATITUDO + 1.5f)]++;
            }
        }
        per (k = ZEPHYRUM; k < HARENA_SEMITARUM; k++)
        {
            CREDO_AEQUALIS_I32(numeri[k], s.divisio.gravitas[k]);
            CREDO_AEQUALIS_I32(glandes[k], III * s.divisio.gravitas[k]);
        }
        CREDO_AEQUALIS_I32(numeri[0] + numeri[1] + numeri[2], VI);
        CREDO_AEQUALIS_I32(numeri[0] * numeri[1] * numeri[2], VI);
        CREDO_VERUM(harena_semitarum_impetus(&s, medium) > 1.2f);
        CREDO_VERUM(harena_semitarum_impetus(&s, s.divisio.x_initii)
            == 1.0f);

        /* electa manet */
        memset(&corpus, ZEPHYRUM, magnitudo(corpus));
        memset(&m, ZEPHYRUM, magnitudo(m));
        m.latus = I;
        harena_semitae_corpus_gradi(&s, &corpus, medium, &m);
        CREDO_AEQUALIS_S32(corpus.semita, ZEPHYRUM);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "non_vacat", _sectio_non_vacat, NIHIL, NIHIL, NIHIL, NIHIL },
    { "latus", _sectio_latus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "impedimenta", _sectio_impedimenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "partes", _sectio_partes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "hiatus", _sectio_hiatus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "locus", _sectio_locus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "divisio", _sectio_divisio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_semitae", SECTIONES);
}
