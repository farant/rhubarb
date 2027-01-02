/* ludus_servatus.c - vide ludus_servatus.h
 *
 * Index (praesentia voluminis "servatus/index"), linea per rem:
 *
 *   forma 1 | ludus X | versio N | campus X | sigillum X | summa X |
 *   tempus N | seq N | catena HEX | probatio HEX
 *
 * catena = SHA-256 (catena prior + textus acti) per acta progressus;
 * probatio = SHA-256 linearum superiorum. Ita octetus mutatus quem
 * sqlite non videt invenitur. Actis checkpoint et cursoris catena non
 * eget: ex illis refici possunt.
 */

#include "ludus_servatus.h"
#include "chorda_aedificator.h"
#include "filum.h"
#include "ludus_exemplaria_index.h"
#include "ludus_servatus_interna.h"
#include "scrinium.h"
#include "sigillum.h"
#include <stdio.h>
#include <string.h>

#define FORMA            I
#define CLAVIS_INDICIS   "servatus/index"
#define CLAVIS_CAMPI     "servatus/campus/"
#define GENUS_ACTORUM    "constitutio-progressus/editio"
#define SEPOSITA_MAXIMA  9999u
#define VIAE_CAPACITAS   (LUDUS_SERVATUS_VIA_MAXIMA + XXXII)
#define TENTAMINIS_MENSURA  65536u   /* "-shm" et prima pars "-wal" */

structura LudusServatus {
              Piscina* piscina;
            FilumSera* sera;
              Volumen* volumen;
          Constitutio* tabula;
      ConstitutioActa* acta;
               chorda  ludus;
                  i32  versio;
                  s64  seq;            /* acti ultimi in catena */
             Sigillum  catena;
                  b32  fractus;
};

nomen structura {
                   i32 forma;
                chorda ludus;
                   i32 versio;
    LudusServatusIndex index;
                   s64 seq;
                chorda catena;
} IndexLectus;

interior chorda
_vacua (vacuum)
{
    chorda c;

    c.datum    = NIHIL;
    c.mensura  = ZEPHYRUM;
    redde c;
}

interior b32
_via_licet (
    constans character* via)
{
    redde via && via[ZEPHYRUM]
        && strlen(via) <= LUDUS_SERVATUS_VIA_MAXIMA;
}


/* ==================================================
 * Index
 * ================================================== */

interior vacuum
_lineam_scribere (
      ChordaAedificator* a,
     constans character* clavis,
                 chorda  valor)
{
    i32 i;

    (vacuum)chorda_aedificator_appendere_literis(a, clavis);
    (vacuum)chorda_aedificator_appendere_character(a, ' ');
    per (i = ZEPHYRUM; i < valor.mensura; i++)
    {
        i8 c = valor.datum[i];

        (vacuum)chorda_aedificator_appendere_character(a,
            c < 0x20u ? ' ' : (character)c);
    }
    (vacuum)chorda_aedificator_appendere_character(a, '\n');
}

interior vacuum
_numerum_scribere (
      ChordaAedificator* a,
     constans character* clavis,
                    s64  numerus,
                Piscina* piscina)
{
    _lineam_scribere(a, clavis, chorda_ex_s64(numerus, piscina));
}

interior chorda
_indicem_scribere (
         constans LudusServatus* s,
    constans LudusServatusIndex* index,
                        Piscina* piscina)
{
    ChordaAedificator* a = chorda_aedificator_creare(piscina, DXII);
             Sigillum  probatio;
            character  hex[SIGILLUM_HEX_MENSURA];
               chorda  textus;

    _numerum_scribere(a, "forma", FORMA, piscina);
    _lineam_scribere(a, "ludus", s->ludus);
    _numerum_scribere(a, "versio", (s64)s->versio, piscina);
    _lineam_scribere(a, "campus", index->campus);
    _lineam_scribere(a, "sigillum", index->sigillum);
    _lineam_scribere(a, "summa", index->summa);
    _numerum_scribere(a, "tempus", index->tempus, piscina);
    _numerum_scribere(a, "seq", s->seq, piscina);
    sigillum_hex(&s->catena, hex);
    _lineam_scribere(a, "catena", chorda_ex_literis(hex, piscina));
    textus    = chorda_aedificator_finire(a);
    probatio  = sigillum_computare(textus.datum,
        (memoriae_index)textus.mensura);
    sigillum_hex(&probatio, hex);
    a = chorda_aedificator_creare(piscina, textus.mensura + C);
    (vacuum)chorda_aedificator_appendere_chorda(a, textus);
    _lineam_scribere(a, "probatio", chorda_ex_literis(hex, piscina));
    redde chorda_aedificator_finire(a);
}

