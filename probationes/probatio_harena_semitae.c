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
        CREDO_VERUM(s.ordinum >= X);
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

            /* semita una mutatur; ordines satis distant */
            inepti += d < -I || d > I || s.ordines[k].x
                - s.ordines[k - I].x < 0.75f * CELERITAS;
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

hic_manens constans CredoSectio SECTIONES[] = {
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "non_vacat", _sectio_non_vacat, NIHIL, NIHIL, NIHIL, NIHIL },
    { "latus", _sectio_latus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "impedimenta", _sectio_impedimenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_semitae", SECTIONES);
}
