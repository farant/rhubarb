/* probatio_sonus_ambiens.c - Sonus ambiens: status, recusationes,
 * circuli et voces e plagulis. Exitus soni NON aperitur (instrumentum
 * in machina probante incertum est): aperire et sonare in ambulatore
 * spectantur. */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "sonus.h"
#include "sonus_ambiens.h"
#include "sonus_wav.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define FREQUENTIA  SONUS_FREQUENTIA

nomen structura {
    constans character* area;
                   i32  petita;
} Fontes;

/* SonusAmbiensVia: AREA/FONS.wav, "abest" semper deest */
interior b32
_viam_dare (
              vacuum* contextus,
  constans character* fons,
           character* via,
                 i32  mensura)
{
    Fontes* f = (Fontes*)contextus;

    f->petita++;
    si (   strcmp(fons, "abest")       == ZEPHYRUM
        || strncmp(fons, "ventus", VI) == ZEPHYRUM
        || strlen(f->area) + strlen(fons) + VIII > mensura)
    {
        redde FALSUM;
    }
    sprintf(via, "%s/%s.wav", f->area, fons);
    redde VERUM;
}

interior SonusAmbiensForma
_forma (
    Fontes* fontes)
{
    SonusAmbiensForma f;

    memset(&f, ZEPHYRUM, magnitudo(f));
    f.titulus    = "probatio";
    f.semen      = VII;
    f.volumen    = 1.0f;
    f.via        = _viam_dare;
    f.contextus  = fontes;
    redde f;
}

/* sinus 440 Hz inter 'ab' et 'ad' (secundae), alibi silentium */
interior vacuum
_tonum_addere (
    f32* x,
    f32  ab,
    f32  ad,
    f32  vis)
{
    i32 k;

    per (k = (i32)(ab * (f32)FREQUENTIA);
        k < (i32)(ad * (f32)FREQUENTIA); k++)
    {
        x[k] = vis * (f32)sin((f64)k * 6.283185307179586 * 440.0
            / (f64)FREQUENTIA);
    }
}

interior vacuum
_sectio_status (
    CredoContextus* c)
{
    hic_manens constans character* constans CLAMORES[I] = { "ovis" };
                                   Fontes fontes;
                        SonusAmbiensForma forma;
                             SonusAmbiens s;

    fontes.area    = "";
    fontes.petita  = ZEPHYRUM;
    forma          = _forma(&fontes);

    CREDO_GRADUS("initiare nihil legit, tabulam ordinariam sumit");
    CREDO_VERUM (sonus_ambiens_initiare(&s, &forma, c->piscina));
    CREDO_AEQUALIS_I32 (fontes.petita, ZEPHYRUM);
    CREDO_MAIOR_I32 (s.loci.numerus, ZEPHYRUM);
    CREDO_FALSUM (s.apertus);

    CREDO_GRADUS("non apertus: nihil agit, claudere tutum");
    CREDO_FALSUM (sonus_ambiens_curare(&s, I, 12.0f, XVI, NIHIL,
        NIHIL));
    CREDO_FALSUM (sonus_ambiens_clamare(&s, ZEPHYRUM, 1.0f, 0.0f,
        0.0f, -1.0f));
    sonus_ambiens_claudere(&s);
    CREDO_FALSUM (s.apertus);

    CREDO_GRADUS("formae pravae recusantur");
    CREDO_FALSUM (sonus_ambiens_initiare(&s, NIHIL, c->piscina));
    forma.via = NIHIL;
    CREDO_FALSUM (sonus_ambiens_initiare(&s, &forma, c->piscina));
    forma           = _forma(&fontes);
    forma.clamorum  = I;
    CREDO_FALSUM (sonus_ambiens_initiare(&s, &forma, c->piscina));
    forma.clamores  = CLAMORES;
    CREDO_VERUM (sonus_ambiens_initiare(&s, &forma, c->piscina));
    forma.clamorum = SONUS_AMBIENS_CLAMORES_MAXIMI + I;
    CREDO_FALSUM (sonus_ambiens_initiare(&s, &forma, c->piscina));
}

