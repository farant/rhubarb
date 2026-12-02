/* probatio_imago_exif.c - lector EXIF et locator (imago_photographica
 * T2, spec II, D5, D6, D7)
 *
 * Capsae TIFF in probatione scriptae (scriptor parvus infra), ordine
 * II et MM: IFD0 (Make, Model, Orientation, DateTime, indices Exif et
 * GPS), IFD Exif (DateTimeOriginal, OffsetTime, OffsetTimeOriginal,
 * SubSecTimeOriginal, PixelX/YDimension), IFD GPS cum rationalibus
 * PLANE FICTIS (12/1 34/1 5678/100; 98/1 76/1 5432/100). Valores
 * mensurati ex missione Safari 2026-12-02 (iPhone 15 Pro Max) ubi
 * referunt.
 *
 * VERRITIO: capsa truncata ad omnem longitudinem et corrupta ad omnem
 * positum, in filio, capsa ad finem regionis custoditae (pagina non
 * mappata sequitur: lectio ultra finem = SIGSEGV).
 */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "imago_forma.h"
#include "imago_jpeg.h"
#include "imago_exif.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

#define CUSTODIA_SPATIUM (LXIV * MXXIV)
#define MORA_VERRITIONIS 60000

/* signa TIFF */
#define SIGNUM_FABRICATOR   0x010F
#define SIGNUM_EXEMPLAR     0x0110
#define SIGNUM_ORIENTATIO   0x0112
#define SIGNUM_DIES         0x0132
#define SIGNUM_EXIF_IFD     0x8769
#define SIGNUM_GPS_IFD      0x8825
#define SIGNUM_DIES_ORIG    0x9003
#define SIGNUM_OFFSET       0x9010
#define SIGNUM_OFFSET_ORIG  0x9011
#define SIGNUM_FRACTIO_ORIG  0x9291
#define SIGNUM_LATITUDO     0xA002
#define SIGNUM_ALTITUDO     0xA003

#define TYPUS_OCTETUS   I
#define TYPUS_ASCII     II
#define TYPUS_BREVIS    III
#define TYPUS_LONGUS    IV
#define TYPUS_RATIO     V


/* ==================================================
 * Scriptor TIFF (probationis tantum)
 * ================================================== */

nomen structura {
     i8 datum[MMXLVIII];
    i32 positus;
    b32 magnus;   /* MM */
} ScriptorTiff;

/* campi photographiae fictae; NIHIL / 0 = absens */
nomen structura {
                    s32  orientatio;
     constans character* fabricator;
     constans character* exemplar;
     constans character* dies;
     constans character* offset;
     constans character* dies_originalis;
     constans character* offset_originalis;
     constans character* subsec;
                    i32  latitudo;
                    i32  altitudo;
                    b32  gps;
} Campi;

interior vacuum
_duo_ponere (
    ScriptorTiff* s,
             i32  positus,
             i32  valor)
{
    si (s->magnus)
    {
        s->datum[positus]      = (i8)(valor >> VIII);
        s->datum[positus + I]  = (i8)valor;
    }
    alioquin
    {
        s->datum[positus]      = (i8)valor;
        s->datum[positus + I]  = (i8)(valor >> VIII);
    }
}

interior vacuum
_quattuor_ponere (
    ScriptorTiff* s,
             i32  positus,
             i32  valor)
{
    si (s->magnus)
    {
        _duo_ponere(s, positus, valor >> XVI);
        _duo_ponere(s, positus + II, valor & 0xFFFF);
    }
    alioquin
    {
        _duo_ponere(s, positus, valor & 0xFFFF);
        _duo_ponere(s, positus + II, valor >> XVI);
    }
}

interior i32
_duo_legere (
    constans ScriptorTiff* s,
                      i32  positus)
{
    redde s->magnus
        ? ((i32)s->datum[positus] << VIII) | (i32)s->datum[positus + I]
        : ((i32)s->datum[positus + I] << VIII) | (i32)s->datum[positus];
}

/* introitus quem IFD scribit: valor inline aut in area datorum */
nomen structura {
                    i32 signum;
                    i32 typus;
                    i32 numerus;
                    /* BREVIS, LONGUS, RATIO (paria) */
                    i32  valores[VI];
     constans character* textus;        /* ASCII */
} Introitus;

