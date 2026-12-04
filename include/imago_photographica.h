/* imago_photographica.h - photographia telephoni servata, erecta ad
 * quamvis magnitudinem, datata (spec project-specs/
 * imago-photographica-spec.md)
 *
 * VOCATIO (spec V.1): octeti + latus longum -> imago sRGB erecta
 * magnitudinis exactae. Intus: limites ex capite (D11), index
 * segmentorum -> EXIF et profilum, scala decodificatoris maxima quae
 * capsam non minorem relinquit, fasciae in deminutorem exactum
 * (imago_deminutio), DEINDE orientatio (D4: deminuere deinde rotare),
 * DEINDE P3 -> sRGB (D8). Numquam auget: imago capsa minor ad
 * magnitudinem suam erecta redditur.
 *
 * MAGNITUDO EXACTA (spec I: numquam imago_scalare_ad_limites, quae bis
 * truncat): latus longum = L, breve = (2 * breve * L + longum) /
 * (2 * longum), saltem I. 5712x4284 -> 1600x1200 per scalam II.
 *
 * PURUM (D2): nulla plagula, nullum rete, nullum volumen; recordum et
 * octeti exemplarium redduntur, vocans servat (volumen hodie, situlae
 * postea). ORIGINALE NUMQUAM MUTATUR NEC RECODIFICATUR (D3).
 *
 * LOCUS NUMQUAM SERVATUR (D6): recordum solum gps_praesens fert;
 * exemplaria PNG recodificata sine EXIF. Originale tamen IFD GPS ut
 * camera scripsit tenet (via Safari eum servat, mensuratum 2026-12-02):
 * quidquid extra domum communicatur exemplar esse debet.
 *
 * RECORDUM UNUM PER ORIGINALE (D13): clavis SHA-256 octetorum ut
 * accepti; receptiones separatae. Identitas captionis (fabricator,
 * exemplar, DateTimeOriginal, SubSec, offset) campus indicis, non
 * clavis: iOS in omni conversione Safari UUID novum in nota
 * fabricatoris scribit, ergo eadem photographia bis missa duos octetos
 * habet (decisio Frani 2026-12-02, a+b).
 *
 * RECEPTA (D9): exemplaria clave SHA-256 originalis + latus +
 * IMAGO_PHOTOGRAPHICA_RECEPTA_VERSIO; intra versionem regeneratio
 * octetim eadem. Versio augetur cum decodificator, filtrum, color aut
 * codificator exitum mutare potest.
 *
 * MEMORIA (V.2; mensurata T6, probatio_imago_photographica memoria):
 * capsa w x h, fons L x A ad scalam s (Ls = ceil(L / s)), octeti:
 *   emissio 4wh, + 4wh copia erecta si orientatio non I
 *   + accumulatores 64w + tabula columnarum 8 Ls
 *   + decodificator sequentialis <= 256 Ls + 512 KiB
 *   + progressivus (4:2:0), per MCU impletam: IV quadra lucis et II
 *     chromatis, quodque II octeti per coefficientem servatum + VIII
 *     (larva) si non omnes LXIV servantur; lux (8/s)^2, chroma
 *     min(8, 16/s)^2. (Spec V.2 larvam omisit: 48 MP ad 1/4 acervus
 *     ~27 MB, non 18.)
 * Mensurata: 24 MP -> 1600 sequentialis 8.1 MB (orientatio I), 15.7
 * MB (VI), progressivus VI 55.5 MB (scala II); 48 MP -> 1600
 * sequentialis VI 15.6 MB, progressivus VI 43.0 MB (scala IV); -> 256
 * sequentialis 0.26 MB, progressivus 7.1 / 14.0 MB. inspicere 24 MP
 * sequentialis 33 KB (lector ad scalam VIII, nulla fascia; progressivus
 * tamen scansiones omnes legit). PNG Adam7 imaginem totam tenet (4F +
 * fluxus inflatus; telephona non mittunt). Magnitudo plena erecta
 * (latus 0): 4F, + 4F si orientatio non I.
 *
 * USUS:
 *   Imago erecta; ImagoPhotographiae de;
 *   si (imago_photographiam_erigere(datum, mensura, 1600, NIHIL,
 *       piscina, &erecta, &de) != IMAGO_PHOTOGRAPHICA_BENE)
 *       ... imago_photographica_nuntius(status, de.forma) ...
 */
