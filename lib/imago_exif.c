/* imago_exif.c - capsam TIFF EXIF legere (imago_photographica T2)
 *
 * Lector: IFD0 et IFD Exif solae; IFD GPS numquam visitatur (D6: solum
 * praesentia indicis 0x8825), IFD1 (pictura minor) neglegitur. Omnis
 * lectio contra mensuram in i64 probatur ANTE lectionem. Introitus
 * cuius valor extra capsam stat praetermittitur et status TRUNCATUM
 * fit; quae iam lecta sunt servantur.
 *
 * Tempus: "YYYY:MM:DD HH:MM:SS" hic parsatur, non per fasti_ex_iso
 * (fractiones secundorum recusat; SubSecTime separatum est). Vacua et
 * nulla = absens.
 */
#include "imago_exif.h"
#include <string.h>

/* typi TIFF */
#define TYPUS_OCTETUS      I
#define TYPUS_ASCII        II
#define TYPUS_BREVIS       III
#define TYPUS_LONGUS       IV
#define TYPUS_IFD          XIII

/* signa */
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

/* genera segmentorum (imago_forma.h) */
#define GENUS_APPLICATIO_PRIMA  0xE1
#define GENUS_EXIF  0x65584966

nomen structura {
    constans i8* datum;
            i32  mensura;
            b32  magnus;
            i32  visitatae[IMAGO_EXIF_IFD_MAXIMAE];
            i32  visitatarum;
} LectorTiff;

/* chordae ASCII collectae ante iudicium temporis */
nomen structura {
    constans i8* textus;
            i32  longitudo;
} Ascii;

nomen structura {
    Ascii dies;
    Ascii dies_originalis;
    Ascii offset;
    Ascii offset_originalis;
    Ascii subsec;
      i32 exif_ifd;
      b32 exif_ifd_praesens;
} Collecta;


/* ==================================================
 * Lectio numerorum
 * ================================================== */

interior b32
_intra (
    constans LectorTiff* l,
                    i64  positus,
                    i64  longitudo)
{
    redde positus + longitudo <= (i64)l->mensura;
}

interior i32
_duo (
    constans LectorTiff* l,
                    i32  p)
{
    redde l->magnus
        ? ((i32)l->datum[p] << VIII) | (i32)l->datum[p + I]
        : ((i32)l->datum[p + I] << VIII) | (i32)l->datum[p];
}

interior i32
_quattuor (
    constans LectorTiff* l,
                    i32  p)
{
    redde l->magnus
        ? (_duo(l, p) << XVI) | _duo(l, p + II)
        : (_duo(l, p + II) << XVI) | _duo(l, p);
}

interior i32
_magnitudo_typi (
    i32 typus)
{
    commutatio (typus)
    {
        casus 1: casus 2: casus 6: casus 7:
            redde I;
        casus 3: casus 8:
            redde II;
        casus 4: casus 9: casus 11: casus 13:
            redde IV;
        casus 5: casus 10: casus 12:
            redde VIII;
        ordinarius:
            redde 0;
    }
}

/* positus valoris introitus q; FALSUM si extra capsam aut typus
 * ignotus */
interior b32
_valorem_invenire (
    constans LectorTiff* l,
                    i32  q,
                    i32* positus,
                    i32* numerus)
{
    i32 typus        = _duo(l, q + II);
    i32 magnitudo_t  = _magnitudo_typi(typus);
    i64 longitudo;

    *numerus   = _quattuor(l, q + IV);
    longitudo  = (i64)magnitudo_t * (i64)*numerus;
    si (magnitudo_t == 0)
    {
        redde FALSUM;
    }
    si (longitudo <= IV)
    {
        *positus = q + VIII;
        redde VERUM;
    }
    *positus = _quattuor(l, q + VIII);
    redde _intra(l, (i64)*positus, longitudo);
}


/* ==================================================
 * Tempus
 * ================================================== */

interior b32
_cifrae (
    constans i8* p,
            i32  n,
            s32* valor)
{
    i32 k;

    *valor = 0;
    per (k = 0; k < n; k++)
    {
        si (p[k] < '0' || p[k] > '9')
        {
            redde FALSUM;
        }
        *valor = *valor * X + (s32)(p[k] - '0');
    }
    redde VERUM;
}