/* linea "clavis valor" ad *locum; FALSUM si alia est */
interior b32
_lineam_legere (
                 chorda  textus,
                    i32* locus,
     constans character* clavis,
                 chorda* valor)
{
    i32 n      = (i32)strlen(clavis);
    i32 finis  = *locus;

    dum (finis < textus.mensura && textus.datum[finis] != '\n')
    {
        finis++;
    }
    si (   finis >= textus.mensura || finis < *locus + n + I
        || memcmp(textus.datum + *locus, clavis, n) != ZEPHYRUM
        || textus.datum[*locus + n] != ' ')
    {
        redde FALSUM;
    }
    valor->datum    = textus.datum + *locus + n + I;
    valor->mensura  = finis - *locus - n - I;
    *locus          = finis + I;
    redde VERUM;
}

interior b32
_numerum_legere (
                 chorda  textus,
                    i32* locus,
     constans character* clavis,
                    s64* numerus)
{
    chorda valor;

    redde _lineam_legere(textus, locus, clavis, &valor)
        && chorda_ut_s64(valor, numerus);
}

/* BONUS, NOVIOR aut LAESUS. Forma prima legitur: cetera formae
 * novioris ignota sunt */
interior LudusServatusStatus
_indicem_legere (
         chorda  textus,
    IndexLectus* l)
{
     Sigillum probatio;
    character hex[SIGILLUM_HEX_MENSURA];
       chorda valor;
          s64 forma;
          s64 versio;
          i32 locus = ZEPHYRUM;
          i32 ante;

    memset(l, ZEPHYRUM, magnitudo(*l));
    si (!_numerum_legere(textus, &locus, "forma", &forma) || forma < I)
    {
        redde LUDUS_SERVATUS_LAESUS;
    }
    si (forma > FORMA)
    {
        redde LUDUS_SERVATUS_NOVIOR;
    }
    si (   !_lineam_legere(textus, &locus, "ludus", &l->ludus)
        || !_numerum_legere(textus, &locus, "versio", &versio)
        || !_lineam_legere(textus, &locus, "campus", &l->index.campus)
        || !_lineam_legere(textus, &locus, "sigillum",
            &l->index.sigillum)
        || !_lineam_legere(textus, &locus, "summa", &l->index.summa)
        || !_numerum_legere(textus, &locus, "tempus", &l->index.tempus)
        || !_numerum_legere(textus, &locus, "seq", &l->seq)
        || !_lineam_legere(textus, &locus, "catena", &l->catena))
    {
        redde LUDUS_SERVATUS_LAESUS;
    }
    ante      = locus;
    probatio  = sigillum_computare(textus.datum, (memoriae_index)ante);
    sigillum_hex(&probatio, hex);
    si (   !_lineam_legere(textus, &locus, "probatio", &valor)
        || !chorda_aequalis_literis(valor, hex))
    {
        redde LUDUS_SERVATUS_LAESUS;
    }
    l->forma   = (i32)forma;
    l->versio  = (i32)versio;
    redde LUDUS_SERVATUS_BONUS;
}


/* ==================================================
 * Catena
 * ================================================== */

/* acta progressus post s->seq in catenam; FALSUM si legi non
 * possunt */