/* IFD ad s->positus: numerus, introitus, proxima 0, deinde data;
 * redde positum IFD. sedes[k] = positus campi valoris introitus k */
interior i32
_ifd_scribere (
          ScriptorTiff* s,
    constans Introitus* introitus,
                   i32  n,
                   i32* sedes)
{
    i32 initium  = s->positus;
    i32 data     = initium + II + n * XII + IV;
    i32 k;

    _duo_ponere(s, initium, n);
    per (k = 0; k < n; k++)
    {
        constans Introitus* t = &introitus[k];
                       i32  q = initium + II + k * XII;
                       i32  magnitudo_typi = t->typus == TYPUS_BREVIS
                           ? II : t->typus == TYPUS_LONGUS ? IV
                           : t->typus == TYPUS_RATIO ? VIII : I;
                       i32 longitudo = magnitudo_typi * t->numerus;
                       i32 locus;
                       i32 m;

        _duo_ponere(s, q, t->signum);
        _duo_ponere(s, q + II, t->typus);
        _quattuor_ponere(s, q + IV, t->numerus);
        _quattuor_ponere(s, q + VIII, 0);
        sedes[k] = q + VIII;
        si (longitudo <= IV)
        {
            locus = q + VIII;
        }
        alioquin
        {
            _quattuor_ponere(s, q + VIII, data);
            locus  = data;
            data   += longitudo + (longitudo & I);
        }
        per (m = 0; m < t->numerus; m++)
        {
            si (t->typus == TYPUS_ASCII || t->typus == TYPUS_OCTETUS)
            {
                s->datum[locus + m] = t->textus != NIHIL
                    ? (i8)t->textus[m] : (i8)t->valores[m];
            }
            alioquin si (t->typus == TYPUS_BREVIS)
            {
                _duo_ponere(s, locus + m * II, t->valores[m]);
            }
            alioquin si (t->typus == TYPUS_LONGUS)
            {
                _quattuor_ponere(s, locus + m * IV, t->valores[m]);
            }
            alioquin
            {
                _quattuor_ponere(s, locus + m * VIII,
                    t->valores[m * II]);
                _quattuor_ponere(s, locus + m * VIII + IV,
                    t->valores[m * II + I]);
            }
        }
    }
    _quattuor_ponere(s, initium + II + n * XII, 0);
    s->positus = data;
    redde initium;
}

interior vacuum
_ascii (
              Introitus* t,
                    i32  signum,
     constans character* textus)
{
    memset(t, ZEPHYRUM, magnitudo(*t));
    t->signum   = signum;
    t->typus    = TYPUS_ASCII;
    t->numerus  = (i32)strlen(textus) + I;
    t->textus   = textus;
}

interior vacuum
_numerus (
    Introitus* t,
          i32  signum,
          i32  typus,
          i32  valor)
{
    memset(t, ZEPHYRUM, magnitudo(*t));
    t->signum      = signum;
    t->typus       = typus;
    t->numerus     = I;
    t->valores[0]  = valor;
}

