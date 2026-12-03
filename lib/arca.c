/* arca.c - volumen in situlam sigillatum (arca.h; arca-plan-2 T6).
 * Volumen solum legitur; situla solum crescit. */
#include "latina.h"
#include "chorda.h"
#include "chorda_aedificator.h"
#include "piscina.h"
#include "xar.h"
#include "filum.h"
#include "moneta.h"
#include "sigillum.h"
#include "tabula_dispersa.h"
#include "volumen.h"
#include "arca_anulus.h"
#include "arca_forma.h"
#include "arca_segmentum.h"
#include "arca_volumen.h"
#include "arca_situla.h"
#include "arca.h"
#include <stdio.h>
#include <string.h>

#define VIA_MAXIMA       DXII
#define PISCINA_GRADUS   (MXXIV * MXXIV)
#define CAPSA_MASSAE     (MXXIV * MXXIV)

interior b32
_cauda_congruit (
               ArcaSitula* s,
                  Volumen* v,
                   chorda  replica,
                   chorda  incarnatio,
    constans ArcaTerminus* finis,
                   chorda* causa,
                  Piscina* p);

interior vacuum
_vacuare (
    chorda* c)
{
    si (c)
    {
        c->datum    = NIHIL;
        c->mensura  = ZEPHYRUM;
    }
}

/* causam in piscina VOCANTIS ponere ("arca: <quid>[: <infra>]");
 * semper FALSUM. 'infra' (causa gradus inferioris aut titulus) ex
 * piscina brevi transcribitur. */
interior b32
_defectus (
                chorda* causa,
               Piscina* p,
    constans character* quid,
                chorda  infra)
{
    ChordaAedificator* a;

    si (!causa || !p)
    {
        redde FALSUM;
    }
    a = chorda_aedificator_creare(p, CCLVI);
    chorda_aedificator_appendere_literis(a, "arca: ");
    chorda_aedificator_appendere_literis(a, quid);
    si (infra.datum && infra.mensura > ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(a, ": ");
        chorda_aedificator_appendere_chorda(a, infra);
    }
    *causa = chorda_aedificator_finire(a);
    redde FALSUM;
}

/* "<opus>/<fortuitum>.<cauda>" */
interior b32
_via_operis (
    constans ArcaSitula* s,
     constans character* cauda,
              character* via)
{
    character signum[MONETA_NANOID_PLAGULAE_MENSURA];

    via[ZEPHYRUM] = '\0';
    si (   !s->opus || strlen(s->opus) + XLVIII > (size_t)VIA_MAXIMA
        || !filum_directorium_existit(s->opus)
        || !moneta_nanoid_plagulae(signum))
    {
        redde FALSUM;
    }
    sprintf(via, "%s/%s.%s", s->opus, signum, cauda);
    redde VERUM;
}

/* plagulam operis cum comitibus sqlite delere */
interior vacuum
_plagulam_delere (
    constans character* via)
{
    character comes[VIA_MAXIMA + XVI];

    (vacuum)filum_delere(via);
    sprintf(comes, "%s-wal", via);
    (vacuum)filum_delere(comes);
    sprintf(comes, "%s-shm", via);
    (vacuum)filum_delere(comes);
}

/* massam ex volumine per partes in filum (0600) scribere. Contentum
 * dum scribitur SHA-256 probatur: *discrepat = contentum sigillo suo
 * non congruit (obiectum situlae numquam superscribitur - massa
 * corrupta ergo numquam ponenda). */
interior b32
_massam_in_filum (
               Volumen* v,
                chorda  sigillum,
    constans character* via,
                   i64* mensura,
                   b32* discrepat,
               Piscina* tp)
{
    VolumenMassaLector* lector = volumen_massam_aperire(v, sigillum,
                                    mensura, tp);
         FilumScriptor* scriptor;
     SigillumContextus  contextus;
              Sigillum  computatum;
             character  hex[SIGILLUM_HEX_MENSURA];
                    i8* capsa;
                   i64  scripta  = ZEPHYRUM;
                   s32  lecta    = ZEPHYRUM;
                   b32  bene;

    *discrepat = FALSUM;
    si (!lector)
    {
        redde FALSUM;
    }
    sigillum_incipere(&contextus);
    scriptor  = filum_scriptor_aperire(via, FILUM_MODUS_CREARE, tp);
    bene      = scriptor != NIHIL && filum_modum_ponere(via, 0600);
    capsa     = (i8*)piscina_allocare(tp, (memoriae_index)CAPSA_MASSAE);
    dum (   bene && (lecta = volumen_massam_legere(lector, capsa,
        CAPSA_MASSAE)) > ZEPHYRUM)
    {
        sigillum_addere(&contextus, capsa, (memoriae_index)lecta);
        bene = filum_scriptor_octetos_scribere(scriptor, capsa,
            (i32)lecta);
        scripta += (i64)lecta;
    }
    bene = bene && lecta == ZEPHYRUM && scripta == *mensura;
    si (bene)
    {
        computatum = sigillum_finire(&contextus);
        sigillum_hex(&computatum, hex);
        si (!chorda_aequalis_literis(sigillum, hex))
        {
            *discrepat  = VERUM;
            bene        = FALSUM;
        }
    }
    si (scriptor)
    {
        bene = filum_scriptor_sync(scriptor) && bene;
        filum_scriptor_claudere(scriptor);
    }
    volumen_massam_claudere(lector);
    redde bene;
}

interior b32
_parata (
    constans ArcaSitula* s,
                Volumen* v,
                 chorda* causa,
                Piscina* p)
{
    chorda vacua;

    _vacuare(&vacua);
    si (!s || !v || !p)
    {
        redde _defectus(causa, p, "argumentum malum (sigillare)",
            vacua);
    }
    si (!s->anulus)
    {
        redde _defectus(causa, p, "sigillatio anulum poscit", vacua);
    }
    redde VERUM;
}

b32
arca_volumen_imaginem_sigillare (
     ArcaSitula* s,
        Volumen* volumen,
    ArcaRelatio* relatio,
         chorda* causa,
        Piscina* piscina)
{
      Piscina* tp;
    character  via[VIA_MAXIMA];
       chorda  titulus;
       chorda  infra;
          s64  seq;
          s64  ordo;
          i64  mensura;
          b32  iam = FALSUM;
          b32  bene;

    _vacuare(causa);
    _vacuare(&infra);
    si (!_parata(s, volumen, causa, piscina))
    {
        redde FALSUM;
    }
    si (!_via_operis(s, "imago", via))
    {
        redde _defectus(causa, piscina, "directorium operis abest",
            infra);
    }
    si (!arca_volumen_imaginem_scribere(volumen, via, &seq, &ordo))
    {
        _plagulam_delere(via);
        redde _defectus(causa, piscina, "imago scribi nequit",
            chorda_ex_literis(arca_volumen_causa(), piscina));
    }
    (vacuum)filum_modum_ponere(via, 0600);
    tp       = piscina_generare_dynamicum("arca_imago", PISCINA_GRADUS);
    mensura  = (i64)filum_mensura(via);
    titulus  = arca_titulus_imaginis(s->arca, volumen_replica(volumen),
        arca_volumen_incarnatio(volumen, tp), seq, ordo, tp);
    bene     = titulus.mensura > ZEPHYRUM
        && arca_situla_ponere_ex_filo(s, ARCA_IMAGO, titulus, via, &iam,
            &infra, tp);
    si (!bene)
    {
        (vacuum)_defectus(causa, piscina, "imago poni nequit",
            infra.mensura > ZEPHYRUM ? infra : titulus);
    }
    alioquin si (!iam && relatio)
    {
        relatio->imago   = VERUM;
        relatio->octeti  += mensura;
    }
    _plagulam_delere(via);
    piscina_destruere(tp);
    redde bene;
}