/* "YYYY:MM:DD HH:MM:SS"; vacua, nulla aut extra fines -> FALSUM */
interior b32
_diem_parsare (
       Ascii  a,
    DiesHora* ex)
{
    constans i8* p = a.textus;

    si (p == NIHIL || a.longitudo < XIX)
    {
        redde FALSUM;
    }
    si (   p[IV]  != ':' || p[VII] != ':' || p[XIII] != ':'
        || p[XVI] != ':')
    {
        redde FALSUM;
    }
    si (   !_cifrae(p, IV, &ex->dies.annus)
        || !_cifrae(p + V, II, &ex->dies.mensis)
        || !_cifrae(p + VIII, II, &ex->dies.dies)
        || !_cifrae(p + XI, II, &ex->hora.hora)
        || !_cifrae(p + XIV, II, &ex->hora.minutum)
        || !_cifrae(p + XVII, II, &ex->hora.secundum))
    {
        redde FALSUM;
    }
    redde ex->dies.annus >= I && ex->dies.mensis >= I
        && ex->dies.mensis <= XII && ex->dies.dies >= I
        && ex->dies.dies <= XXXI && ex->hora.hora <= XXIII
        && ex->hora.minutum <= LIX && ex->hora.secundum <= LIX;
}

/* "+HH:MM" aut "-HH:MM" */
interior b32
_offset_parsare (
    Ascii  a,
      s32* minuta)
{
     constans i8* p = a.textus;
             s32  horae;
             s32  min;

    si (   p      == NIHIL || a.longitudo < VI
        || (p[0] != '+' && p[0] != '-')
        || p[III] != ':' || !_cifrae(p + I, II, &horae)
        || !_cifrae(p + IV, II, &min) || horae > XXIII || min > LIX)
    {
        redde FALSUM;
    }
    *minuta = horae * LX + min;
    si (p[0] == '-')
    {
        *minuta = -*minuta;
    }
    redde VERUM;
}

/* fractio decimalis: cifrae tres primae, dextra zephyris impletae */
interior i32
_millesimae (
    Ascii a)
{
    i32 valor = 0;
    i32 k;

    si (a.textus == NIHIL)
    {
        redde 0;
    }
    per (k = 0; k < III; k++)
    {
        i32 cifra = 0;

        si (   k < a.longitudo && a.textus[k] >= '0'
            && a.textus[k] <= '9')
        {
            cifra = (i32)(a.textus[k] - '0');
        }
        alioquin
        {
            /* finis cifrarum: reliqua zephyri */
            a.longitudo = k;
        }
        valor = valor * X + cifra;
    }
    redde valor;
}


/* ==================================================
 * IFD
 * ================================================== */

interior vacuum
_praefinita (
    ImagoExif* e)
{
    memset(e, ZEPHYRUM, magnitudo(*e));
    e->orientatio         = I;
    e->orientatio_absens  = VERUM;
}

interior vacuum
_notare (
    ImagoExifStatus* status,
    ImagoExifStatus  novus)
{
    si (*status == IMAGO_EXIF_BENE)
    {
        *status = novus;
    }
}

/* ASCII in characteres[LXIV]: usque ad NUL, LXIII ad summum, spatia
 * finalia abscisa */
interior vacuum
_ascii_copiare (
    constans LectorTiff* l,
                    i32  positus,
                    i32  numerus,
              character* ex)
{
    i32 n = 0;

    dum (   n < numerus && n < LXIII
         && l->datum[positus + n] != 0)
    {
        ex[n] = (character)l->datum[positus + n];
        n++;
    }
    dum (n > 0 && ex[n - I] == ' ')
    {
        n--;
    }
    ex[n] = '\0';
}

interior b32
_ascii_capere (
    constans LectorTiff* l,
                    i32  q,
                  Ascii* a)
{
    i32 positus;
    i32 numerus;

    si (   _duo(l, q + II) != TYPUS_ASCII
        || !_valorem_invenire(l, q, &positus, &numerus))
    {
        redde FALSUM;
    }
    a->textus     = l->datum + positus;
    a->longitudo  = numerus;
    redde VERUM;
}

/* numerus unus BREVIS aut LONGUS */
interior b32
_numerum_capere (
    constans LectorTiff* l,
                    i32  q,
                    i32* valor)
{
    i32 typus = _duo(l, q + II);

    si (_quattuor(l, q + IV) != I)
    {
        redde FALSUM;
    }
    si (typus == TYPUS_BREVIS)
    {
        *valor = _duo(l, q + VIII);
        redde VERUM;
    }
    si (typus == TYPUS_LONGUS || typus == TYPUS_IFD)
    {
        *valor = _quattuor(l, q + VIII);
        redde VERUM;
    }
    redde FALSUM;
}