/* capsam TIFF ex campis construere; mensura redditur */
interior i32
_tiff_construere (
      ScriptorTiff* s,
               b32  magnus,
    constans Campi* f)
{
    Introitus introitus_primi[VI];
    Introitus exif[VI];
    Introitus gps[V];
          i32 sedes_primae[VI];
          i32 sedes[VI];
          i32 n0          = 0;
          i32 n           = 0;
          s32 index_exif  = -1;
          s32 index_gps   = -1;
          i32 positus;

    memset(s, ZEPHYRUM, magnitudo(*s));
    s->magnus    = magnus;
    s->datum[0]  = magnus ? 'M' : 'I';
    s->datum[I]  = magnus ? 'M' : 'I';
    _duo_ponere(s, II, XLII);
    _quattuor_ponere(s, IV, VIII);
    s->positus = VIII;
    si (f->fabricator != NIHIL)
    {
        _ascii(&introitus_primi[n0++], SIGNUM_FABRICATOR,
            f->fabricator);
    }
    si (f->exemplar != NIHIL)
    {
        _ascii(&introitus_primi[n0++], SIGNUM_EXEMPLAR, f->exemplar);
    }
    si (f->orientatio != 0)
    {
        _numerus(&introitus_primi[n0++], SIGNUM_ORIENTATIO,
            TYPUS_BREVIS,
            (i32)f->orientatio);
    }
    si (f->dies != NIHIL)
    {
        _ascii(&introitus_primi[n0++], SIGNUM_DIES, f->dies);
    }
    index_exif = (s32)n0;
    _numerus(&introitus_primi[n0++], SIGNUM_EXIF_IFD, TYPUS_LONGUS, 0);
    si (f->gps)
    {
        index_gps = (s32)n0;
        _numerus(&introitus_primi[n0++], SIGNUM_GPS_IFD, TYPUS_LONGUS,
            0);
    }
    (vacuum)_ifd_scribere(s, introitus_primi, n0, sedes_primae);

    si (f->dies_originalis != NIHIL)
    {
        _ascii(&exif[n++], SIGNUM_DIES_ORIG, f->dies_originalis);
    }
    si (f->offset != NIHIL)
    {
        _ascii(&exif[n++], SIGNUM_OFFSET, f->offset);
    }
    si (f->offset_originalis != NIHIL)
    {
        _ascii(&exif[n++], SIGNUM_OFFSET_ORIG, f->offset_originalis);
    }
    si (f->subsec != NIHIL)
    {
        _ascii(&exif[n++], SIGNUM_FRACTIO_ORIG, f->subsec);
    }
    si (f->latitudo != 0)
    {
        _numerus(&exif[n++], SIGNUM_LATITUDO, TYPUS_LONGUS,
            f->latitudo);
        _numerus(&exif[n++], SIGNUM_ALTITUDO, TYPUS_LONGUS,
            f->altitudo);
    }
    positus = _ifd_scribere(s, exif, n, sedes);
    _quattuor_ponere(s, sedes_primae[index_exif], positus);

    si (index_gps >= 0)
    {
        hic_manens constans i32 LAT[VI] = { 12, 1, 34, 1, 5678, 100 };
        hic_manens constans i32 LON[VI] = { 98, 1, 76, 1, 5432, 100 };

        memset(gps, ZEPHYRUM, magnitudo(gps));
        gps[0].signum = 0x0000; gps[0].typus = TYPUS_OCTETUS;
        gps[0].numerus = IV; gps[0].valores[0] = II;
        gps[0].valores[I] = III;
        _ascii(&gps[I], 0x0001, "N");
        gps[II].signum = 0x0002; gps[II].typus = TYPUS_RATIO;
        gps[II].numerus = III;
        memcpy(gps[II].valores, LAT, magnitudo(LAT));
        _ascii(&gps[III], 0x0003, "W");
        gps[IV].signum = 0x0004; gps[IV].typus = TYPUS_RATIO;
        gps[IV].numerus = III;
        memcpy(gps[IV].valores, LON, magnitudo(LON));
        positus = _ifd_scribere(s, gps, V, sedes);
        _quattuor_ponere(s, sedes_primae[index_gps], positus);
    }
    redde s->positus;
}

/* positus introitus signi in IFD0; -1 si abest */
interior s32
_introitus_primus (
    constans ScriptorTiff* s,
                      i32  signum)
{
    i32 n = _duo_legere(s, VIII);
    i32 k;

    per (k = 0; k < n; k++)
    {
        si (_duo_legere(s, VIII + II + k * XII) == signum)
        {
            redde (s32)(VIII + II + k * XII);
        }
    }
    redde -1;
}

/* photographia mensurata (IMG_2315, Safari 2026-12-02) */
interior Campi
_campi_telephoni (vacuum)
{
    Campi f;

    memset(&f, ZEPHYRUM, magnitudo(f));
    f.orientatio         = I;
    f.fabricator         = "Apple";
    f.exemplar           = "iPhone 15 Pro Max";
    f.dies               = "2026:12:02 01:33:27";
    f.dies_originalis    = "2026:12:02 01:33:27";
    f.offset             = "-05:00";
    f.offset_originalis  = "-05:00";
    f.subsec             = "461";
    f.latitudo           = 5712;
    f.altitudo           = 4284;
    f.gps                = VERUM;
    redde f;
}


/* ==================================================
 * Sectiones
 * ================================================== */