interior b32
_catenam_producere (
    LudusServatus* s,
          Piscina* piscina)
{
     constans character* genera[II];
                    Xar* acta;
                    i32  i;

    genera[ZEPHYRUM]  = GENUS_ACTORUM;
    genera[I]         = NIHIL;
    acta = volumen_acta_generum_legere(s->volumen, s->seq, genera,
        piscina);
    si (!acta)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < xar_numerus(acta); i++)
    {
        constans VolumenActum* actum = (constans VolumenActum*)
            xar_obtinere(acta, i);
             SigillumContextus sc;

        sigillum_incipere(&sc);
        sigillum_addere(&sc, s->catena.octeti,
            magnitudo(s->catena.octeti));
        sigillum_addere(&sc, actum->datum.datum,
            (memoriae_index)actum->datum.mensura);
        s->catena  = sigillum_finire(&sc);
        s->seq     = actum->seq;
    }
    redde VERUM;
}


/* ==================================================
 * Plagula
 * ================================================== */

/* sqlite plagulam vacuam pro nova haberet: caput prius legitur */
interior b32
_caput_sanum (
     constans character* via,
                Piscina* piscina)
{
                               i8  caput[XVI];
             FilumOctetorumLector* lector;
                              s32  n;
    hic_manens constans character  MAGIA[XVI] = "SQLite format 3";

    lector = filum_octeti_aperire(via, piscina);
    si (!lector)
    {
        redde FALSUM;
    }
    n = filum_octeti_legere(lector, caput, XVI);
    filum_octeti_claudere(lector);
    redde n == XVI && memcmp(caput, MAGIA, XVI) == ZEPHYRUM;
}

interior b32
_structura_sana (
    Volumen* volumen,
    Piscina* piscina)
{
    ScriniumEnuntiatum* e;
                   b32  sana = FALSUM;

    e = scrinium_praeparare(volumen_scrinium(volumen),
        "PRAGMA quick_check(1)");
    si (e && scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        sana = chorda_aequalis_literis(scrinium_columna_textus(e,
            ZEPHYRUM, piscina), "ok");
    }
    si (e)
    {
        scrinium_finire(e);
    }
    redde sana;
}

interior FilumSera*
_seram_capere (
      constans character* via,
                 Piscina* piscina,
     LudusServatusStatus* status)
{
    character  via_serae[VIAE_CAPACITAS];
    FilumSera* sera;

    sprintf(via_serae, "%s.sera", via);
    sera = filum_seram_capere(via_serae, ZEPHYRUM, piscina);
    si (!sera)
    {
        *status = filum_existit(via_serae) ? LUDUS_SERVATUS_OCCUPATUS
            : LUDUS_SERVATUS_INACCESSUS;
    }
    redde sera;
}

interior Volumen*
_volumen_aperire (
     constans character* via,
                Piscina* piscina)
{
    VolumenOptiones optiones;

    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.durabilitas_plena = VERUM;
    redde volumen_aperire_aut_creare_cum(piscina, via, &optiones);
}

/* sera iam tenetur, plagula adest. BONUS: s->volumen apertum, catena
 * probata; aliter clausum */
interior LudusServatusStatus
_plagulam_probare (
                  LudusServatus* s,
             constans character* via,
    constans LudusServatusForma* forma,
                    IndexLectus* l)
{
    LudusServatusStatus status;
                 chorda textus;
              character hex[SIGILLUM_HEX_MENSURA];
                    b32 inventum = FALSUM;

    memset(l, ZEPHYRUM, magnitudo(*l));
    si (!_caput_sanum(via, s->piscina))
    {
        redde LUDUS_SERVATUS_LAESUS;
    }
    s->volumen = _volumen_aperire(via, s->piscina);
    si (!s->volumen)
    {
        redde LUDUS_SERVATUS_LAESUS;
    }
    status = LUDUS_SERVATUS_LAESUS;
    textus = volumen_praesens_legere(s->volumen, chorda_ex_literis(
        CLAVIS_INDICIS, s->piscina), s->piscina, &inventum);
    si (volumen_novius(s->volumen))
    {
        status = LUDUS_SERVATUS_NOVIOR;
    }
    alioquin si (inventum && _structura_sana(s->volumen, s->piscina))
    {
        status = _indicem_legere(textus, l);
    }
    si (status == LUDUS_SERVATUS_BONUS)
    {
        s->seq = ZEPHYRUM;
        memset(&s->catena, ZEPHYRUM, magnitudo(s->catena));
        inventum = _catenam_producere(s, s->piscina);
        sigillum_hex(&s->catena, hex);
        si (!chorda_aequalis_literis(l->ludus, forma->ludus))
        {
            status = LUDUS_SERVATUS_ALIENUS;
        }
        alioquin si (l->versio > forma->versio)
        {
            status = LUDUS_SERVATUS_NOVIOR;
        }
        alioquin si (   !inventum || s->seq != l->seq
                     || !chorda_aequalis_literis(l->catena, hex))
        {
            status = LUDUS_SERVATUS_LAESUS;
        }
    }
    si (status != LUDUS_SERVATUS_BONUS)
    {
        volumen_claudere(s->volumen);
        s->volumen = NIHIL;
    }
    redde status;
}