interior vacuum
_sectio_circulus (
    CredoContextus* c)
{
    constans character* area = credo_area(c);
                Fontes  fontes;
     SonusAmbiensForma  forma;
          SonusAmbiens  s;
             character  via[DXII];
          constans f32* y;
                   f32* x;
                   i32  n          = VI * FREQUENTIA;
                   i32  longitudo  = ZEPHYRUM;
                   i32  k;
                   f32  saltus = 0.0f;

    fontes.area    = area;
    fontes.petita  = ZEPHYRUM;
    forma          = _forma(&fontes);
    CREDO_VERUM (sonus_ambiens_initiare(&s, &forma, c->piscina));
    x = (f32*)piscina_allocare(c->piscina,
        (memoriae_index)n * magnitudo(f32));
    _tonum_addere(x, 0.0f, 6.0f, 0.02f);
    sprintf(via, "%s/tonus.wav", area);
    CREDO_VERUM (sonus_wav_scribere(via, x, n, I, FREQUENTIA,
        c->piscina));

    CREDO_GRADUS("cauda I s in caput mixta: longitudo I s minor");
    y = sonus_ambiens_circulum_legere(&s, "tonus", I, &longitudo);
    CREDO_NON_NIHIL (y);
    CREDO_AEQUALIS_I32 (longitudo, V * FREQUENTIA);
    CREDO_AEQUALIS_I32 (s.plagulae, I);
    CREDO_GRADUS("iunctura circuli non salit");
    per (k = I; k < C; k++)
    {
        f32 d = y[k] - y[k - I];

        saltus = d > saltus ? d : saltus;
    }
    CREDO_VERUM (y[ZEPHYRUM] - y[longitudo - I] <= saltus * 1.5f);
    CREDO_VERUM (y[longitudo - I] - y[ZEPHYRUM] <= saltus * 1.5f);

    CREDO_GRADUS("sine plagula: ventus generatur, fons ignotus tacet");
    CREDO_NON_NIHIL (sonus_ambiens_circulum_legere(&s, "ventus_montis",
        I, &longitudo));
    CREDO_AEQUALIS_I32 (s.plagulae, I);
    CREDO_NIHIL (sonus_ambiens_circulum_legere(&s, "abest", I,
        &longitudo));
}

interior vacuum
_sectio_voces (
    CredoContextus* c)
{
    constans character* area = credo_area(c);
                Fontes  fontes;
     SonusAmbiensForma  forma;
          SonusAmbiens  s;
    SonusLociSegmentum  segmenta[VIII];
             character  via[DXII];
          constans f32* y;
                   f32* x;
                   i32  n        = XII * FREQUENTIA;
                   i32  numerus  = ZEPHYRUM;
                   i32  k;
                   f32  apex     = 0.0f;

    fontes.area    = area;
    fontes.petita  = ZEPHYRUM;
    forma          = _forma(&fontes);
    CREDO_VERUM (sonus_ambiens_initiare(&s, &forma, c->piscina));
    x = (f32*)piscina_allocare(c->piscina,
        (memoriae_index)n * magnitudo(f32));
    memset(x, ZEPHYRUM, (memoriae_index)n * magnitudo(f32));
    _tonum_addere(x, 2.0f, 3.5f, 0.1f);
    _tonum_addere(x, 7.0f, 8.5f, 0.1f);
    sprintf(via, "%s/duae.wav", area);
    CREDO_VERUM (sonus_wav_scribere(via, x, n, I, FREQUENTIA,
        c->piscina));

    CREDO_GRADUS("duae voces, in tabula una contiguae");
    y = sonus_ambiens_voces_legere(&s, "duae", segmenta, VIII,
        &numerus);
    CREDO_NON_NIHIL (y);
    CREDO_AEQUALIS_I32 (numerus, II);
    CREDO_AEQUALIS_I32 (segmenta[ZEPHYRUM].initium, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (segmenta[I].initium,
        segmenta[ZEPHYRUM].longitudo);

    CREDO_GRADUS("apex 0.7, orae ad 0 lenitae");
    n = segmenta[I].initium + segmenta[I].longitudo;
    per (k = ZEPHYRUM; k < n; k++)
    {
        apex = y[k] > apex ? y[k] : apex;
    }
    CREDO_VERUM (apex > 0.68f && apex < 0.72f);
    CREDO_VERUM (y[ZEPHYRUM] == 0.0f);

    CREDO_GRADUS("plagula tacens aut absens: nulla vox");
    memset(x, ZEPHYRUM, (memoriae_index)FREQUENTIA * magnitudo(f32));
    sprintf(via, "%s/tacet.wav", area);
    CREDO_VERUM (sonus_wav_scribere(via, x, FREQUENTIA, I, FREQUENTIA,
        c->piscina));
    CREDO_NIHIL (sonus_ambiens_voces_legere(&s, "tacet", segmenta,
        VIII, &numerus));
    CREDO_AEQUALIS_I32 (numerus, ZEPHYRUM);
    CREDO_NIHIL (sonus_ambiens_voces_legere(&s, "abest", segmenta,
        VIII, &numerus));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "statum", _sectio_status, NIHIL, NIHIL, NIHIL, NIHIL },
    { "circulum", _sectio_circulus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "voces", _sectio_voces, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("sonus_ambiens", SECTIONES);
}