#ifndef IMAGO_PHOTOGRAPHICA_H
#define IMAGO_PHOTOGRAPHICA_H

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "imago_typus.h"
#include "imago_forma.h"
#include "imago_exif.h"
#include "imago_profilum.h"

/* <aedilis corpus="lib/imago_photographica.c"/> */
/* <aedilis corpus="lib/imago_photographica_recordum.c"/> */

#define IMAGO_PHOTOGRAPHICA_RECEPTA_VERSIO    I

/* limites praefiniti (D11; Franus 2026-11-30: L MP et latus 8192;
 * octeti LXIV MiB, ruling T1) */
#define IMAGO_PHOTOGRAPHICA_PIXELA_ORDINARIA  50000000
#define IMAGO_PHOTOGRAPHICA_LATUS_ORDINARIUM  8192
#define IMAGO_PHOTOGRAPHICA_OCTETI_ORDINARII  67108864

#define IMAGO_PHOTOGRAPHICA_EXEMPLARIA_MAXIMA IV

/* notae (bits in ImagoPhotographiae.notae) */
/* magnitudo EXIF a capite imaginis differt */
#define IMAGO_PHOTOGRAPHICA_NOTA_DIMENSIONES_EXIF 0x01
#define IMAGO_PHOTOGRAPHICA_NOTA_PROFILUM_MALUM   0x02

/* 0 = praefinitum */
nomen structura {
    i32 octeti_maximi;
    i32 pixela_maxima;
    i32 latus_maximum;
} ImagoPhotographicaOptiones;

nomen enumeratio {
    IMAGO_PHOTOGRAPHICA_BENE = 0,
    IMAGO_PHOTOGRAPHICA_NIMIS_OCTETORUM,
    IMAGO_PHOTOGRAPHICA_NIMIS_PIXELORUM,
    IMAGO_PHOTOGRAPHICA_LATUS_NIMIUM,
    IMAGO_PHOTOGRAPHICA_NON_IMAGO,
    /* HEIC, WebP...: forma nominata */
    IMAGO_PHOTOGRAPHICA_FORMA_NON_DECODIFICATA,
    /* status decodificatoris traditus */
    IMAGO_PHOTOGRAPHICA_MALA,
    IMAGO_PHOTOGRAPHICA_MEMORIA
} ImagoPhotographicaStatus;

/* quod capita et metadata dicunt (sine pixelis decodificatis) */
nomen structura {
       ImagoForma forma;
              i32 latitudo;          /* caput imaginis (verum) */
              i32 altitudo;
        ImagoExif exif;
    ImagoProfilum profilum;
              i32 notae;
      ImagoStatus status_decodificatoris; /* si MALA */
} ImagoPhotographiae;

/*
 * imago_photographica_nuntius - sententia una ANGLICE quam pagina
 * telephoni monstrare potest (Franus 2026-12-02: textus usui exhibitus
 * Anglicus est; identificatores et nuntii interni Latini manent).
 * Forma nominatur ubi refert ("HEIF photos are not supported yet: set
 * the camera to Most Compatible, or send as JPEG.").
 */
constans character*
imago_photographica_nuntius (
    ImagoPhotographicaStatus status,
                  ImagoForma forma);

/* capita, index, EXIF, profilum; nulla decodificatio pixelorum */
ImagoPhotographicaStatus
imago_photographiam_inspicere (
                            constans i8* datum,
                                    i32  mensura,
    constans ImagoPhotographicaOptiones* optiones,
                                Piscina* piscina,
                     ImagoPhotographiae* de);

/*
 * imago_photographiam_erigere - spec V.1
 *
 * latus_longum 0 = magnitudo plena erecta (ad petitionem: 8 octeti per
 * pixelum, V.2). optiones NIHIL = praefinita. ex nulla nisi BENE.
 */
