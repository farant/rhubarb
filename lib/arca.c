/* arca.c - volumen in situlam sigillatum (arca.h; arca-plan-2 T6).
 * Volumen solum legitur; situla solum crescit. */
#include "latina.h"
#include "chorda.h"
#include "chorda_aedificator.h"
#include "piscina.h"
#include "xar.h"
#include "filum.h"
#include "moneta.h"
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

/* massam ex volumine per partes in filum (0600) scribere */
interior b32
_massam_in_filum (
               Volumen* v,
                chorda  sigillum,
    constans character* via,
                   i64* mensura,
               Piscina* tp)
{
    VolumenMassaLector* lector = volumen_massam_aperire(v, sigillum,
                                    mensura, tp);
         FilumScriptor* scriptor;
                    i8* capsa;
                   i64  scripta  = ZEPHYRUM;
                   s32  lecta    = ZEPHYRUM;
                   b32  bene;

    si (!lector)
    {
        redde FALSUM;
    }
    scriptor  = filum_scriptor_aperire(via, FILUM_MODUS_CREARE, tp);
    bene      = scriptor != NIHIL && filum_modum_ponere(via, 0600);
    capsa     = (i8*)piscina_allocare(tp, (memoriae_index)CAPSA_MASSAE);
    dum (   bene && (lecta = volumen_massam_legere(lector, capsa,
        CAPSA_MASSAE)) > ZEPHYRUM)
    {
        bene = filum_scriptor_octetos_scribere(scriptor, capsa,
            (i32)lecta);
        scripta += (i64)lecta;
    }
    bene = bene && lecta == ZEPHYRUM && scripta == *mensura;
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
                  i64 mensura  = ZEPHYRUM;
                  b32 adest    = FALSUM;
                  b32 iam      = FALSUM;
                  b32 bene     = VERUM;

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
            si (!_massam_in_filum(v, nota->sigillum, via, &mensura, tp))
            {
                bene = _defectus(causa, p,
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
        si (!acta || !massae)
        {
            bene = _defectus(causa, piscina, "volumen legi nequit",
                infra);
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