interior vacuum
_tituli_probare (
    CredoContextus* c)
{
    i32 m;

    (vacuum)c;
    per (m = 0; m < (i32)II; m++)
    {
        ScriptorTiff s;
               Campi f = _campi_telephoni();
           ImagoExif e;
                 i32 n = _tiff_construere(&s, (b32)m, &f);

        CREDO_AEQUALIS_I32((i32)imago_exif_legere(s.datum, n, &e),
            (i32)IMAGO_EXIF_BENE);
        CREDO_AEQUALIS_I32(e.orientatio, I);
        CREDO_FALSUM(e.orientatio_absens);
        CREDO_FALSUM(e.orientatio_mala);
        CREDO_LITERAE_AEQUALES(e.fabricator, "Apple");
        CREDO_LITERAE_AEQUALES(e.exemplar, "iPhone 15 Pro Max");
        CREDO_VERUM(e.captio.praesens);
        CREDO_FALSUM(e.captio_ex_subsidio);
        CREDO_AEQUALIS_S32(e.captio.dies_hora.dies.annus, 2026);
        CREDO_AEQUALIS_S32(e.captio.dies_hora.dies.mensis, 12);
        CREDO_AEQUALIS_S32(e.captio.dies_hora.dies.dies, 2);
        CREDO_AEQUALIS_S32(e.captio.dies_hora.hora.hora, 1);
        CREDO_AEQUALIS_S32(e.captio.dies_hora.hora.minutum, 33);
        CREDO_AEQUALIS_S32(e.captio.dies_hora.hora.secundum, 27);
        CREDO_AEQUALIS_I32(e.captio.millesimae, 461);
        CREDO_VERUM(e.captio.zona_nota);
        CREDO_AEQUALIS_S32(e.captio.offset_minuta, -300);
        CREDO_VERUM(e.gps_praesens);
        CREDO_AEQUALIS_I32(e.latitudo_exif, 5712);
        CREDO_AEQUALIS_I32(e.altitudo_exif, 4284);
    }
}

interior vacuum
_orientationes_probare (
    CredoContextus* c)
{
    s32 o;
    i32 m;

    (vacuum)c;
    per (m = 0; m < (i32)II; m++)
    {
        per (o = 0; o <= (s32)VIII; o++)
        {
            ScriptorTiff s;
                   Campi f = _campi_telephoni();
               ImagoExif e;
                     i32 n;

            f.orientatio  = o;
            n             = _tiff_construere(&s, (b32)m, &f);
            CREDO_AEQUALIS_I32((i32)imago_exif_legere(s.datum, n, &e),
                (i32)IMAGO_EXIF_BENE);
            CREDO_AEQUALIS_I32(e.orientatio, o == 0 ? I : (i32)o);
            CREDO_AEQUALIS_I32((i32)e.orientatio_absens, o
                == 0 ? I : 0);
            CREDO_FALSUM(e.orientatio_mala);
        }
    }
}

/* Review Focus 5: typus aut numerus malus, valor 0 aut IX -> I cum
 * orientatio_mala, status BENE */
interior vacuum
_orientatio_mala_probare (
    CredoContextus* c)
{
    i32 m;
    i32 k;

    (vacuum)c;
    per (m = 0; m < (i32)II; m++)
    {
        per (k = 0; k < (i32)IV; k++)
        {
            ScriptorTiff s;
                   Campi f = _campi_telephoni();
               ImagoExif e;
                     i32 n;
                     s32 q;

            f.orientatio  = VI;
            n             = _tiff_construere(&s, (b32)m, &f);
            q             = _introitus_primus(&s, SIGNUM_ORIENTATIO);
            CREDO_NECESSE(q > 0);
            commutatio (k)
            {
                casus 0:  _duo_ponere(&s, (i32)q + II,
                              TYPUS_LONGUS); frange;
                casus I:  _quattuor_ponere(&s, (i32)q + IV,
                              II);      frange;
                casus II: _duo_ponere(&s, (i32)q + VIII,
                              0);          frange;
                ordinarius: _duo_ponere(&s, (i32)q + VIII,
                                IX);       frange;
            }
            CREDO_AEQUALIS_I32((i32)imago_exif_legere(s.datum, n, &e),
                (i32)IMAGO_EXIF_BENE);
            CREDO_AEQUALIS_I32(e.orientatio, I);
            CREDO_VERUM(e.orientatio_mala);
            CREDO_LITERAE_AEQUALES(e.fabricator, "Apple");
        }
    }
}

