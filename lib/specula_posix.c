/* specula_posix.c - specula plagulae per inotify (varians aedilis
 * posix: Linux, Android); systema posix aliud: specula_creare NIHIL -
 * vocator ad pulsus crebros redit (vicus quies T6c).
 *
 * Forma eadem ac specula_macos.c: fossa inotify una; custos in
 * plagula (scripta, truncata, attributa, deleta, renominata) aut, dum
 * plagula abest, in directorio parentis (introitus nomine NOSTRO
 * creatus aut huc motus). Nullum octetum plagulae legitur: inotify
 * viam accipit, descriptorem plagulae non aperit.
 *
 * ROTATIO sine stat: post IN_ATTRIB, IN_DELETE_SELF aut IN_MOVE_SELF
 * via iterum custoditur. inotify_add_watch in inodo EODEM custodem
 * eundem reddit (nihil mutatur), in novo novum - vetus tunc tollitur.
 * IN_ATTRIB necessaria est: plagula deleta quam scriptor adhuc
 * apertam tenet IN_DELETE_SELF non mittit donec ille claudat, sed
 * numerus nexuum mutatus IN_ATTRIB statim mittit. */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "specula.h"

#ifdef __linux__

#include <string.h>
#include <unistd.h>
#include <sys/inotify.h>

structura Specula {
      integer  fossa_notarum;       /* -1 = clausa */
      integer  custos_plagulae;     /* -1 = plagula absens */
      integer  custos_directorii;   /* parentis, dum plagula abest */
    character* via;
    character* parens;
    character* titulus;             /* pars ultima viae (in via) */
};

/* notae plagulae: quidquid contentum aut viam mutat. Truncatio per
 * O_TRUNC IN_MODIFY mittit; lectio sola (IN_ACCESS) non petitur -
 * lector se non excitat */
#define NOTAE_PLAGULAE                                              \
    (IN_MODIFY | IN_ATTRIB | IN_DELETE_SELF | IN_MOVE_SELF)

#define NOTAE_DIRECTORII (IN_CREATE | IN_MOVED_TO | IN_ONLYDIR)

/* custodem tollere; iam sublatum (inodus periit) nihil nocet */
interior vacuum
custodem_tollere (
     Specula* s,
    integer*  custos)
{
    si (*custos >= ZEPHYRUM)
    {
        (vacuum)inotify_rm_watch(s->fossa_notarum, *custos);
        *custos = -I;
    }
}

/* plagulam custodire si exstat (directorium tunc dimittitur), aliter
 * directorium parentis (si nondum). VERUM si plagula custoditur */
interior b32
plagulam_quaerere (
    Specula* s)
{
    integer custos;
    integer conatus;

    per (conatus = ZEPHYRUM; conatus < II; conatus++)
    {
        custos = inotify_add_watch(s->fossa_notarum, s->via,
            (uint32_t)NOTAE_PLAGULAE);
        si (custos >= ZEPHYRUM)
        {
            si (custos != s->custos_plagulae)
            {
                /* inodus novus sub via eadem: vetus dimittitur */
                custodem_tollere(s, &s->custos_plagulae);
                s->custos_plagulae = custos;
            }
            custodem_tollere(s, &s->custos_directorii);
            redde VERUM;
        }
        custodem_tollere(s, &s->custos_plagulae);
        si (s->custos_directorii >= ZEPHYRUM)
        {
            redde FALSUM;
        }
        s->custos_directorii = inotify_add_watch(s->fossa_notarum,
            s->parens, (uint32_t)NOTAE_DIRECTORII);
        si (s->custos_directorii < ZEPHYRUM)
        {
            redde FALSUM;
        }
        /* plagula inter conatum et custodem directorii creata esse
         * potest: semel iterum quaeritur */
    }
    redde FALSUM;
}

Specula*
specula_creare (
               Piscina* piscina,
    constans character* via)
{
                    Specula* s;
         constans character* ultima;
             memoriae_index  n;

    si (!piscina || !via || via[ZEPHYRUM] == '\0')
    {
        redde NIHIL;
    }
    s = (Specula*)piscina_allocare(piscina, magnitudo(Specula));
    si (!s)
    {
        redde NIHIL;
    }
    n          = strlen(via);
    s->via     = (character*)piscina_allocare(piscina, (i64)n + I);
    s->parens  = (character*)piscina_allocare(piscina, (i64)n + II);
    si (!s->via || !s->parens)
    {
        redde NIHIL;
    }
    memcpy(s->via, via, n + I);
    ultima = strrchr(via, '/');
    si (!ultima)
    {
        strcpy(s->parens, ".");
        s->titulus = s->via;
    }
    alioquin
    {
        si (ultima == via)
        {
            strcpy(s->parens, "/");
        }
        alioquin
        {
            memcpy(s->parens, via, (memoriae_index)(ultima - via));
            s->parens[ultima - via] = '\0';
        }
        s->titulus = s->via + (ultima - via) + I;
    }
    s->custos_plagulae    = -I;
    s->custos_directorii  = -I;
    s->fossa_notarum      = inotify_init1(IN_NONBLOCK | IN_CLOEXEC);
    si (s->fossa_notarum < ZEPHYRUM)
    {
        redde NIHIL;
    }
    (vacuum)plagulam_quaerere(s);
    si (   s->custos_plagulae < ZEPHYRUM
        && s->custos_directorii < ZEPHYRUM)
    {
        (vacuum)close(s->fossa_notarum);
        s->fossa_notarum = -I;
        redde NIHIL;
    }
    redde s;
}