ImagoPhotographicaStatus
imago_photographiam_erigere (
                            constans i8* datum,
                                    i32  mensura,
                                    i32  latus_longum,
    constans ImagoPhotographicaOptiones* optiones,
                                Piscina* piscina,
                                  Imago* ex,
                     ImagoPhotographiae* de);


/* ==================================================
 * Recordum et receptiones (pars V; lib/imago_photographica_recordum.c)
 * ================================================== */

/* exemplar derivatum: cache - deletum nihil perdit */
nomen structura {
          i32 latus_longum;     /* capsa petita */
          i32 latitudo;         /* magnitudo exacta erecta */
          i32 altitudo;
    character forma[VIII];      /* "PNG" (D10: forma nominatur) */
           i8 friatio[XXXII];   /* SHA-256 octetorum exemplaris */
} ImagoExemplar;

nomen structura {
               i8 friatio[XXXII];   /* SHA-256 originalis: CLAVIS */
              i64 octeti;
       ImagoForma forma;
              i32 latitudo;
              i32 altitudo;
        ImagoExif exif;             /* sine GPS praeter praesentiam */
    ImagoProfilum profilum;
              i32 notae;
              i32 recepta_versio;
           chorda identitas_captionis; /* vacua si EXIF deficit */
    ImagoExemplar exemplaria[IMAGO_PHOTOGRAPHICA_EXEMPLARIA_MAXIMA];
              i32 exemplaria_numerus;
} ImagoRecordum;

/* instans UTC (millesimae ab MCMLXX) - tempus mittentis
 * (File.lastModified in pagina) et receptionis */
nomen structura {
    s64 millesimae_unix;
    b32 praesens;
} ImagoInstans;

/* receptio: eventus missionis; ad recordum per friationem (D13) */
nomen structura {
              i8 friatio_originalis[XXXII];
          chorda mittens;
          chorda nota;
    ImagoInstans tempus_mittentis;
    ImagoInstans tempus_receptionis;
} ImagoReceptio;

/*
 * imago_recordum_facere - SHA-256, inspectio, et exemplar PNG unum per
 * latus in 'latera' (spec: 256, 1600). exemplaria[k] = octeti PNG
 * lateris k (in piscina; NIHIL licet); vocans eos servat. Numerus
 * supra IMAGO_PHOTOGRAPHICA_EXEMPLARIA_MAXIMA ad eum truncatur; 0 =
 * inspectio sola. Memoria: erectiones in eadem piscina summantur (una
 * per latus). Identitas captionis ex EXIF (vacua sine
 * DateTimeOriginal). In defectu recordum quantum notum est fert.
 */
ImagoPhotographicaStatus
imago_recordum_facere (
                            constans i8* datum,
                                    i32  mensura,
                           constans i32* latera,
                                    i32  numerus,
    constans ImagoPhotographicaOptiones* optiones,
                                Piscina* piscina,
                          ImagoRecordum* recordum,
                                 chorda* exemplaria);

/* textus STML (legibilis homini et horreo); legere FALSUM si malum.
 * Forma in lib/imago_photographica_recordum.c. Textus liber
 * (fabricator, exemplar, identitas, mittens, nota): valor cum '"' in
 * forma <@titulus=> (stml_attributum_addere). NORMALIZATUR quia STML
 * id non reddit: "\r\n" et "\r" -> "\n", cursus spatiorum in margine
 * qui lineam novam continet removetur, vacuum = absens. Ergo
 * legere(scribere(r)) campos normalizatos reddit et
 * scribere(legere(t)) == t. */
chorda
imago_recordum_scribere (
    constans ImagoRecordum* recordum,
                   Piscina* piscina);

b32
imago_recordum_legere (
            chorda  textus,
           Piscina* piscina,
     ImagoRecordum* recordum);

chorda
imago_receptionem_scribere (
    constans ImagoReceptio* receptio,
                   Piscina* piscina);

b32
imago_receptionem_legere (
            chorda  textus,
           Piscina* piscina,
     ImagoReceptio* receptio);

#endif /* IMAGO_PHOTOGRAPHICA_H */