interior vacuum
_dies_probare (
    CredoContextus* c)
{
    ScriptorTiff s;
           Campi f;
       ImagoExif e;
             i32 n;

    (vacuum)c;
    /* sine offset et sine subsec */
    f                    = _campi_telephoni();
    f.offset_originalis  = NIHIL;
    f.offset             = NIHIL;
    f.subsec             = NIHIL;
    n                    = _tiff_construere(&s, VERUM, &f);
    CREDO_AEQUALIS_I32((i32)imago_exif_legere(s.datum, n, &e),
        (i32)IMAGO_EXIF_BENE);
    CREDO_VERUM(e.captio.praesens);
    CREDO_FALSUM(e.captio.zona_nota);
    CREDO_AEQUALIS_S32(e.captio.offset_minuta, 0);
    CREDO_AEQUALIS_I32(e.captio.millesimae, 0);

    /* +05:30, subsec "09" = 90 ms, "5" = 500 ms */
    f                    = _campi_telephoni();
    f.offset_originalis  = "+05:30";
    f.subsec             = "09";
    n                    = _tiff_construere(&s, FALSUM, &f);
    (vacuum)imago_exif_legere(s.datum, n, &e);
    CREDO_AEQUALIS_S32(e.captio.offset_minuta, 330);
    CREDO_AEQUALIS_I32(e.captio.millesimae, 90);
    f.subsec  = "5";
    n         = _tiff_construere(&s, FALSUM, &f);
    (vacuum)imago_exif_legere(s.datum, n, &e);
    CREDO_AEQUALIS_I32(e.captio.millesimae, 500);

    /* subsidium: DateTime + OffsetTime */
    f                    = _campi_telephoni();
    f.dies_originalis    = NIHIL;
    f.offset_originalis  = NIHIL;
    f.subsec             = NIHIL;
    f.dies               = "2026:12:01 10:00:00";
    f.offset             = "-06:00";
    n                    = _tiff_construere(&s, VERUM, &f);
    CREDO_AEQUALIS_I32((i32)imago_exif_legere(s.datum, n, &e),
        (i32)IMAGO_EXIF_BENE);
    CREDO_VERUM(e.captio.praesens);
    CREDO_VERUM(e.captio_ex_subsidio);
    CREDO_AEQUALIS_S32(e.captio.dies_hora.dies.dies, 1);
    CREDO_AEQUALIS_S32(e.captio.dies_hora.hora.hora, 10);
    CREDO_AEQUALIS_S32(e.captio.offset_minuta, -360);

    /* nullum tempus */
    f                  = _campi_telephoni();
    f.dies_originalis  = NIHIL;
    f.dies             = NIHIL;
    n                  = _tiff_construere(&s, VERUM, &f);
    (vacuum)imago_exif_legere(s.datum, n, &e);
    CREDO_FALSUM(e.captio.praesens);
}

/* Review Focus 2: dies vacui aut nulli = absens, subsidium tentatur */
interior vacuum
_dies_vacui_probare (
    CredoContextus* c)
{
    constans character* vacui[] = {
        "    :  :     :  :  ", "0000:00:00 00:00:00", NIHIL };
    i32 k;

    (vacuum)c;
    per (k = 0; vacui[k] != NIHIL; k++)
    {
        ScriptorTiff s;
               Campi f = _campi_telephoni();
           ImagoExif e;
                 i32 n;

        f.dies_originalis  = vacui[k];
        f.dies             = "2026:12:01 10:00:00";
        n                  = _tiff_construere(&s, VERUM, &f);
        CREDO_AEQUALIS_I32((i32)imago_exif_legere(s.datum, n, &e),
            (i32)IMAGO_EXIF_BENE);
        CREDO_VERUM(e.captio.praesens);
        CREDO_VERUM(e.captio_ex_subsidio);
        CREDO_AEQUALIS_S32(e.captio.dies_hora.dies.dies, 1);

        f.dies  = vacui[k];
        n       = _tiff_construere(&s, VERUM, &f);
        CREDO_AEQUALIS_I32((i32)imago_exif_legere(s.datum, n, &e),
            (i32)IMAGO_EXIF_BENE);
        CREDO_FALSUM(e.captio.praesens);
    }
}