s32
specula_fossa (
    constans Specula* s)
{
    redde s ? (s32)s->fossa_notarum : -I;
}

/* eventus in alveo lectos iudicare. *mutata: plagula nostra tacta;
 * *rotatio: via iterum custodienda */
interior vacuum
eventus_iudicare (
               Specula* s,
    constans character* alveus,
        memoriae_index  lecta,
                   b32* mutata,
                   b32* rotatio)
{
    structura inotify_event  e;
             memoriae_index  locus = ZEPHYRUM;

    dum (locus + magnitudo(e) <= lecta)
    {
        constans character* titulus;

        /* caput per memcpy: alveus octetorum ordinatus non est */
        memcpy(&e, alveus + locus, magnitudo(e));
        titulus  = alveus + locus + magnitudo(e);
        locus   += magnitudo(e) + (memoriae_index)e.len;
        si (locus > lecta)
        {
            frange;
        }
        si ((e.mask & (uint32_t)IN_Q_OVERFLOW) != ZEPHYRUM)
        {
            /* cauda nuclei exundavit: quid perierit nescitur */
            *mutata   = VERUM;
            *rotatio  = VERUM;
            perge;
        }
        si ((e.mask & (uint32_t)IN_IGNORED) != ZEPHYRUM)
        {
            /* custos a nucleo sublatus (inodus periit) aut a nobis */
            si (e.wd == s->custos_plagulae)
            {
                s->custos_plagulae  = -I;
                *rotatio            = VERUM;
            }
            alioquin si (e.wd == s->custos_directorii)
            {
                s->custos_directorii  = -I;
                *rotatio              = VERUM;
            }
            perge;
        }
        si (e.wd == s->custos_plagulae)
        {
            *mutata = VERUM;
            si ((e.mask & (uint32_t)(IN_ATTRIB | IN_DELETE_SELF
                | IN_MOVE_SELF))
                != ZEPHYRUM)
            {
                *rotatio = VERUM;
            }
        }
        alioquin si (   e.wd == s->custos_directorii
                     && e.len > ZEPHYRUM
                     && strcmp(titulus, s->titulus) == ZEPHYRUM)
        {
            *mutata   = VERUM;
            *rotatio  = VERUM;
        }
        /* custos alius: vetus, iam dimissus - tacetur */
    }
}

b32
specula_exhaurire (
    Specula* s)
{
    character  alveus[IV * MXXIV];
      ssize_t  n;
          b32  mutata   = FALSUM;
          b32  rotatio;
      integer  gradus;

    si (!s || s->fossa_notarum < ZEPHYRUM)
    {
        redde FALSUM;
    }
    /* custodes mutati eventus novos gignunt (IN_IGNORED): iterum
     * hauritur, ne fossa post exhaustionem legenda maneat. Limes
     * graduum: scriptor assiduus ansam hic tenere non potest */
    per (gradus = ZEPHYRUM; gradus < IV; gradus++)
    {
        rotatio = FALSUM;
        dum ((n = read(s->fossa_notarum, alveus, magnitudo(alveus)))
             > ZEPHYRUM)
        {
            eventus_iudicare(s, alveus, (memoriae_index)n, &mutata,
                &rotatio);
        }
        si (!rotatio)
        {
            frange;
        }
        (vacuum)plagulam_quaerere(s);
    }
    redde mutata;
}

vacuum
specula_claudere (
    Specula* s)
{
    si (!s)
    {
        redde;
    }
    si (s->fossa_notarum >= ZEPHYRUM)
    {
        /* custodes cum fossa pereunt */
        (vacuum)close(s->fossa_notarum);
    }
    s->custos_plagulae    = -I;
    s->custos_directorii  = -I;
    s->fossa_notarum      = -I;
}

#else /* !__linux__: inotify deest */

Specula*
specula_creare (
               Piscina* piscina,
    constans character* via)
{
    (vacuum)piscina;
    (vacuum)via;
    redde NIHIL;
}

s32
specula_fossa (
    constans Specula* s)
{
    (vacuum)s;
    redde -I;
}

b32
specula_exhaurire (
    Specula* s)
{
    (vacuum)s;
    redde FALSUM;
}

vacuum
specula_claudere (
    Specula* s)
{
    (vacuum)s;
}

#endif /* __linux__ */