interior ImagoExifStatus
_ifd_legere (
    LectorTiff* l,
           i32  positus,
           b32  prima,
     ImagoExif* e,
      Collecta* collecta)
{
    ImagoExifStatus status = IMAGO_EXIF_BENE;
                i32 n;
                i32 k;

    per (k = 0; k < l->visitatarum; k++)
    {
        si (l->visitatae[k] == positus)
        {
            redde IMAGO_EXIF_CIRCULUS;
        }
    }
    si (l->visitatarum >= IMAGO_EXIF_IFD_MAXIMAE)
    {
        redde IMAGO_EXIF_NIMIS_INTROITUUM;
    }
    l->visitatae[l->visitatarum++] = positus;
    si (!_intra(l, (i64)positus, II))
    {
        redde IMAGO_EXIF_TRUNCATUM;
    }
    n = _duo(l, positus);
    si (n > IMAGO_EXIF_INTROITUS_MAXIMI)
    {
        redde IMAGO_EXIF_NIMIS_INTROITUUM;
    }
    si (!_intra(l, (i64)positus + II, (i64)n * XII))
    {
        redde IMAGO_EXIF_TRUNCATUM;
    }
    per (k = 0; k < n; k++)
    {
        i32 q       = positus + II + k * XII;
        i32 signum  = _duo(l, q);
        i32 valor;
        i32 locus;
        i32 numerus;

        si (prima)
        {
            commutatio (signum)
            {
                casus SIGNUM_FABRICATOR:
                casus SIGNUM_EXEMPLAR:
                    si (   _duo(l, q + II) == TYPUS_ASCII
                        && _valorem_invenire(l, q, &locus, &numerus))
                    {
                        _ascii_copiare(l, locus, numerus,
                            signum == SIGNUM_FABRICATOR ? e->fabricator
                            : e->exemplar);
                    }
                    alioquin si (_duo(l, q + II) == TYPUS_ASCII)
                    {
                        _notare(&status, IMAGO_EXIF_TRUNCATUM);
                    }
                    frange;
                casus SIGNUM_ORIENTATIO:
                    e->orientatio_absens = FALSUM;
                    si (   _duo(l, q + II) == TYPUS_BREVIS
                        && _numerum_capere(l, q, &valor) && valor >= I
                        && valor           <= VIII)
                    {
                        e->orientatio = valor;
                    }
                    alioquin
                    {
                        e->orientatio       = I;
                        e->orientatio_mala  = VERUM;
                    }
                    frange;
                casus SIGNUM_DIES:
                    si (!_ascii_capere(l, q, &collecta->dies))
                    {
                        _notare(&status, IMAGO_EXIF_TRUNCATUM);
                    }
                    frange;
                casus SIGNUM_EXIF_IFD:
                    si (_numerum_capere(l, q, &valor))
                    {
                        collecta->exif_ifd           = valor;
                        collecta->exif_ifd_praesens  = VERUM;
                    }
                    frange;
                casus SIGNUM_GPS_IFD:
                    /* D6: praesentia sola, IFD numquam legitur */
                    e->gps_praesens = VERUM;
                    frange;
                ordinarius:
                    frange;
            }
        }
        alioquin
        {
            Ascii* a = NIHIL;

            commutatio (signum)
            {
                casus SIGNUM_DIES_ORIG:
                    a = &collecta->dies_originalis;
                    frange;
                casus SIGNUM_OFFSET:
                    a = &collecta->offset;
                    frange;
                casus SIGNUM_OFFSET_ORIG:
                    a = &collecta->offset_originalis;
                    frange;
                casus SIGNUM_FRACTIO_ORIG:
                    a = &collecta->subsec;
                    frange;
                casus SIGNUM_LATITUDO:
                    si (_numerum_capere(l, q, &valor))
                    {
                        e->latitudo_exif = valor;
                    }
                    frange;
                casus SIGNUM_ALTITUDO:
                    si (_numerum_capere(l, q, &valor))
                    {
                        e->altitudo_exif = valor;
                    }
                    frange;
                ordinarius:
                    frange;
            }
            si (a != NIHIL && !_ascii_capere(l, q, a))
            {
                _notare(&status, IMAGO_EXIF_TRUNCATUM);
            }
        }
    }
    redde status;
}