/* D6: praesentia sola; structura nullum valorem GPS fert */
interior vacuum
_gps_probare (
    CredoContextus* c)
{
    i32 m;

    (vacuum)c;
    per (m = 0; m < (i32)II; m++)
    {
         ScriptorTiff  s;
                Campi  f = _campi_telephoni();
            ImagoExif  e;
          constans i8* octeti = (constans i8*)&e;
                  i32  n;
                  i32  k;
                  b32  inventum = FALSUM;

        n = _tiff_construere(&s, (b32)m, &f);
        (vacuum)imago_exif_legere(s.datum, n, &e);
        CREDO_VERUM(e.gps_praesens);
        /* 5678 et 5432 (minuta decimalia ficta), ordine utroque */
        per (k = 0; k + IV <= (i32)magnitudo(e); k++)
        {
            si (   (octeti[k] == 0x2E && octeti[k + I] == 0x16)
                || (octeti[k] == 0x16 && octeti[k + I] == 0x2E)
                || (octeti[k] == 0x38 && octeti[k + I] == 0x15)
                || (octeti[k] == 0x15 && octeti[k + I] == 0x38))
            {
                inventum = VERUM;
            }
        }
        CREDO_FALSUM(inventum);

        f.gps  = FALSUM;
        n      = _tiff_construere(&s, (b32)m, &f);
        (vacuum)imago_exif_legere(s.datum, n, &e);
        CREDO_FALSUM(e.gps_praesens);
    }
}

/* Review Focus 1: XMP APP1 ante Exif APP1; PNG eXIf; nullum */
interior vacuum
_locator_probare (
    CredoContextus* c)
{
    hic_manens constans character XMP[] =
        "http://ns.adobe.com/xap/1.0/\0<x:xmpmeta/>";
    ScriptorTiff  s;
           Campi  f = _campi_telephoni();
          chorda  fons;
              i8* datum;
             i32  n              = _tiff_construere(&s, VERUM, &f);
             i32  k              = 0;
             i32  longitudo_xmp  = (i32)magnitudo(XMP) - I;
   ImagoOptiones  o;
    ImagoRelatio  r;
       ImagoExif  e;
     constans i8* tiff;
             i32  longitudo;
  ImagoSegmentum  segmenta[II];

    /* JPEG verum: SOI + APP1 XMP + APP1 Exif + reliqua
     * gradus_1x1_q50 */
    fons = filum_legere_totum(
        "probationes/fixa/imago_jpeg/gradus_1x1_q50.jpg", c->piscina);
    CREDO_NECESSE(fons.mensura > ZEPHYRUM);
    datum = (i8*)piscina_allocare(c->piscina, (memoriae_index)(
        (i32)fons.mensura + n + longitudo_xmp + XXXII));
    datum[k++] = 0xFF; datum[k++] = 0xD8;
    datum[k++] = 0xFF; datum[k++] = 0xE1;
    datum[k++] = (i8)((longitudo_xmp + II) >> VIII);
    datum[k++] = (i8)(longitudo_xmp + II);
    memcpy(datum + k, XMP, (size_t)longitudo_xmp);
    k           += longitudo_xmp;
    datum[k++]  = 0xFF; datum[k++] = 0xE1;
    datum[k++] = (i8)((n + VIII) >> VIII);
    datum[k++] = (i8)(n + VIII);
    memcpy(datum + k, "Exif\0\0", VI);
    k += VI;
    memcpy(datum + k, s.datum, (size_t)n);
    k += n;
    memcpy(datum + k, fons.datum + II, (size_t)((i32)fons.mensura
        - II));
    k += (i32)fons.mensura - II;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.segmenta = VERUM;
    CREDO_NECESSE_NON_NIHIL(imago_jpeg_aperire(datum, k, &o, c->piscina,
        &r));
    CREDO_AEQUALIS_I32((i32)imago_exif_invenire(datum, k, &r, &tiff,
        &longitudo), (i32)IMAGO_EXIF_BENE);
    CREDO_AEQUALIS_I32(longitudo, n);
    CREDO_VERUM(memcmp(tiff, s.datum, (size_t)n) == ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)imago_exif_ex_datis(datum, k, &r, &e),
        (i32)IMAGO_EXIF_BENE);
    CREDO_LITERAE_AEQUALES(e.exemplar, "iPhone 15 Pro Max");

    /* JPEG sine APP1 Exif (fixum ipsum) */
    CREDO_NECESSE_NON_NIHIL(imago_jpeg_aperire(fons.datum,
        (i32)fons.mensura, &o, c->piscina, &r));
    CREDO_AEQUALIS_I32((i32)imago_exif_invenire(fons.datum,
        (i32)fons.mensura, &r, &tiff, &longitudo),
        (i32)IMAGO_EXIF_ABSENS);
    CREDO_AEQUALIS_I32((i32)imago_exif_ex_datis(fons.datum,
        (i32)fons.mensura, &r, &e), (i32)IMAGO_EXIF_ABSENS);
    CREDO_AEQUALIS_I32(e.orientatio, I);

    /* PNG eXIf: relatio manu (oneratio TIFF ipsa, sine "Exif\0\0") */
    memset(&r, ZEPHYRUM, magnitudo(r));
    r.forma                = IMAGO_FORMA_PNG;
    segmenta[0].genus      = 0x74455874;   /* tEXt */
    segmenta[0].positus    = 0;
    segmenta[0].longitudo  = IV;
    segmenta[I].genus      = 0x65584966;   /* eXIf */
    segmenta[I].positus    = 0;
    segmenta[I].longitudo  = n;
    r.segmenta             = segmenta;
    r.segmenta_numerus     = II;
    CREDO_AEQUALIS_I32((i32)imago_exif_invenire(s.datum, n, &r, &tiff,
        &longitudo), (i32)IMAGO_EXIF_BENE);
    CREDO_AEQUALIS_I32(longitudo, n);
    CREDO_VERUM(tiff == s.datum);
}