/* iuxta plagulam scribi potest quantum sqlite ad aperiendum poscit */
interior b32
_scribi_potest (
    constans character* via,
               Piscina* piscina)
{
      character tentamen[VIAE_CAPACITAS];
         chorda onus;
            b32 bene;

    sprintf(tentamen, "%s.tentamen", via);
    onus.mensura  = TENTAMINIS_MENSURA;
    onus.datum    = (i8*)piscina_allocare(piscina, TENTAMINIS_MENSURA);
    si (!onus.datum)
    {
        redde FALSUM;
    }
    memset(onus.datum, I, TENTAMINIS_MENSURA);
    bene = (!filum_existit(tentamen) || filum_delere(tentamen))
        && filum_appendere_firmiter(tentamen, onus);
    si (filum_existit(tentamen))
    {
        (vacuum)filum_delere(tentamen);
    }
    redde bene;
}

/* ut _plagulam_probare; sed plagula quae disco pleno aut directorio
 * clauso aperiri non potest laesa non dicitur: fortasse sana est */
interior LudusServatusStatus
_probare (
                  LudusServatus* s,
             constans character* via,
    constans LudusServatusForma* forma,
                    IndexLectus* l)
{
    LudusServatusStatus status = _plagulam_probare(s, via, forma, l);

    redde status == LUDUS_SERVATUS_LAESUS
        && !_scribi_potest(via, s->piscina) ? LUDUS_SERVATUS_INACCESSUS
        : status;
}

/* comites sqlite ("-wal", "-shm") plagulae quae ipsa abest */
interior vacuum
_comites_delere (
    constans character* via)
{
    character comes[VIAE_CAPACITAS];

    sprintf(comes, "%s-wal", via);
    si (filum_existit(comes))
    {
        (vacuum)filum_delere(comes);
    }
    sprintf(comes, "%s-shm", via);
    si (filum_existit(comes))
    {
        (vacuum)filum_delere(comes);
    }
}

/* plagula tota sub "VIA.novum", deinde nomen suum accipit */
interior b32
_plagulam_creare (
          LudusServatus* s,
     constans character* via)
{
    LudusServatusIndex  index;
             character  novum[VIAE_CAPACITAS];
               Volumen* volumen;
                   b32  factum;

    sprintf(novum, "%s.novum", via);
    si (filum_existit(novum))
    {
        /* creatio interrupta: numquam nominata, vacua */
        (vacuum)filum_delere(novum);
    }
    _comites_delere(novum);
    volumen = _volumen_aperire(novum, s->piscina);
    si (!volumen)
    {
        redde FALSUM;
    }
    memset(&index, ZEPHYRUM, magnitudo(index));
    factum = volumen_praesens_ponere(volumen, chorda_ex_literis(
        CLAVIS_INDICIS, s->piscina), _indicem_scribere(s, &index,
        s->piscina));
    volumen_claudere(volumen);
    redde factum && filum_movere(novum, via);
}


/* ==================================================
 * Vita
 * ================================================== */

interior LudusServatusIndex
_indicem_transcribere (
    constans LudusServatusIndex* index,
                        Piscina* piscina)
{
    LudusServatusIndex exitus = *index;

    exitus.campus    = chorda_transcribere(index->campus, piscina);
    exitus.sigillum  = chorda_transcribere(index->sigillum, piscina);
    exitus.summa     = chorda_transcribere(index->summa, piscina);
    redde exitus;
}