/* captio ex collectis (D7): originalis, aliter subsidium */
interior vacuum
_captionem_ponere (
    constans Collecta* collecta,
            ImagoExif* e)
{
     ImagoTempus* t = &e->captio;
           Ascii  offset;

    si (_diem_parsare(collecta->dies_originalis, &t->dies_hora))
    {
        offset         = collecta->offset_originalis;
        t->millesimae  = _millesimae(collecta->subsec);
    }
    alioquin si (_diem_parsare(collecta->dies, &t->dies_hora))
    {
        offset                 = collecta->offset;
        e->captio_ex_subsidio  = VERUM;
    }
    alioquin
    {
        memset(t, ZEPHYRUM, magnitudo(*t));
        redde;
    }
    t->praesens   = VERUM;
    t->zona_nota  = _offset_parsare(offset, &t->offset_minuta);
    si (!t->zona_nota)
    {
        t->offset_minuta = 0;
    }
}


/* ==================================================
 * Functiones publicae
 * ================================================== */

ImagoExifStatus
imago_exif_legere (
    constans i8* tiff,
            i32  mensura,
      ImagoExif* exif)
{
         LectorTiff l;
           Collecta collecta;
    ImagoExifStatus status;
    ImagoExifStatus secundus;

    _praefinita(exif);
    memset(&collecta, ZEPHYRUM, magnitudo(collecta));
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.datum    = tiff;
    l.mensura  = mensura;
    si (tiff == NIHIL || mensura < II)
    {
        redde IMAGO_EXIF_TRUNCATUM;
    }
    si (tiff[0] == 'M' && tiff[I] == 'M')
    {
        l.magnus = VERUM;
    }
    alioquin si (tiff[0] != 'I' || tiff[I] != 'I')
    {
        redde IMAGO_EXIF_NON_TIFF;
    }
    si (mensura < VIII)
    {
        redde IMAGO_EXIF_TRUNCATUM;
    }
    si (_duo(&l, II) != XLII)
    {
        redde IMAGO_EXIF_MAGICUS_MALUS;
    }
    status = _ifd_legere(&l, _quattuor(&l, IV), VERUM, exif, &collecta);
    si (   collecta.exif_ifd_praesens
        && status != IMAGO_EXIF_CIRCULUS
        && status != IMAGO_EXIF_NIMIS_INTROITUUM)
    {
        secundus = _ifd_legere(&l, collecta.exif_ifd, FALSUM, exif,
            &collecta);
        _notare(&status, secundus);
    }
    _captionem_ponere(&collecta, exif);
    redde status;
}

ImagoExifStatus
imago_exif_invenire (
                 constans i8*  datum,
                         i32   mensura,
       constans ImagoRelatio*  relatio,
                 constans i8** tiff,
                         i32*  longitudo)
{
    i32 k;

    *tiff       = NIHIL;
    *longitudo  = 0;
    si (   datum             == NIHIL || relatio == NIHIL
        || relatio->segmenta == NIHIL)
    {
        redde IMAGO_EXIF_ABSENS;
    }
    per (k = 0; k < relatio->segmenta_numerus; k++)
    {
        constans ImagoSegmentum* s = &relatio->segmenta[k];

        si ((i64)s->positus + (i64)s->longitudo > (i64)mensura)
        {
            perge;
        }
        si (   relatio->forma == IMAGO_FORMA_JPEG
            && s->genus == GENUS_APPLICATIO_PRIMA
            && s->longitudo >= VI
            && memcmp(datum + s->positus, "Exif\0\0", VI) == ZEPHYRUM)
        {
            *tiff       = datum + s->positus + VI;
            *longitudo  = s->longitudo - VI;
            redde IMAGO_EXIF_BENE;
        }
        si (relatio->forma == IMAGO_FORMA_PNG && s->genus == GENUS_EXIF)
        {
            *tiff       = datum + s->positus;
            *longitudo  = s->longitudo;
            redde IMAGO_EXIF_BENE;
        }
    }
    redde IMAGO_EXIF_ABSENS;
}

ImagoExifStatus
imago_exif_ex_datis (
              constans i8* datum,
                      i32  mensura,
    constans ImagoRelatio* relatio,
                ImagoExif* exif)
{
    constans i8* tiff;
            i32  longitudo;

    si (imago_exif_invenire(datum, mensura, relatio, &tiff, &longitudo)
        != IMAGO_EXIF_BENE)
    {
        _praefinita(exif);
        redde IMAGO_EXIF_ABSENS;
    }
    redde imago_exif_legere(tiff, longitudo, exif);
}