/* massas segmenti ponere quae absunt. FALSUM: causa posita. */
interior b32
_massas_ponere (
     ArcaSitula* s,
        Volumen* v,
            Xar* massae,
    ArcaRelatio* r,
         chorda* causa,
        Piscina* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < (i32)xar_numerus(massae); k++)
    {
              Piscina* tp = piscina_generare_dynamicum("arca_massa",
                               PISCINA_GRADUS);
        ArcaMassaNota* nota = (ArcaMassaNota*)xar_obtinere(massae, k);
               chorda  titulus = arca_titulus_massae(s->anulus,
                                    nota->sigillum, tp);
               chorda infra;
            character via[VIA_MAXIMA];
                  i64 mensura    = ZEPHYRUM;
                  b32 adest      = FALSUM;
                  b32 iam        = FALSUM;
                  b32 discrepat  = FALSUM;
                  b32 bene       = VERUM;

        _vacuare(&infra);
        si (titulus.mensura == ZEPHYRUM)
        {
            bene = _defectus(causa, p, "sigillum massae malum",
                nota->sigillum);
        }
        alioquin si (!arca_situla_adest(s, titulus, &adest, NIHIL,
                         &infra, tp))
        {
            bene = _defectus(causa, p, "massa inspici nequit", infra);
        }
        alioquin si (adest)
        {
            r->massae_iam++;
        }
        alioquin si (!_via_operis(s, "planum", via))
        {
            bene = _defectus(causa, p, "directorium operis abest",
                infra);
        }
        alioquin
        {
            si (!_massam_in_filum(v, nota->sigillum, via, &mensura,
                    &discrepat, tp))
            {
                bene = discrepat
                    ? _defectus(causa, p,
                        "massa in volumine sigillo suo non congruit"
                        " (nihil positum)", nota->sigillum)
                    : _defectus(causa, p,
                        "massa ex volumine legi nequit", titulus);
            }
            alioquin si (!arca_situla_ponere_ex_filo(s, ARCA_MASSA,
                             titulus, via, &iam, &infra, tp))
            {
                bene = _defectus(causa, p, "massa poni nequit", infra);
            }
            alioquin si (iam)
            {
                r->massae_iam++;
            }
            alioquin
            {
                r->massae++;
                r->octeti += mensura;
            }
            (vacuum)filum_delere(via);
        }
        piscina_destruere(tp);
        si (!bene)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

b32
arca_volumen_sigillare (
            ArcaSitula* s,
               Volumen* volumen,
    constans character* via_memoriae,
           ArcaRelatio* relatio,
                chorda* causa,
               Piscina* piscina)
{
         Piscina* cp;
     ArcaRelatio  r;
    ArcaTerminus  notus;
    ArcaTerminus  finis;
          chorda  replica;
          chorda  incarnatio;
          chorda  memorata;
          chorda  infra;
             Xar* imagines;
             s64  seq_ultimum;
             s64  massa_ultima;
             b32  habet_notum;
             b32  memoria_bona;
             b32  bene     = VERUM;
             b32  pergere  = VERUM;

    _vacuare(causa);
    _vacuare(&infra);
    memset(&r, ZEPHYRUM, magnitudo(r));
    si (relatio)
    {
        *relatio = r;
    }
    si (!_parata(s, volumen, causa, piscina))
    {
        redde FALSUM;
    }
    cp          = piscina_generare_dynamicum("arca_cursus",
        PISCINA_GRADUS);
    replica     = chorda_transcribere(volumen_replica(volumen), cp);
    incarnatio  = arca_volumen_incarnatio(volumen, cp);
    memset(&notus, ZEPHYRUM, magnitudo(notus));
    memset(&finis, ZEPHYRUM, magnitudo(finis));

    /* 1. finis rivi: memoria solum ut punctum notum; enumeratio
     * iudicat */
    habet_notum = via_memoriae
        && arca_memoria_legere(via_memoriae, &memorata, &notus, cp)
        && chorda_aequalis(memorata, incarnatio);
    si (!arca_situla_finem_rivi(s, replica, incarnatio, habet_notum
            ? &notus : NIHIL, &finis, &infra, cp))
    {
        bene = _defectus(causa, piscina, "finis rivi inveniri nequit",
            infra);
    }
    memoria_bona = habet_notum && notus.k == finis.k
        && notus.m == finis.m && notus.b == finis.b;

    /* volumen retro iit (plagula vetus manu reposita)? situla tunc
     * acta tenet quae volumen nescit: rivus hic pergere non potest */
    si (   bene && (   !arca_volumen_terminos(volumen, &seq_ultimum,
                        &massa_ultima)
                 || seq_ultimum < finis.m || massa_ultima < finis.b))
    {
        bene = _defectus(causa, piscina,
            "situla volumen superat (volumen retro iit: incarnatio"
            " nova poscitur)", incarnatio);
    }

    /* volumen quod crevit sed cuius historia ALIA est (plagula vetus
     * reposita quae deinde aliter crevit): cauda rivi in volumine
     * eadem esse debet, aliter rivus mixtus fieret quem restitutio
     * sine querela acciperet */
    si (bene && finis.k > ZEPHYRUM)
    {
        bene = _cauda_congruit(s, volumen, replica, incarnatio, &finis,
            causa, piscina);
    }

    /* rivus vacuus: incarnatio haec novissima replicae esse debet -
     * restitutio ordinaria NOVISSIMAM sumit, et rivus sub vetustiore
     * inceptus numquam restitueretur */
    si (bene && finis.k == ZEPHYRUM)
    {
        Xar* omnes = arca_situla_incarnationes(s, replica, &infra, cp);

        si (!omnes)
        {
            bene = _defectus(causa, piscina,
                "incarnationes enumerari nequeunt", infra);
        }
        alioquin si (   xar_numerus(omnes) > ZEPHYRUM
                     && chorda_comparare(*(chorda*)xar_obtinere(omnes,
                            xar_numerus(omnes) - I), incarnatio)
                        > ZEPHYRUM)
        {
            bene = _defectus(causa, piscina,
                "situla incarnationem recentiorem huius replicae tenet"
                " (rivus novus sub vetustiore incipi nequit)",
                *(chorda*)xar_obtinere(omnes, xar_numerus(omnes) - I));
        }
    }

    /* 2. rivus vacuus et nulla imago: imago prima */
    si (bene && finis.k == ZEPHYRUM)
    {
        imagines = arca_situla_imagines(s, replica, incarnatio, &infra,
            cp);
        si (!imagines)
        {
            bene = _defectus(causa, piscina,
                "imagines enumerari nequeunt", infra);
        }
        alioquin si (xar_numerus(imagines) == ZEPHYRUM)
        {
            bene = arca_volumen_imaginem_sigillare(s, volumen, &r,
                causa, piscina);
        }
    }

    /* 3. donec nihil novi */
    dum (bene && pergere)
    {
                  Piscina* ip = piscina_generare_dynamicum(
                                   "arca_segmentum", PISCINA_GRADUS);
                      Xar* acta;
                      Xar* massae;
        ArcaSegmentiCaput  caput;
             ArcaTerminus  novus;
                   chorda  textus;
                   chorda  titulus;
                      s64  ad_massam = finis.b;
                      i32  actorum;
                      b32  iam = FALSUM;

        /* acta PRIUS, massae DEINDE: massa quam actum lectum nominat
         * iam in tabula est cum massae leguntur */
        acta = arca_volumen_acta_post(volumen, finis.m,
            ARCA_SEGMENTI_ACTA_MAXIMA, ARCA_SEGMENTI_ACTA_OCTETI, ip);
        massae = acta ? arca_volumen_massae_post(volumen, finis.b,
            ARCA_SEGMENTI_MASSAE_MAXIMAE, &ad_massam, ip) : NIHIL;
        /* pagina massarum PLENA: tabula forte ultra it, et acta lecta
         * massas nominare possunt quae in hac pagina non sunt.
         * Segmentum ergo massas SOLAS fert; acta cursu proximo iterum
         * leguntur et cum pagina non plena (quae finem tabulae post
         * acta lecta attingit) eunt. */
        si (   acta && massae && (i32)xar_numerus(massae)
            >= ARCA_SEGMENTI_MASSAE_MAXIMAE)
        {
            acta = xar_creare(ip, (i32)magnitudo(VolumenActum));
        }
        si (!acta || !massae)
        {
            bene = _defectus(causa, piscina, "volumen legi nequit",
                infra);
        }
        alioquin si ((s64)xar_numerus(massae) != ad_massam - finis.b)
        {
            /* restitutio et verificatio numerum massarum contra
             * ambitum probant: segmentum tale numquam ponendum */
            bene = _defectus(causa, piscina,
                "ordo massarum voluminis lacunam habet (segmentum"
                " restitui non posset)", incarnatio);
        }
        alioquin si (   xar_numerus(acta)   == ZEPHYRUM
                     && xar_numerus(massae) == ZEPHYRUM)
        {
            pergere = FALSUM;
        }
        alioquin si (_massas_ponere(s, volumen, massae, &r, causa,
                         piscina))
        {
            actorum = (i32)xar_numerus(acta);
            memset(&caput, ZEPHYRUM, magnitudo(caput));
            caput.replica     = replica;
            caput.incarnatio  = incarnatio;
            caput.k           = finis.k + I;
            caput.ab          = finis.m + I;
            caput.ad          = actorum > ZEPHYRUM
                ? ((VolumenActum*)xar_obtinere(acta, actorum - I))->seq
                : finis.m;
            caput.massae_ab  = finis.b;
            caput.massae_ad  = ad_massam;
            novus.k          = caput.k;
            novus.m          = caput.ad;
            novus.b          = caput.massae_ad;
            textus = arca_segmentum_scribere(&caput, acta, massae,
                ip);
            titulus  = arca_titulus_segmenti(s->arca, replica,
                incarnatio, &novus, ip);
            _vacuare(&infra);
            si (   textus.mensura == ZEPHYRUM || titulus.mensura
                == ZEPHYRUM)
            {
                bene = _defectus(causa, piscina,
                    "segmentum scribi nequit", titulus);
            }
            alioquin si (!arca_situla_ponere(s, ARCA_SEGMENTUM, titulus,
                             textus, &iam, &infra, ip))
            {
                bene = _defectus(causa, piscina,
                    "segmentum poni nequit", infra);
            }
            alioquin
            {
                si (!iam)
                {
                    r.segmenta++;
                    r.acta    += (s64)actorum;
                    r.octeti  += (i64)textus.mensura;
                }
                finis         = novus;
                memoria_bona  = FALSUM;
                si (via_memoriae)
                {
                    memoria_bona = arca_memoria_scribere(via_memoriae,
                        incarnatio, &finis);
                    si (!memoria_bona)
                    {
                        bene = _defectus(causa, piscina,
                            "memoria localis scribi nequit (segmentum"
                            " in situla est)", titulus);
                    }
                }
            }
        }
        alioquin
        {
            bene = FALSUM;
        }
        piscina_destruere(ip);
    }
    /* memoria absens aut mendax, nihil novi: rescribitur */
    si (bene && via_memoriae && !memoria_bona)
    {
        si (!arca_memoria_scribere(via_memoriae, incarnatio, &finis))
        {
            bene = _defectus(causa, piscina,
                "memoria localis scribi nequit", infra);
        }
    }
    r.finis = finis;
    si (relatio)
    {
        *relatio = r;
    }
    piscina_destruere(cp);
    redde bene;
}


/* ==================================================
 * RESTITUTIO (T7)
 * ================================================== */

#define SIGILLUM_VACUI \
    "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"
#define MASSAE_PER_PAGINAM  M

/* caput segmenti cum titulo suo et (si 'prior' datur) cum segmento
 * priore congruit, et tot massas tenet quot ambitus dicit */
interior b32
_caput_congruit (
    constans ArcaSegmentiCaput* caput,
                           Xar* massae,
                        chorda  replica,
                        chorda  incarnatio,
         constans ArcaTerminus* prior,
         constans ArcaTerminus* terminus)
{
    redde caput->k == terminus->k && caput->ad == terminus->m
        && caput->massae_ad == terminus->b
        && chorda_aequalis(caput->replica, replica)
        && chorda_aequalis(caput->incarnatio, incarnatio)
        && (   !prior
            || (   caput->ab == prior->m + I
                && caput->massae_ab == prior->b))
        && (s64)xar_numerus(massae) == caput->massae_ad
            - caput->massae_ab;
}

/* imaginem planam ut volumen aperire et contra titulum probare
 * (replica, seq ultimum, massa ultima). NIHIL: non congruit. */
interior Volumen*
_imaginem_aperire (
                  Piscina* p,
       constans character* via,
                   chorda  replica,
    constans ArcaTerminus* terminus)
{
    Volumen* v = volumen_aperire(p, via);
        s64  seq_ultimum;
        s64  massa_ultima;

    si (!v)
    {
        redde NIHIL;
    }
    si (   !chorda_aequalis(volumen_replica(v), replica)
        || !arca_volumen_terminos(v, &seq_ultimum, &massa_ultima)
        || seq_ultimum  != terminus->m
        || massa_ultima != terminus->b)
    {
        volumen_claudere(v);
        redde NIHIL;
    }
    redde v;
}

/* incarnatio novissima replicae (in cp); FALSUM: causa in p */
interior b32
_incarnatio_novissima (
    ArcaSitula* s,
        chorda  replica,
        chorda* incarnatio,
        chorda* causa,
       Piscina* p,
       Piscina* cp)
{
    chorda  infra;
       Xar* x;

    _vacuare(&infra);
    x = arca_situla_incarnationes(s, replica, &infra, cp);
    si (!x)
    {
        redde _defectus(causa, p, "incarnationes enumerari nequeunt",
            infra);
    }
    si (xar_numerus(x) == ZEPHYRUM)
    {
        redde _defectus(causa, p,
            "nulla incarnatio huius replicae in situla", replica);
    }
    *incarnatio = *(chorda*)xar_obtinere(x, xar_numerus(x) - I);
    redde VERUM;
}

/* segmentum unum applicare: caput probatur, ordines massarum vacui,
 * acta supra *m verbatim. prior = terminus segmenti prioris. */
interior b32
_segmentum_applicare (
               ArcaSitula* s,
                  Volumen* v,
                   chorda  replica,
                   chorda  incarnatio,
    constans ArcaTerminus* prior,
    constans ArcaTerminus* terminus,
                      s64* m,
                      s64* b,
              ArcaRelatio* r,
                   chorda* causa,
                  Piscina* p)
{
              Piscina* ip = piscina_generare_dynamicum(
                               "arca_restitutio", PISCINA_GRADUS);
               chorda titulus = arca_titulus_segmenti(s->arca, replica,
                                    incarnatio, terminus, ip);
               chorda  textus;
               chorda  infra;
    ArcaSegmentiCaput  caput;
                  Xar* acta    = NIHIL;
                  Xar* massae  = NIHIL;
                  s64  seq_ultimum;
                  s64  massa_ultima;
                  s64  applicata = ZEPHYRUM;
                  i32  k;
                  b32  bene             = VERUM;
                  b32  in_transactione  = FALSUM;

    _vacuare(&infra);
    si (!arca_situla_capere(s, titulus, ARCA_SEGMENTUM, &textus, &infra,
            ip))
    {
        bene = _defectus(causa, p, "segmentum capi nequit", infra);
    }
    alioquin si (!arca_segmentum_legere(textus, &caput, &acta, &massae,
                     ip))
    {
        bene = _defectus(causa, p, "segmentum legi nequit", titulus);
    }
    alioquin si (!_caput_congruit(&caput, massae, replica, incarnatio,
                     prior, terminus))
    {
        bene = _defectus(causa, p,
            "segmentum titulo suo aut priori non congruit", titulus);
    }
    si (bene)
    {
        in_transactione  = volumen_transactionem_incipere(v);
        bene             = in_transactione;
    }
    per (k = ZEPHYRUM; bene && k < (i32)xar_numerus(massae); k++)
    {
        /* ordo huius massae in tabula fontis */
        si (caput.massae_ab + (s64)k + I > *b)
        {
            bene = arca_volumen_massam_vacuam_ponere(v,
                ((ArcaMassaNota*)xar_obtinere(massae, k))->sigillum);
        }
    }
    per (k = ZEPHYRUM; bene && k < (i32)xar_numerus(acta); k++)
    {
        VolumenActum* actum = (VolumenActum*)xar_obtinere(acta, k);

        si (actum->seq > *m)
        {
            bene = arca_volumen_actum_restituere(v, actum);
            applicata++;
        }
    }
    si (in_transactione)
    {
        si (bene)
        {
            bene = volumen_transactionem_committere(v);
        }
        alioquin
        {
            (vacuum)volumen_transactionem_revolvere(v);
        }
    }
    si (bene)
    {
        si (terminus->m > *m)
        {
            *m = terminus->m;
        }
        si (terminus->b > *b)
        {
            *b = terminus->b;
        }
        /* numeri voluminis nunc numeri tituli esse debent */
        bene = arca_volumen_terminos(v, &seq_ultimum, &massa_ultima)
            && seq_ultimum == *m && massa_ultima == *b;
    }
    si (!bene && causa && causa->mensura == ZEPHYRUM)
    {
        (vacuum)_defectus(causa, p, "segmentum applicari nequit",
            titulus);
    }
    si (bene)
    {
        r->segmenta++;
        r->acta += applicata;
    }
    piscina_destruere(ip);
    redde bene;
}

/* omnem massam vacuam ex situla implere */
interior b32
_massas_implere (
     ArcaSitula* s,
        Volumen* v,
    ArcaRelatio* r,
         chorda* causa,
        Piscina* p)
{
    s64 post     = ZEPHYRUM;
    b32 bene     = VERUM;
    b32 pergere  = VERUM;

    dum (bene && pergere)
    {
        Piscina* ip = piscina_generare_dynamicum("arca_massae",
                         PISCINA_GRADUS);
            s64  ad = post;
            Xar* massae = arca_volumen_massae_post(v, post,
                             MASSAE_PER_PAGINAM, &ad, ip);
            i32 k;

        si (!massae)
        {
            chorda vacua;

            _vacuare(&vacua);
            bene = _defectus(causa, p, "massae voluminis legi nequeunt",
                vacua);
        }
        alioquin si (xar_numerus(massae) == ZEPHYRUM)
        {
            pergere = FALSUM;
        }
        per (k = ZEPHYRUM; bene && massae && k < (i32)xar_numerus(
            massae); k++)
        {
            ArcaMassaNota* nota = (ArcaMassaNota*)xar_obtinere(massae,
                                    k);
                   chorda titulus;
                   chorda infra;
                character via[VIA_MAXIMA];
                      i64 mensura;

            si (   nota->mensura != ZEPHYRUM
                || chorda_aequalis_literis(nota->sigillum,
                       SIGILLUM_VACUI))
            {
                perge;
            }
            _vacuare(&infra);
            titulus = arca_titulus_massae(s->anulus, nota->sigillum,
                ip);
            si (titulus.mensura == ZEPHYRUM || !_via_operis(s, "planum",
                    via))
            {
                bene = _defectus(causa, p,
                    "massa parari nequit (sigillum aut directorium"
                    " operis)", nota->sigillum);
            }
            alioquin si (!arca_situla_capere_in_filum(s, titulus,
                             ARCA_MASSA, via, &infra, ip))
            {
                bene = _defectus(causa, p, "massa capi nequit", infra);
            }
            alioquin
            {
                mensura = (i64)filum_mensura(via);
                si (!arca_volumen_massam_supplere(v, nota->sigillum,
                        via))
                {
                    bene = _defectus(causa, p,
                        "massa sigillo suo non congruit", titulus);
                }
                alioquin
                {
                    r->massae++;
                    r->octeti += mensura;
                }
                (vacuum)filum_delere(via);
            }
        }
        post = ad;
        piscina_destruere(ip);
    }
    si (bene && arca_volumen_massae_vacuae(v) != ZEPHYRUM)
    {
        chorda vacua;

        _vacuare(&vacua);
        bene = _defectus(causa, p, "massae vacuae manent", vacua);
    }
    redde bene;
}

/* volumen in 'via' (quae non exsistit) aedificare et claudere */
interior b32
_restituere_in (
            ArcaSitula* s,
                chorda  replica,
                chorda  incarnatio,
    constans character* via,
                   b32  sine_imagine,
           ArcaRelatio* r,
                chorda* causa,
               Piscina* p)
{
           Piscina* cp = piscina_generare_dynamicum("arca_restituere",
                            PISCINA_GRADUS);
           Volumen* v         = NIHIL;
               Xar* segmenta  = NIHIL;
               Xar* imagines  = NIHIL;
            chorda  infra;
            chorda  titulus;
      ArcaTerminus  finis;
      ArcaTerminus  prior;
    ArcaInscriptio* imago  = NIHIL;
            chorda  novissima;
               s64  m = ZEPHYRUM;
               s64  b = ZEPHYRUM;
               i32  k;
               b32  bene = VERUM;

    _vacuare(&infra);
    _vacuare(&novissima);
    memset(&finis, ZEPHYRUM, magnitudo(finis));
    memset(&prior, ZEPHYRUM, magnitudo(prior));
    replica = chorda_transcribere(replica, cp);

    /* 1. incarnatio. Novissima SEMPER quaeritur: incarnatio nova
     * supra eam notanda est (gradus 5) */
    bene = _incarnatio_novissima(s, replica, &novissima, causa, p, cp);
    si (incarnatio.mensura == ZEPHYRUM)
    {
        incarnatio = novissima;
    }
    alioquin
    {
        incarnatio = chorda_transcribere(incarnatio, cp);
    }

    /* 2. rivus et imago */
    si (bene)
    {
        segmenta = arca_situla_segmenta(s, replica, incarnatio, &infra,
            cp);
        si (!segmenta)
        {
            bene = _defectus(causa, p, "rivus enumerari nequit", infra);
        }
    }
    si (bene)
    {
        imagines = arca_situla_imagines(s, replica, incarnatio, &infra,
            cp);
        si (!imagines)
        {
            bene = _defectus(causa, p, "imagines enumerari nequeunt",
                infra);
        }
    }
    si (   bene && xar_numerus(segmenta) == ZEPHYRUM
        && (sine_imagine || xar_numerus(imagines) == ZEPHYRUM))
    {
        bene = _defectus(causa, p, sine_imagine
            ? "incarnatio nulla segmenta habet"
            : "incarnatio nec segmenta nec imaginem habet", incarnatio);
    }
    si (bene)
    {
        si (xar_numerus(segmenta) > ZEPHYRUM)
        {
            finis = ((ArcaInscriptio*)xar_obtinere(segmenta,
                xar_numerus(segmenta) - I))->terminus;
        }
        /* imago novissima quae finem rivi non superat: quod imago
         * ultra finem tenet (massae forte nondum positae) rivus non
         * promittit */
        per (k = sine_imagine ? ZEPHYRUM : (i32)xar_numerus(imagines);
            k > ZEPHYRUM && !imago; k--)
        {
            ArcaInscriptio* i = (ArcaInscriptio*)xar_obtinere(imagines,
                                   k - I);

            si (   xar_numerus(segmenta) == ZEPHYRUM
                || (   i->terminus.m <= finis.m
                    && i->terminus.b <= finis.b))
            {
                imago = i;
            }
        }
    }
    si (bene && imago)
    {
        titulus = arca_titulus_imaginis(s->arca, replica, incarnatio,
            imago->terminus.m, imago->terminus.b, cp);
        si (!arca_situla_capere_in_filum(s, titulus, ARCA_IMAGO, via,
                &infra, cp))
        {
            bene = _defectus(causa, p, "imago capi nequit", infra);
        }
        alioquin
        {
            v = _imaginem_aperire(cp, via, replica, &imago->terminus);
            si (!v)
            {
                bene = _defectus(causa, p,
                    "imago titulo suo non congruit", titulus);
            }
            alioquin
            {
                m         = imago->terminus.m;
                b         = imago->terminus.b;
                r->imago  = VERUM;
            }
        }
    }
    alioquin si (bene)
    {
        v = arca_volumen_condere(cp, via, replica);
        si (!v || !filum_modum_ponere(via, 0600))
        {
            bene = _defectus(causa, p, "volumen vacuum condi nequit",
                replica);
        }
    }

    /* 3. segmenta ultra imaginem */
    per (k = ZEPHYRUM; bene && k < (i32)xar_numerus(segmenta); k++)
    {
        ArcaInscriptio* i = (ArcaInscriptio*)xar_obtinere(segmenta, k);

        si (i->terminus.m > m || i->terminus.b > b)
        {
            bene = _segmentum_applicare(s, v, replica, incarnatio,
                &prior, &i->terminus, &m, &b, r, causa, p);
        }
        prior = i->terminus;
    }

    /* 4. massae; 5. incarnatio nova */
    bene = bene && _massas_implere(s, v, r, causa, p);
    /* supra OMNES incarnationes situlae: horologium huius machinae
     * retro esse potest, et "novissima" ordine nominum iudicatur */
    si (bene && !arca_volumen_incarnationem_novare_supra(v, novissima))
    {
        bene = _defectus(causa, p,
            "incarnatio nova supra novissimam situlae notari nequit",
            novissima);
    }
    si (v)
    {
        volumen_claudere(v);
    }
    r->finis = finis;
    piscina_destruere(cp);
    redde bene;
}

interior b32
_restituere (
            ArcaSitula* s,
                chorda  replica,
                chorda  incarnatio,
    constans character* via_exitus,
                   b32  sine_imagine,
           ArcaRelatio* relatio,
                chorda* causa,
               Piscina* piscina)
{
    ArcaRelatio r;
      character via[VIA_MAXIMA];
      character comes[VIA_MAXIMA + XVI];
         chorda vacua;
            b32 bene;

    _vacuare(causa);
    _vacuare(&vacua);
    memset(&r, ZEPHYRUM, magnitudo(r));
    si (relatio)
    {
        *relatio = r;
    }
    si (   !s || !piscina || !via_exitus || !replica.datum
        || strlen(via_exitus) + XXXII > (size_t)VIA_MAXIMA)
    {
        redde _defectus(causa, piscina, "argumentum malum (restituere)",
            vacua);
    }
    si (!s->anulus)
    {
        redde _defectus(causa, piscina, "restitutio anulum poscit",
            vacua);
    }
    si (filum_existit(via_exitus))
    {
        redde _defectus(causa, piscina, "meta iam exsistit", vacua);
    }
    /* restitutio interrupta ab initio incipit */
    sprintf(via, "%s.restituens", via_exitus);
    _plagulam_delere(via);
    bene = _restituere_in(s, replica, incarnatio, via, sine_imagine, &r,
        causa, piscina);
    si (bene)
    {
        /* volumen clausum: diarium sqlite vacuum esse debet, aliter
         * renominatio acta relinqueret */
        sprintf(comes, "%s-wal", via);
        si (filum_existit(comes) && filum_mensura(comes) > ZEPHYRUM)
        {
            bene = _defectus(causa, piscina,
                "volumen restitutum claudi nequit", vacua);
        }
    }
    si (bene)
    {
        (vacuum)filum_delere(comes);
        sprintf(comes, "%s-shm", via);
        (vacuum)filum_delere(comes);
        si (!filum_movere(via, via_exitus))
        {
            bene = _defectus(causa, piscina,
                "volumen in locum suum moveri nequit", vacua);
        }
    }
    si (!bene)
    {
        _plagulam_delere(via);
    }
    si (relatio)
    {
        *relatio = r;
    }
    redde bene;
}

b32
arca_volumen_restituere (
            ArcaSitula* s,
                chorda  replica,
                chorda  incarnatio,
    constans character* via_exitus,
           ArcaRelatio* relatio,
                chorda* causa,
               Piscina* piscina)
{
    redde _restituere(s, replica, incarnatio, via_exitus, FALSUM,
        relatio, causa, piscina);
}

b32
arca_volumen_restituere_sine_imagine (
            ArcaSitula* s,
                chorda  replica,
                chorda  incarnatio,
    constans character* via_exitus,
           ArcaRelatio* relatio,
                chorda* causa,
               Piscina* piscina)
{
    redde _restituere(s, replica, incarnatio, via_exitus, VERUM,
        relatio, causa, piscina);
}


/* ==================================================
 * VERIFICATIO ET STATUS (T8)
 * ================================================== */

#define PAGINA_COMPARATIONIS  M
#define OCTETI_SINE_LIMITE    0x7fffffff

/* obiectum quod specimen capere potest */
nomen structura {
          chorda titulus;
          chorda sigillum;      /* massa: LXIV hex */
    ArcaTerminus terminus;      /* imago */
             b32 imago;
} Probandum;

/* vitium addere (textus in piscina vocantis). FALSUM: tabula plena -
 * vitium "plura" semel additum, vocator sistat. */
interior b32
_vitium_addere (
                   Xar* vitia,
               Piscina* p,
                chorda  titulus,
    constans character* quid,
                chorda  infra)
{
           ArcaVitium* v;
    ChordaAedificator* a;
                  i32  n = (i32)xar_numerus(vitia);

    si (n > ARCA_VITIA_MAXIMA)
    {
        redde FALSUM;
    }
    v = (ArcaVitium*)xar_addere(vitia);
    si (n == ARCA_VITIA_MAXIMA)
    {
        v->titulus  = chorda_ex_literis("...", p);
        v->vitium   = chorda_ex_literis(
            "plura vitia: enumeratio hic sistit", p);
        redde FALSUM;
    }
    v->titulus  = chorda_transcribere(titulus, p);
    a           = chorda_aedificator_creare(p, CXXVIII);
    chorda_aedificator_appendere_literis(a, quid);
    si (infra.datum && infra.mensura > ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(a, ": ");
        chorda_aedificator_appendere_chorda(a, infra);
    }
    v->vitium = chorda_aedificator_finire(a);
    redde VERUM;
}

/* SHA-256 fili per partes cum sigillo (LXIV hex) comparare */
interior b32
_filum_sigillo_congruit (
    constans character* via,
                chorda  sigillum,
               Piscina* tp)
{
    FilumOctetorumLector* lector = filum_octeti_aperire(via, tp);
       SigillumContextus  contextus;
                Sigillum  computatum;
               character  hex[SIGILLUM_HEX_MENSURA];
                      i8* capsa;
                     s32  lecta = ZEPHYRUM;

    si (!lector || sigillum.mensura != II * SIGILLUM_OCTETI)
    {
        filum_octeti_claudere(lector);
        redde FALSUM;
    }
    capsa = (i8*)piscina_allocare(tp, (memoriae_index)CAPSA_MASSAE);
    sigillum_incipere(&contextus);
    dum ((lecta = filum_octeti_legere(lector, capsa, CAPSA_MASSAE))
        > ZEPHYRUM)
    {
        sigillum_addere(&contextus, capsa, (memoriae_index)lecta);
    }
    filum_octeti_claudere(lector);
    computatum = sigillum_finire(&contextus);
    sigillum_hex(&computatum, hex);
    redde lecta == ZEPHYRUM && memcmp(hex, sigillum.datum, II
        * SIGILLUM_OCTETI) == ZEPHYRUM;
}

/* segmentum unum capere, aperire, legere, probare; massas eius contra
 * enumerationem. Redde: locus vitiis restat. */
interior b32
_segmentum_inspicere (
               ArcaSitula* s,
                   chorda  titulus,
                   chorda  replica,
                   chorda  incarnatio,
    constans ArcaTerminus* prior,
    constans ArcaTerminus* terminus,
           TabulaDispersa* adsunt,
                      Xar* probanda,
                      Xar* vitia,
            ArcaInspectio* inspectio,
                  Piscina* p,
                  Piscina* cp)
{
              Piscina* ip = piscina_generare_dynamicum(
                               "arca_inspectio", PISCINA_GRADUS);
    ArcaSegmentiCaput  caput;
               chorda  textus;
               chorda  infra;
               chorda  vacua;
                  Xar* acta    = NIHIL;
                  Xar* massae  = NIHIL;
                  i32  k;
                  b32  locus = VERUM;

    _vacuare(&infra);
    _vacuare(&vacua);
    si (!arca_situla_capere(s, titulus, ARCA_SEGMENTUM, &textus, &infra,
            ip))
    {
        locus = _vitium_addere(vitia, p, titulus,
            "segmentum capi aut aperiri nequit", infra);
    }
    alioquin si (!arca_segmentum_legere(textus, &caput, &acta, &massae,
                     ip))
    {
        locus = _vitium_addere(vitia, p, titulus,
            "segmentum legi nequit", vacua);
    }
    alioquin si (!_caput_congruit(&caput, massae, replica, incarnatio,
                     prior, terminus))
    {
        locus = _vitium_addere(vitia, p, titulus,
            "segmentum titulo suo aut priori non congruit", vacua);
    }
    alioquin
    {
        inspectio->segmenta++;
        per (k = ZEPHYRUM; locus && k < (i32)xar_numerus(massae); k++)
        {
            ArcaMassaNota* nota = (ArcaMassaNota*)xar_obtinere(massae,
                                    k);
                   chorda titulus_massae = arca_titulus_massae(
                                                s->anulus,
                                                nota->sigillum,
                                                ip);

            si (titulus_massae.mensura == ZEPHYRUM)
            {
                locus = _vitium_addere(vitia, p, titulus,
                    "segmentum sigillum massae malum tenet", vacua);
            }
            alioquin si (!tabula_dispersa_continet(adsunt,
                             titulus_massae))
            {
                locus = _vitium_addere(vitia, p, titulus_massae,
                    "massa abest (segmentum eam nominat)", vacua);
            }
            alioquin
            {
                Probandum* pr = (Probandum*)xar_addere(probanda);

                memset(pr, ZEPHYRUM, magnitudo(*pr));
                pr->titulus   = chorda_transcribere(titulus_massae, cp);
                pr->sigillum  = chorda_transcribere(nota->sigillum, cp);
                inspectio->massae++;
            }
        }
    }
    piscina_destruere(ip);
    redde locus;
}

/* obiectum speciminis capere, aperire, probare. Redde: locus vitiis
 * restat. */
interior b32
_probandum_inspicere (
        ArcaSitula* s,
            chorda  replica,
         Probandum* pr,
               Xar* vitia,
     ArcaInspectio* inspectio,
           Piscina* p)
{
      Piscina* ip = piscina_generare_dynamicum("arca_specimen",
                       PISCINA_GRADUS);
      Volumen* v;
    character  via[VIA_MAXIMA];
       chorda  infra;
       chorda  vacua;
          b32  locus = VERUM;

    _vacuare(&infra);
    _vacuare(&vacua);
    si (!_via_operis(s, pr->imago ? "imago" : "planum", via))
    {
        locus = _vitium_addere(vitia, p, pr->titulus,
            "probari nequit: directorium operis abest", vacua);
    }
    alioquin si (!arca_situla_capere_in_filum(s, pr->titulus, pr->imago
                     ? ARCA_IMAGO : ARCA_MASSA, via, &infra, ip))
    {
        locus = _vitium_addere(vitia, p, pr->titulus,
            "obiectum capi aut aperiri nequit", infra);
    }
    alioquin si (pr->imago)
    {
        v = _imaginem_aperire(ip, via, replica, &pr->terminus);
        si (!v)
        {
            locus = _vitium_addere(vitia, p, pr->titulus,
                "imago titulo suo non congruit", vacua);
        }
        alioquin
        {
            volumen_claudere(v);
        }
    }
    alioquin si (!_filum_sigillo_congruit(via, pr->sigillum, ip))
    {
        locus = _vitium_addere(vitia, p, pr->titulus,
            "massa sigillo suo non congruit", vacua);
    }
    inspectio->specimen++;
    _plagulam_delere(via);
    piscina_destruere(ip);
    redde locus;
}

b32
arca_volumen_verificare (
       ArcaSitula*  s,
           chorda   replica,
              i32   specimen,
    ArcaInspectio*  inspectio,
              Xar** vitia,
           chorda*  causa,
          Piscina*  piscina)
{
           Piscina* cp;
     ArcaInspectio  in;
      ArcaTerminus  prior;
      ArcaTerminus  ultimus;
    TabulaDispersa* adsunt    = NIHIL;
               Xar* cruda     = NIHIL;
               Xar* imagines  = NIHIL;
               Xar* tituli    = NIHIL;
               Xar* probanda;
            chorda  incarnatio;
            chorda  infra;
            chorda  vacua;
               i32  speratus   = I;
               i32  k;
               b32  contiguus  = VERUM;
               b32  locus      = VERUM;
               b32  bene;

    _vacuare(causa);
    _vacuare(&infra);
    _vacuare(&vacua);
    _vacuare(&incarnatio);
    memset(&in, ZEPHYRUM, magnitudo(in));
    memset(&prior, ZEPHYRUM, magnitudo(prior));
    memset(&ultimus, ZEPHYRUM, magnitudo(ultimus));
    si (inspectio)
    {
        *inspectio = in;
    }
    si (vitia)
    {
        *vitia = NIHIL;
    }
    si (!s || !piscina || !vitia || !replica.datum)
    {
        redde _defectus(causa, piscina, "argumentum malum (verificare)",
            vacua);
    }
    si (!s->anulus)
    {
        redde _defectus(causa, piscina, "verificatio anulum poscit",
            vacua);
    }
    si (specimen > ZEPHYRUM && (!s->opus || !filum_directorium_existit(
            s->opus)))
    {
        redde _defectus(causa, piscina, "directorium operis abest",
            vacua);
    }
    *vitia  = xar_creare(piscina, (i32)magnitudo(ArcaVitium));
    cp      = piscina_generare_dynamicum("arca_verificare",
        PISCINA_GRADUS);
    replica   = chorda_transcribere(replica, cp);
    probanda  = xar_creare(cp, (i32)magnitudo(Probandum));
    bene      = _incarnatio_novissima(s, replica, &incarnatio, causa,
        piscina, cp);

    /* 1. enumerationes */
    si (bene)
    {
        cruda = arca_situla_segmenta_cruda(s, replica, incarnatio,
            &infra, cp);
        si (!cruda)
        {
            bene = _defectus(causa, piscina, "rivus enumerari nequit",
                infra);
        }
    }
    si (bene)
    {
        imagines = arca_situla_imagines(s, replica, incarnatio, &infra,
            cp);
        si (!imagines)
        {
            bene = _defectus(causa, piscina,
                "imagines enumerari nequeunt", infra);
        }
    }
    si (bene)
    {
        tituli = arca_situla_massae(s, &infra, cp);
        si (!tituli)
        {
            bene = _defectus(causa, piscina,
                "massae enumerari nequeunt", infra);
        }
    }
    si (bene)
    {
        adsunt = tabula_dispersa_creare_chorda(cp, (i32)xar_numerus(
            tituli) * II + XVI);
        per (k = ZEPHYRUM; k < (i32)xar_numerus(tituli); k++)
        {
            (vacuum)tabula_dispersa_inserere(adsunt, *(chorda*)
                xar_obtinere(tituli, k), (vacuum*)tituli);
        }
    }

    /* 2. rivus: ordo, deinde segmentum quodque */
    per (k = ZEPHYRUM; bene && locus && k < (i32)xar_numerus(cruda);
        k++)
    {
        ArcaInscriptio* i = (ArcaInscriptio*)xar_obtinere(cruda, k);
                chorda  titulus = arca_titulus_segmenti(s->arca,
                                     replica, incarnatio, &i->terminus,
                                     cp);

        dum (locus && speratus < i->terminus.k)
        {
            ArcaTerminus absens;
                  chorda titulus_absentis;

            absens.k = speratus;
            absens.m = ZEPHYRUM;
            absens.b = ZEPHYRUM;
            titulus_absentis  = arca_titulus_segmenti(s->arca, replica,
                incarnatio, &absens, cp);
            /* M et B absentis nesciuntur: directorium + k */
            si (titulus_absentis.mensura > XXXIV)
            {
                titulus_absentis.mensura -= XXXIV;
            }
            locus = _vitium_addere(*vitia, piscina, titulus_absentis,
                "segmentum deest", vacua);
            speratus++;
            contiguus = FALSUM;
        }
        si (!locus)
        {
            frange;
        }
        si (i->terminus.k < speratus)
        {
            locus = _vitium_addere(*vitia, piscina, titulus,
                "segmentum iteratum (k idem bis)", vacua);
            perge;
        }
        speratus = i->terminus.k + I;
        si (i->terminus.m < ultimus.m || i->terminus.b < ultimus.b)
        {
            locus = _vitium_addere(*vitia, piscina, titulus,
                "M aut B decrescit", vacua);
        }
        alioquin
        {
            locus = _segmentum_inspicere(s, titulus, replica,
                incarnatio, contiguus ? &prior : NIHIL, &i->terminus,
                adsunt, probanda, *vitia, &in, piscina, cp);
        }
        prior      = i->terminus;
        ultimus    = i->terminus;
        contiguus  = VERUM;
        in.finis   = i->terminus;
    }

    /* 3. imagines in copiam speciminis */
    si (bene)
    {
        in.imagines = (i32)xar_numerus(imagines);
        per (k = ZEPHYRUM; k < (i32)xar_numerus(imagines); k++)
        {
            ArcaInscriptio* i = (ArcaInscriptio*)xar_obtinere(imagines,
                                   k);
                 Probandum* pr = (Probandum*)xar_addere(probanda);

            memset(pr, ZEPHYRUM, magnitudo(*pr));
            pr->titulus = arca_titulus_imaginis(s->arca, replica,
                incarnatio, i->terminus.m, i->terminus.b, cp);
            pr->terminus  = i->terminus;
            pr->imago     = VERUM;
        }
    }

    /* 4. specimen: obiecta fortuita et distincta (Fisher-Yates
     * partialis) */
    si (   bene && locus && specimen > ZEPHYRUM
        && xar_numerus(probanda) > ZEPHYRUM)
    {
        i32  copia    = (i32)xar_numerus(probanda);
        i32  sumenda  = specimen < copia ? specimen : copia;
        i32* ordo = (i32*)piscina_allocare(cp, (memoriae_index)copia
                       * magnitudo(i32));

        per (k = ZEPHYRUM; k < copia; k++)
        {
            ordo[k] = k;
        }
        per (k = ZEPHYRUM; bene && locus && k < sumenda; k++)
        {
            i32 j = k;
            i32 alter;

            si (copia - k > I)
            {
                i8 fortuita[IV];

                si (!moneta_octeti_fortuiti(fortuita, IV))
                {
                    bene = _defectus(causa, piscina,
                        "fortuita desunt (specimen)", vacua);
                    frange;
                }
                j = k + (  ((i32)fortuita[ZEPHYRUM] << XXIV)
                         | ((i32)fortuita[I] << XVI)
                         | ((i32)fortuita[II] << VIII)
                         | (i32)fortuita[III]) % (copia - k);
            }
            alter    = ordo[k];
            ordo[k]  = ordo[j];
            ordo[j]  = alter;
            locus    = _probandum_inspicere(s, replica, (Probandum*)
                xar_obtinere(probanda, ordo[k]), *vitia, &in, piscina);
        }
    }
    si (bene)
    {
        in.incarnatio = chorda_transcribere(incarnatio, piscina);
    }
    si (inspectio)
    {
        *inspectio = in;
    }
    piscina_destruere(cp);
    redde bene;
}

interior b32
_actum_aequale (
    constans VolumenActum* a,
    constans VolumenActum* b)
{
    redde a->seq == b->seq
        && chorda_aequalis(a->momentum, b->momentum)
        && chorda_aequalis(a->genus, b->genus)
        && chorda_aequalis(a->datum, b->datum)
        && a->identitas.hora == b->identitas.hora
        && chorda_aequalis(a->identitas.machina, b->identitas.machina)
        && chorda_aequalis(a->identitas.replica, b->identitas.replica)
        && a->basis.hora == b->basis.hora
        && chorda_aequalis(a->basis.machina, b->basis.machina)
        && chorda_aequalis(a->basis.replica, b->basis.replica)
        && a->seq_originis == b->seq_originis;
}

/* actum ultimum rivi (et massa ultima segmenti ultimi) in volumine
 * EADEM sunt? Segmentum ultimum capitur; si acta non fert (massae
 * solae), retro itur donec segmentum cum actis invenitur. FALSUM:
 * causa posita (discessus, aut cauda legi non potuit - tunc nihil
 * addendum est). */
interior b32
_cauda_congruit (
               ArcaSitula* s,
                  Volumen* v,
                   chorda  replica,
                   chorda  incarnatio,
    constans ArcaTerminus* finis,
                   chorda* causa,
                  Piscina* p)
{
         Piscina* ip = piscina_generare_dynamicum("arca_cauda",
                          PISCINA_GRADUS);
    ArcaTerminus  t         = *finis;
             Xar* segmenta  = NIHIL;
          chorda  infra;
             s32  index        = -I;
             b32  massa_visa   = FALSUM;
             b32  actum_visum  = FALSUM;
             b32  bene         = VERUM;

    _vacuare(&infra);
    dum (bene && !actum_visum)
    {
        ArcaSegmentiCaput caput;
                   chorda titulus = arca_titulus_segmenti(s->arca,
                                        replica, incarnatio, &t, ip);
                   chorda  textus;
                      Xar* acta    = NIHIL;
                      Xar* massae  = NIHIL;
                      Xar* nostra;
                      s64  ad;

        si (!arca_situla_capere(s, titulus, ARCA_SEGMENTUM, &textus,
                &infra, ip))
        {
            bene = _defectus(causa, p, "cauda rivi capi nequit", infra);
            frange;
        }
        si (!arca_segmentum_legere(textus, &caput, &acta, &massae, ip))
        {
            bene = _defectus(causa, p, "cauda rivi legi nequit",
                titulus);
            frange;
        }
        si (!massa_visa && xar_numerus(massae) > ZEPHYRUM)
        {
            ArcaMassaNota* ultima = (ArcaMassaNota*)xar_obtinere(massae,
                                       xar_numerus(massae) - I);

            nostra = arca_volumen_massae_post(v, caput.massae_ad - I, I,
                &ad, ip);
            si (   !nostra || xar_numerus(nostra) != I
                || !chorda_aequalis(((ArcaMassaNota*)xar_obtinere(
                       nostra, ZEPHYRUM))->sigillum, ultima->sigillum))
            {
                bene = _defectus(causa, p,
                    "volumen a rivo discedit (massa ultima rivi in"
                    " volumine alia est: incarnatio nova poscitur)",
                    titulus);
                frange;
            }
        }
        massa_visa = VERUM;
        si (xar_numerus(acta) > ZEPHYRUM)
        {
            VolumenActum* ultimum = (VolumenActum*)xar_obtinere(acta,
                                       xar_numerus(acta) - I);

            nostra = arca_volumen_acta_post(v, ultimum->seq - I, I,
                OCTETI_SINE_LIMITE, ip);
            si (   !nostra || xar_numerus(nostra) != I
                || !_actum_aequale((VolumenActum*)xar_obtinere(nostra,
                       ZEPHYRUM), ultimum))
            {
                bene = _defectus(causa, p,
                    "volumen a rivo discedit (actum ultimum rivi in"
                    " volumine aliud est: incarnatio nova poscitur)",
                    titulus);
                frange;
            }
            actum_visum = VERUM;
        }
        alioquin
        {
            si (!segmenta)
            {
                segmenta = arca_situla_segmenta(s, replica, incarnatio,
                    &infra, ip);
                si (!segmenta)
                {
                    bene = _defectus(causa, p,
                        "rivus enumerari nequit", infra);
                    frange;
                }
                index = (s32)xar_numerus(segmenta) - I;
            }
            /* rivus sine ullo acto: nihil comparandum */
            si (index <= ZEPHYRUM)
            {
                frange;
            }
            index--;
            t = ((ArcaInscriptio*)xar_obtinere(segmenta,
                (i32)index))->terminus;
        }
    }
    piscina_destruere(ip);
    redde bene;
}

/* acta 'restituti' (I..finis) cum vivo comparare */
interior b32
_acta_comparare (
    Volumen* restitutum,
    Volumen* vivum,
        s64  finis,
        s64* comparata,
        Xar* vitia,
     chorda* causa,
    Piscina* p)
{
    chorda vacua;
       s64 post   = ZEPHYRUM;
       b32 bene   = VERUM;
       b32 locus  = VERUM;

    _vacuare(&vacua);
    dum (bene && locus && post < finis)
    {
        Piscina* ip = piscina_generare_dynamicum("arca_comparatio",
                         PISCINA_GRADUS);
            Xar* a = arca_volumen_acta_post(restitutum, post,
                        PAGINA_COMPARATIONIS, ARCA_SEGMENTI_ACTA_OCTETI,
                        ip);
            /* viva eiusdem ambitus: seq viva subcopia ambitus sunt,
             * ergo tot acta sufficiunt */
            Xar* b = a && xar_numerus(a) > ZEPHYRUM
                ? arca_volumen_acta_post(vivum, post, (i32)xar_numerus(
                    a), OCTETI_SINE_LIMITE, ip) : NIHIL;
            i32 j = ZEPHYRUM;
            i32 k;

        si (!a || xar_numerus(a) == ZEPHYRUM || !b)
        {
            bene = _defectus(causa, p, "acta comparanda legi nequeunt",
                vacua);
        }
        per (k = ZEPHYRUM; bene && locus && k < (i32)xar_numerus(a);
            k++)
        {
            VolumenActum* nostrum = (VolumenActum*)xar_obtinere(a, k);
               character  nota[XL];

            dum (   j < (i32)xar_numerus(b) && ((VolumenActum*)
                xar_obtinere(b, j))->seq < nostrum->seq)
            {
                j++;
            }
            sprintf(nota, "actum %ld", (longus)nostrum->seq);
            si (   j >= (i32)xar_numerus(b) || ((VolumenActum*)
                xar_obtinere(b, j))->seq != nostrum->seq)
            {
                locus = _vitium_addere(vitia, p, chorda_ex_literis(nota,
                    ip), "in volumine vivo abest", vacua);
            }
            alioquin si (!_actum_aequale(nostrum, (VolumenActum*)
                             xar_obtinere(b, j)))
            {
                locus = _vitium_addere(vitia, p, chorda_ex_literis(nota,
                    ip), "situla a volumine vivo differt", vacua);
            }
            post = nostrum->seq;
            (*comparata)++;
        }
        piscina_destruere(ip);
    }
    redde bene;
}

b32
arca_volumen_acta_comparare (
    ArcaSitula*  s,
       Volumen*  vivum,
           s64*  comparata,
           Xar** vitia,
        chorda*  causa,
       Piscina*  piscina)
{
         Piscina* cp;
         Volumen* v         = NIHIL;
             Xar* segmenta  = NIHIL;
     ArcaRelatio  r;
    ArcaTerminus  prior;
       character  via[VIA_MAXIMA];
          chorda  replica;
          chorda  incarnatio;
          chorda  infra;
          chorda  vacua;
             s64  m        = ZEPHYRUM;
             s64  b        = ZEPHYRUM;
             s64  numerus  = ZEPHYRUM;
             i32  k;
             b32  sanum  = VERUM;
             b32  bene   = VERUM;

    _vacuare(causa);
    _vacuare(&infra);
    _vacuare(&vacua);
    memset(&r, ZEPHYRUM, magnitudo(r));
    memset(&prior, ZEPHYRUM, magnitudo(prior));
    via[ZEPHYRUM] = '\0';
    si (comparata)
    {
        *comparata = ZEPHYRUM;
    }
    si (vitia)
    {
        *vitia = NIHIL;
    }
    si (!s || !vivum || !vitia || !piscina)
    {
        redde _defectus(causa, piscina, "argumentum malum (comparare)",
            vacua);
    }
    si (!s->anulus)
    {
        redde _defectus(causa, piscina, "comparatio anulum poscit",
            vacua);
    }
    *vitia  = xar_creare(piscina, (i32)magnitudo(ArcaVitium));
    cp      = piscina_generare_dynamicum("arca_comparare",
        PISCINA_GRADUS);
    replica     = chorda_transcribere(volumen_replica(vivum), cp);
    incarnatio  = arca_volumen_incarnatio(vivum, cp);
    segmenta    = arca_situla_segmenta(s, replica, incarnatio, &infra,
        cp);
    si (!segmenta)
    {
        bene = _defectus(causa, piscina, "rivus enumerari nequit",
            infra);
    }
    alioquin si (xar_numerus(segmenta) == ZEPHYRUM)
    {
        bene = _defectus(causa, piscina,
            "incarnatio voluminis vivi nullum segmentum in situla"
            " habet", incarnatio);
    }
    alioquin si (!_via_operis(s, "comparatio", via))
    {
        bene = _defectus(causa, piscina, "directorium operis abest",
            vacua);
    }
    alioquin
    {
        v = arca_volumen_condere(cp, via, replica);
        si (!v)
        {
            bene = _defectus(causa, piscina,
                "volumen comparationis condi nequit", vacua);
        }
    }

    /* acta sola restituere: quodque segmentum ut in restitutione */
    per (k = ZEPHYRUM; bene && sanum && k < (i32)xar_numerus(segmenta);
        k++)
    {
        ArcaInscriptio* i = (ArcaInscriptio*)xar_obtinere(segmenta, k);
                chorda  causa_segmenti;

        _vacuare(&causa_segmenti);
        si (!_segmentum_applicare(s, v, replica, incarnatio, &prior,
                &i->terminus, &m, &b, &r, &causa_segmenti, cp))
        {
            (vacuum)_vitium_addere(*vitia, piscina,
                arca_titulus_segmenti(s->arca, replica, incarnatio,
                &i->terminus, cp), "segmentum applicari nequit",
                causa_segmenti);
            sanum = FALSUM;
        }
        prior = i->terminus;
    }
    si (bene && sanum)
    {
        bene = _acta_comparare(v, vivum, m, &numerus, *vitia, causa,
            piscina);
    }
    si (comparata)
    {
        *comparata = numerus;
    }
    si (v)
    {
        volumen_claudere(v);
    }
    si (via[ZEPHYRUM])
    {
        _plagulam_delere(via);
    }
    piscina_destruere(cp);
    redde bene;
}

b32
arca_volumen_status (
    ArcaSitula* s,
        chorda  replica,
    ArcaStatus* status,
        chorda* causa,
       Piscina* piscina)
{
       Piscina* cp;
    ArcaStatus  st;
           Xar* segmenta;
           Xar* imagines;
        chorda  incarnatio;
        chorda  infra;
        chorda  vacua;
           b32  bene;

    _vacuare(causa);
    _vacuare(&infra);
    _vacuare(&vacua);
    _vacuare(&incarnatio);
    memset(&st, ZEPHYRUM, magnitudo(st));
    si (status)
    {
        *status = st;
    }
    si (!s || !status || !piscina || !replica.datum)
    {
        redde _defectus(causa, piscina, "argumentum malum (status)",
            vacua);
    }
    cp = piscina_generare_dynamicum("arca_status",
        PISCINA_GRADUS);
    replica = chorda_transcribere(replica, cp);
    bene     = _incarnatio_novissima(s, replica, &incarnatio, causa,
        piscina, cp);
    si (bene)
    {
        segmenta = arca_situla_segmenta(s, replica, incarnatio, &infra,
            cp);
        si (!segmenta)
        {
            bene = _defectus(causa, piscina, "rivus enumerari nequit",
                infra);
        }
        alioquin si (xar_numerus(segmenta) > ZEPHYRUM)
        {
            ArcaInscriptio* i = (ArcaInscriptio*)xar_obtinere(segmenta,
                                   xar_numerus(segmenta) - I);

            st.finis                 = i->terminus;
            st.segmentum_novissimum  = i->mutatum;
        }
    }
    si (bene)
    {
        imagines = arca_situla_imagines(s, replica, incarnatio, &infra,
            cp);
        si (!imagines)
        {
            bene = _defectus(causa, piscina,
                "imagines enumerari nequeunt", infra);
        }
        alioquin si (xar_numerus(imagines) > ZEPHYRUM)
        {
            st.imago_novissima = ((ArcaInscriptio*)xar_obtinere(
                imagines, xar_numerus(imagines) - I))->mutatum;
        }
    }
    si (   bene && !arca_claves_versio_summa(s->horreum, s->situla,
        s->arca, &st.claves_versio, &infra, cp))
    {
        bene = _defectus(causa, piscina, "claves enumerari nequeunt",
            infra);
    }
    si (bene)
    {
        st.incarnatio  = chorda_transcribere(incarnatio, piscina);
        *status        = st;
    }
    piscina_destruere(cp);
    redde bene;
}