interior b32
_diarium_orbum (
    constans character* via)
{
    character diarium[VIAE_CAPACITAS];

    sprintf(diarium, "%s-wal", via);
    redde filum_existit(diarium);
}

/* seram capere et plagulam probare; s->sera NIHIL si non capta */
interior LudusServatusStatus
_capere (
                  LudusServatus* s,
             constans character* via,
    constans LudusServatusForma* forma,
                    IndexLectus* l)
{
    LudusServatusStatus status = LUDUS_SERVATUS_INACCESSUS;

    memset(l, ZEPHYRUM, magnitudo(*l));
    s->sera = _seram_capere(via, s->piscina, &status);
    si (!s->sera)
    {
        redde status;
    }
    si (!filum_existit(via))
    {
        /* acta sine plagula: homo plagulam movit, non ludus novus */
        redde _diarium_orbum(via) ? LUDUS_SERVATUS_LAESUS
            : LUDUS_SERVATUS_VACUUS;
    }
    redde _probare(s, via, forma, l);
}

FilumSera*
ludus_servatus_probare_sub_sera (
              constans character* via,
     constans LudusServatusForma* forma,
                         Piscina* piscina,
            LudusServatusNotitia* notitia)
{
    LudusServatus s;
      IndexLectus l;

    memset(notitia, ZEPHYRUM, magnitudo(*notitia));
    memset(&s, ZEPHYRUM, magnitudo(s));
    si (!_via_licet(via) || !filum_existit(via))
    {
        character acta[VIAE_CAPACITAS];

        si (!_via_licet(via))
        {
            notitia->status = LUDUS_SERVATUS_INACCESSUS;
            redde NIHIL;
        }
        /* acta orba sine plagula laesa sunt; aliter nihil est, nec
         * sera creanda */
        sprintf(acta, "%s-wal", via);
        si (!filum_existit(acta))
        {
            redde NIHIL;
        }
    }
    s.piscina        = piscina;
    notitia->status  = _capere(&s, via, forma, &l);
    notitia->versio  = l.versio;
    si (notitia->status == LUDUS_SERVATUS_BONUS)
    {
        notitia->index = _indicem_transcribere(&l.index, piscina);
    }
    si (s.volumen)
    {
        volumen_claudere(s.volumen);
    }
    redde s.sera;
}

LudusServatusNotitia
ludus_servatus_inspicere (
              constans character* via,
     constans LudusServatusForma* forma,
                         Piscina* piscina)
{
    LudusServatusNotitia  notitia;
           LudusServatus  s;
             IndexLectus  l;
               character  directorium[VIAE_CAPACITAS];
               character* finis;

    memset(&notitia, ZEPHYRUM, magnitudo(notitia));
    memset(&s, ZEPHYRUM, magnitudo(s));
    si (!_via_licet(via))
    {
        notitia.status = LUDUS_SERVATUS_INACCESSUS;
        redde notitia;
    }
    strcpy(directorium, via);
    finis = strrchr(directorium, '/');
    si (finis)
    {
        *finis = '\0';
        si (!filum_directorium_existit(directorium))
        {
            redde notitia;
        }
    }
    s.piscina = piscina_generare_dynamicum("ludus_servatus_inspectio",
        LXIV * M);
    notitia.status = _capere(&s, via, forma, &l);
    notitia.versio = l.versio;
    si (notitia.status == LUDUS_SERVATUS_BONUS)
    {
        notitia.index = _indicem_transcribere(&l.index, piscina);
    }
    si (s.volumen)
    {
        volumen_claudere(s.volumen);
    }
    filum_seram_liberare(s.sera);
    piscina_destruere(s.piscina);
    redde notitia;
}