interior vacuum
_structura_mala_probare (
    CredoContextus* c)
{
    ScriptorTiff s;
           Campi f = _campi_telephoni();
       ImagoExif e;
             i32 n;
             s32 q;

    (vacuum)c;
    n = _tiff_construere(&s, VERUM, &f);
    CREDO_AEQUALIS_I32((i32)imago_exif_legere(s.datum, I, &e),
        (i32)IMAGO_EXIF_TRUNCATUM);
    CREDO_AEQUALIS_I32((i32)imago_exif_legere((constans i8*)"XX*\0", IV,
        &e), (i32)IMAGO_EXIF_NON_TIFF);
    CREDO_AEQUALIS_I32((i32)imago_exif_legere(s.datum, VII, &e),
        (i32)IMAGO_EXIF_TRUNCATUM);
    CREDO_AEQUALIS_I32(e.orientatio, I);

    /* magicus non XLII */
    _duo_ponere(&s, II, XLIII);
    CREDO_AEQUALIS_I32((i32)imago_exif_legere(s.datum, n, &e),
        (i32)IMAGO_EXIF_MAGICUS_MALUS);

    /* IFD Exif ad IFD0 ipsam: circulus; IFD0 tamen lecta servatur */
    n = _tiff_construere(&s, VERUM, &f);
    q = _introitus_primus(&s, SIGNUM_EXIF_IFD);
    CREDO_NECESSE(q > 0);
    _quattuor_ponere(&s, (i32)q + VIII, VIII);
    CREDO_AEQUALIS_I32((i32)imago_exif_legere(s.datum, n, &e),
        (i32)IMAGO_EXIF_CIRCULUS);
    CREDO_LITERAE_AEQUALES(e.fabricator, "Apple");

    /* numerus introituum 65535 */
    n = _tiff_construere(&s, FALSUM, &f);
    _duo_ponere(&s, VIII, 0xFFFF);
    CREDO_AEQUALIS_I32((i32)imago_exif_legere(s.datum, n, &e),
        (i32)IMAGO_EXIF_NIMIS_INTROITUUM);

    /* Make: offset ad octetum ultimum (VI octeti petiti) */
    n = _tiff_construere(&s, FALSUM, &f);
    q = _introitus_primus(&s, SIGNUM_FABRICATOR);
    CREDO_NECESSE(q > 0);
    _quattuor_ponere(&s, (i32)q + VIII, n - I);
    CREDO_AEQUALIS_I32((i32)imago_exif_legere(s.datum, n, &e),
        (i32)IMAGO_EXIF_TRUNCATUM);
    CREDO_AEQUALIS_I32(e.orientatio, I);

    /* Model: numerus ultra finem */
    n = _tiff_construere(&s, VERUM, &f);
    q = _introitus_primus(&s, SIGNUM_EXEMPLAR);
    CREDO_NECESSE(q > 0);
    _quattuor_ponere(&s, (i32)q + IV, 0x7FFFFFFF);
    CREDO_AEQUALIS_I32((i32)imago_exif_legere(s.datum, n, &e),
        (i32)IMAGO_EXIF_TRUNCATUM);
}