LudusServatus*
ludus_servatus_aperire (
              constans character* via,
     constans LudusServatusForma* forma,
                     Constitutio* tabula,
                         Piscina* piscina,
            LudusServatusNotitia* notitia)
{
    LudusServatus* s;
      IndexLectus  l;
        character  directorium[VIAE_CAPACITAS];
        character* finis;

    memset(notitia, ZEPHYRUM, magnitudo(*notitia));
    notitia->status = LUDUS_SERVATUS_INACCESSUS;
    si (!_via_licet(via) || !tabula)
    {
        redde NIHIL;
    }
    strcpy(directorium, via);
    finis = strrchr(directorium, '/');
    si (finis)
    {
        *finis = '\0';
        si (!filum_directorium_creare_cum_parentibus(directorium))
        {
            redde NIHIL;
        }
    }
    s = (LudusServatus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*s), VIII);
    si (!s)
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->piscina = piscina_generare_dynamicum("ludus_servatus",
        LXIV * M);
    s->tabula        = tabula;
    s->ludus         = chorda_ex_literis(forma->ludus, s->piscina);
    s->versio        = forma->versio;
    notitia->status  = _capere(s, via, forma, &l);
    notitia->versio  = l.versio;
    si (notitia->status == LUDUS_SERVATUS_BONUS)
    {
        notitia->index = _indicem_transcribere(&l.index, piscina);
    }
    alioquin si (   notitia->status == LUDUS_SERVATUS_VACUUS
                 && (!_plagulam_creare(s, via)
                 || _probare(s, via, forma, &l)
                     != LUDUS_SERVATUS_BONUS))
    {
        notitia->status = LUDUS_SERVATUS_INACCESSUS;
    }
    si (s->volumen)
    {
        s->acta = constitutio_acta_aperire(tabula,
            CONSTITUTIO_PROGRESSUS, s->volumen, forma->optiones,
            s->piscina, NIHIL);
        si (!s->acta)
        {
            notitia->status = LUDUS_SERVATUS_INACCESSUS;
        }
    }
    si (!s->acta)
    {
        ludus_servatus_claudere(s);
        redde NIHIL;
    }
    redde s;
}

vacuum
ludus_servatus_claudere (
    LudusServatus* s)
{
    Piscina* piscina;

    si (!s || !s->piscina)
    {
        redde;
    }
    si (s->acta)
    {
        constitutio_acta_claudere(s->acta);
    }
    si (s->volumen)
    {
        volumen_claudere(s->volumen);
    }
    filum_seram_liberare(s->sera);
    piscina = s->piscina;
    memset(s, ZEPHYRUM, magnitudo(*s));
    piscina_destruere(piscina);
}

b32
ludus_servatus_seponere (
    constans character* via,
               Piscina* piscina,
                chorda* nova)
{
    LudusServatusStatus  status;
              FilumSera* sera;
              character  meta[VIAE_CAPACITAS];
              character  fons[VIAE_CAPACITAS];
              character  comes[VIAE_CAPACITAS];
                    i32  n;
                    b32  factum;

    si (nova)
    {
        *nova = _vacua();
    }
    si (!_via_licet(via))
    {
        redde FALSUM;
    }
    sprintf(comes, "%s-wal", via);
    si (!filum_existit(via) && !filum_existit(comes))
    {
        redde VERUM;
    }
    sera = _seram_capere(via, piscina, &status);
    si (!sera)
    {
        redde FALSUM;
    }
    per (n = I; n < SEPOSITA_MAXIMA; n++)
    {
        sprintf(meta, "%s.prior-%u", via, n);
        sprintf(comes, "%s.prior-%u-wal", via, n);
        si (!filum_existit(meta) && !filum_existit(comes))
        {
            frange;
        }
    }
    factum = n < SEPOSITA_MAXIMA;
    /* acta primum: plagula nova actis alienis numquam iungatur */
    sprintf(fons, "%s-wal", via);
    si (factum && filum_existit(fons))
    {
        factum = filum_movere(fons, comes);
    }
    si (factum && filum_existit(via))
    {
        factum = filum_movere(via, meta);
    }
    si (factum)
    {
        /* "-shm" index actorum est, a sqlite refectus */
        _comites_delere(via);
        ludus_exemplaria_sequi(via, meta, piscina);
        si (nova)
        {
            *nova = chorda_ex_literis(meta, piscina);
        }
    }
    filum_seram_liberare(sera);
    redde factum;
}


/* ==================================================
 * Scribere
 * ================================================== */

ConstitutioGrex*
ludus_servatus_gregem_incipere (
          LudusServatus* s,
     constans character* additamentum,
                    s64  tempus,
                Piscina* piscina)
{
    ConstitutioAuctor auctor;

    auctor.auctor        = s->ludus;
    auctor.additamentum  = chorda_ex_literis(additamentum
        ? additamentum : "", piscina);
    auctor.tempus        = tempus;
    redde constitutio_gregem_incipere(s->tabula,
        CONSTITUTIO_PROGRESSUS, &auctor, piscina);
}

interior chorda
_clavis_campi (
     chorda  campus,
    Piscina* piscina)
{
    redde chorda_concatenare(chorda_ex_literis(CLAVIS_CAMPI, piscina),
        campus, piscina);
}

/* intra transactionem: catena, index, sigillum campi */
interior b32
_indicem_condere (
                  LudusServatus* s,
    constans LudusServatusIndex* index,
                        Piscina* piscina)
{
    redde _catenam_producere(s, piscina)
        && volumen_praesens_ponere(s->volumen, chorda_ex_literis(
            CLAVIS_INDICIS, piscina), _indicem_scribere(s, index,
            piscina))
        && (index->campus.mensura == ZEPHYRUM
        || volumen_praesens_ponere(s->volumen, _clavis_campi(
            index->campus, piscina), index->sigillum));
}

b32
ludus_servatus_committere (
                  LudusServatus* s,
                ConstitutioGrex* grex,
    constans LudusServatusIndex* index,
               ConstitutioCausa* causa)
{
     Piscina* piscina;
    Sigillum  catena;
      chorda  nihil = _vacua();
         s64  seq;
         b32  factum;

    si (!s || s->fractus || !grex)
    {
        redde constitutio_recusare(causa, "ludus servatus non patet",
            nihil, nihil, nihil);
    }
    si (!volumen_transactionem_incipere(s->volumen))
    {
        redde constitutio_recusare(causa, "volumen scribi non potest",
            nihil, nihil, nihil);
    }
    piscina = piscina_generare_dynamicum("ludus_servatus_scriptio",
        LXIV * M);
    catena  = s->catena;
    seq     = s->seq;
    factum = constitutio_grex_numerus(grex) == ZEPHYRUM
        || constitutio_gregem_committere(grex, causa);
    si (   factum && (!_indicem_condere(s, index, piscina)
        || !volumen_transactionem_committere(s->volumen)))
    {
        factum = constitutio_recusare(causa,
            "volumen scribi non potest", nihil, nihil, nihil);
    }
    si (!factum)
    {
        /* tabula ad id quod in plagula est redit */
        (vacuum)volumen_transactionem_revolvere(s->volumen);
        s->catena   = catena;
        s->seq      = seq;
        s->fractus  = !constitutio_acta_renovare(s->acta);
    }
    piscina_destruere(piscina);
    redde factum;
}


/* ==================================================
 * Lectio
 * ================================================== */

LudusServatusCampus
ludus_servatus_campum_conferre (
    LudusServatus* s,
           chorda  campus,
           chorda  sigillum)
{
                Piscina* piscina;
    LudusServatusCampus  exitus = LUDUS_SERVATUS_CAMPUS_NOVUS;
                 chorda  prius;
                    b32  inventum = FALSUM;

    piscina = piscina_generare_dynamicum("ludus_servatus_campus", M);
    prius = volumen_praesens_legere(s->volumen, _clavis_campi(campus,
        piscina), piscina, &inventum);
    si (inventum)
    {
        exitus = chorda_aequalis(prius, sigillum)
            ? LUDUS_SERVATUS_CAMPUS_IDEM
            : LUDUS_SERVATUS_CAMPUS_MUTATUS;
    }
    piscina_destruere(piscina);
    redde exitus;
}

ConstitutioActa*
ludus_servatus_acta (
    LudusServatus* s)
{
    redde s->acta;
}

Volumen*
ludus_servatus_volumen (
    LudusServatus* s)
{
    redde s->volumen;
}