/* ==================================================
 * Verritio hostilis (in filio, custodia)
 * ================================================== */

interior vacuum
_fractura (
    constans character* genus,
                   i32  positus,
                   i32  valor)
{
    imprimere("  FRACTURA %s: positus %u valor %u\n", genus,
        (insignatus integer)positus, (insignatus integer)valor);
    fflush(stdout);
    abort();
}

/* fructus licitus: status notus, orientatio I..VIII, chordae
 * terminatae */
interior vacuum
_licitum_probare (
       ImagoExifStatus  status,
    constans ImagoExif* e,
    constans character* genus,
                   i32  positus,
                   i32  valor)
{
    si (   (i32)status > (i32)IMAGO_EXIF_NIMIS_INTROITUUM
        || e->orientatio < I || e->orientatio > VIII
        || memchr(e->fabricator, 0, LXIV) == NIHIL
        || memchr(e->exemplar, 0, LXIV)   == NIHIL)
    {
        _fractura(genus, positus, valor);
    }
}

interior vacuum
_verrere (
    b32 magnus)
{
    i8* custodia = (i8*)mmap(NIHIL, (size_t)(II * CUSTODIA_SPATIUM),
        PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -I, ZEPHYRUM);
    ScriptorTiff s;
           Campi f = _campi_telephoni();
             i32 n;
             i32 k;
             i32 g;
             i32 conatus = 0;

    si ((vacuum*)custodia == MAP_FAILED)
    {
        _fractura("praeparatio", 0, 0);
    }
    (vacuum)munmap(custodia + CUSTODIA_SPATIUM,
        (size_t)CUSTODIA_SPATIUM);
    n = _tiff_construere(&s, magnus, &f);
    per (k = 0; k <= n; k++)
    {
               i8* datum = custodia + CUSTODIA_SPATIUM - k;
        ImagoExif  e;

        memcpy(datum, s.datum, (size_t)k);
        _licitum_probare(imago_exif_legere(datum, k, &e), &e,
            "truncatio", k, 0);
        conatus++;
    }
    per (k = 0; k < n; k++)
    {
        per (g = 0; g < (i32)IV; g++)
        {
                   i8* datum = custodia + CUSTODIA_SPATIUM - n;
            ImagoExif  e;

            memcpy(datum, s.datum, (size_t)n);
            datum[k] = g == 0 ? 0x00 : g == I ? 0xFF
                : g == II ? (i8)(datum[k] ^ 0x01) : (i8)(datum[k]
                    ^ 0x80);
            _licitum_probare(imago_exif_legere(datum, n, &e), &e,
                "corruptio", k, g);
            conatus++;
        }
    }
    imprimere("  %s: %u octeti, %u conatus\n", magnus ? "MM" : "II",
        (insignatus integer)n, (insignatus integer)conatus);
    fflush(stdout);
    (vacuum)munmap(custodia, (size_t)CUSTODIA_SPATIUM);
}

interior vacuum
_hostilis_probare (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_NON_PENDET(_verrere(FALSUM), MORA_VERRITIONIS);
    CREDO_NON_PENDET(_verrere(VERUM), MORA_VERRITIONIS);
}


hic_manens constans CredoSectio SECTIONES[] = {
    { "tituli", _tituli_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "orientationes", _orientationes_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "orientatio mala", _orientatio_mala_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "dies", _dies_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "dies vacui", _dies_vacui_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gps", _gps_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "locator", _locator_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "structura mala", _structura_mala_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "hostilis", _hostilis_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("imago_exif", SECTIONES);
}
