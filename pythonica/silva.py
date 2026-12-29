"""silva.py - facies Pythonica instrumentorum silvae (dev-time SOLUM).

Bibliotheca stdlib sola; nihil navatum ab ea pendet. Veritas in C manet
(formator, differre, examen) - hic involucra subprocessus super CLIs
cum effusu -machina, ut scripta editionis codicem NOMINE, non textu,
tangant et post se ipsa iudicent.

Usus typicus in scripto editionis:

    import sys; sys.path.insert(0, 'pythonica'); import silva
    e = silva.Editio('lib/chorda.c')
    e.substituere('chorda_mensura', NOVUM)      # corpus functionis nomine
    e.replace('x  = I;', 'x = II;')             # ancora spatiis tolerans
    f = e.applicare()                           # omnia aut nihil; portae
    r = silva.Refactio()                         # trans plagulas, unum applicare
    r.editio('lib/x.c').substituere('f', NOVUM)
    r.prototypum_synchronizare('lib/x.c', 'include/x.h', 'f')
    fructus = r.applicare()                      # [Fructus] post omnes scriptas
    print(f)                                    # examen, forma, unitates, diff
    assert f.sana and f.unitates() == [('MUTATA', 'chorda_mensura', 'substantiva')]

Contractus:
  - Editio mutat textum IN MEMORIA; nihil in discum it ante applicare().
    Ancora fallens levat SilvaError - plagula intacta (omnia aut nihil).
  - applicare() = punctum scripturae unicum, ergo sedes portarum: custos
    lectionis rancidae, scriptura, forma (plagula tota), examen, differre
    contra textum ante editionem. Fructus refert; strictum revertit.
  - Ancorae tolerantes = SERIES LEXEMATUM (spatia ubique indifferentia:
    reordinatio formatoris ancoram non frangit). LEX FORMAE: novus PLANUS
    lexematibus paribus lexemata sola mutat - forma plagulae manet, etiam
    trans lineas; novus planus super extentum plurium linearum
    lexematibus imparibus REFUSATUR (lineae perderentur); novus cum
    lineis novis = forma auctoris verbatim. Ancora absens sedem PROXIMAM
    nominat (lexema divergens, linea).
  - Nomina (substituere/inserere) per formator -extenta resolvuntur in
    textu PRAESENTI (post editiones priores) - lineae labuntur, nomina
    manent.
"""
import contextlib
import difflib
import fnmatch
import functools
import os
import glob
import random
import re
import signal
import subprocess
import sys
import tempfile
import threading
import time
from collections import namedtuple

RADIX = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


class SilvaError(Exception):
    """Apparatus fractus aut ancora fallens - numquam tacitum."""


Extentum = namedtuple('Extentum',
                      'titulus linea_a linea_nodi linea_b definitio genus')
Divergentia = namedtuple('Divergentia',
                         'linea columna regula inventum exspectatum '
                         'nuntius emendationes')
Par = namedtuple('Par', 'genus titulus status classificatio additae '
                 'deletae')
Differentia = namedtuple('Differentia',
                         'paria verdictum cosmetica_solum rc')


def _curre(args, stdin=None, cwd=None, env=None):
    # errors='replace': effusum portae octetos non-UTF-8 ferre potest
    # (probatio octetos crudos imprimens) - decodificatio stricta
    # operarium umbrae 2026-09-02 tacite necavit, signum pendens mansit.
    # cwd: radix altera (clone photographiae) - ordinarius RADIX.
    # env: ambitus totus alter (oraculum: ORACULUM_OMNIA) - None = hereditas
    return subprocess.run(args, cwd=cwd or RADIX, capture_output=True,
                          text=True, errors='replace', input=stdin, env=env)


def _absoluta(via):
    return via if os.path.isabs(via) else os.path.join(RADIX, via)


def _capita(via):
    """directorium plagulae (-capita) - typi extra silvam visibiles"""
    d = os.path.dirname(_absoluta(via))
    return ['-capita', d] if os.path.isdir(d) else []


def _tsv(effusum):
    ordines = []
    for linea in effusum.splitlines():
        if not linea or linea.startswith('#'):
            continue
        ordines.append(linea.split('\t'))
    return ordines


# ---------------------------------------------------------------- extenta

_VEXILLA = None


def _vexilla():
    """vexilla domus (tools/vexilla.sh VEXILLA_C89) - semel lecta"""
    global _VEXILLA
    if _VEXILLA is None:
        r = _curre(['bash', '-c',
                    'source tools/vexilla.sh && '
                    'printf "%s\\n" "${VEXILLA_C89[@]}"'])
        _VEXILLA = [l for l in r.stdout.splitlines() if l.strip()]
        if not _VEXILLA:
            raise SilvaError('tools/vexilla.sh: VEXILLA_C89 vacua')
    return list(_VEXILLA)


_RADICES = None


def _radices_aedilis():
    """radices inclusionis DECLARATAE (bin/aedilis --radices, aedilis.stml
    <inclusa>) - semel lectae; [] si bin/aedilis abest"""
    global _RADICES
    if _RADICES is None:
        aed = os.path.join(RADIX, 'bin', 'aedilis')
        _RADICES = []
        if os.access(aed, os.X_OK):
            r = _curre([aed, '--radices'])
            if r.returncode == 0:
                _RADICES = [os.path.join(RADIX, l.strip())
                            for l in r.stdout.splitlines() if l.strip()]
    return list(_RADICES)


def _inclusiones_clang(via):
    """-I pro probatione syntaxis: include/, directorium plagulae, et
    fontes/ suitae cuiusque (md fontes materiae includit)"""
    dirs = [os.path.join(RADIX, 'include'), os.path.dirname(_absoluta(via))]
    dirs += sorted(glob.glob(os.path.join(RADIX, '*', 'fontes')))
    # mundus amalgamatis ULTIMUS (2026-09-07): nexus_ordines.c, praeparator
    # (silva.h + silva/instrumenta) - praevolatus plantae eas olim recusabat
    dirs += [os.path.join(RADIX, 'silva', 'amalgama'),
             os.path.join(RADIX, 'silva', 'instrumenta')]
    # radices aedilis POST (ordo pristinus intactus): vendor/ inter eas -
    # planta in plagula quae vendor/bearssl_amalgama.h aut sqlite3.h
    # includit praevolatum olim fallebat ('file not found', tls-bearssl
    # T1, 2026-10-15)
    dirs += [d for d in _radices_aedilis() if d not in dirs]
    return ['-I' + d for d in dirs]


def syntaxis(via, textus=None):
    """clang -fsyntax-only vexillis domus: None = sana, aliter linea prima
    'error:' (chorda). textus non-None = copia temporaria iuxta plagulam
    iudicatur (plagula viva intacta)."""
    if textus is None:
        via_t = _absoluta(via)
    else:
        d = os.path.dirname(_absoluta(via))
        fd, via_t = tempfile.mkstemp(prefix='.syntaxis_', suffix='.c', dir=d)
        with os.fdopen(fd, 'w') as f:
            f.write(textus)
    try:
        # caput solum compilatum: tabulae et functiones static nemini
        # adhibentur - in contextu vero (inclusum) id non est error
        # (fons_8x16.h: praevolatus plantae caput datorum recusabat)
        solum = (['-Wno-unused-const-variable', '-Wno-unused-function']
                 if via.endswith('.h') else [])
        r = _curre(['clang', '-fsyntax-only'] + _vexilla() + solum
                   + _inclusiones_clang(via_t) + [via_t])
        if r.returncode == 0:
            return None
        for l in (r.stderr or '').splitlines():
            if 'error:' in l:
                return l.replace(via_t, via)
        cauda = (r.stderr or '').strip().splitlines()
        return cauda[-1] if cauda else 'clang rc %d' % r.returncode
    finally:
        if textus is not None:
            os.unlink(via_t)


def probatio_addere(via, novus, ante='credo_imprimere_compendium',
                    **applicare):
    """casum probationis ante vocationem 'ante(' inserere et applicare
    (Fructus redditur; **applicare -> Editio.applicare, e.g. iudica=False)"""
    e = Editio(via)
    e.inserere_ante_vocationem(ante, novus)
    return e.applicare(**applicare)


Expansio = namedtuple('Expansio',
                      'successus vitium linea fragmentum loculus textus')


def expandere(fons):
    """stml expandere (bin/stml, aliter ~/.bin/stml) super viam aut TEXTUM
    STML (copia temporaria in build/pythonica): Expansio(successus,
    vitium (titulus, e.g. LOCULUS_IGNOTUS), linea, fragmentum, loculus,
    textus expansus pulcher). Sondae C pro numero vitii non iam
    necessariae (B1: tres scriptae, instrumento iam adstante)."""
    binarium = os.path.join(RADIX, 'bin', 'stml')
    if not os.path.exists(binarium):
        binarium = os.path.expanduser('~/.bin/stml')
    if not os.path.exists(binarium):
        raise SilvaError('stml absens - strue: ./tools/stml_struere.sh')
    temporaria = None
    if '<' in fons or '\n' in fons or not os.path.exists(_absoluta(fons)):
        d = os.path.join(RADIX, 'build', 'pythonica')
        os.makedirs(d, exist_ok=True)
        fd, temporaria = tempfile.mkstemp(prefix='expandere_', suffix='.stml',
                                          dir=d)
        with os.fdopen(fd, 'w') as f:
            f.write(fons)
        via = temporaria
    else:
        via = _absoluta(fons)
    try:
        r = _curre([binarium, 'expandere', via])
    finally:
        if temporaria:
            os.unlink(temporaria)
    if r.returncode == 0:
        return Expansio(True, None, 0, None, None, r.stdout)
    m = re.search(r":(\d+): ([A-Z_]+)(?: \(fragmentum '([^']*)'\))?"
                  r"(?: \(loculus '([^']*)'\))?", r.stderr or '')
    if not m:
        raise SilvaError('stml expandere rc %d sine vitio nominato: %s'
                         % (r.returncode, (r.stderr or '').strip()[-300:]))
    return Expansio(False, m.group(2), int(m.group(1)), m.group(3),
                    m.group(4), '')


# ---------------------------------------------------------------- oraculum md

FracturaOraculi = namedtuple('FracturaOraculi',
                             'numerus plagula sectio causa sperata nostra')
ExemplumOraculi = namedtuple('ExemplumOraculi',
                             'numerus plagula md sperata nostra')
Oraculum = namedtuple('Oraculum', 'praeterita totalis pinna sectiones '
                      'fracturae exempla ignoscentiae acta')
_ORACULI_FINIS = r'\n(?=  #\d|\n===|\n---|=== CREDO)'


def oraculum(exemplum=None):
    """probatio_md_oraculum uno vocamine (ambitus ORACULUM_OMNIA +
    ORACULUM_EXEMPLUM, grep non iam): Oraculum(praeterita, totalis,
    pinna, sectiones {titulus: (praeterita, totalis)} ordine, fracturae
    [FracturaOraculi] OMNES - causa = vitium programmatis aut None cum
    sperata/nostra NORMATAE (truncatae CXX) -, exempla [ExemplumOraculi]
    pro numero dato: md, sperata cruda, nostra cruda (linea nova finali
    dempta; plagula quaeque numerum suum habet - GFM post sectiones
    extensionum aliter numerat, ergo bina), ignoscentiae {titulus: n},
    acta. Suita md filtro 'oraculum' curritur (secunda pauca)."""
    ambitus = dict(os.environ)
    ambitus['ORACULUM_OMNIA'] = '1'
    if exemplum is not None:
        ambitus['ORACULUM_EXEMPLUM'] = str(int(exemplum))
    # -vis (cursores ad gradus T4): suita md gradus est - membrum frescum
    # SERVARETUR (verdictum idem, ORACULUM_* effusionem solam mutat) et
    # nihil imprimeret; vocator EFFUSIONEM poscit, ergo cursus cogitur
    r = _curre(['./md/compile_probationes.sh', '-vis', 'oraculum'],
               env=ambitus)
    acta = _ANSI.sub('', r.stdout + r.stderr)
    m = re.search(r'--- ORACULUM: (\d+)/(\d+) praeterita \(pinna (\d+)\) ---',
                  acta)
    if r.returncode == 2 or not m:
        raise SilvaError('oraculum non cucurrit (rc=%d): %s'
                         % (r.returncode, acta.strip()[-300:]))
    praeterita, totalis, pinna = (int(x) for x in m.groups())
    sectiones = {}
    ms = re.search(r'--- sectiones.*?---\n(.*?)\n--- ignoscentiae', acta, re.S)
    for o in re.finditer(r'(?m)^ +(\d+)/(\d+) +(.+?)\s*$', ms.group(1) if ms
                         else ''):
        sectiones[o.group(3)] = (int(o.group(1)), int(o.group(2)))
    ignoscentiae = {}
    mi = re.search(r'--- ignoscentiae: (.*?) ---', acta, re.S)
    for o in re.finditer(r"([\w' /<>]+?) (\d+)(?:,|$)", mi.group(1) if mi
                         else ''):
        ignoscentiae[o.group(1).strip()] = int(o.group(2))
    fracturae = []
    exempla = []
    partes = re.split(r'\n--- (\S+): \d+ exempla ---\n', acta)
    for k in range(1, len(partes) - 1, 2):
        plagula, textus = partes[k], partes[k + 1]
        for o in re.finditer(
                r'^  #(\d+) \[([^\]]*)\](?: FRACTA: ([^\n]*)|\n    sperata: (.*?)'
                r'\n    nostra:  (.*?))' + _ORACULI_FINIS, textus, re.S | re.M):
            fracturae.append(FracturaOraculi(
                int(o.group(1)), plagula, o.group(2), o.group(3),
                o.group(4), o.group(5)))
        for o in re.finditer(
                r'=== EXEMPLUM (\d+) \((\S+)\) ===\nmd: (.*?)\nsperata cruda: '
                r'(.*?)\nnostra cruda:  (.*?)' + _ORACULI_FINIS, textus, re.S):
            exempla.append(ExemplumOraculi(
                int(o.group(1)), o.group(2), o.group(3), o.group(4), o.group(5)))
    return Oraculum(praeterita, totalis, pinna, sectiones, fracturae, exempla,
                    ignoscentiae, acta)


def extenta(via):
    """Extenta functionum radicis (definitiones + prototypa) ordine fontis.
    Extentum = a linea post nodum priorem (commentarium ducens inclusum)
    ad lineam ultimam; linea_nodi = linea prima nodi ipsius."""
    r = _curre(['./silva/formator.sh', _absoluta(via), '-extenta']
               + _capita(via))
    if r.returncode == 2 or '# via' not in r.stdout:
        raise SilvaError('formator -extenta fractus: %s' % r.stderr.strip()
                         [-300:])
    exitus = []
    for o in _tsv(r.stdout):
        if len(o) < 6:
            continue
        exitus.append(Extentum(o[1], int(o[2]), int(o[3]), int(o[4]),
                               o[5] == 'definitio', o[5]))
    return exitus


TYPI = ('structura', 'unio', 'enumeratio')


def _extentum_nominis(lista, nomen, definitio=True, genus=None):
    """genus: 'definitio' | 'prototypum' | 'structura' | 'unio' |
    'enumeratio' | 'typus' (quilibet ex TYPI); definitio (bool) forma
    vetus pro functionibus"""
    if genus is None:
        genus = 'definitio' if definitio else 'prototypum'
    if genus == 'typus':
        candidati = [x for x in lista if x.titulus == nomen
                     and x.genus in TYPI]
    else:
        candidati = [x for x in lista if x.titulus == nomen
                     and x.genus == genus]
    if not candidati:
        alia = sorted(set(x.genus for x in lista if x.titulus == nomen))
        if alia:
            raise SilvaError("'%s' (%s) non inventum - hic ut %s adest"
                             % (nomen, genus, '/'.join(alia)))
        raise SilvaError("'%s' (%s) non inventum in hac plagula (vocatio, non"
                         " definitio? definitiones: %s ...)" % (nomen, genus,
                         ', '.join(x.titulus for x in lista if x.definitio)[:120]))
    if len(candidati) > 1:
        raise SilvaError("functio '%s' ambigua (%d extenta)"
                         % (nomen, len(candidati)))
    return candidati[0]


def corpus(via, nomen, definitio=True, genus=None):
    """Textus nodi (sine commentario ducente) functionis aut typi nomine
    (genus='typus' pro structura/unio/enumeratio)."""
    x = _extentum_nominis(extenta(via), nomen, definitio, genus)
    lineae = open(_absoluta(via)).read().splitlines(True)
    return ''.join(lineae[x.linea_nodi - 1:x.linea_b])


# ---------------------------------------------------------------- editio

def _exemplar_tolerans(vetus):
    verba = vetus.split()
    if not verba:
        raise SilvaError('ancora vacua')
    return re.compile(r'\s+'.join(re.escape(v) for v in verba))


def _exemplar_verborum(vetus):
    """tolerans='verba': verba ancorae spatiis quibuslibet ET marginibus
    ' * ' commentorum reflexorum separata - prosa in commentis (formator
    lineas commenti refringit: ancora exacta bis in B3 mortua)"""
    verba = vetus.split()
    if not verba:
        raise SilvaError('ancora vacua')
    return re.compile(r'(?:\s+(?:\*(?!/)[ \t]*)?)+'.join(
        re.escape(v) for v in verba))


# margo commenti: '*' ducens linearum sequentium (non '*/')
_MARGO = re.compile(r'(?m)^[ \t]*\*(?!/)')


# lexator C rudis pro ANCORIS (non pro veritate): litterae chordae et
# characteris, commenta, identificatores, numeri, interpunctiones
# longissimae primum. Ancora et plagula ambae lexantur; series
# lexematum ancorae in serie plagulae quaeritur - spatia ubique
# indifferentia (formator spatia addit, aufert, lineas findit: nihil
# horum seriem lexematum tangit).
_LEX = re.compile(r"""
    /\*.*?\*/                      # commentum
  | "(?:\\.|[^"\\])*"             # littera chordae
  | '(?:\\.|[^'\\])*'             # littera characteris
  | [A-Za-z_]\w*                   # identificator
  | 0[xX][0-9A-Fa-f]+[uUlL]*        # numerus hex
  | \d+(?:\.\d*)?(?:[eE][+-]?\d+)?[uUlLfF]*  # numerus
  | \.\.\.|<<=|>>=|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=
  | [-+*/%&|^~!<>=?:;,.(){}\[\]\#\\]
""", re.S | re.X)


def _lexemata(textus):
    """[(lexema, initium, finis)] - spatia omissa"""
    return [(m.group(0), m.start(), m.end()) for m in _LEX.finditer(textus)]


def _lexema_norma(t):
    """commentum = lexema unum: margines '*' linearum sequentium ablati
    (reflexio formatoris, 2026-09-03) et spatia INTRA collapsa (tabulae,
    lineae refractae, indentatio commenti ancoram non frangunt -
    2026-09-02); cetera exacta"""
    if t.startswith('/*'):
        return ' '.join(_MARGO.sub('', t).split())
    return t


def _series_lexematum(textus, vetus):
    """[[(a, b) lexematis cuiusque], ...] - sedes serierum lexematum
    ancorae in textu, lexema quodque cum spatio suo (substitutio in situ)"""
    anc = [_lexema_norma(t) for t, _, _ in _lexemata(vetus)]
    if not anc:
        raise SilvaError('ancora sine lexematis')
    lex = [(_lexema_norma(t), a, b) for t, a, b in _lexemata(textus)]
    n = len(anc)
    series = []
    for i in range(len(lex) - n + 1):
        if all(lex[i + k][0] == anc[k] for k in range(n)):
            series.append([(lex[i + k][1], lex[i + k][2]) for k in range(n)])
    return series


def _sedes_lexematum(textus, vetus):
    """spatia [initium, finis) ubi series lexematum ancorae in textu
    apparet"""
    return [(s[0][0], s[-1][1]) for s in _series_lexematum(textus, vetus)]


def _proxima_ancorae(textus, vetus):
    """ancora absente: ubi series lexematum LONGISSIME congruit - lexema
    divergens exspectatum/inventum cum linea eius et textu lineae (grep
    post refusionem non iam: quinquies in B3, 2026-09-03)"""
    anc = [_lexema_norma(t) for t, _, _ in _lexemata(vetus)]
    if not anc:
        return ''
    lex = [(_lexema_norma(t), a, b) for t, a, b in _lexemata(textus)]
    optimum, sedes = 0, -1
    for i in range(len(lex)):
        if lex[i][0] != anc[0]:
            continue
        k = 1
        while k < len(anc) and i + k < len(lex) and lex[i + k][0] == anc[k]:
            k += 1
        if k > optimum:
            optimum, sedes = k, i
    if sedes < 0:
        return " - lexema primum ancorae %r in plagula absens" % anc[0]
    linea = textus.count('\n', 0, lex[sedes][1]) + 1
    j = sedes + optimum
    if optimum == len(anc) or j >= len(lex):
        return (" - proxima: lexemata %d/%d congruunt a linea %d, plagula"
                " finit" % (optimum, len(anc), linea))
    linea_div = textus.count('\n', 0, lex[j][1]) + 1
    lineae = textus.splitlines()
    textus_lineae = lineae[linea_div - 1].strip() if linea_div <= len(lineae) \
        else ''
    return (" - proxima: lexemata %d/%d congruunt a linea %d; lexema %d"
            " exspectatum %r, inventum %r (linea %d: %s)"
            % (optimum, len(anc), linea, optimum + 1, anc[optimum],
               lex[j][0], linea_div, textus_lineae[:80]))


def _nomen_planum(nomen, quid='nomen'):
    """nomen ut segmentum viae UNUM: litterae, numeri, . _ - ; nihil
    aliud (nec /, nec .., nec vacuum) - nomina in vias directoriorum
    iunguntur (imagines, clones umbrae, recepta) et deletio recursiva
    eas sequitur"""
    if not isinstance(nomen, str) or not re.fullmatch(r'[A-Za-z0-9._-]+', nomen) \
            or nomen in ('.', '..'):
        raise SilvaError('%s non planum (segmentum viae unum exspectatum): %r'
                         % (quid, nomen))
    return nomen


def _lineae_sedium(textus, sedes):
    """' - lineae [12, 340]' pro refusione ancorae: ubi ancora inventa
    sit, ut ancora longior sine grep eligatur; '' si nulla"""
    if not sedes:
        return ''
    return ' - lineae %s' % [textus.count('\n', 0, a) + 1 for a, _ in sedes]


class Editio(object):
    """Editiones unius plagulae in memoria; applicare() scribit semel.

    replace(vetus, novus, tolerans=True, numerus=1): ancora exacte
    numerus vicibus congruat (ordinarius semel), aliter SilvaError.
    substituere(nomen, novus, definitio=True): corpus nodi (linea_nodi..
    linea_b) nomine substituitur - commentarium ducens manet.
    inserere_post(nomen, novus) / inserere_ante(nomen, novus).
    diff(): textus unificatus; applicare(): scribit et diff reddit."""

    def __init__(self, via):
        self.via = via
        self.originalis = open(_absoluta(via)).read()
        self.textus = self.originalis
        self.acta = []
        self._extenta_originalia = None

    # -- ancorae textuales --
    def replace(self, vetus, novus, tolerans=True, numerus=1):
        """tolerans=True (ordinarius): ancora ut SERIES LEXEMATUM - spatia
        ubique indifferentia, etiam addita/ablata ('a(vacuum)' congruit
        'a (vacuum)', parametra in lineas fissa congruunt); litterae
        chordae exacte. LEX FORMAE (2026-09-03): novus PLANUS (sine linea
        nova) lexematibus paribus = substitutio lexematum IN SITU, forma
        plagulae servata (etiam trans lineas); novus planus lexematibus
        imparibus super extentum plurium linearum = REFUSIO (lineae
        perderentur - quattuor sedes in md_arbor.c ita contortae, quas
        formator sine regula 'sententia in linea sua' accepit); novus
        vacuus delet; novus cum lineis novis = forma auctoris verbatim.
        'spatia': cursus spatiorum solum, scriptura verbatim (forma
        vetus). 'verba': verba prosae trans margines ' * ' commentorum,
        verbatim. False: octeti exacti. Ancora absens: sedes proxima."""
        series = None
        if tolerans is True:
            series = _series_lexematum(self.textus, vetus)
            sedes = [(s[0][0], s[-1][1]) for s in series]
        elif tolerans == 'spatia':
            sedes = [m.span() for m in
                     _exemplar_tolerans(vetus).finditer(self.textus)]
        elif tolerans == 'verba':
            sedes = [m.span() for m in
                     _exemplar_verborum(vetus).finditer(self.textus)]
        else:
            sedes = []
            i = self.textus.find(vetus)
            while i >= 0:
                sedes.append((i, i + len(vetus)))
                i = self.textus.find(vetus, i + 1)
        if len(sedes) != numerus:
            nota = _lineae_sedium(self.textus, sedes) \
                or self._proxima(vetus, tolerans)
            if sedes and self.acta:
                # lineae textus IN MEMORIA post editiones priores; lineae
                # plagulae in disco quoque (residuum 01M1YPXPF9 I)
                try:
                    disco = _sedes_lexematum(self.originalis, vetus) \
                        if tolerans is True else \
                        [(m.start(), m.end()) for m in
                         _exemplar_tolerans(vetus).finditer(self.originalis)]
                except SilvaError:
                    disco = []
                nota += (' (in memoria post %d editiones; in plagula%s)'
                         % (len(self.acta),
                            _lineae_sedium(self.originalis, disco)
                            or ' absens'))
            raise SilvaError("ancora %d vicibus inventa (exspectatae %d)%s:"
                             " %r" % (len(sedes), numerus, nota, vetus[:60]))
        if series is not None:
            self._substituere_lexemata(series, sedes, vetus, novus)
        else:
            for a, b in reversed(sedes):
                self.textus = self.textus[:a] + novus + self.textus[b:]
        self.acta.append('replace %r' % vetus[:40])
        return self

    def _proxima(self, vetus, tolerans):
        """refusio ancorae absentis: series lexematum proxima (tolerans)
        aut, ancora exacta absente, series lexematum inventa"""
        if tolerans is True:
            return (_intra_commentum(self.textus, vetus)
                    or _proxima_ancorae(self.textus, vetus))
        try:
            s = _sedes_lexematum(self.textus, vetus)
        except SilvaError:
            return ''
        if s:
            return (' - series lexematum congruit%s (tolerans=True)'
                    % _lineae_sedium(self.textus, s))
        return _proxima_ancorae(self.textus, vetus)

    def _substituere_lexemata(self, series, sedes, vetus, novus):
        """lex formae ancorarum tolerantium (vide replace)"""
        nova = [t for t, _, _ in _lexemata(novus)]
        planus = '\n' not in novus
        if planus and nova and len(nova) == len(series[0]):
            for s in reversed(series):
                for (a, b), t in reversed(list(zip(s, nova))):
                    self.textus = self.textus[:a] + t + self.textus[b:]
            return
        if planus and nova:
            multae = [(a, b) for a, b in sedes if '\n' in self.textus[a:b]]
            if multae:
                raise SilvaError(
                    "ancora lineas plures tenet%s, novus planus lexematibus"
                    " imparibus (%d pro %d): forma perderetur - novus cum"
                    " lineis novis scribatur (aut tolerans='spatia' pro"
                    " scriptura verbatim): %r"
                    % (_lineae_sedium(self.textus, multae), len(nova),
                       len(series[0]), vetus[:60]))
        for a, b in reversed(sedes):
            self.textus = self.textus[:a] \
                + _novus_in_situ(self.textus, a, b, novus) + self.textus[b:]

    def replace_inter(self, initium, finis, novus, tolerans=True,
                      inclusae=False):
        """spatium INTER ancoram 'initium' (semel) et ancoram 'finis'
        (primam POST initium) substituere - ambae breves, unicae,
        SERVATAE (novus inter eas stat); inclusae=True: ancorae ipsae
        quoque abeunt (mos ante 2026-09-02, qui caput 'si' devoravit).
        Pro blocis quae commenta tenent: ancora totius bloci commenta
        omnia ferre deberet (lexema unum quodque) - hic duae solae."""
        if tolerans is True:
            a = _sedes_lexematum(self.textus, initium)
        else:
            a = [(i, i + len(initium)) for i in
                 [j for j in range(len(self.textus))
                  if self.textus.startswith(initium, j)]]
        if len(a) != 1:
            raise SilvaError("ancora initii %d vicibus inventa%s: %r"
                             % (len(a), _lineae_sedium(self.textus, a)
                                or self._proxima(initium, tolerans),
                                initium[:60]))
        a0, a1 = a[0]
        cauda = self.textus[a1:]
        if tolerans is True:
            b = _sedes_lexematum(cauda, finis)
        else:
            b = [(i, i + len(finis)) for i in
                 [j for j in range(len(cauda)) if cauda.startswith(finis, j)]]
        if len(b) < 1:
            raise SilvaError("ancora finis post initium non inventa%s: %r"
                             % (_proxima_ancorae(cauda, finis)
                                if tolerans is True else '', finis[:60]))
        b0, b1 = a1 + b[0][0], a1 + b[0][1]
        if inclusae:
            self.textus = self.textus[:a0] + novus + self.textus[b1:]
        else:
            self.textus = self.textus[:a1] + novus + self.textus[b0:]
        self.acta.append('replace_inter %r..%r' % (initium[:20], finis[:20]))
        return self

    # -- nomina --
    def _extenta_praesentia(self):
        """extenta in textu PRAESENTI: copia temporaria iuxta plagulam
        (idem directorium -> eadem capita), deleta post."""
        d = os.path.dirname(_absoluta(self.via))
        fd, via_t = tempfile.mkstemp(prefix='.editio_', suffix='.c', dir=d)
        try:
            with os.fdopen(fd, 'w') as f:
                f.write(self.textus)
            return extenta(via_t)
        finally:
            os.unlink(via_t)

    def _extentum_praesens(self, nomen, definitio=True, genus=None):
        """extentum nominis in textu praesenti; nomine absente
        PARSATIONEM interrogat: textus praesens pauciora extenta quam
        originalis reddens = parsatio mortua (verbum latinum ut
        identificator - 'structura' = struct - lexema ineptum ...), et
        causa nominatur (clang -fsyntax-only linea prima, aliter examen),
        ne 'non inventum' de functione quaque posteriore mentiatur
        (2026-09-03, B1.1: hora perdita)."""
        ext = self._extenta_praesentia()
        try:
            return _extentum_nominis(ext, nomen, definitio, genus)
        except SilvaError as ex:
            if self._extenta_originalia is None:
                self._extenta_originalia = extenta(self.via)
            if len(ext) < len(self._extenta_originalia):
                raise SilvaError(
                    'parsatio textus praesentis MORTUA (%d extenta pro %d):'
                    ' %s\n  (%s)' % (len(ext), len(self._extenta_originalia),
                                     syntaxis(self.via, self.textus)
                                     or self._causa_examinis(), ex))
            raise

    def _causa_examinis(self):
        """violatio examinis prima super copiam temporariam (cum clang
        tacet); './silva/censor.sh <via>' pro macro in declaratore."""
        d = os.path.dirname(_absoluta(self.via))
        fd, via_t = tempfile.mkstemp(prefix='.editio_', suffix='.c', dir=d)
        try:
            with os.fdopen(fd, 'w') as f:
                f.write(self.textus)
            r = _curre(['./silva/examen.sh', via_t, '-machina'])
            for o in _tsv(r.stdout):
                if o and o[0] != 'VERDICTUM' and len(o) >= 7:
                    return 'examen: %s (linea %s)' % (o[6], o[1])
            return 'causa ignota - ./silva/censor.sh %s' % self.via
        finally:
            os.unlink(via_t)

    def _lineae(self):
        return self.textus.splitlines(True)

    def substituere(self, nomen, novus, definitio=True, genus=None):
        """corpus nodi nomine substituere (commentarium ducens manet);
        genus='typus' pro structura/unione/enumeratione (aut genus
        exactum: 'structura' ...) - sine genere functiones solae."""
        x = self._extentum_praesens(nomen, definitio, genus)
        if not novus.endswith('\n'):
            novus += '\n'
        lineae = self._lineae()
        self.textus = ''.join(lineae[:x.linea_nodi - 1]) + novus \
            + ''.join(lineae[x.linea_b:])
        self.acta.append('substituere %s' % nomen)
        return self

    def inserere_post(self, nomen, novus, definitio=True, genus=None):
        x = self._extentum_praesens(nomen, definitio, genus)
        if not novus.endswith('\n'):
            novus += '\n'
        lineae = self._lineae()
        self.textus = ''.join(lineae[:x.linea_b]) + '\n' + novus \
            + ''.join(lineae[x.linea_b:])
        self.acta.append('inserere_post %s' % nomen)
        return self

    def inserere_ante(self, nomen, novus, definitio=True, genus=None):
        x = self._extentum_praesens(nomen, definitio, genus)
        if not novus.endswith('\n'):
            novus += '\n'
        lineae = self._lineae()
        # ante nodum ipsum (post commentarium ducens functionis sequentis?
        # non: ante commentarium - extentum incipit post nodum priorem)
        self.textus = ''.join(lineae[:x.linea_a - 1]) + novus + '\n' \
            + ''.join(lineae[x.linea_a - 1:])
        self.acta.append('inserere_ante %s' % nomen)
        return self

    def commentum(self, nomen, novus=None, definitio=True, genus=None):
        """commentarium DUCENS nodi nominati substituere (substituere
        corpus solum tangit et commentarium servat - hic via ad ipsum):
        lineae a '/*' primo intra [linea_a, linea_nodi) usque ad lineam
        ante nodum; sine commentario novus ante nodum inseritur.
        NOVUS ABSENS (2026-09-07): res Commentum redditur - nomen =
        fragmentum unicum commenti cuiuslibet aut nomen functionis
        (.textus, .substituere(prosa), .paragraphum_addere(prosa))."""
        if novus is None:
            return Commentum(self, nomen)
        x = self._extentum_praesens(nomen, definitio, genus)
        if not novus.endswith('\n'):
            novus += '\n'
        lineae = self._lineae()
        initium = None
        for i in range(x.linea_a - 1, x.linea_nodi - 1):
            if lineae[i].lstrip().startswith('/*'):
                initium = i
                break
        if initium is None:
            initium = x.linea_nodi - 1
        self.textus = ''.join(lineae[:initium]) + novus \
            + ''.join(lineae[x.linea_nodi - 1:])
        self.acta.append('commentum %s' % nomen)
        return self

    def inserere_ante_vocationem(self, functio, novus):
        """novus ante lineam UNICAM quae 'functio(' vocat (e.g. casus
        probationis ante 'credo_imprimere_compendium();' - forma quater
        manu ancorata in B1); vocatio nulla aut plures = SilvaError."""
        if not novus.endswith('\n'):
            novus += '\n'
        lineae = self._lineae()
        exemplar = re.compile(r'^\s*' + re.escape(functio) + r'\s*\(')
        sedes = [i for i, l in enumerate(lineae) if exemplar.match(l)]
        if len(sedes) != 1:
            raise SilvaError("vocatio '%s(' %d vicibus inventa (exspectata 1)"
                             % (functio, len(sedes)))
        i = sedes[0]
        self.textus = ''.join(lineae[:i]) + novus + ''.join(lineae[i:])
        self.acta.append('inserere_ante_vocationem %s' % functio)
        return self

    def membrum_addere(self, typus, textus, post=None):
        """membrum structurae/unionis/enumerationis nomine typi addere:
        ante lineam claudentem ('} Titulus;'), aut post membrum cuius
        linea 'post' (ancora tolerans intra typum) continet. Forma
        (applicare) columnas ordinat."""
        x = self._extentum_praesens(typus, genus='typus')
        if not textus.endswith('\n'):
            textus += '\n'
        lineae = self._lineae()
        a, b = x.linea_nodi - 1, x.linea_b      # [a, b) 0-basatae
        sedes = b - 1                           # linea claudens
        if post is not None:
            ex = _exemplar_tolerans(post)
            hits = [i for i in range(a, b) if ex.search(lineae[i])]
            if len(hits) != 1:
                raise SilvaError("membrum 'post' %d vicibus in %s: %r"
                                 % (len(hits), typus, post[:40]))
            sedes = hits[0] + 1
        self.textus = ''.join(lineae[:sedes]) + textus \
            + ''.join(lineae[sedes:])
        self.acta.append('membrum_addere %s' % typus)
        return self

    def replace_selecta(self, selector, novus, intra=None):
        """sedes structuralis (selecta) in textu PRAESENTI, exacte una,
        lineis [a, b] substitutis - ancora sine textu litterali:
        'redde' -intra f, 'si', 'vocatio' ..."""
        d = os.path.dirname(_absoluta(self.via))
        fd, via_t = tempfile.mkstemp(prefix='.editio_', suffix='.c', dir=d)
        try:
            with os.fdopen(fd, 'w') as f:
                f.write(self.textus)
            sedes = selecta(via_t, selector, intra)
        finally:
            os.unlink(via_t)
        if len(sedes) != 1:
            raise SilvaError("selector %r %d sedes (exspectata una)"
                             % (selector, len(sedes)))
        x = sedes[0]
        if not novus.endswith('\n'):
            novus += '\n'
        lineae = self._lineae()
        self.textus = ''.join(lineae[:x.linea_a - 1]) + novus \
            + ''.join(lineae[x.linea_b:])
        self.acta.append('replace_selecta %r' % selector)
        return self

    # -- exitus --
    def diff(self):
        return ''.join(difflib.unified_diff(
            self.originalis.splitlines(True), self.textus.splitlines(True),
            'a/' + self.via, 'b/' + self.via))

    def mutata(self):
        return self.textus != self.originalis

    # -- phases (Refactio eas trans plagulas ordinat) --
    def _custodire(self):
        """custos lectionis rancidae: discus == textus lectus"""
        if open(_absoluta(self.via)).read() != self.originalis:
            raise SilvaError('plagula in disco mutata post lectionem'
                             ' (%s) - relege ante editionem' % self.via)

    def _scribere(self):
        """scriptura cruda; reddit textum ante"""
        ante = self.originalis
        with open(_absoluta(self.via), 'w') as f:
            f.write(self.textus)
        return ante

    def _formare(self):
        formata = formare(self.via)
        self.textus = open(_absoluta(self.via)).read()
        return formata

    def _restituere(self, ante):
        with open(_absoluta(self.via), 'w') as f:
            f.write(ante)
        self.textus = ante

    def _fructus(self, ante, formata, iudica):
        d = ''.join(difflib.unified_diff(
            ante.splitlines(True), self.textus.splitlines(True),
            'a/' + self.via, 'b/' + self.via))
        verd = examen(self.via) if iudica else None
        dif = differre(ante, self.via) if iudica else None
        return Fructus(self.via, d, verd, formata, dif)

    def applicare(self, forma=True, iudica=True, strictum=False):
        """Scribit SEMEL (omnia aut nihil) et Fructum reddit.

        Portae in ordine: (1) custos lectionis rancidae - discus a textu
        lecto differens = alius scripsit interea (uncus, processus
        alius): SilvaError, nihil scriptum; (2) scriptura; (3) forma:
        formator plagulae totius (diff redditus = quod in disco est);
        (4) iudica: examen + differre contra textum ante editionem
        (unitates mutatae nominatae - mea substantiva, formatoris
        cosmetica). strictum: examen non ACCIPE -> textus ante
        editionem restituitur et SilvaError. Ordinarius: refertur,
        numquam tacite revertitur (status medius refactionis licitus
        est; uncus commissionis porta manet)."""
        self._custodire()
        if not self.mutata():
            return Fructus(self.via, '', None, False, None)
        ante = self._scribere()
        formata = self._formare() if forma else False
        f = self._fructus(ante, formata, iudica)
        if strictum and not f.sana:
            self._restituere(ante)
            raise SilvaError('examen %s - scriptura restituta (strictum)'
                             % f.examen)
        self.originalis = self.textus
        return f


class Fructus(object):
    """exitus applicare: diff (post formam), examen, formata, differentia.
    str(fructus) = compendium quattuor linearum + diff."""

    def __init__(self, via, diff, examen_verdictum, formata, differentia):
        self.via = via
        self.diff = diff
        self.examen = examen_verdictum
        self.formata = formata
        self.differentia = differentia

    @property
    def sana(self):
        return self.examen in (None, 'ACCIPE')

    def unitates(self):
        if self.differentia is None:
            return []
        return [(p.status, p.titulus, p.classificatio)
                for p in self.differentia.paria]

    def __str__(self):
        lineae = ['applicare %s: %s' % (self.via, 'mutata' if self.diff
                                         else 'intacta')]
        if self.examen is not None:
            lineae.append('  examen: %s' % self.examen)
        lineae.append('  forma: %s' % ('scripta' if self.formata
                                        else 'nihil'))
        if self.differentia is not None:
            lineae.append('  differre: %s %s' % (
                self.differentia.verdictum, self.unitates()))
        return '\n'.join(lineae) + ('\n' + self.diff if self.diff else '')


class FructusOmnes(list):
    """fructus transactionis (Refactio): lista Fructus per plagulam, cum
    .sana (omnes sanae) et str = compendia omnium - eadem assertio ac
    Fructus unius (f.sana), ne lista muta assertionem fallat"""

    @property
    def sana(self):
        return all(f.sana for f in self)

    def __str__(self):
        return '\n'.join(str(f) for f in self)


# ---------------------------------------------------------------- textus

class Textus(object):
    """Editio textus PLANI (sh, md, html, toml, py): ancorae exactae
    numero asserto (tolerans='spatia' cursus spatiorum), omnia aut
    nihil, custos lectionis rancidae, applicare() scribit SEMEL -
    sine formatore, sine examine: pro plagulis quas silva non legit.
    Idem mos ac Editio, ne 'lege, conta, substitue, scribe' sexies
    per diem manu iteretur."""

    def __init__(self, via):
        self.via = via
        self.originalis = open(_absoluta(via)).read()
        self.textus = self.originalis
        self.acta = []

    def replace(self, vetus, novus, numerus=1, tolerans=False):
        if tolerans == 'spatia':
            sedes = [m.span() for m in
                     _exemplar_tolerans(vetus).finditer(self.textus)]
        else:
            sedes = []
            i = self.textus.find(vetus)
            while i >= 0:
                sedes.append((i, i + len(vetus)))
                i = self.textus.find(vetus, i + 1)
        if len(sedes) != numerus:
            raise SilvaError("ancora %d vicibus inventa (exspectatae %d)%s:"
                             " %r" % (len(sedes), numerus,
                                      _lineae_sedium(self.textus, sedes),
                                      vetus[:60]))
        for a, b in reversed(sedes):
            self.textus = self.textus[:a] + novus + self.textus[b:]
        self.acta.append('replace %r' % vetus[:40])
        return self

    def inserere_post(self, vetus, novus, numerus=1):
        return self.replace(vetus, vetus + novus, numerus)

    def inserere_ante(self, vetus, novus, numerus=1):
        return self.replace(vetus, novus + vetus, numerus)

    def replace_inter(self, initium, finis, novus, inclusae=False):
        """spatium INTER 'initium' (semel) et 'finis' (primam post
        initium) substituere, exacte; ancorae SERVATAE nisi
        inclusae=True"""
        sedes = []
        i = self.textus.find(initium)
        while i >= 0:
            sedes.append((i, i + len(initium)))
            i = self.textus.find(initium, i + 1)
        if len(sedes) != 1:
            raise SilvaError("ancora initii %d vicibus%s: %r"
                             % (len(sedes), _lineae_sedium(self.textus, sedes),
                                initium[:60]))
        a0, a1 = sedes[0]
        b0 = self.textus.find(finis, a1)
        if b0 < 0:
            raise SilvaError("ancora finis post initium non inventa: %r"
                             % finis[:60])
        b1 = b0 + len(finis)
        if inclusae:
            self.textus = self.textus[:a0] + novus + self.textus[b1:]
        else:
            self.textus = self.textus[:a1] + novus + self.textus[b0:]
        self.acta.append('replace_inter %r..%r' % (initium[:20], finis[:20]))
        return self

    def appendere(self, novus):
        self.textus += novus
        self.acta.append('appendere')
        return self

    def diff(self):
        return ''.join(difflib.unified_diff(
            self.originalis.splitlines(True), self.textus.splitlines(True),
            'a/' + self.via, 'b/' + self.via))

    def mutata(self):
        return self.textus != self.originalis

    def applicare(self):
        """custos lectionis rancidae, scriptura semel; Fructus sine
        examine/forma/differentia"""
        if open(_absoluta(self.via)).read() != self.originalis:
            raise SilvaError('plagula in disco mutata post lectionem'
                             ' (%s) - relege ante editionem' % self.via)
        if not self.mutata():
            return Fructus(self.via, '', None, False, None)
        d = self.diff()
        with open(_absoluta(self.via), 'w') as f:
            f.write(self.textus)
        self.originalis = self.textus
        return Fructus(self.via, d, None, False, None)


# ---------------------------------------------------------------- prosa (md)

ProsaExtentum = namedtuple('ProsaExtentum',
                           'tag initium finis linea columna linea_finis versio'
                           ' caput_finis', defaults=(0,))


def prosa_extenta(via, selector, versio=0):
    """[ProsaExtentum] per md/extenta.sh (selectio super proiectionem md):
    OCTETI [initium, finis) in plagula, lineae/columnae I-basatae. rc 1 =
    nulla congruentia (lista vacua); rc 2 = fractura (selector, parsura)"""
    r = _curre(['./md/extenta.sh', _absoluta(via), selector])
    if r.returncode == 2:
        raise SilvaError('extenta fractus: %s' % r.stderr.strip()[-300:])
    exitus = []
    for linea in r.stdout.splitlines():
        if linea.startswith('#') or not linea.strip():
            continue
        p = linea.split('\t')
        exitus.append(ProsaExtentum(p[2], int(p[3]), int(p[4]), int(p[5]),
                                    int(p[6]), int(p[7]), versio))
    return exitus


class ProsaFructus(object):
    """fructus Prosa.applicare: diff, sana (parsura plagulae scriptae +
    extentum 'documentum' == plagula tota), ancorae {ancora: numerus post
    scripturam} - RELATAE, non assertae"""

    def __init__(self, via, diff, sana, ancorae, causa=''):
        self.via = via
        self.diff = diff
        self.sana = sana
        self.ancorae = ancorae
        self.causa = causa

    def __str__(self):
        lineae = ['applicare %s: %s' % (self.via, 'sana' if self.sana
                                        else 'NON SANA - ' + self.causa)]
        for k in sorted(self.ancorae):
            lineae.append('  ancora %s -> %d' % (k, self.ancorae[k]))
        return '\n'.join(lineae) + ('\n' + self.diff if self.diff else '')


class Prosa(object):
    """Editio markdown per ANCORAS STRUCTURALES (C1, spec md par. IX):
    Textus (custos lectionis rancidae, omnia aut nihil, scriptura semel,
    sine formatore) + extenta per md/extenta.sh. OCTETI, non characteres:
    plagula ut bytes tenetur (extenta octetim sunt), textus utf-8
    decodificatur. Extenta post editionem RANCESCUNT (offsets labuntur):
    quodque versionem editionis fert, methodus editionis extentum vetus
    refutat - reselige post editionem. sectio(titulus) = capitulum cum
    corpore usque ad capitulum proximum gradus aequalis aut superioris
    (lineae vacuae caudales exclusae, ut separatio post substitutionem
    maneat). applicare() scribit semel et IUDICAT: parsura super plagulam
    scriptam + extentum 'documentum' == plagula tota (lex octetorum); ancorae
    adhibitae iterum numerantur et REFERUNTUR (substitutio quae capitulum
    ipsum renominat licita est - relatio, non refusio)."""

    def __init__(self, via):
        self.via = via
        self.originalis = open(_absoluta(via), 'rb').read()
        self.octeti = self.originalis
        self.acta = []
        self.versio = 0
        self.ancorae = []

    # -- textus --
    @property
    def textus(self):
        return self.octeti.decode('utf-8', errors='replace')

    def corpus(self, x):
        """textus extenti (decodificatus)"""
        self._recens(x)
        return self.octeti[x.initium:x.finis].decode('utf-8',
                                                     errors='replace')

    # -- extenta --
    def _plagula_praesens(self):
        d = os.path.join(RADIX, 'build', 'pythonica')
        os.makedirs(d, exist_ok=True)
        fd, via_t = tempfile.mkstemp(prefix='.prosa_', suffix='.md', dir=d)
        with os.fdopen(fd, 'wb') as f:
            f.write(self.octeti)
        return via_t

    def selecta(self, selector):
        """[ProsaExtentum] per selectorem in textu PRAESENTI"""
        via_t = self._plagula_praesens()
        try:
            return prosa_extenta(via_t, selector, self.versio)
        finally:
            os.unlink(via_t)

    def _capitula(self):
        """[(extentum, gradus, titulus)] - titulus sine marcis (ATX: '#'
        ducentes et clausura; setext: subductio ablata)"""
        exitus = []
        for x in self.selecta('capitulum'):
            crudum = self.octeti[x.initium:x.finis]
            lineae = crudum.split(b'\n')
            prima = lineae[0].lstrip(b' ')
            if prima.startswith(b'#'):
                gradus = len(prima) - len(prima.lstrip(b'#'))
                t = prima[gradus:].strip()
                t = re.sub(rb'(^|\s)#+\s*$', b'', t).rstrip()
            else:
                plenae = [l for l in lineae if l.strip()]
                gradus = 1 if plenae[-1].strip().startswith(b'=') else 2
                t = b' '.join(l.strip() for l in plenae[:-1])
            exitus.append((x, gradus, t.decode('utf-8', errors='replace')))
        return exitus

    def _capitulum_index(self, titulus, gradus, incipit, continet):
        modi = [(k, v) for k, v in (('titulus', titulus), ('incipit', incipit),
                                    ('continet', continet)) if v is not None]
        if len(modi) != 1:
            raise SilvaError('capitulum: unum ex titulus / incipit / continet'
                             ' da (%d data)' % len(modi))
        modus, clavis = modi[0]
        congruit = {'titulus': lambda t: t == clavis,
                    'incipit': lambda t: t.startswith(clavis),
                    'continet': lambda t: clavis in t}[modus]
        c = self._capitula()
        hits = [i for i, (x, g, t) in enumerate(c)
                if congruit(t) and (gradus is None or g == gradus)]
        self.ancorae.append(('capitulum', clavis))
        if len(hits) != 1:
            if hits:
                praesentia = ', '.join('%r (h%d, linea %d)' % (c[i][2], c[i][1],
                                                              c[i][0].linea)
                                       for i in hits[:20])
            else:
                praesentia = ', '.join('%r (h%d, linea %d)' % (t, g, x.linea)
                                       for x, g, t in c[:40]) or '(nulla)'
            raise SilvaError('capitulum %s=%r %d vicibus inventum (exspectatum'
                             ' semel); %s: %s'
                             % (modus, clavis, len(hits),
                                'congruentia' if hits else 'praesentia',
                                praesentia))
        return hits[0], c

    def capitulum(self, titulus=None, gradus=None, incipit=None, continet=None):
        """extentum LINEAE capituli: titulus (textus sine marcis ==) aut
        incipit (praefixum) aut continet (pars); gradus filtrat (1..6);
        absens/ambiguum refutatur, capitula praesentia aut congruentia
        nominata"""
        i, c = self._capitulum_index(titulus, gradus, incipit, continet)
        return c[i][0]

    def sectio(self, titulus=None, gradus=None, incipit=None, continet=None):
        """capitulum CUM corpore: usque ad capitulum proximum gradus <=
        suo (ultimum: usque ad finem); lineae vacuae caudales exclusae;
        caput_finis = post lineam capituli (setext: post subductionem)"""
        i, c = self._capitulum_index(titulus, gradus, incipit, continet)
        x, g, _ = c[i]
        finis = len(self.octeti)
        for xj, gj, _ in c[i + 1:]:
            if gj <= g:
                finis = xj.initium
                break
        corpus = self.octeti[x.initium:finis]
        nudum = corpus.rstrip(b' \t\n')
        finis = x.initium + len(nudum) + (1 if corpus[len(nudum):]
                                          .startswith(b'\n') else 0)
        linea_finis = x.linea + self.octeti[x.initium:finis].count(b'\n') \
            - (1 if self.octeti[finis - 1:finis] == b'\n' else 0)
        return ProsaExtentum('sectio', x.initium, finis, x.linea, x.columna,
                             linea_finis, self.versio, x.finis)

    def paragraphum_addere(self, x, novus, ubi='finis'):
        """paragraphum sectioni (aut extento) addere cum separatione recta:
        ubi='finis' = post lineam contenti ultimam (linea vacua una inter,
        separatio ad capitulum proximum manet); ubi='initium' = post
        lineam capituli (setext: post subductionem), linea vacua ante et,
        si corpus statim sequitur, post"""
        self._recens(x)
        n = self._octeti_novi(novus)
        if not n.endswith(b'\n'):
            n += b'\n'
        if ubi == 'finis':
            sedes = x.finis
            n = b'\n' + n
        elif ubi == 'initium':
            sedes = x.caput_finis if x.caput_finis > x.initium \
                else self.octeti.find(b'\n', x.initium) + 1
            proxima = self.octeti[sedes:sedes + 1]
            n = b'\n' + n + (b'\n' if proxima not in (b'\n', b'') else b'')
        else:
            raise SilvaError("paragraphum_addere: ubi = 'finis' | 'initium'")
        self.octeti = self.octeti[:sedes] + n + self.octeti[sedes:]
        self.versio += 1
        self.acta.append('paragraphum_addere %s@%d %s' % (x.tag, x.linea, ubi))
        return self

    def _intra(self, xs, intra):
        if intra is None:
            return xs
        self._recens(intra)
        return [x for x in xs
                if x.initium >= intra.initium and x.finis <= intra.finis]

    def _n(self, quid, xs, n):
        if n < 0 or n >= len(xs):
            raise SilvaError('%s: %d praesentia, n=%d petitum'
                             % (quid, len(xs), n))
        return xs[n]

    def elementum(self, n=0, intra=None):
        """elementum listae n-tum (ordine documenti, nidificata inclusa);
        intra = extentum (sectio ...) quod ea continet"""
        self.ancorae.append(('elementum', n))
        return self._n('elementum', self._intra(self.selecta('elementum'),
                                                intra), n)

    def _lingua(self, x):
        prima = self.octeti[x.initium:x.finis].split(b'\n', 1)[0]
        info = prima.strip().lstrip(b'`~').strip()
        return info.split()[0].decode('utf-8', errors='replace') \
            if info else ''

    def saeptum(self, lingua=None, n=0, intra=None):
        """saeptum codicis n-tum (lingua = verbum primum info)"""
        self.ancorae.append(('saeptum', lingua))
        xs = self._intra(self.selecta('saeptum'), intra)
        if lingua is not None:
            xs = [x for x in xs if self._lingua(x) == lingua]
        return self._n('saeptum %r' % lingua, xs, n)

    def _sententiae(self, intra=None):
        """[ProsaExtentum 'sententia'] paragraphorum md intra extentum (aut
        omnium): paragraphi Orationi ut textus unus traditi (lineis vacuis
        separati), extenta in octetos plagulae remissa"""
        paragraphi = self._intra(self.selecta('paragraphus'), intra)
        partes, sedes, cursor = [], [], 0
        for x in paragraphi:
            corpus = self.octeti[x.initium:x.finis]
            if not corpus.endswith(b'\n'):
                corpus += b'\n'
            partes.append(corpus + b'\n')
            sedes.append((cursor, cursor + len(corpus), x))
            cursor += len(corpus) + 1
        xs = []
        if partes:
            for s in Oratio(b''.join(partes)).sententiae():
                for a, b, x in sedes:
                    if a <= s.initium and s.finis <= b:
                        initium = x.initium + (s.initium - a)
                        finis = x.initium + (s.finis - a)
                        linea = x.linea + self.octeti.count(b'\n', x.initium,
                                                            initium)
                        xs.append(ProsaExtentum(
                            'sententia', initium, finis, linea,
                            initium - self.octeti.rfind(b'\n', 0, initium),
                            linea + self.octeti.count(b'\n', initium, finis),
                            self.versio))
                        break
        return xs

    def sententia(self, n=0, intra=None):
        """sententia n-ta (ordine documenti) paragraphorum markdown intra
        extentum (sectio ...) aut totius plagulae - delegatio Orationi
        (T14): capitula, saepta, html numquam; elementum listae
        paragraphus est (nota '- ' intra sententiam primam); lineae novae
        intra sententiam manent; caudae exclusae - ancora pro
        substituere / inserere_post"""
        self.ancorae.append(('sententia', n))
        return self._n('sententia', self._sententiae(intra), n)

    # -- editiones --
    def _recens(self, x):
        if x.versio != self.versio:
            raise SilvaError('extentum rancidum (selectum in versione %d,'
                             ' praesens %d) - reselige post editionem'
                             % (x.versio, self.versio))

    def _octeti_novi(self, novus):
        return novus if isinstance(novus, bytes) else novus.encode('utf-8')

    def substituere(self, x, novus):
        """extentum substituere (octeti [initium, finis) -> novus)"""
        self._recens(x)
        self.octeti = self.octeti[:x.initium] + self._octeti_novi(novus) \
            + self.octeti[x.finis:]
        self.versio += 1
        self.acta.append('substituere %s@%d' % (x.tag, x.linea))
        return self

    def inserere_post(self, x, novus):
        self._recens(x)
        self.octeti = self.octeti[:x.finis] + self._octeti_novi(novus) \
            + self.octeti[x.finis:]
        self.versio += 1
        self.acta.append('inserere_post %s@%d' % (x.tag, x.linea))
        return self

    def inserere_ante(self, x, novus):
        self._recens(x)
        self.octeti = self.octeti[:x.initium] + self._octeti_novi(novus) \
            + self.octeti[x.initium:]
        self.versio += 1
        self.acta.append('inserere_ante %s@%d' % (x.tag, x.linea))
        return self

    def replace(self, vetus, novus, numerus=1):
        """ancora textualis EXACTA (ut Textus), numero asserto"""
        v = self._octeti_novi(vetus)
        sedes = []
        i = self.octeti.find(v)
        while i >= 0:
            sedes.append((i, i + len(v)))
            i = self.octeti.find(v, i + 1)
        if len(sedes) != numerus:
            raise SilvaError("ancora %d vicibus inventa (exspectatae %d)%s:"
                             " %r" % (len(sedes), numerus,
                                      _lineae_sedium(self.textus, [
                                          (len(self.octeti[:a].decode(
                                              'utf-8', errors='replace')), 0)
                                          for a, _ in sedes]),
                                      vetus[:60]))
        n = self._octeti_novi(novus)
        for a, b in reversed(sedes):
            self.octeti = self.octeti[:a] + n + self.octeti[b:]
        self.versio += 1
        self.acta.append('replace %r' % vetus[:40])
        return self

    def appendere(self, novus):
        self.octeti += self._octeti_novi(novus)
        self.versio += 1
        self.acta.append('appendere')
        return self

    # -- exitus --
    def diff(self):
        a = self.originalis.decode('utf-8', errors='replace')
        b = self.textus
        return ''.join(difflib.unified_diff(
            a.splitlines(True), b.splitlines(True),
            'a/' + self.via, 'b/' + self.via))

    def mutata(self):
        return self.octeti != self.originalis

    def _ancorae_numerare(self):
        numeri = {}
        capitula = None
        for genus, clavis in self.ancorae:
            if genus == 'capitulum':
                if capitula is None:
                    capitula = self._capitula()
                numeri['capitulum %r' % clavis] = sum(
                    1 for _, _, t in capitula if t == clavis)
            elif genus == 'sententia':
                numeri[genus] = len(self._sententiae())
            else:
                numeri[genus] = len(self.selecta(genus))
        return numeri

    def applicare(self):
        """custos lectionis rancidae, scriptura semel, iudex: parsura +
        extentum documenti == plagula tota; ancorae relatae"""
        if open(_absoluta(self.via), 'rb').read() != self.originalis:
            raise SilvaError('plagula in disco mutata post lectionem'
                             ' (%s) - relege ante editionem' % self.via)
        if not self.mutata():
            return ProsaFructus(self.via, '', True, {})
        d = self.diff()
        with open(_absoluta(self.via), 'wb') as f:
            f.write(self.octeti)
        self.originalis = self.octeti
        sana, causa = True, ''
        if self.octeti:
            try:
                doc = prosa_extenta(self.via, 'documentum')
                if len(doc) != 1 or doc[0].initium != 0 \
                        or doc[0].finis != len(self.octeti):
                    sana, causa = False, ('extentum documenti != plagula:'
                                          ' %r pro %d octetis'
                                          % (doc, len(self.octeti)))
            except SilvaError as ex:
                sana, causa = False, str(ex)
        return ProsaFructus(self.via, d, sana, self._ancorae_numerare(),
                            causa)


# ---------------------------------------------------------------- citata (md)

Citatum = namedtuple('Citatum', 'via linea textus genus verdictum sedes')
Citata = namedtuple('Citata', 'numeri absentia mota nuda')
_VIA_CITATA = re.compile(
    r'^(?:\./)?((?:\.\./)*[A-Za-z0-9_][A-Za-z0-9_./-]*\.(?:c|h|sh|md|py|stml|canon|tsv'
    r'|txt|json|toml|html|css|js))$')
_SYMBOLUM_CITATUM = re.compile(r'^([a-z_][a-z0-9_]*)\(\)?$')


def _nexus_definitiones():
    """symbola cum 'sedes' in build/nexus.tsv (tabula disponibilis nexus)"""
    via = os.path.join(RADIX, 'build', 'nexus.tsv')
    if not os.path.exists(via):
        raise SilvaError('build/nexus.tsv absens - ./silva/nexus.sh -renovare')
    sedes = set()
    with open(via, errors='replace') as f:
        for l in f:
            if l.startswith('#'):
                continue
            p = l.split('\t')
            if len(p) > 1 and p[1] == 'sedes':
                sedes.add(p[0])
    return sedes


def citata(via=None, praefixa=None):
    """CITATIONES in verbatim (code spans) corporis markdown contra arborem
    et tabulam symbolorum (md/census.sh -citata; putredo documentorum):
    VIAE (textus suffixo plagulae; relativae ad directorium plagulae md
    quoque) - adest | nudum (nomen sine directorio: plagulae eodem nomine
    in sedes nominatae) | motum (via cum directorio absens, plagulae eodem
    nomine alibi) | absens (nulla plagula eo nomine); SYMBOLA (nomen minusculum cum '('
    scriptum) - adest (sedes in nexus.tsv) | absens. via = plagula md una
    (etiam extra git); praefixa = filtrum viarum md corporis. Reddit
    Citata(numeri, absentia [Citatum], mota, nuda)."""
    args = ['./md/census.sh', '-citata'] + ([_absoluta(via)] if via else [])
    r = _curre(args)
    if r.returncode != 0:
        raise SilvaError('census -citata fractus: %s' % r.stderr.strip()[-200:])
    tractae = _curre(['git', 'ls-files']).stdout.splitlines()
    tractae_set = set(tractae)
    per_nomen = {}
    for t in tractae:
        per_nomen.setdefault(os.path.basename(t), []).append(t)
    definitiones = None
    absentia, mota, nuda = [], [], []
    numeri = dict((k, 0) for k in (
        'citata viae viae_adsunt viae_nudae viae_motae viae_absunt '
        'symbola symbola_adsunt symbola_absunt').split())
    for linea in r.stdout.splitlines():
        p = linea.split('\t', 2)
        if len(p) < 3:
            continue
        via_md, num, textus = p[0], int(p[1]), p[2].strip()
        if praefixa and not any(via_md.startswith(x) for x in praefixa):
            continue
        numeri['citata'] += 1
        m = _VIA_CITATA.match(textus)
        if m:
            numeri['viae'] += 1
            cand = m.group(1)
            relativa = os.path.normpath(os.path.join(os.path.dirname(via_md),
                                                     cand))
            if cand in tractae_set or relativa in tractae_set \
                    or os.path.exists(os.path.join(RADIX, cand)) \
                    or os.path.exists(os.path.join(RADIX, relativa)):
                numeri['viae_adsunt'] += 1
                continue
            alt = per_nomen.get(os.path.basename(cand), [])
            if not alt:
                numeri['viae_absunt'] += 1
                absentia.append(Citatum(via_md, num, textus, 'via', 'absens', ''))
            elif '/' not in cand:
                numeri['viae_nudae'] += 1
                nuda.append(Citatum(via_md, num, textus, 'via', 'nudum',
                                    ' '.join(alt[:3])))
            else:
                numeri['viae_motae'] += 1
                mota.append(Citatum(via_md, num, textus, 'via', 'motum',
                                    ' '.join(alt[:3])))
            continue
        m = _SYMBOLUM_CITATUM.match(textus)
        if m:
            if definitiones is None:
                definitiones = _nexus_definitiones()
            numeri['symbola'] += 1
            if m.group(1) in definitiones:
                numeri['symbola_adsunt'] += 1
            else:
                numeri['symbola_absunt'] += 1
                absentia.append(Citatum(via_md, num, textus, 'symbolum',
                                        'absens', ''))
    return Citata(numeri, absentia, mota, nuda)


def citata_textus(c, tectum=40):
    """compendium + absentia prima (via:linea textus)"""
    n = c.numeri
    lineae = ['citata %d: viae %d (adsunt %d, nudae %d, motae %d, ABSUNT %d);'
              ' symbola %d (adsunt %d, ABSUNT %d)'
              % (n['citata'], n['viae'], n['viae_adsunt'], n['viae_nudae'],
                 n['viae_motae'], n['viae_absunt'], n['symbola'],
                 n['symbola_adsunt'], n['symbola_absunt'])]
    per_dir = {}
    for x in c.absentia:
        d = x.via.split('/')[0] if '/' in x.via else '.'
        per_dir[d] = per_dir.get(d, 0) + 1
    if per_dir:
        lineae.append('absentia per directorium: ' + ', '.join(
            '%s %d' % kv for kv in sorted(per_dir.items(),
                                          key=lambda kv: -kv[1])[:8]))
    for x in c.absentia[:tectum]:
        lineae.append('  %s:%d  %s  (%s absens)' % (x.via, x.linea, x.textus,
                                                     x.genus))
    if len(c.absentia) > tectum:
        lineae.append('  ... %d cetera' % (len(c.absentia) - tectum))
    return '\n'.join(lineae)


# ---------------------------------------------------------------- portae

# rancida: arbor mutata DUM porta viva currebat (sigillum ante != post);
# receptum: via recepti (vivi aut umbrae) quo porta legitur, None si nullum
Porta = namedtuple('Porta', 'nomen cucurrit sana compendium rc acta fracturae'
                   ' rancida receptum', defaults=(None, False, None))
# fractura = probatio una fracta intra portam: nomen + lineae diagnosticae
# effusus SUI (FRACTA/Speratus/Receptus/compendium/error), non cauda actorum
Fractura = namedtuple('Fractura', 'nomen relatio')

# porta: (imperium, signum 'cucurrit' (regex)). 'cucurrit' = porta
# suam mensuram edidit - rc 0 sine signo = nihil cucurrit (exitus 2
# in cursoribus domus, sed signum id probat, non rc).
PORTAE = {
    'radix': (['./compile_tests.sh'],
              r'Tests Passed:|PROBATIONES: \d+/\d+'),
    'silva': (['./silva/compile_probationes.sh'],
              r'probationes_silva: \d+/\d+ praeteritae'),
    'css': (['./css/compile_probationes.sh'],
            r'probationes_css: \d+/\d+ praeteritae'),
    'materia': (['./materia/compile_probationes.sh'],
                r'probationes_materia: \d+/\d+ praeteritae'),
    'md': (['./md/compile_probationes.sh'],
           r'probationes_md: \d+/\d+ praeteritae'),
    'html': (['./html/compile_probationes.sh'],
             r'probationes_html: \d+/\d+ praeteritae'),
    'crusta': (['./crusta/compile_probationes.sh'],
               r'CRUSTA PROBATIONES: \d+/\d+'),
    'toml': (['./toml/compile_probationes.sh'],
             r'probationes_toml: \d+/\d+ praeteritae'),
    'xml': (['./xml/compile_probationes.sh'],
            r'probationes_xml: \d+/\d+ praeteritae'),
    'umbrator': (['./umbrator/compile_probationes.sh'],
                 r'probationes_umbrator: \d+/\d+ praeteritae'),
    'briar': (['./briar/compile_probationes.sh'],
              r'BRIAR PROBATIONES: \d+/\d+'),
    'oratio': (['./oratio/compile_probationes.sh'],
               r'ORATIO PROBATIONES: \d+/\d+'),
    'officina': (['./officina/compile_probationes.sh'],
                 r'OFFICINA PROBATIONES: \d+/\d+'),
    'gesta': (['./gesta/compile_probationes.sh'],
              r'GESTA PROBATIONES: \d+/\d+'),
    'tessera': (['./tessera/compile_probationes.sh'],
                r'TESSERA PROBATIONES: \d+/\d+'),
    'saltuarius': (['./saltuarius/compile_probationes.sh'],
                   r'probationes_saltuarius: \d+/\d+ praeteritae'),
    # modulus 013 (project-specs/ludus-tessera-plan.md A0): glutinum
    # ludus -> tessera
    'ludus_tessera': (['./ludus_tessera/compile_probationes.sh'],
                      r'LUDUS_TESSERA PROBATIONES: \d+/\d+'),
    'pythonica': (['./pythonica/probare.sh'], r'PYTHONICA: (sana|FRACTA)'),
    'pythonica-arboris': (['./pythonica/probare.sh', '-arboris'],
                          r'PYTHONICA ARBORIS: (sana|FRACTA)'),
    # tls-bearssl-plan T1: integritas vendor/bearssl + KAT upstream
    'bearssl': (['./tools/bearssl_probare.sh'], r'BEARSSL: (sana|FRACTA)'),
    'formator-intra': (['./silva/formator_intra_fumus.sh'],
                       r'fumus intra: (sanum|FRACTUM)'),
    'formator-delta': (['./silva/formator_delta_fumus.sh'],
                       r'fumus delta: (sanum|FRACTUM)'),
    'differre': (['./silva/differre_fumus.sh'],
                 r'fumus differre: (sanum|FRACTUM)'),
    'unci': (['./tools/unci-git/fumus.sh'], r'fumus unci: (sanum|FRACTUM)'),
    # vectis differentialis examinis (M4a) + loca syntaxis et excerpta
    # (silva-migratio T15b): ante 2026-09-25 in PORTAE ABERAT - manu
    # solum currebat, ergo nulla commissio eam debebat
    'examen-vectis': (['./silva/examen_vectis.sh'],
                      r'VECTIS (TENET|FRACTUS)'),
    # budget X (2026-11-07): percursus ex plagula una contra obiecta
    # singula - relatio eadem (mores indefiniti modos dividerent)
    'unitas-percursus': (['./silva/unitas_probare.sh'],
                         r'UNITAS PERCURSUS: (sana|FRACTA)'),
    # latus examinis super CORPUS verum (percursus REICE contra
    # exclusiones pinnatas, ~CLX s): ante 2026-09-25 manu solum -
    # exclusiones a ~09-14 staluerant (codex 90 novus plagulas domus
    # REICE fecit, #line ignota plagulas a briar genitas). Debita cum
    # IUDEX mutatur (annotatio <porta> tegit), non per editionem
    # quamque - examen plagulas mutatas ad commissionem iam iudicat
    # (silva-migratio T19a)
    'examen-corpus': (['./silva/examen_vectis.sh', '-corpus'],
                      r'VECTIS (TENET|FRACTUS)'),
    # artificia derivata commissa == regeneratio hodierna: amalgamata
    # (caput vivum == caput intra .c), lexicon C89, snippets aedilis,
    # manifesta amalgamatoris (porta_vetustatis, olim intra
    # amalgamare.sh solum) - aedilis.stml sic primum tegitur
    # (silva-migratio T19a)
    # fabrica plan 5 T7a: iudex = bin/fabrica (iudicare -plenus -omnia,
    # artificia COMMISSA): succedit generata_probare.sh (stadia I-VIII,
    # XXXIV consensus oraculi; deleta T7c) - CXXXV artificia, ~XX s; et omnis
    # plagula GENERATUM commissa iudicata esse debet (T7b)
    'generata': (['./tools/generata_iudicare.sh'],
                 r'generata: (sana|FRACTA)'),
    # 'fabrica' (oraculum, plan 1a T8) RECESSIT (plan 5 T7b, 2026-10-07):
    # generata ipsa per fabricam iudicat - iudex alter nullus restat.
    # Tegmen eius ('declaratio omissa') nunc in generata_iudicare.sh
    # (GENERATUM sine iudicio). fumus = porta natalis bin/fabrica
    'fabrica-fumus': (['./tools/fabrica_fumus.sh'],
                      r'fumus fabricae: (sanum|FRACTUM)'),
    # pars ARBORIS VIVAE fumi fabricae (casus VI VII VIII XI XXXIII XLI,
    # XLVII memoriae vivae; desideratum …VXWK8)
    'fabrica-fumus-vivus': (['./tools/fabrica_fumus_vivus.sh'],
                            r'fumus fabricae vivus: (sanum|FRACTUM)'),
    # iudicium (fabrica spec 3 T7): porta ut actio - plantae P1-P8 et
    # auditus in radice temporaria (bin/fabrica, bin/compilator,
    # crusta/effectus.sh veri); ~XXV s
    'iudicium-fumus': (['./tools/iudicium_fumus.sh'],
                       r'fumus iudicii: (sanum|FRACTUM)'),
    # compilator (fabrica plan 2 T4): 'clang -c' per thesaurum - octeti
    # idem ac clang, hit sine clang, obumbratio, compilator alius
    'compilator': (['./tools/compilator_fumus.sh'],
                   r'fumus compilatoris: (sanum|FRACTUM)'),
    'diagnostica': (['./tools/diagnostica_fumus.sh'],
                    r'fumus diagnostica: (sanum|FRACTUM)'),
    'mensor-suitae': (['./tools/mensor_suitae_fumus.sh'],
                      r'fumus mensor_suitae: (sanum|FRACTUM)'),
    'mensor-cursus': (['./tools/mensor_cursus_fumus.sh'],
                      r'fumus mensor_cursus: (sanum|FRACTUM)'),
    'sonda': (['./tools/sonda_fumus.sh'], r'fumus sonda: (sanum|FRACTUM)'),
    'vexilla': (['./tools/vexilla_fumus.sh'], r'fumus vexilla: (sanum|FRACTUM)'),
    # oraculum gyri QR (CoreImage) - olim in residuis radicis, nunc
    # porta sua ex clausura qr (2026-10-23)
    'qr-gyrus': (['./probationes/probatio_qr_gyrus.sh'],
                 r'QR GYRUS: (\d+/\d+ legibiles|\d+ ex \d+ FRACTAE)'),
    # corpus silvestre musicxml (plan musicxml P8): OpenScore CC0 contra
    # aurum commissum, sub custode X GB; corpus absens = OMISSA nominata
    'musicxml-oraculum': (['./tools/musicxml_silvestria.sh'],
                          r'MUSICXML SILVESTRIA: (sana|FRACTA|OMISSA)'),
    # corpus GregoBase psalmodiae (psalmodia plan-2 T8): syllabae, EUOUAE,
    # psalmi scripti contra manifestum discordiarum; corpus absens = OMISSA
    'psalmodia-oraculum': (['./tools/psalmodia_oraculum.sh'],
                           r'PSALMODIA ORACULUM: (sana|FRACTA|OMISSA)'),
    # fontes conversi auditionis (-gabc, -musicxml; plan gabc T8):
    # instrumentum bin/auditio, sonus non probatur
    'auditio-fumus': (['./tools/auditio_fumus.sh'],
                      r'fumus auditio: (omnia sana|\d+ FRACTA)'),
    # instrumentum neumae (plan gabc-2 P4): cantus gabc in PNG sine
    # fenestra - exitus, latitudo, scala, vitium, corpus
    'neumae-fumus': (['./tools/neumae_fumus.sh'],
                     r'fumus neumae: (omnia sana|\d+ FRACTA)'),
    'scribe': (['./silva/scribe_fumus.sh'], r'fumus scribe: (sanum|FRACTUM)'),
    'aequivalentia': (['./silva/aequivalentia.sh', '-conferre'],
                      r'aequivalentia: (sana|FRACTA)'),
    'amalgamata': (['./tools/amalgamata_probare.sh'],
                   r'amalgamata: \d+ compilata, \d+ fracta'),
    'aedilis': (['./tools/aedilis_porta.sh'],
                r'PORTA AEDILIS: \d+'),
    'android-struere': (['./tools/android_struere_porta.sh'],
                        r'PORTA ANDROID-STRUERE: (viridis|FRACTA)'),
    'ios-struere': (['./tools/ios_struere_porta.sh'],
                    r'PORTA IOS-STRUERE: (viridis|FRACTA)'),
    'briar-fumus': (['./tools/briar_fumus.sh'],
                    r'fumus briar: (sanum|FRACTUM)'),
    # 'materia-shim' RECESSIT (silva-migratio T10c, 2026-09-25): silva
    # ipsa super materiam scribit et legit, ergo shim silvam contra se
    # ipsam conferret. Munus eius oraculum-silvae capit (silva viva
    # contra silvam ad pignus, octeti + STML + lectio + comparator).
    # silva viva contra silvam ad pignus (silva-migratio T3); dispares
    # nominati in materia/oraculum_silvae.dispares, stali rubent
    'oraculum-silvae': (['./materia/oraculum_probare.sh'],
                        r'VERDICTUM: ORACULUM SILVAE (sanum|FRACTUM|NIHIL CURSUM)'),
    # crepido cursoris officinae (M5b I.8): suitae indicis
    # fixa/cursor_transitus.txt in machinula, effusio = nativa
    'cursor': (['./officina/cursor_porta.sh'],
               r'PORTA CURSORIS: \d+ sanae \| \d+ regressae / \d+'),
    # crepido census nativi (M5b II.10): pars functionum domus
    # nativarum infra fixa/census_minimum.txt cadere non potest
    'census-nativus': (['./officina/census_porta.sh'],
                       r'PORTA CENSUS: [\d.]+% nativae, minimum \d+% - '
                       r'(sana|INFRA)'),
    # portae M3 (acceptio phasis V, silva-migratio-plan T1): sex
    # portae silvae contra pignora; 'NIHIL CURSUM' quoque verdictum est
    'silva-m3': (['./silva/m3_probare.sh'],
                 r'VERDICTUM: M3 (\d/6|NIHIL CURSUM)'),
    'sera': (['./tools/sera_fumus.sh'], r'fumus sera: (sanum|FRACTUM)'),
    # sera una per machinam (cursus pleni ex arboribus pluribus)
    'sera-machinae': (['./tools/sera_machinae_fumus.sh'],
                      r'fumus sera-machinae: (sanum|FRACTUM)'),
    # ordo cursuum per machinam (tesserae; Windows et mini)
    'ordo': (['./tools/ordo_fumus.sh'], r'fumus ordo: (sanum|FRACTUM)'),
    # custos staleness (budget B2 H2: via angusta filtri; olim nulla
    # porta verdicta eius asserebat)
    'excubitor': (['./tools/excubitor_fumus.sh'],
                  r'fumus excubitoris: (sanum|FRACTUM)'),
    'frigida': (['./gesta/frigida_fumus.sh'],
                r'fumus frigida: (sanum|FRACTUM)'),
    # percursus incrementalis nexus (budget B2 N1: caput tactum sine
    # mutatione non re-iudicat; paritas contra plenum)
    'nexus': (['./tools/nexus_fumus.sh'],
              r'fumus nexus: (sanum|FRACTUM)'),
    # sedes annalium (domus tota, non arbor): custos, genesis expressa,
    # scriptores simul, restitutio - in sedibus temporariis solum
    'annales': (['./gesta/annales_fumus.sh'],
                r'fumus annalium: (sanum|FRACTUM)'),
    # credo v2 (sectiones, plagula verdictorum, NECESSE): suitae fictae
    'credo': (['./tools/credo_fumus.sh'], r'fumus credo: (sanum|FRACTUM)'),
    # agmen (SIMD per compilatorem): ansae nuclei notatae vectorizatae,
    # via relata scalaris - celeritas invisibilis aliter tacite periret
    'agmen-vectorizatio': (['./tools/agmen_vectorizatio.sh'],
                           r'vectorizatio agminis: (sana|FRACTA|nihil actum)'),
    # fumi sine oculis (2026-09-24, ex inventario 'suitae
    # probationum'): villa crure faciei omisso, silex sine -agere
    'villa': (['./apps/villa/fumus.sh', '-sine-facie'],
              r'FUMUS (PLENUS|FRACTUS)|FRACTUM:'),
    'silex-semen': (['./tools/silex_semen_fumus.sh'],
                    r'FUMUS: FACTUM|FUMUS DEFECIT'),
    # piscina venenata (-DPISCINA_VENENUM=1) + ASan/UBSan super suitas
    # quae notant et reficiunt (piscina, magnus, fractio, situs,
    # polynomium): vitia vitae quae suita ordinaria non videt, quia
    # reficere memoriam non delet (recensio polynomium-II, 2026-10-06)
    'venenum': (['./tools/venenum_probare.sh'],
                r'venenum: (sana|FRACTA)'),
    # nexus instrumentorum solum si stalum, atomice (tools/
    # instrumentum_nectere.sh; …WB6Q3H - selecta.sh in OMNI vocatione
    # nectebat, vocationes concurrentes inter se frangebant)
    'nexus-instrumentorum': (['./tools/instrumenta_nexus_fumus.sh'],
                             r'fumus nexus: (sanum|FRACTUM)'),
    # portae declaratae (T5): omnis clavis PORTAE cursorem annotatum
    # unum habet; debita sine annalibus computantur (clone frigidus)
    'portae-declaratae': (['./tools/portae_declaratae_fumus.sh'],
                          r'fumus portae declaratae: (sanum|FRACTUM)'),
    # unitates codicis (U3): politica + declarationes super arborem
    # veram - canon, lectio sine recusatione, responsa nota, iudex
    'unitates': (['./tools/unitates_fumus.sh'],
                 r'fumus unitatum: (sanum|FRACTUM)'),
    # strata machinae ludorum (strata.stml): nullus modulus stratum
    # superius includit; exceptiones solum minuuntur
    'strata': (['./tools/strata.sh'], r'strata: \d+ moduli'),
    # interrogationes (U5b gradus 3): responsum mortuum - omnis ancora
    # (symbolum in fonte manu scripto, via, imperium) rem veram nominat
    'interrogationes': (['./tools/interrogationes_fumus.sh'],
                        r'fumus interrogationum: (sanum|FRACTUM)'),
    # instrumenta (U5 b): omnis programma domesticus (C per aedilis,
    # thistle per briar -struere/-probatio) aedificatur - gradus fusio
    'instrumenta': (['./tools/instrumenta_fumus.sh'],
                    r'fumus instrumentorum: (sanum|FRACTUM)'),
}
_ANSI = re.compile(r'\x1b\[[0-9;]*m')

# forma effusus portae: 'radix' (Testing: X ... ✗ TEST FAILED: X (t)),
# 'suita' (=== X === ... FRACTAE: X Y - silva et sub-suitae omnes),
# aliter 'generica' (porta tota = fractura una)
FORMAE = {'radix': 'radix', 'silva': 'suita', 'css': 'suita',
          'materia': 'suita', 'md': 'suita', 'oratio': 'suita',
          'html': 'suita', 'crusta': 'suita', 'toml': 'suita',
          'xml': 'suita', 'umbrator': 'suita',
          'briar': 'suita',
          'officina': 'suita', 'gesta': 'suita',
          'tessera': 'suita', 'saltuarius': 'suita',
          'ludus_tessera': 'suita', 'aedilis': 'suita'}
_RELATIO_RE = re.compile(r'FRACTA|FRACTUM|FATALE|Speratus|Receptus|Totalis|'
                         r'Praeteriti|Fracti|Conditio|error:|Segmentation|'
                         r'Abort|exitus|FAILED|SINE VERDICTO')


def _relatio(lineae, tectum=14):
    """lineae diagnosticae ex effusu probationis unius; si nullae, cauda"""
    d = [l.rstrip() for l in lineae if _RELATIO_RE.search(l)]
    if not d:
        d = [l.rstrip() for l in lineae if l.strip()][-5:]
    if len(d) > tectum:
        d = d[:tectum - 1] + ['... (%d lineae plures)' % (len(d) - tectum + 1)]
    return '\n'.join(d)


def fracturae(acta, nomen='', forma=None):
    """probationes fractae ex actis portae: [Fractura(nomen, relatio)] -
    lectio actorum, non cursus. relatio = lineae diagnosticae effusus
    probationis IPSIUS (inter vexillum eius et verdictum), ut 'CXXIV
    assertiones, 0 fractae, exitus I' uno aspectu legatur."""
    forma = forma or FORMAE.get(nomen, 'generica')
    lineae = _ANSI.sub('', acta).splitlines()
    exitus = []
    if forma == 'radix':
        nomina = []
        for l in lineae:
            m = re.search(r'✗ (?:(?:TEST |COMPILATION |BUILD )?FAILED|'
                          r'SINE VERDICTO): (\S+)', l)
            if m and m.group(1) not in nomina:
                nomina.append(m.group(1))
        for n in nomina:
            a = b = None
            for i, l in enumerate(lineae):
                if a is None and l.strip() == 'Testing: ' + n:
                    a = i
                if re.search(r'FAILED: ' + re.escape(n) + r'\b', l):
                    b = i
                    break
            if a is None:
                a = max(-1, (b or 0) - 20)
            fin = len(lineae) if b is None else b + 1
            exitus.append(Fractura(n, _relatio(lineae[a + 1:fin])))
    elif forma == 'suita':
        m = re.search(r'^FRACTAE:(.*)$', '\n'.join(lineae), re.M)
        for n in (m.group(1).split() if m else []):
            a = None
            b = len(lineae)
            for i, l in enumerate(lineae):
                if a is None:
                    if l.strip() == '=== %s ===' % n:
                        a = i
                elif l.startswith('=== ') or l.startswith('====='):
                    b = i
                    break
            exitus.append(Fractura(n, _relatio(lineae[a + 1:b])
                                   if a is not None else '(effusus absens)'))
    else:
        if any(_RELATIO_RE.search(l) for l in lineae):
            exitus.append(Fractura(nomen or '?', _relatio(lineae)))
    return exitus


def relatio_fracturarum(fr, tectum=10):
    """textus relationis: nomina, deinde lineae diagnosticae per fracturam;
    '' si nullae. Hoc in errore commissionis et in recepto legitur."""
    if not fr:
        return ''
    partes = ['\nfractae (%d): %s' % (len(fr), ', '.join(f.nomen for f in fr))]
    for f in fr:
        ls = f.relatio.splitlines()
        partes.append('  --- ' + f.nomen)
        partes.extend('      ' + l for l in ls[:tectum])
        if len(ls) > tectum:
            partes.append('      ... (%d lineae plures)' % (len(ls) - tectum))
    return '\n'.join(partes)


def _summa_fracturae(f):
    """linea una quae fracturam nominat (FRACTA (...) / Conditio / error)"""
    for l in f.relatio.splitlines():
        if re.search(r'FRACTA \(|Conditio:|FATALE|error:|Segmentation', l):
            return l.strip()
    # fumi (forma generica): gradus 'XL FRACTUM (...)' - non linea prima
    # relationis ('XVII ... -> FRACT. OK' per 'exitus' capta, 2026-10-09)
    for l in f.relatio.splitlines():
        if re.search(r'\bFRACTUM\b', l):
            return l.strip()
    ls = f.relatio.splitlines()
    return ls[0].strip() if ls else '?'


def _portae_fictae():
    # portae fictae probationum: JSON {nomen: [imperium, signum, forma?]}
    # in ambitu - operarius umbrae (processus separatus, PORTAE suae)
    # easdem videt, aliter porta ficta ibi ignota est
    import json as _json
    try:
        d = _json.loads(os.environ.get('PYTHONICA_PORTAE_FICTAE', '{}'))
    except ValueError:
        return
    for k, v in d.items():
        PORTAE[k] = (list(v[0]), v[1])
        if len(v) > 2:
            FORMAE[k] = v[2]


_portae_fictae()


def porta_viae(via):
    """porta directorii plagulae: radix pro lib/include/probationes/tools"""
    v = via.replace('\\', '/')
    prima = v.split('/')[0]
    if prima in ('lib', 'include', 'probationes', 'tools'):
        return 'radix'
    if prima in PORTAE:
        return prima
    raise SilvaError('porta viae ignota: %s' % via)


def _tempus_notare(genus, titulus, initium, sana=None, rc=None):
    """linea una in TEMPORA_VIA (append): tempus UTC, genus (porta |
    phasis), titulus, duratio_s, sana (1/0/vacuum), rc. Scriptura
    fracta portam numquam frangit - nominatur in stderr."""
    linea = '%s\t%s\t%s\t%.1f\t%s\t%s\n' % (
        time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime()), genus,
        titulus, time.time() - initium,
        '' if sana is None else int(bool(sana)), '' if rc is None else rc)
    try:
        os.makedirs(os.path.dirname(TEMPORA_VIA), exist_ok=True)
        with open(TEMPORA_VIA, 'a') as f:
            f.write(linea)
    except OSError as ex:
        sys.stderr.write('tempora non notata (%s): %s' % (ex, linea))


MENSOR_BIN = os.path.join(RADIX, 'bin', 'mensor')


class _CursusApertus(object):
    """cursus apertus: corpus 'with' exitum, notam et acta (corpus
    actorum, in diurna per 'finire -acta -') ponere potest"""
    def __init__(self):
        self.exitus = 0
        self.nota = ''
        self.acta = ''


@contextlib.contextmanager
def _cursus(titulus, vocator_filiorum=None):
    """CURSUS in annalibus (analytica T3): 'bin/mensor cursus incipere'
    lineas ambitus reddit (MENSOR_PARENS = id novum + contextus), quae
    in os.environ ponuntur DUM corpus currit - processus filii omnes
    (portae, bin/fabrica, scripta chassis) sub hoc cursu nidificantur;
    post corpus ambitus restituitur et 'finire' exitum + notam scribit.
    Exceptio = exitus 1 (nota = nuntius); KeyboardInterrupt/SystemExit
    finem NON scribit -> INTERRUPTUS, ut processus necatus. Python
    formam nullam reimplementat (lineae, contextus in C).
    vocator_filiorum: MENSOR_VOCATOR filiorum (commissio). CURSUS_NULLUS
    aut bin/mensor absens = nihil notatur. Scriptura fracta cursum
    numquam frangit - nominatur in stderr."""
    c = _CursusApertus()
    amb = None
    if not os.environ.get('CURSUS_NULLUS') and os.access(MENSOR_BIN,
                                                         os.X_OK):
        r = subprocess.run([MENSOR_BIN, 'cursus', 'incipere', '-titulus',
                            titulus], capture_output=True, text=True,
                           errors='replace')
        if r.returncode == 0:
            amb = dict(l.split('=', 1) for l in r.stdout.splitlines()
                       if '=' in l)
        else:
            sys.stderr.write('cursus non notatus (%s): %s' % (titulus,
                                                             r.stderr))
    if not amb or 'MENSOR_PARENS' not in amb:
        yield c
        return
    if vocator_filiorum:
        amb['MENSOR_VOCATOR'] = vocator_filiorum
    veteres = dict((k, os.environ.get(k)) for k in amb)
    os.environ.update(amb)
    initium = time.monotonic()
    finitus = False
    try:
        yield c
        finitus = True
    except Exception as ex:
        finitus = True
        c.exitus = c.exitus or 1
        nuntius = '%s: %s' % (type(ex).__name__, ex)
        c.nota = c.nota or nuntius.split('\n')[0]
        # corpus = nuntius TOTUS (refusio integra: 'quid commissionem
        # fregit' - Franus 10-13), non linea prima
        c.acta = c.acta or nuntius
        raise
    finally:
        for k, v in veteres.items():
            if v is None:
                os.environ.pop(k, None)
            else:
                os.environ[k] = v
        if finitus:
            r = subprocess.run(
                [MENSOR_BIN, 'cursus', 'finire', '-id', amb['MENSOR_PARENS'],
                 '-exitus', str(c.exitus), '-duratio_ms',
                 str(int((time.monotonic() - initium) * 1000)), '-nota',
                 c.nota] + (['-titulus', titulus, '-acta', '-'] if c.acta
                            else []),
                input=c.acta or None, capture_output=True, text=True,
                errors='replace')
            if r.returncode != 0:
                sys.stderr.write('finis cursus non notatus (%s): %s'
                                 % (titulus, r.stderr))


def cursus(nomen, **par):
    """QUAESTIO NOMINATA cursuum (analytica T5): 'bin/mensor quaestio
    <nomen> par=valor ... -machina' - logica tota in C
    (lib/mensura_quaestio); hic involucrum tenue. Reddit ordines (tuplae
    camporum TSV, genere omisso); 'acta' textum corporis reddit.
    Quaestio aut parametrum ignotum -> SilvaError cum nuntio mensoris.
    nomina: historia ultimum fracta acta tendentia filii summa iudicia
    commissiones numquam discus."""
    args = [MENSOR_BIN, 'quaestio', nomen] + [
        '%s=%s' % (k, v) for k, v in sorted(par.items())]
    if nomen != 'acta':
        args.append('-machina')
    r = subprocess.run(args, capture_output=True, text=True, errors='replace')
    if r.returncode != 0:
        raise SilvaError('quaestio %s: %s' % (nomen, r.stderr.strip()))
    if nomen == 'acta':
        return r.stdout
    return [tuple(l.split('\t')[1:]) for l in r.stdout.splitlines()
            if '\t' in l]


@contextlib.contextmanager
def _clang_verum():
    """VIA VERA CLANG per cursum (budget B2 J8): 'clang
    -print-prog-name=clang' SEMEL, exportata ut COMPILATOR_CLANG_VERUM
    ("clang" TAB via) - processus bin/compilator singuli portarum (~DCL
    per fusionem, ~XI ms quisque) eam legunt (lib/compilator.c
    compilator_clang_verum). Iam posita (cursus exterior) non
    iteratur; post cursum restituitur (Xcode mutatum cursum proximum
    non fallit). Fractura tacet: compilator ipse resolvit."""
    if os.environ.get('COMPILATOR_CLANG_VERUM', '').startswith('clang\t/'):
        yield
        return
    vetus = os.environ.get('COMPILATOR_CLANG_VERUM')
    try:
        via = subprocess.run(['clang', '-print-prog-name=clang'],
                             capture_output=True, text=True,
                             errors='replace').stdout.strip()
    except OSError:
        via = ''
    if not via.startswith('/'):
        yield
        return
    os.environ['COMPILATOR_CLANG_VERUM'] = 'clang\t' + via
    try:
        yield
    finally:
        if vetus is None:
            os.environ.pop('COMPILATOR_CLANG_VERUM', None)
        else:
            os.environ['COMPILATOR_CLANG_VERUM'] = vetus


def _cursu_notatum(titulus, exitus_ex, vocator_filiorum=None):
    """decorator: vocatio tota = cursus unus. titulus(*a, **k) -> nomen;
    exitus_ex(fructus) -> (exitus, nota) aut (exitus, nota, acta)"""
    def decorator(f):
        @functools.wraps(f)
        def involucrum(*a, **k):
            with _clang_verum(), \
                    _cursus(titulus(*a, **k), vocator_filiorum) as c:
                fructus = f(*a, **k)
                e = exitus_ex(fructus)
                c.exitus, c.nota = e[0], e[1]
                c.acta = e[2] if len(e) > 2 else ''
                return fructus
        return involucrum
    return decorator


def _factum_notare(titulus, valor, unitas):
    """FACTUM CURSUS (colloquia T8c): 'bin/mensor cursus factum' -
    mensura cursui aperto (MENSOR_PARENS) adhaerens; forma et via
    diarii in C. Sine cursu aut sine mensore nihil; scriptura fracta
    nihil frangit."""
    if (os.environ.get('CURSUS_NULLUS') or not os.environ.get('MENSOR_PARENS')
            or not os.access(MENSOR_BIN, os.X_OK)):
        return
    subprocess.run([MENSOR_BIN, 'cursus', 'factum', '-titulus', titulus,
                    '-valor', str(valor), '-unitas', unitas],
                   capture_output=True)


@contextlib.contextmanager
def _phasis(nomen):
    """phasis commissionis: cursus 'phasis:<nomen>' + linea temporum
    (tempora.tsv manet ut cache, Q3) - haec solum post successum, ut
    olim"""
    initium = time.time()
    with _cursus('phasis:' + nomen):
        yield
    _tempus_notare('phasis', nomen, initium)


@_cursu_notatum(lambda nomen, filtrum=None, *a, **k:
                'porta:' + nomen + ('.' + filtrum if filtrum else ''),
                lambda p: (0 if p.sana else 1, p.compendium, p.acta or ''))
def porta(nomen, filtrum=None, radix=None, receptum=True, vis=False,
          auditus=None):
    """portam currere. VERDICTUM (fabrica spec 3 T6): porta sine filtro in
    arbore viva cuius actio 'iudicium' declarata est (porta_<nomen>,
    _portae_verdictorum) per fabricam it - 'bin/fabrica iudicare' RECENS
    = transitus servatus redditur, NIHIL cursum (compendium '[transitus
    servatus, ante N]'); aliter 'bin/fabrica sanare' portam currit et
    vestigium servat. vis=True: currit semper (et servat). Ceterae
    (filtrum, umbra, portae sine actione, bin/fabrica absens aut sera
    tenta) via cruda: _porta_cruda. auditus: None = FABRICA_AUDITUS
    ambitus; VERUM/FALSUM expresse (commissio: _auditum_commissionis)."""
    if filtrum is None and radix is None and receptum:
        p = _porta_per_gradum(nomen, vis, auditus)
        if p is not None:
            return p
        p = _porta_per_fabricam(nomen, vis, auditus)
        if p is not None:
            return p
    return _porta_cruda(nomen, filtrum, radix, receptum)


# PORTAE GRADUUM (fabrica-6 T10): porta iudicata per COMPOSITUM actionis
# gradus (membra = probationes singulae) - linea 'VERDICTUM <c>: N/M'
# bin/fabrica, non signum cursoris. Cursor (PORTAE[nomen]) manet: filtrum,
# umbra, bin/fabrica absens; cursor conversus = ianua tenuis ipsa 'bin/fabrica
# probare' vocans (cursores ad gradus), oraculum tools/gradus_oraculum.sh.
PORTAE_GRADUUM = {'toml': 'probationes_toml',
                  'xml': 'probationes_xml',
                  'umbrator': 'probationes_umbrator',
                  'css': 'probationes_css',
                  'md': 'probationes_md',
                  'html': 'probationes_html',
                  'saltuarius': 'probationes_saltuarius',
                  'materia': 'probationes_materia',
                  'silva': 'probationes_silva',
                  'radix': 'probationes_radicis'}
# RESIDUA (fabrica-7 T7): quod porta PRAETER membra probat - portae
# radix: 'prae' ANTE compositum (bibliothecae omnes, generare ->
# bin/generare quod probatio_generare currit, speculum + JS), 'post'
# POST eum (oracula Apple binaria membrorum legunt). Arbor frigida
# ordinem hunc docuit. Sana SOLUM si compositum et residua sana.
PORTAE_RESIDUA = {'radix': [
    ('prae', ['./compile_tests.sh', '--residua-prae'], 'RESIDUA: sana'),
    ('post', ['./compile_tests.sh', '--residua-post'], 'RESIDUA: sana')]}


def _machina_legere(textus):
    """lineae '-machina' bin/fabrica (fabrica-6 H1): [(genus, campi...)]
    ex lineis TSV quarum genus in campo primo est; ceterae (stderr,
    errata) omittuntur"""
    ordines = []
    for linea in textus.splitlines():
        campi = linea.split('\t')
        if len(campi) >= 2 and campi[0].isupper() and campi[0].isalpha():
            ordines.append(tuple(campi))
    return ordines


def _machina_humana(ordines):
    """ordines machinae in lineas legibiles (nuntii erratorum)"""
    lineae = []
    for o in ordines:
        if o[0] == 'IUDICIUM' and len(o) >= 4:
            lineae.append('%s %s - %s' % (o[1], o[2], o[3]))
        elif o[0] == 'SECTIO' and len(o) >= 7:
            # fabrica-7 T1: sectiones membri (cursus ultimi) - non
            # transeuntes solae nominantur
            if o[3] != 'TRANSIIT':
                lineae.append("  sectio '%s' %s %s/%s%s" % (
                    o[2], o[3], o[4], o[5], ' ad ' + o[6] if o[6] else ''))
        elif o[0] == 'SANANDA' and len(o) >= 4:
            lineae.append('  %s   # %s (%s)' % (o[3] or '(sanatio non declarata)',
                                                o[1], o[2]))
        elif o[0] == 'SANATIO' and len(o) >= 5:
            lineae.append('%-11s %s%s' % (o[1], o[2],
                                          ' - ' + o[4] if o[4] else ''))
        elif o[0] == 'SUMMA' and len(o) >= 7:
            lineae.append('fabrica: %s recentia, %s stala, %s ignota, %s non'
                          ' iudicata (%s), %s orphana'
                          % (o[1], o[2], o[3], o[4], o[6], o[5]))
        elif o[0] == 'NOTA':
            lineae.append('fabrica: ' + o[1])
        else:
            lineae.append(' '.join(o))
    return lineae


def _porta_per_gradum(nomen, vis=False, auditus=None):
    """porta per compositum gradus; None = via altera (fabrica verdicti
    cursoris, deinde cruda). Vocatio UNA 'bin/fabrica probare -machina
    <c>' (cursores ad gradus T2: logica in C, eadem ac homini per
    <sub>/compile_probationes.sh): membra stala et producentes currunt,
    fresca servantur; linea PROBARE c N M cursae servatae - sana SOLUM si
    N == M. vis -> '-vis' (omnia currunt); auditus -> '-audit'."""
    compositum = PORTAE_GRADUUM.get(nomen)
    if compositum is None or not os.path.exists(FABRICA_BIN):
        return None
    initium = time.time()
    if auditus is None:
        auditus = bool(os.environ.get('FABRICA_AUDITUS'))
    residua = PORTAE_RESIDUA.get(nomen, [])
    residua_facta = [(g, _curre(cmd), signum) for g, cmd, signum in residua
                     if g == 'prae']
    # MODUS VESTIGII (fabrica-plan-8; decretum Franis 2026-11-10 post
    # T5): porta nihil ponit - ordinarius fabricae est 'liber' (membra
    # sine ambulatione arboris). Modus expressus vocantis
    # (FABRICA_VESTIGIUM=umbra ad auditum, 'photographia') hereditatur.
    ambitus = dict(os.environ)
    r = _curre([FABRICA_BIN, 'probare', '-machina']
               + (['-vis'] if vis else []) + (['-audit'] if auditus else [])
               + [compositum], env=ambitus)
    if r.returncode == 2:
        print('porta %s: fabrica probare %s nequit (exitus 2) - via altera'
              % (nomen, compositum))
        return None
    ordines = _machina_legere(r.stdout)
    v = [o for o in ordines if o[0] == 'PROBARE' and len(o) >= 6
         and o[1] == compositum]
    if not v:
        print('porta %s: PROBARE %s absens - via altera' % (nomen, compositum))
        return None
    transeuntes, omnia = int(v[0][2]), int(v[0][3])
    cursae, servatae = int(v[0][4]), int(v[0][5])
    membra = [o for o in ordines if o[0] == 'MEMBRUM' and len(o) >= 5]
    mala = [o for o in membra if o[2] not in ('transiit', 'servata')]
    # producentes (post, praecondiciones) fracti: probatio non
    # iudicabilis - probare ipse tunc exitu 1 redit (sana non est); hic
    # solum NOMINANTUR
    productores = [o for o in ordines if o[0] == 'SANATIO' and len(o) >= 5
                   and o[1] in ('FRACTUM', 'OMISSUM', 'AUDITUM DISCORS')
                   and not o[2].startswith(compositum + '/')]
    sana = r.returncode == 0 and omnia > 0 and transeuntes == omnia
    non_recentia = [o[1] for o in mala]
    compendium = '%s: %d/%d%s [membra cursa %d/%d, servatae %d]' % (
        compositum, transeuntes, omnia,
        (' - non recentia: ' + ', '.join(non_recentia[:3])
         + (' +%d' % (len(non_recentia) - 3) if len(non_recentia) > 3 else ''))
        if non_recentia else '', cursae, omnia, servatae)
    # relatio = TEXTUS (relatio_fracturarum / _summa_fracturae
    # .splitlines() vocant; olim lista - porta gradus rubra ruisset)
    fr = [] if sana else (
        [Fractura(o[2], ('%s: %s' % (o[1], o[4]))[:300]) for o in productores]
        + [Fractura(compositum + '/' + o[1], ('%s: %s' % (o[2], o[4]))[:300])
           for o in mala])
    acta = _ANSI.sub('', r.stdout + r.stderr)
    residua_facta += [(g, _curre(cmd), signum) for g, cmd, signum
                      in residua if g == 'post']
    for g, rr, signum in residua_facta:
        textus = _ANSI.sub('', rr.stdout + rr.stderr)
        residua_sana = rr.returncode == 0 and signum in textus
        m = re.search(r'^RESIDUA: .*$', textus, re.M)
        compendium += ' | %s %s' % (g, m.group(0) if m else
                                    'RESIDUA: exitus %d sine linea'
                                    % rr.returncode)
        if not residua_sana:
            fr.append(Fractura('residua_' + g, '\n'.join(
                [l for l in textus.splitlines() if l.strip()][-10:])))
        sana = sana and residua_sana
        acta += '\n== residua %s ==\n%s' % (g, textus)
    _tempus_notare('porta', nomen, initium, sana, 0 if sana else 1)
    return Porta(nomen, True, sana, compendium, 0 if sana else 1,
                 acta, fr, False)


def _portae_verdictorum():
    """nomina portarum (set) quarum actio 'iudicium' declarata est:
    tituli 'porta_<nomen>' genere iudicium in aedificatio.stml
    subsystematum (fabrica.stml). Lectio textus, non iudicium - iudex
    verus bin/fabrica manet; memoratur per processum."""
    global _VERDICTA_MEMORATA
    if _VERDICTA_MEMORATA is not None:
        return _VERDICTA_MEMORATA
    nomina = set()
    try:
        radix_stml = open(os.path.join(RADIX, 'fabrica.stml')).read()
    except (IOError, OSError):
        radix_stml = ''
    for sub in re.findall(r'<subsystema via="([^"]+)"', radix_stml):
        try:
            t = open(os.path.join(RADIX, sub, 'aedificatio.stml')).read()
        except (IOError, OSError):
            continue
        # PRAEVIA (ingressus build/ ante iudicium sanandi, spec 3 XIII v5)
        # deleta 2026-10-15: iudicare ipse catenam iudicat (FORTASSE,
        # parcum 190VQB) et praevia vacua erant post portas ad gradus
        nomina.update(re.findall(
            r'<actio titulus="porta_([^"]+)" genus="iudicium"', t))
    _VERDICTA_MEMORATA = nomina
    return nomina


_VERDICTA_MEMORATA = None


def _argumenta_discordantia(textus, portae):
    """ARGV RADICIS DECLARATA (effectus-plan-3 T5, A1) contra PORTAE:
    in actione 'porta_<G>' (genus iudicium; mandatum 'silva.py -iudicium
    G' PORTAE[G] currit) ingressus 'effectus' cum <argumenta> radicem
    PORTAE[G] nominare et verba eius declarare debet. Reddit lineas
    discordiae (vacuum = concordia)."""
    discordiae = []
    for m in re.finditer(r'<actio titulus="porta_([^"]+)" genus="iudicium"'
                         r'(.*?)</actio>', textus, re.S):
        nomen, corpus = m.group(1), m.group(2)
        # MANDATUM = cursor ipse (fabrica plan 5 T3, A3): verba eius ==
        # PORTAE[G] (argv ex mandato derivatur, <argumenta> non eget)
        mand = re.search(r'<mandatum>(.*?)</mandatum>', corpus, re.S)
        verba_mandati = (re.findall(r'<verbum! \(>(.*)', mand.group(1))
                         if mand else [])
        if verba_mandati and 'pythonica/silva.py' not in verba_mandati:
            if nomen not in portae:
                discordiae.append('porta_%s: porta ignota in PORTAE' % nomen)
            elif ([v[2:] if v.startswith('./') else v for v in verba_mandati]
                  != [v[2:] if v.startswith('./') else v
                      for v in portae[nomen][0]]):
                discordiae.append('porta_%s: mandatum %r, PORTAE %r'
                                  % (nomen, verba_mandati,
                                     list(portae[nomen][0])))
        for g in re.finditer(r'<ingressus genus="effectus" via="([^"]+)"'
                             r'\s*(/>|>(.*?)</ingressus>)', corpus, re.S):
            via, intus = g.group(1), g.group(3) or ''
            a = re.search(r'<argumenta\s*/>|<argumenta>(.*?)</argumenta>',
                          intus, re.S)
            if a is None:
                continue
            verba = re.findall(r'<verbum! \(>(.*)', a.group(1) or '')
            if nomen not in portae:
                discordiae.append('porta_%s: porta ignota in PORTAE' % nomen)
                continue
            argv = portae[nomen][0]
            radix = argv[0][2:] if argv[0].startswith('./') else argv[0]
            if via != radix:
                discordiae.append('porta_%s: radix %s, PORTAE currit %s'
                                  % (nomen, via, radix))
            elif verba != list(argv[1:]):
                discordiae.append('porta_%s: argumenta %r, PORTAE %r'
                                  % (nomen, verba, list(argv[1:])))
    return discordiae


def argumenta_catenarum():
    """_argumenta_discordantia super aedificatio.stml omnium
    subsystematum arboris vivae (fabrica.stml)."""
    discordiae = []
    try:
        radix_stml = open(os.path.join(RADIX, 'fabrica.stml')).read()
    except (IOError, OSError):
        return discordiae
    for sub in re.findall(r'<subsystema via="([^"]+)"', radix_stml):
        try:
            t = open(os.path.join(RADIX, sub, 'aedificatio.stml')).read()
        except (IOError, OSError):
            continue
        discordiae += _argumenta_discordantia(t, PORTAE)
    return discordiae


def _verdicti_via(nomen):
    return os.path.join('build', 'fabrica', 'verdicta', nomen + '.txt')


# AUDITUS COMMISSIONIS (fabrica spec 3, post T9): commissio transitum
# reutilem unum ex N tamen currit (sanare -audit) - fiducia vestigii
# continue mensurata, non solum cum quis meminit. Sortitio PER VOCATIONEM
# (non per clavem ut FABRICA_AUDITUS=N in fabrica: transitus cuius
# ingressus diu immoti sunt aut semper aut numquam auditur).
# FABRICA_AUDITUS_COMMISSIONIS=N (ordinarie X; 0 = nullus). _alea
# substituibilis in probationibus.
AUDITUS_COMMISSIONIS = 10
_alea = random.random


def _auditum_commissionis(nomen):
    """sortitio auditus pro porta verdicti in commissione"""
    try:
        n = int(os.environ.get('FABRICA_AUDITUS_COMMISSIONIS',
                               AUDITUS_COMMISSIONIS))
    except ValueError:
        n = AUDITUS_COMMISSIONIS
    if n <= 0 or nomen not in _portae_verdictorum():
        return False
    return _alea() < 1.0 / n


def _porta_per_fabricam(nomen, vis=False, auditus=None):
    """porta per actionem 'iudicium' fabricae; None = via cruda.
    'iudicare' verdictum CUM CATENA iudicat (parcum 190VQB, a12bd04b):
    ingressus build/ stalus supra = FORTASSE, non RECENS - tum 'sanare
    <verdictum>' dependentias ordine realizat, DEINDE verdictum iudicat
    (olim 'praevia' ex STML Pythonice lecta ante iudicium sanabantur,
    gradus unus solum). Limes: celer generatores non memorabiles non
    iudicat ('regeneratio omissa') - per eos catena non transit. Nulla linea 'SANATUM porta_<nomen>' + exitus 0 + verdictum
    praesens = transitus servatus (nihil cursum). FABRICA_AUDITUS=N:
    '-audit' - transitus RECENS tamen currit; defectus = AUDITUM DISCORS
    (fracta, lectiones novae nominatae)."""
    if nomen not in PORTAE:
        raise SilvaError('porta ignota: %s (nota: %s)'
                         % (nomen, ', '.join(sorted(PORTAE))))
    if nomen not in _portae_verdictorum() or not os.path.exists(FABRICA_BIN):
        return None
    via = _verdicti_via(nomen)
    initium = time.time()
    if vis:
        # verdictum deletum = STALUM: sanare portam currit etsi RECENS erat
        try:
            os.unlink(os.path.join(RADIX, via))
        except OSError:
            pass
    if auditus is None:
        auditus = bool(os.environ.get('FABRICA_AUDITUS'))
    # I. iudicium solum (vile): RECENS = transitus servatus (catena
    # inclusa: producens supra non recens = FORTASSE -> II)
    if not vis and not auditus:
        rj = _curre([FABRICA_BIN, 'iudicare', '-omnia', '-machina', via])
        if any(o[0] == 'IUDICIUM' and len(o) >= 3 and o[1] == 'RECENS'
               for o in _machina_legere(rj.stdout)):
            try:
                textus = open(os.path.join(RADIX, via)).read().strip()
                aetas = time.time() - os.path.getmtime(os.path.join(RADIX, via))
            except (IOError, OSError):
                textus, aetas = '', 0
            compendium = textus.split(': ', 1)[-1] or '(verdictum)'
            _tempus_notare('porta', nomen + ' (transitus)', initium, True, 0)
            return Porta(nomen, True, True, '%s [transitus servatus, ante %s]'
                         % (compendium, _aetas(aetas)), 0, '', [], False)
    # II. sanare: porta currit (auditus: etiam RECENS) et servatur
    argv = ([FABRICA_BIN, 'sanare', '-machina']
            + (['-audit'] if auditus else []) + [via])
    r = _curre(argv)
    if r.returncode == 2:
        # sera tenta aut declaratio fracta: via cruda (nihil servatum)
        print('porta %s: fabrica sanare nequit (exitus 2) - via cruda'
              % nomen)
        return None
    sanationes = [o for o in _machina_legere(r.stdout)
                  if o[0] == 'SANATIO' and len(o) >= 5
                  and o[2] == 'porta_%s' % nomen]
    cucurrit = any(o[1].startswith(('SANATUM', 'FRACTUM', 'AUDITUM'))
                   for o in sanationes)
    adest = os.path.exists(os.path.join(RADIX, via))
    if not cucurrit and r.returncode == 0 and adest:
        try:
            textus = open(os.path.join(RADIX, via)).read().strip()
            aetas = time.time() - os.path.getmtime(os.path.join(RADIX, via))
        except (IOError, OSError):
            textus, aetas = '', 0
        compendium = textus.split(': ', 1)[-1] or '(verdictum)'
        _tempus_notare('porta', nomen + ' (transitus)', initium, True, 0)
        return Porta(nomen, True, True, '%s [transitus servatus, ante %s]'
                     % (compendium, _aetas(aetas)), 0, '', [], False)
    try:
        acta = _ANSI.sub('', open(os.path.join(
            RADIX, 'build', 'fabrica', 'acta', 'porta_%s.log' % nomen),
            errors='replace').read())
    except (IOError, OSError):
        acta = r.stdout + r.stderr
    sana = r.returncode == 0 and adest
    imperium, signum = PORTAE[nomen]
    m = re.search(signum, acta)
    compendium = m.group(0) if m else '(signum absens)'
    nota = None
    for o in sanationes:
        nota = nota or re.search(r'(transitus non servatus.*|auditus: .*'
                                 r'|AUDITUM DISCORS.*)', o[4])
    if nota:
        compendium += ' [%s]' % nota.group(0)[:300]
    fr = [] if sana else fracturae(acta, nomen)
    _tempus_notare('porta', nomen, initium, sana, r.returncode)
    return Porta(nomen, m is not None, sana, compendium, r.returncode, acta,
                 fr, False)


def _porta_cruda(nomen, filtrum=None, radix=None, receptum=True,
                 notare=True):
    """portam currere: Porta(nomen, cucurrit, sana, compendium, rc,
    acta, fracturae, rancida, receptum). sana SOLUM si cucurrit ET
    rc == 0 ET signum non fractum. radix: directorium operis alterum
    (clone photographiae umbrae). In arbore viva (radix None) cursus
    RECEPTUM VIVUM scribit (build/portae/<nomen>[.<filtrum>].viva.json,
    sigillum arboris ANTE cursum): commissio idem sigillum inveniens
    portam sanam non iterum currit (receptum_vivum). rancida = arbor
    mutata DUM currebat (sigillum post != ante): verdictum manet,
    receptum numquam valet. receptum=False = nihil scriptum (operarius
    umbrae). NB: suites totae (radix, silva) minuta capiunt - in
    vocamine instrumenti tectum X minutorum: filtrum da aut in umbra
    curre."""
    if nomen not in PORTAE:
        raise SilvaError('porta ignota: %s (nota: %s)'
                         % (nomen, ', '.join(sorted(PORTAE))))
    imperium, signum = PORTAE[nomen]
    args = list(imperium) + ([filtrum] if filtrum else [])
    sig = sigillum_arboris(nomen) if (radix is None and receptum) else None
    initium = time.time()
    r = _curre(args, cwd=radix)
    acta = _ANSI.sub('', r.stdout + r.stderr)
    m = re.search(signum, acta)
    cucurrit = m is not None
    compendium = m.group(0) if m else '(signum absens)'
    sana = cucurrit and r.returncode == 0 \
        and not re.search(r'FRACT|Fracti:\s*[1-9]|Failed:\s*[1-9]',
                          compendium)
    fr = [] if sana else fracturae(acta, nomen)
    rancida = sig is not None and sig != sigillum_arboris(nomen)
    p = Porta(nomen, cucurrit, sana, compendium, r.returncode, acta, fr,
              rancida)
    if notare:
        _tempus_notare('porta', nomen + ('.' + filtrum if filtrum else '')
                       + (' (umbra)' if radix is not None else ''),
                       initium, sana, r.returncode)
    if sig is not None:
        p = p._replace(receptum=_receptum_vivum_scribere(p, filtrum, sig))
    return p


VETITAE = ('silva/grammatica/c89-formatted.stml',)


def _trailer():
    r = _curre(['git', 'log', '-30', '--format=%B'])
    for linea in r.stdout.splitlines():
        if linea.startswith('Co-Authored-By:'):
            return linea
    return 'Co-Authored-By: Claude <noreply@anthropic.com>'


def _nuntium_cum_trailer(nuntius):
    """nuntius commissionis cum linea auctoris - SEMEL. Nuntius qui
    'Co-Authored-By:' IAM fert intactus manet: olim commissio suam
    caece appendebat, et nuntius lineam propriam ferens DUAS accepit
    (2026-09-21: quinque commissa, unum cum exemplaribus DIVERSIS -
    linea ex historia sumpta exemplar prius nominabat)."""
    corpus = nuntius.rstrip('\n')
    if re.search(r'^Co-Authored-By:', corpus, re.M):
        return corpus + '\n'
    return corpus + '\n\n' + _trailer() + '\n'


# ---------------------------------------------------------------- opus

# via frigida tabularii (substituibilis in probationibus: porta
# pythonica NUMQUAM in tabularium vivum scribat)
FRIGIDA_IMPERIUM = ['./gesta/frigida.sh']
OPERIS_STATUS_APERTI = ('pendens', 'susceptum')


class SilvaOpusError(SilvaError):
    """COMMISSUM FACTUM EST, sed opus in tabulario claudi non potuit.
    .hash = commissum. Numquam causa commissionis iterandae."""

    def __init__(self, hash_commissi, nuntius):
        SilvaError.__init__(self, nuntius)
        self.hash = hash_commissi


def _frigida_imperium(argumenta):
    """linea imperii pasta-parata (pro nuntiis erroris)"""
    partes = []
    for a in list(FRIGIDA_IMPERIUM) + list(argumenta):
        partes.append(a if re.match(r'^[A-Za-z0-9_./:-]+$', a)
                      else '"%s"' % a.replace('"', '\\"'))
    return ' '.join(partes)


def opus_praeiudicare(opus):
    """causae cur OPUS claudi non possit ([] = licet). LECTIO SOLA
    (via frigida -res). Ante portas vocatur: vitium identificatoris
    post commissum demum apparens = commissum sine clausura."""
    r = _curre(list(FRIGIDA_IMPERIUM) + ['-res', opus])
    if r.returncode != 0:
        return ["opus '%s' non solvitur (%s) - res_id aut titulus"
                " exactus" % (opus, (r.stderr or r.stdout).strip()
                              .splitlines()[-1] if (r.stderr or r.stdout)
                              .strip() else 'via frigida rc=%d'
                              % r.returncode)]
    lineae = [l for l in r.stdout.splitlines()
              if l.strip() and not l.lstrip().startswith('[')]
    m = re.search(r'\(([^(),]+), ?([^(),]*)\)\s*$',
                  lineae[0]) if lineae else None
    if m is None:
        return ["opus '%s': linea prima breviarii non intellecta: %r"
                % (opus, lineae[0] if lineae else '')]
    genus, status = m.group(1).strip(), m.group(2).strip()
    causae = []
    if genus != 'opus':
        causae.append("'%s' genus '%s' est, non 'opus' - commissio"
                      " OPERA sola claudit (parcum/desideratum manu:"
                      " gerere status)" % (opus, genus))
    elif status not in OPERIS_STATUS_APERTI:
        causae.append("opus '%s' statum '%s' habet - 'perfectum' solum"
                      " ex %s fit" % (opus, status,
                                      ' | '.join(OPERIS_STATUS_APERTI)))
    return causae


def opus_claudere(opus, hash_commissi, nuntius, actor='claude'):
    """'effectus' (commissum + linea prima nuntii) et status
    'perfectum' per viam frigidam. Ritus perfectionis domus idem
    (mutatio {effectus} + status perfectum). Defectus: SilvaOpusError
    CLARE - commissum STAT - cum imperio ad clausuram manu finiendam."""
    linea = (nuntius.strip().splitlines() or [''])[0][:160]
    effectus = '%s: %s' % (hash_commissi, linea)
    caput = ['-actor', actor, '-origo', 'commissum:' + hash_commissi]
    gradus = [caput + ['-mutatio', opus, 'effectus', effectus],
              caput + ['-status', opus, 'perfectum']]
    for k, args in enumerate(gradus):
        r = _curre(list(FRIGIDA_IMPERIUM) + args)
        if r.returncode != 0:
            restant = '\n  '.join(_frigida_imperium(g) for g in gradus[k:])
            raise SilvaOpusError(hash_commissi,
                'COMMISSUM %s FACTUM EST et stat - NOLI iterare. Sed opus'
                ' %s claudi non potuit (gradus %d ex %d, rc=%d):\n%s\n'
                'Ad finiendum manu:\n  %s'
                % (hash_commissi, opus, k + 1, len(gradus),
                   r.returncode, (r.stderr or r.stdout).strip()[-600:],
                   restant))
    return effectus


# INTERVENTIO (budget B9, 2026-10-27): commissio mutationem perficientiae
# notat ('mensor interventio notare') ut cohortes ('mensor quaestio
# cohortes') eam inveniant. Substituibilis in probationibus (porta
# pythonica NUMQUAM in annales vivos scribat).
MENSOR_IMPERIUM = ['bin/mensor']


class SilvaInterventioError(SilvaError):
    """COMMISSUM FACTUM EST, sed interventio notari non potuit. .hash =
    commissum. Numquam causa commissionis iterandae - nota manu."""

    def __init__(self, hash_commissi, nuntius):
        SilvaError.__init__(self, nuntius)
        self.hash = hash_commissi


def interventio_praeiudicare(interventio, budget):
    """causae cur interventio notari non possit ([] = licet). Ante
    portas: mensor absens post commissum demum apparens = mutatio sine
    nota (cohors eius cum vicina confunditur, tacite)."""
    causae = []
    if interventio is None:
        if budget is not None:
            causae.append("budget='%s' sine interventio= - budget"
                          " interventionis titulum non fert" % budget)
        return causae
    if not str(interventio).strip():
        causae.append('interventio titulum poscit (quid mutatum est?) -'
                      ' nihil cursum')
    via = MENSOR_IMPERIUM[0]
    if not os.access(_absoluta(via), os.X_OK):
        causae.append('interventio: %s absens - ./tools/mensor_struere.sh'
                      ' (commissum sine nota cohortes confunderet)' % via)
    return causae


def interventio_notare(hash_commissi, interventio, budget=None):
    """'mensor interventio notare' super commissum (sha PLENUM - lib/git
    sha breve non resolvit). Reddit lineam ultimam mensoris. Defectus:
    SilvaInterventioError CLARE cum imperio pasta-parato."""
    args = list(MENSOR_IMPERIUM) + ['interventio', 'notare', '-commissum',
                                    hash_commissi, '-titulus', interventio]
    if budget:
        args += ['-budget', budget]
    r = _curre(args)
    if r.returncode != 0:
        imperium = ' '.join(a if re.match(r'^[A-Za-z0-9_./:~-]+$', a)
                            else '"%s"' % a.replace('"', '\\"')
                            for a in args)
        raise SilvaInterventioError(hash_commissi,
            'COMMISSUM %s FACTUM EST et stat - NOLI iterare. Sed interventio'
            ' notari non potuit (rc=%d):\n%s\nAd notandum manu:\n  %s'
            % (hash_commissi[:8], r.returncode,
               (r.stderr or r.stdout).strip()[-600:], imperium))
    lineae = [l for l in r.stdout.splitlines() if l.strip()]
    return lineae[-1] if lineae else 'interventio notata'


def _sigilla_viarum(viae):
    """{via: hash blob praesentis (None si absens)} - plagulae
    commissionis ante et post portam rancidam conferuntur"""
    exitus = dict((v, None) for v in viae)
    praesentes = [v for v in viae if os.path.exists(_absoluta(v))]
    if praesentes:
        r = _curre(['git', 'hash-object', '--stdin-paths'],
                   stdin='\n'.join(praesentes) + '\n')
        for v, h in zip(praesentes, r.stdout.split()):
            exitus[v] = h
    return exitus


# ------------------------------------------------------ portae debitae
# Quae portae mutationi debentur: CALCULUS IN C (bin/fabrica portae,
# lib/portae.c; spec portae-declaratae) ex declarationibus <porta> in
# cursoribus et derivatione - numquam ex tabulario (…RBA4W73). Hic
# involucrum TENUE (…Z2Y555): registrum PORTAE tradere, contractum
# machinae legere (include/portae.h), relationem hominis transmittere.

Debitum = namedtuple('Debitum', 'porta causa manu')
_EFFUGIA = {'\\': '\\', 't': '\t', 'n': '\n', 'r': '\r'}
_SUFFIXA_C = ('.c', '.h', '.m')
# bin/fabrica: FABRICA_BIN (infra, cum fabrica ante portas) - idem
# binarium, probationibus substituibile


def _ineffugere(textus):
    """'\\\\' '\\t' '\\n' formae machinae solvere (contractus include/portae.h)"""
    fructus, k = [], 0
    while k < len(textus):
        if textus[k] == '\\' and k + 1 < len(textus) \
                and textus[k + 1] in _EFFUGIA:
            fructus.append(_EFFUGIA[textus[k + 1]])
            k += 2
        else:
            fructus.append(textus[k])
            k += 1
    return ''.join(fructus)


def _via_normata(via):
    v = os.path.normpath(via)
    if os.path.isabs(v):
        v = os.path.relpath(v, RADIX)
    return v


def portae_tabula():
    """registrum PORTAE pro bin/fabrica portae (-portae TSV; portae-
    declaratae T4): 'clavis<TAB>cursor[<TAB>directorium probationum]'
    per portam, ordine PORTAE; cursor = verbum primum argv sine './',
    probationes ex SUITAE. Involucrum solum - C Pythonem non parsat."""
    lineae = []
    for clavis, (argv, _signum) in PORTAE.items():
        cursor = argv[0][2:] if argv[0].startswith('./') else argv[0]
        campi = [clavis, cursor]
        if clavis in SUITAE:
            campi.append(SUITAE[clavis][0])
        lineae.append('\t'.join(campi))
    return '\n'.join(lineae) + '\n'


def _portae_fabricae(modus, viae, machina, normare=True):
    """bin/fabrica portae <modus> [-machina] -portae <registrum> <viae>
    -> effusio; exitus non 0 (RECUSATIO declarationum, fabrica absens aut
    fracta) = SilvaError cum effusione tota"""
    with tempfile.NamedTemporaryFile('w', prefix='portae_', suffix='.tsv',
                                     delete=False) as t:
        t.write(portae_tabula())
    try:
        argv = ([FABRICA_BIN, 'portae', modus]
                + (['-machina'] if machina else [])
                + ['-portae', t.name]
                + [_via_normata(v) if normare else v for v in viae])
        try:
            r = _curre(argv)
        except OSError as ex:
            raise SilvaError('bin/fabrica portae vocari non potuit (%s) -'
                             ' ./tools/fabrica_struere.sh' % ex)
    finally:
        os.unlink(t.name)
    if r.returncode != 0:
        raise SilvaError('bin/fabrica portae %s rc=%d:\n%s' % (
            modus, r.returncode, (r.stdout + r.stderr).strip()))
    return r.stdout


def _portae_debitae_plenae(viae):
    """(debita, intecta, binaria): ut portae_debitae, et binaria
    {porta: [(bin/x, ratio)]} ex lineis BINARIUM (circulus commissionis
    II T2: binaria arboris quae porta debita currit - praevolatus ea
    sanat). Linea extra contractum = SilvaError (numquam tacite)."""
    debita, intecta, binaria = [], [], {}
    for linea in _portae_fabricae('debitae', viae, True).splitlines():
        f = [_ineffugere(x) for x in linea.split('\t')]
        if f[0] == 'DEBITUM' and len(f) == 4:
            debita.append(Debitum(f[1], f[3], f[2] == '1'))
        elif f[0] == 'INTECTUM' and len(f) == 2:
            intecta.append(f[1])
        elif f[0] == 'BINARIUM' and len(f) == 4:
            binaria.setdefault(f[1], []).append((f[2], f[3]))
        else:
            raise SilvaError('bin/fabrica portae: linea extra contractum:'
                             ' %r' % linea)
    return debita, intecta, binaria


# binaria vocationis ULTIMAE portae_debitae: (viae, {porta: [...]}) -
# _portae_debitas_addere ea legit si viae eaedem (portae_debitae ficta
# probationum nihil ponit -> nihil sanatur)
_BINARIA_ULTIMA = (None, {})


def portae_debitae(viae):
    """(debita, intecta): Debitum(porta, causa, manu) ex lineis DEBITUM,
    viae nullius portae ex INTECTUM - ordine fabricae (registrum, deinde
    manu). Binaria (BINARIUM) in _BINARIA_ULTIMA servantur."""
    global _BINARIA_ULTIMA
    debita, intecta, binaria = _portae_debitae_plenae(viae)
    _BINARIA_ULTIMA = (tuple(viae), binaria)
    return debita, intecta


def portae_debitae_relatio(viae):
    """relatio hominis (tools/portae_debitae.sh): forma fabricae ipsa"""
    return _portae_fabricae('debitae', viae, False)


def viae_mutatae():
    """viae arboris mutatae contra HEAD: mutatae (tractae et paratae),
    deletae, et novae non ignoratae - quod 'portae_debitae.sh' sine
    argumentis iudicat"""
    mut = _curre(['git', 'diff', '--name-only', 'HEAD']).stdout.split('\n')
    novae = _curre(['git', 'ls-files', '--others',
                    '--exclude-standard']).stdout.split('\n')
    return sorted(set(v for v in mut + novae if v))


def _excusatas_praeiudicare(excusatae, portae, sine_debitis):
    """causae praeviae excusatarum (ANTE omnia): causa vacua, porta
    ignota, petita simul, sine_debitis simul - [] = sanum"""
    causae = []
    if not excusatae:
        return causae
    if sine_debitis is not None:
        causae.append('excusatae cum sine_debitis: contraria (sine_debitis'
                      ' omnes omittit, excusatae singulas) - elige unum')
    petitae = set(p if isinstance(p, str) else p[0] for p in portae)
    for nomen, causa in sorted(excusatae.items()):
        if not str(causa or '').strip():
            causae.append('excusatae %s causam poscit: cur porta debita'
                          ' omittitur?' % nomen)
        if nomen not in PORTAE:
            causae.append('excusatae %s: porta ignota (non in PORTAE)'
                          % nomen)
        if nomen in petitae:
            causae.append('excusatae %s: porta petita et excusata simul'
                          % nomen)
    return causae


def _portae_debitas_addere(viae, portae, excusatae=None, binaria_out=None,
                           additae_out=None):
    """portae petitae + DEBITAE absentes (portae_debitae), ordine: petitae,
    deinde additae ordine PORTAE. Linea una per additam cum causa sua;
    debitae manu nominantur, numquam curruntur. excusatae {porta: causa}
    (circulus commissionis P5): debitae nominatae NON adduntur, linea
    'porta debita EXCUSATA'; excusata quae debita non est = SilvaError
    (nihil excusandum - numquam tacite). Debita INCOMPUTABILIA
    (RECUSATIO declarationum, bin/fabrica absens aut fractum) = SilvaError
    ANTE portas, causa et remedium nominata (parcum …CYF3PX, 2026-10-20:
    olim MONITUM et petitae solae - commissio sine portis XIX debitis
    commisit; porta quae in 'nihil' cadit porta mortua est). Decretum
    01M38VGAK8 (monet, non recusat) debita NOTA supponit - computatio
    fracta extra eum stat. Evasio consulta: sine_debitis='<causa>'
    (impressa). binaria_out
    (dict, circulus commissionis II T2) impletur {porta: [(bin, ratio)]}
    portarum quae current (petitae et additae, non manu nec excusatae).
    additae_out (dict, gradus-portarum T3) impletur {porta: causa}
    additarum (non petitarum) - 'porta debita addita' tunc NON hic
    imprimitur sed a _portas_ordinare, post divisionem graduum."""
    global _BINARIA_ULTIMA
    _BINARIA_ULTIMA = (None, {})
    try:
        debita, _ = portae_debitae(viae)
    except SilvaError as ex:
        raise SilvaError('PORTAE DEBITAE computari non potuerunt - nihil'
                         ' cursum, nihil commissum (porta in nihil cadens'
                         ' porta mortua est; parcum …CYF3PX):\n  %s\n'
                         'remedium: causam sana (e.g. clavis PORTAE in'
                         ' pythonica/silva.py, ./tools/fabrica_struere.sh);'
                         ' evasio consulta: sine_debitis=\'<causa>\''
                         % str(ex).replace('\n', '\n  '))
    excusatae = excusatae or {}
    debitae = set(d.porta for d in debita if not d.manu)
    vanae = sorted(n for n in excusatae if n not in debitae)
    if vanae:
        raise SilvaError('excusatae non debitae (nihil excusandum): %s -'
                         ' nihil cursum' % ', '.join(vanae))
    petitae = set()
    for p in portae:
        if isinstance(p, str) and not p.endswith('.json'):
            petitae.add(p)
        elif not isinstance(p, str):
            petitae.add(p[0])
    fructus = list(portae)
    for d in debita:
        if d.manu:
            print('manu debita: %s - %s' % (d.porta, d.causa))
        elif d.porta in excusatae:
            print('porta debita EXCUSATA: %s - %s' % (d.porta,
                                                      excusatae[d.porta]))
        elif d.porta not in petitae:
            if additae_out is None:
                print('porta debita addita: %s - %s' % (d.porta, d.causa))
            else:
                additae_out[d.porta] = d.causa
            fructus.append(d.porta)
    binaria = (_BINARIA_ULTIMA[1] if _BINARIA_ULTIMA[0] == tuple(viae)
               else {})
    if binaria_out is not None:
        currentes = set(petitae) | set(p for p in fructus if isinstance(p, str))
        for porta, bina in binaria.items():
            if porta in currentes and porta not in excusatae:
                binaria_out[porta] = list(bina)
    return fructus


def _portas_ordinare(portae, additae=None, plena=True, recepta=False):
    """ORDO PORTARUM (circulus commissionis II T5): (portae ordinatae,
    genera {nomen: 'praeiudicium'|'probatio'}, gradus {nomen:
    'commissio'|'fusio'} - gradus-portarum T1, dilatae {porta: causa})
    per 'bin/fabrica portae
    ordo -machina' (C: genus ex annotatione, mediana ultimorum X cursuum
    sanorum ex tempora.tsv, sine historia primae). Recepta umbrae (.json)
    prima manent ordine suo; ordo stabilis. Fractura quaevis = MONITUM et
    ordo datus (numquam obstat).
    GRADUS (gradus-portarum T3, spec §II): additae {porta: causa} = portae
    debitae a commissione additae (non petitae). Nisi plena, additae
    gradus 'fusio' DILATANTUR: e portis tolluntur, linea 'porta debita
    DILATA ad fusionem', in 'dilatae' redduntur (debitum rami post
    commissionem). Additae ceterae: 'porta debita addita'. Petitae
    numquam dilatantur. Ordo incomputabilis = nihil dilatatum (plus
    currit, numquam minus). Deinde 'aestimatio portarum' ex medianis;
    supra AESTIMATIO_MONITUM s = MONITUM (non recusatio). recepta=True
    (commissio): porta cuius omnes petitiones RECEPTUM VIVUM sanum habent
    non iterum currit (_portas_currere) - in aestimatione 0 s, in ordine
    '[receptum]' (parcum BEN87: mos agentis 'porta ipse, deinde
    portae=[X]' MONITUM falsum semper excitabat, 478 s pro ~1 min)."""
    additae = additae or {}

    def _additas_nuntiare(dilatae):
        for n, causa in additae.items():
            if n not in dilatae:
                print('porta debita addita: %s - %s' % (n, causa))
    receptae = [p for p in portae if isinstance(p, str) and p.endswith('.json')]
    ceterae = [p for p in portae
               if not (isinstance(p, str) and p.endswith('.json'))]
    nomina = []
    for p in ceterae:
        n = p if isinstance(p, str) else p[0]
        if n not in nomina:
            nomina.append(n)
    if not nomina or not os.path.exists(FABRICA_BIN):
        _additas_nuntiare({})
        return list(portae), {}, {}, {}
    try:
        textus = _portae_fabricae('ordo', nomina, True, normare=False)
    except SilvaError as ex:
        print('MONITUM: ordo portarum computari non potuit (%s) - ordo'
              ' datus' % str(ex).splitlines()[0])
        _additas_nuntiare({})
        return list(portae), {}, {}, {}
    ordo, genera, sumptus, gradus = [], {}, {}, {}
    for linea in textus.splitlines():
        f = linea.split('\t')
        if (f[0] == 'ORDO' and len(f) == 5
                and f[4] in ('commissio', 'fusio')):
            ordo.append(f[1])
            genera[f[1]] = f[2]
            sumptus[f[1]] = f[3]
            gradus[f[1]] = f[4]
        else:
            print('MONITUM: ordo portarum: linea extra contractum %r - ordo'
                  ' datus' % linea)
            _additas_nuntiare({})
            return list(portae), {}, {}, {}
    if sorted(ordo) != sorted(nomina):
        print('MONITUM: ordo portarum nomina non reddidit omnia - ordo datus')
        _additas_nuntiare({})
        return list(portae), {}, {}, {}
    dilatae = {}
    if not plena:
        for n, causa in additae.items():
            if gradus.get(n) == 'fusio':
                dilatae[n] = causa
    _additas_nuntiare(dilatae)
    for n in ordo:
        if n in dilatae:
            print('porta debita DILATA ad fusionem: %s - %s' % (n, dilatae[n]))
    if dilatae:
        ordo = [n for n in ordo if n not in dilatae]
        ceterae = [p for p in ceterae
                   if (p if isinstance(p, str) else p[0]) not in dilatae]
    positio = dict((n, i) for i, n in enumerate(ordo))
    ceterae.sort(key=lambda p: positio[p if isinstance(p, str) else p[0]])
    # recepta viva (BEN87): eadem probatio ac _portas_currere (sana,
    # sigillum arboris idem) - omnes petitiones nominis receptae
    receptae_vivae = set()
    if recepta:
        petitiones = {}
        for p in ceterae:
            n, filtrum = (p, None) if isinstance(p, str) else p
            petitiones.setdefault(n, []).append(filtrum)
        for n, filtra in petitiones.items():
            vivae = [receptum_vivum(n, filtrum) for filtrum in filtra]
            if all(f is not None and f.sana for f in vivae):
                receptae_vivae.add(n)

    def _pars(g):
        return ', '.join('%s %s%s' % (n, ('(nova)' if sumptus[n] == '-' else
                                          '%d s' % ((int(sumptus[n]) + 500) // 1000)),
                                      ' [receptum]' if n in receptae_vivae else '')
                         for n in ordo if genera[n] == g) or '(nullae)'
    print('ordo portarum: praeiudicia: %s | probationes: %s'
          % (_pars('praeiudicium'), _pars('probatio')))
    currendae = [n for n in ordo if n not in receptae_vivae]
    notae = [int(sumptus[n]) for n in currendae if sumptus[n] != '-']
    secundae = (sum(notae) + 500) // 1000
    ignotae = len(currendae) - len(notae)
    print('aestimatio portarum: %d s%s%s%s%s' % (
        secundae, ', %d sine historia' % ignotae if ignotae else '',
        '; %d cum recepto vivo (~0 s)' % len(receptae_vivae)
        if receptae_vivae else '',
        '; dilatae ad fusionem: %d' % len(dilatae) if dilatae else '',
        ' (plena: gradus ambo)' if plena else ''))
    # plena (commissio plena, fusio_probare) gradus ambo vult: longa recte
    if secundae > AESTIMATIO_MONITUM and not plena:
        print('MONITUM: aestimatio portarum %d s > %d s (gradus-portarum'
              ' §II: commissio ~V min summum) - portae gradus commissionis'
              ' nimis multae aut lentae; annotatio gradus="fusio" consideranda'
              % (secundae, AESTIMATIO_MONITUM))
    return receptae + ceterae, genera, gradus, dilatae


def _debita_fusionis_scribere(h, dilatae):
    """DEBITUM RAMI (gradus-portarum T3): portae dilatae commissionis h
    in DEBITA_FUSIONIS_VIA (TSV: tempus, porta, commissio, causa)
    appenduntur - fusio_probare eas currit et purgat. Per arborem
    (build/ non commissum)."""
    if not dilatae:
        return
    os.makedirs(os.path.dirname(DEBITA_FUSIONIS_VIA), exist_ok=True)
    with open(DEBITA_FUSIONIS_VIA, 'a') as f:
        for n in sorted(dilatae):
            causa = re.sub(r'[\t\n]+', ' ', str(dilatae[n]))
            f.write('%d\t%s\t%s\t%s\n' % (int(time.time()), n, h, causa))
    print('debitum rami: %d portae dilatae ad fusionem (%s) - %s'
          % (len(dilatae), ', '.join(sorted(dilatae)), DEBITA_FUSIONIS_VIA))


def _debita_fusionis_purgare(h, virides):
    """DEBITUM SOLUTUM: porta gradus 'fusio' quam commissio h VIRIDEM
    TOTAM (sine filtro) cucurrit debitum rami suum solvit - lineae eius
    (commissionum priorum, quae in arbore iudicata insunt) delentur.
    fusio_probare portas ex diff rami TOTO iterum computat: purgatio
    indicem impactus et candidatos bisectionis acuit, numquam portam
    fusionis omittit."""
    nomina = set(virides or ())
    debita = debita_fusionis()
    solutae = [d for d in debita if d[1] in nomina]
    if not solutae:
        return
    manent = [d for d in debita if d[1] not in nomina]
    with open(DEBITA_FUSIONIS_VIA + '.novum', 'w') as f:
        for t, n, c, causa in manent:
            f.write('%d\t%s\t%s\t%s\n' % (t, n, c, causa))
    os.replace(DEBITA_FUSIONIS_VIA + '.novum', DEBITA_FUSIONIS_VIA)
    portae_solutae = sorted(set(d[1] for d in solutae))
    print('debitum rami solutum: %s (%d lineae; viridis in %s) - manent %d'
          % (', '.join(portae_solutae), len(solutae), h, len(manent)))


def debita_fusionis():
    """debita rami (gradus-portarum): [(tempus, porta, commissio,
    causa)] ex DEBITA_FUSIONIS_VIA; [] si nulla."""
    if not os.path.exists(DEBITA_FUSIONIS_VIA):
        return []
    fructus = []
    for linea in open(DEBITA_FUSIONIS_VIA).read().splitlines():
        f = linea.split('\t')
        if len(f) == 4:
            fructus.append((int(f[0]), f[1], f[2], f[3]))
    return fructus


def _instrumenta_portarum_sanare(binaria):
    """PRAEVOLATUS (circulus commissionis II T2): binaria arboris quae
    portae currentes currunt ('bin/x' - BINARIUM portae debitae) iudicantur
    et stala per bin/fabrica sanare IN ARBORE sanantur ANTE portas -
    numquam institutio (~/.bin): sanare bin/x actionem eius solam agit
    (FABRICA_AGIT, nectere solum). Conatus IV T1 canalis lectionum:
    briar-fumus post ~18 min portarum sanarum in praecondicione sua
    (bin/briar non recens, 4 s) cecidit. Fabrica ignota praeterit
    (candidati 'currit tools/x.c' -> bin/x). Sanatio fracta = SilvaError
    ante portas."""
    porta_binarii = {}
    for porta, bina in sorted(binaria.items()):
        for b, _ratio in bina:
            if b.startswith('bin/'):
                porta_binarii.setdefault(b, []).append(porta)
    if not porta_binarii or not os.path.exists(FABRICA_BIN):
        return
    r = _curre([FABRICA_BIN, 'iudicare', '-machina'] + sorted(porta_binarii))
    if r.returncode == 2:
        raise SilvaError('FABRICA (ante portas): instrumenta portarum'
                         ' iudicari non possunt (exitus 2) - nihil cursum,'
                         ' nihil commissum:\n%s'
                         % (r.stdout + r.stderr).strip()[-2000:])
    # FORTASSE (parcum 190VQB): binarium ipsum congruit sed producens
    # supra (capsula generata) non recens - olim 'RECENS', porta altera
    # capsulam regenerabat et binarium medio cursu stalum fiebat
    stala = [o[2] for o in _machina_legere(r.stdout)
             if o[0] == 'IUDICIUM' and len(o) >= 3
             and o[1] in ('STALUM', 'IGNOTUM', 'FORTASSE')
             and o[2] in porta_binarii]
    if not stala:
        print('instrumenta portarum: %d recentia' % len(porta_binarii))
        return
    r2 = _curre([FABRICA_BIN, 'sanare', '-machina'] + stala)
    if r2.returncode != 0:
        raise SilvaError('FABRICA (ante portas): instrumenta portarum'
                         ' sanari non potuerunt (%s, exitus %d) - nihil'
                         ' cursum, nihil commissum:\n%s'
                         % (', '.join(stala), r2.returncode,
                            (r2.stdout + r2.stderr).strip()[-2000:]))
    for b in stala:
        print('instrumentum sanatum: %s (portae: %s)'
              % (b, ', '.join(porta_binarii[b][:3])
                 + (' +%d' % (len(porta_binarii[b]) - 3)
                    if len(porta_binarii[b]) > 3 else '')))


# LINT LATINUS PRAEVIUS (fail-fast, Fran 2026-09-25): verba identificatorum
# ignota NOVA commissionem ad FINEM obstabant (uncus pre-commit, post
# portas omnes) aut per portam 'oratio' (debita, post petitas) - bis
# eodem die commissio post ~X minuta portarum viridium refutata est
# ('summare', 'mappatio'), dum lint ipse ~I s currit. Nunc ANTE portas,
# eadem functio quam uncus currit (tools/unci-git/lint_latinus.sh,
# UNCUS_LINT_VIAE = viae commissionis) - sedes veritatis una.
# Quae plagulae iudicantur: iudex lint_latinus (unitates.stml) quem
# lint_latinus.sh per tools/iudex_unitatum.sh rogat - nullus index viarum hic (spec unitates-codicis
# U4, 2026-10-15).


def lint_latinus_praevium(viae):
    """lint latinus uncI ante portas: (sana, relatio). Viae .c/.h/.m
    commissionis (iudex lint_latinus eas in uncO filtrat) -> sanatio
    indicis symbolorum + vocabula.sh -nova (arborem TOTAM iudicat).
    Nulla plagula C = (True, 'nihil iudicatum'). Apparatus fractus =
    (False, relatio) - clamat, ut uncus."""
    c = [v for v in viae if v.endswith(_SUFFIXA_C)]
    if not c:
        return True, ('lint latinus praevius: nulla plagula .c/.h/.m'
                      ' - nihil iudicatum')
    env = dict(os.environ, UNCUS_LINT_VIAE=' '.join(c))
    r = _curre(['bash', '-c',
                '. tools/unci-git/lint_latinus.sh && lint_latinus'],
               env=env)
    return r.returncode == 0, (r.stderr + r.stdout).strip()


# iudex fabricae (plan 1a T8 gradus III, Fran optio B): commissio
# artificia GENERATA quae viae eius tangunt iudicat (-plenus -tacta);
# STALUM/IGNOTUM obstat cum sanatione. Probationes FABRICA_BIN fingunt.
FABRICA_BIN = os.path.join(RADIX, 'bin', 'fabrica')
# forma ANTE iudicium (parcum …QGT1): sutura (probationes fictum ponunt)
FORMA_BIN = os.path.join(RADIX, 'tools', 'formare_viae.sh')


def _formam_praeparare(viae):
    """plagulas .c/.h viarum in arbore operis FORMARE ante lint,
    fabricam et portas (tools/formare_viae.sh - regulae eaedem ac uncus,
    sedes una). Olim uncus formabat POST iudicium: artificium generatum
    ex plagula reformata (amalgama silvae ex lib/xar.c, e5112e37) stalum
    committebatur. Nunc octeti iudicati = octeti commissi. Forma monet,
    numquam obstat; lineae scripti (FORMATA, monita) impressae."""
    formandae = [v for v in viae if v.endswith(('.c', '.h'))]
    if not formandae:
        return
    r = _curre([FORMA_BIN] + formandae)
    for linea in (r.stdout + r.stderr).splitlines():
        if linea.strip():
            print(linea)



def _stala_celeria():
    """bin/fabrica iudicare (celer, ~1.4 s): viae STALUM et lineae
    effusionis - status installatorum ante et post formam"""
    r = subprocess.run([FABRICA_BIN, 'iudicare', '-machina'], cwd=RADIX,
                       capture_output=True, text=True)
    ordines = _machina_legere(r.stdout)
    stala = set(o[2] for o in ordines
                if o[0] == 'IUDICIUM' and len(o) >= 3 and o[1] == 'STALUM')
    return stala, ordines


CONSILIUM_DIR = os.path.join(RADIX, 'build', 'consilium')


def _arbor_secundaria():
    """VERUM in arbore secundaria (git worktree): git-dir a git-common-dir
    differt. Politica consilii (consilium S3c): ibi nihil extra arborem
    scribitur"""
    partes = _curre(['git', 'rev-parse', '--git-dir',
                     '--git-common-dir']).stdout.split()
    if len(partes) != 2:
        return False
    return (os.path.realpath(os.path.join(RADIX, partes[0]))
            != os.path.realpath(os.path.join(RADIX, partes[1])))


def _attributum_consilii(v):
    """valor attributi inline in documento consilii: '"' recusatur (valor
    crudus; elementum attributi <@a=> id ferret - aedificator STML,
    desideratum ...F149VW)"""
    if '"' in v:
        raise SilvaError('consilium: valor cum \'"\' non scribitur: %s' % v)
    return v


def _consilium_regulae(secundaria):
    """regulae consiliorum commissionis (consilium S5c2): scriptura extra
    arborem - classis a LECTORE ex re inferta (domus '~/', externa
    absoluta), numquam hic computata - in arbore secundaria VETITA (S4),
    in principali ROGANDA: commissio numquam sponte extra arborem
    scribit. Prima congruens vincit: secundaria ante rogandam."""
    lineae = []
    if secundaria:
        lineae.append('  <regula titulus="arbor_secundaria" classis="domus"'
                      ' sententia="vetitum" causa="in arbore secundaria'
                      ' nihil extra arborem scribitur"/>')
    lineae.append('  <regula titulus="domus_roganda" classis="domus"'
                  ' sententia="rogandum" causa="scriptura in domo'
                  ' (institutio): Franus (bin/fabrica sanare installata in'
                  ' main)"/>')
    lineae.append('  <regula titulus="externa_roganda" classis="externa"'
                  ' sententia="rogandum" causa="scriptura extra arborem et'
                  ' domum: Franus"/>')
    return lineae


def _vestigia_sanandi(viae):
    """quae 'bin/fabrica sanare X' scribere potest, per X (parcum …AG7):
    exitus et vestigia DECLARATA ambitus eius et iudicum, a fabrica
    computata ('sanare -vestigium', lineae '<via>\t<exemplar>'; vocatio
    UNA - initium fabricae ~VI s). Defectus = SilvaError, numquam
    reditus tacitus ad bin/* build/* (consilium angustum = recusatio
    falsa, latum sine causa = custodia mortua)."""
    # extra arborem ('~', '/'): regulae consilii iudicant (domus VETITA
    # in arbore secundaria) - vestigium intra arborem eas non tangit
    viae = sorted(set(v for v in viae if not v.startswith(('~', '/'))))
    if not viae:
        return {}
    r = subprocess.run([FABRICA_BIN, 'sanare', '-vestigium'] + viae,
                       cwd=RADIX, capture_output=True, text=True)
    if r.returncode != 0:
        raise SilvaError('fabrica sanare -vestigium fractum (exitus %d; '
                         'bin/fabrica vetus? ./tools/fabrica_struere.sh): %s'
                         % (r.returncode, r.stderr.strip()[-400:]))
    vestigia = dict((v, []) for v in viae)
    for linea in r.stdout.splitlines():
        via, sep, exemplar = linea.partition('\t')
        if sep and via in vestigia:
            vestigia[via].append(exemplar)
    return vestigia


def _gradus_sanationis(x, auctor, legit=(), sequitur=(), alia=(),
                       declarata=()):
    """gradus 'sana X' cum MANDATO (consilium S5c2): iudex ipse
    (bin/fabrica) per tools/fabrica_struere.sh (in arbore, nihil
    instituit), ceteri per 'bin/fabrica sanare X'. Vestigium bin/* et
    build/* - sanatio praecondiciones suas (obiecta, capsulae, binaria
    arboris) ibi scribit; scriptura alibi (fons commissus, domus) per
    exsecutorem FRACTA nominatur. alia = exitus ceteri actionis (scribit
    et in vestigio). declarata = exemplaria ex _vestigia_sanandi (parcum
    …AG7): sanatio X praecondiciones et iudices stalos quoque sanat, qui
    extra bin/ build/ scribunt (silva/build ab tabulae_silvae) - eorum
    vestigia declarata vestigio gradus adduntur."""
    iudex = os.path.relpath(FABRICA_BIN, RADIX)
    argv = (['tools/fabrica_struere.sh'] if x == iudex
            else [iudex, 'sanare', x])
    lineae = ['  <gradus titulus="sana %s" genus="%s" auctor="%s">'
              % (_attributum_consilii(x), 'iudex' if x == iudex
                 else 'sanatio', auctor),
              '    <mandatum>' + ''.join('<argumentum valor="%s"/>'
                                         % _attributum_consilii(v)
                                         for v in argv) + '</mandatum>']
    for f in legit:
        lineae.append('    <effectus verbum="legere" res="%s"/>'
                      % _attributum_consilii(f))
    scripta = [x] + [_attributum_consilii(v) for v in alia if v != x]
    for v in scripta:
        lineae.append('    <effectus verbum="scribere" res="%s"'
                      ' cognitio="declaratum"/>' % v)
    exemplaria = ['bin/*', 'build/*']
    for v in ([v for v in scripta if not v.startswith(('bin/', 'build/'))]
              + [_attributum_consilii(v) for v in declarata]):
        if v not in exemplaria and not v.startswith(('bin/', 'build/')):
            exemplaria.append(v)
    for v in exemplaria:
        lineae.append('    <vestigium exemplar="%s"/>' % v)
    for t in sequitur:
        lineae.append('    <sequitur titulus="sana %s"/>' % t)
    lineae.append('  </gradus>')
    return lineae


def _consilium_formae(formatae, novae, secundaria):
    """documentum consilii (consilium.canon) pro forma quae artificia
    stala fecit (consilium S3c, S5c2): 'forma' iam ACTA est (factum - in
    consilio ut iudicium scripturas eius videat, numquam agitur); 'sana
    X' fontes formatos legit et X scribit, mandato suo. Iudex ipse
    (bin/fabrica) se sanare nequit ('iudex ipse non recens'): eius
    structura prima, ceterae eam sequuntur. Portae extra consilium
    (commissio eas postea currit, debitis suis)."""
    lineae = ['<consilium>'] + _consilium_regulae(secundaria)
    lineae.append('  <gradus titulus="forma" genus="formatio"'
                  ' auctor="commissio" factum="verum">')
    for f in formatae:
        lineae.append('    <effectus verbum="scribere" res="%s"/>'
                      % _attributum_consilii(f))
    lineae.append('  </gradus>')
    iudex = os.path.relpath(FABRICA_BIN, RADIX)
    declarata = _vestigia_sanandi(novae)
    for x in novae:
        lineae += _gradus_sanationis(
            x, 'forma', formatae,
            [iudex] if iudex in novae and x != iudex else [],
            declarata=declarata.get(x, ()))
    lineae.append('</consilium>')
    return '\n'.join(lineae) + '\n'


def _consilium_via(nomen):
    return os.path.join(CONSILIUM_DIR, nomen + '.stml')


def _consilium_iudicare(textus, nomen):
    """bin/fabrica consilium -machina super documentum (build/consilium/
    <nomen>.stml): (exitus, ordines machinae, via documenti) - iudicium
    solum, nihil agitur"""
    os.makedirs(CONSILIUM_DIR, exist_ok=True)
    via = _consilium_via(nomen)
    with open(via, 'w') as f:
        f.write(textus)
    r = subprocess.run([FABRICA_BIN, 'consilium', '-machina', via],
                       cwd=RADIX, capture_output=True, text=True)
    return r.returncode, _machina_legere(r.stdout) + _machina_legere(
        r.stderr), os.path.relpath(via, RADIX)


def _consilium_agere(textus, nomen):
    """consilium exsequi per 'bin/fabrica consilium -agere -machina'
    (consilium S5c2; olim undae in pythonica): iudicium, ordo, observatio,
    diarium omnia in C. Reddit (exitus, ordines ACTUS/EXTRA/SUMMA,
    stderr, via documenti). Exitus 0 omnia acta, 1 nihil actum
    (recusatio), 3 actum cum fractura, 2 illegibile."""
    os.makedirs(CONSILIUM_DIR, exist_ok=True)
    via = _consilium_via(nomen)
    with open(via, 'w') as f:
        f.write(textus)
    r = subprocess.run([FABRICA_BIN, 'consilium', '-agere', '-machina',
                        via], cwd=RADIX, capture_output=True, text=True)
    ordines = _machina_legere(r.stdout)
    # DOMUS ALIENA (parcum …QX6SQ0): mutatio in ~/ observata, a gradu non
    # notata, ubi regula domum vetat - nominatur, numquam obstat
    for o in ordines:
        if o[0] == 'MONITUM' and len(o) >= 3:
            print('MONITUM consilium: %s mutata dum "%s" currebat - arbor'
                  ' alia aut sessio alia? (non fractura: arbor secundaria'
                  ' in domo non scribit)' % (o[2], o[1]))
    return (r.returncode, ordines, r.stderr, os.path.relpath(via, RADIX))


def _consilium_acta(ordines):
    """gradus 'sana X' ACTI (non facti, non ex actis) ex ordinibus -agere:
    viae X"""
    return [o[2][len('sana '):] for o in ordines
            if o[0] == 'ACTUS' and len(o) >= 7 and o[3] == 'ACTUM'
            and o[2].startswith('sana ')]


def _consilium_fracturae(ordines, stderr):
    """causae consilii non acti aut fracti, lineae legibiles"""
    lineae = ['  %s %s: %s' % (o[2], o[3], o[6]) for o in ordines
              if o[0] == 'ACTUS' and len(o) >= 7 and o[3] != 'ACTUM']
    lineae += ['  EXTRA %s %s' % (o[1], o[2]) for o in ordines
               if o[0] == 'EXTRA' and len(o) >= 3]
    lineae += ['  MONITUM %s %s (non fractura)' % (o[1], o[2])
               for o in ordines if o[0] == 'MONITUM' and len(o) >= 3]
    lineae += ['  ' + l for l in stderr.splitlines()
               if l.strip() and not l.startswith('  agitur ')]
    return '\n'.join(lineae)


def _formam_custodire(viae, sine_fabrica=None):
    """forma (…QGT1) cum CUSTODIA INSTALLATORUM (parcum …ET4262):
    artificium RECENS ante formam, STALUM post eam = forma fontes eius
    post aedificationem rescripsit. Bis 2026-10-02 bin/fabrica: porta
    fabrica-fumus (casus VI) post ~2 min fracta, causa in actis sepulta.
    Nunc obstat STATIM cum sanatione - nihil cursum. Iudicium celer ante
    formam (solum si .c/.h in viis) et post (solum si forma aliquid
    mutavit). Stalum iam ante formam non a forma factum: non obstat hic.
    sine_fabrica et bin/fabrica absens custodiam omittunt."""
    formandae = [v for v in viae if v.endswith(('.c', '.h'))]
    custodia = (bool(formandae) and sine_fabrica is None
                and os.path.exists(FABRICA_BIN))
    if custodia:
        ante_stala, _ = _stala_celeria()
        ante_sigilla = _sigilla_viarum(formandae)
    _formam_praeparare(viae)
    if not custodia or _sigilla_viarum(formandae) == ante_sigilla:
        return
    post_sigilla = _sigilla_viarum(formandae)
    post_stala, ordines = _stala_celeria()
    novae = sorted(post_stala - ante_stala)
    if not novae:
        return
    # CONSILIUM (consilium S3c, S5c2): forma artificia stala fecit -
    # consilium sanationis proponitur et per 'bin/fabrica consilium
    # -agere' iudicatur, exsequitur, observatur (diarium build/consilium/
    # acta/forma.tsv); olim semper recusabat
    formatae = [v for v in formandae if post_sigilla[v] != ante_sigilla[v]]
    rc, acta, stderr, via = _consilium_agere(
        _consilium_formae(formatae, novae, _arbor_secundaria()), 'forma')
    if rc == 1 or rc == 2:
        sanatio = _machina_humana([o for o in ordines if o[0] == 'SANANDA'])
        raise SilvaError(
            'FORMA artificia stala fecit (%s): forma fontes eorum post'
            ' aedificationem rescripsit, et consilium sanationis (%s) sine'
            ' iudicio exsequi NON licet:\n%s\nNihil cursum, nihil'
            ' commissum. Aedifica iterum (fontes iam formati) et committe'
            ' iterum:\n%s'
            % (', '.join(novae), via, _consilium_fracturae(acta, stderr),
               '\n'.join(sanatio) or '  bin/fabrica sanare installata'))
    if rc != 0:
        raise SilvaError('FORMA: consilium sanationis (%s) fractum - nihil'
                         ' cursum:\n%s' % (via, _consilium_fracturae(
                             acta, stderr)))
    sanatae = _consilium_acta(acta)
    restant = sorted(set(novae) & _stala_celeria()[0])
    if restant:
        raise SilvaError('FORMA: post consilium (%s) adhuc stala: %s -'
                         ' nihil cursum' % (via, ', '.join(restant)))
    print('forma: %d artificia stala per consilium in arbore sanata (%s;'
          ' %s)' % (len(sanatae), ', '.join(sanatae), via))

def _viae_commissae(viae):
    """viae (ex 'viae') quas git sequitur (ls-files) - fabricae ante
    portas: artificium stalum NON commissum (build/, ~/.bin) commissionem
    non obstat (fabrica 1b T7). Probationes substituunt VIAE_COMMISSAE."""
    if not viae:
        return set()
    r = subprocess.run(['git', 'ls-files', '-z', '--'] + list(viae),
                       cwd=RADIX, capture_output=True, text=True)
    return set(x for x in r.stdout.split('\0') if x)


VIAE_COMMISSAE = _viae_commissae


# UNCUS PRAEVIUS (circulus commissionis II T3): uncus pre-commit ipse
# (examen .c/.m, diagnostica .sh/.css) in viis commissionis ANTE portas -
# olim solum in 'git commit', POST portas omnes (REICE ibi = cursus totus
# perditus). UNCUS_VIAE + UNCUS_CRIBRUM=1: eadem cribra ac via git,
# regulae in uno sede (tools/unci-git/pre-commit). Uncus in 'git commit'
# manet - receptaculum pro 'git commit' nudo.
UNCUS_PRAECOMMISSIONIS = os.path.join(RADIX, 'tools', 'unci-git', 'pre-commit')


def _uncum_praevium_exigere(viae):
    """uncum pre-commit in viis commissionis (.c .m .sh .css exstantibus)
    currere; exitus non 0 = SilvaError ante portas cum effusione uncI."""
    eligendae = [_via_normata(v) for v in viae
                 if v.endswith(('.c', '.m', '.sh', '.css'))
                 and os.path.exists(_absoluta(v))]
    if not eligendae:
        return
    env = dict(os.environ, UNCUS_VIAE=' '.join(eligendae), UNCUS_CRIBRUM='1')
    r = subprocess.run([UNCUS_PRAECOMMISSIONIS], cwd=RADIX, env=env,
                       capture_output=True, text=True)
    textus = (r.stdout + r.stderr).strip()
    if r.returncode != 0:
        raise SilvaError('UNCUS (ante portas): examen/diagnostica obstant -'
                         ' nihil cursum, nihil commissum:\n%s'
                         % textus[-3000:])
    summae = [l for l in textus.splitlines()
              if l.startswith(('examen (pre-commit):', 'diagnostica (pre-commit):'))]
    print('uncus (ante portas): %s' % ('; '.join(summae[-2:]) or 'sanus'))


# IUDICES SANABILES (circulus commissionis P3): iudex stalus fabricae
# (binarium domus quod iudicat) per struere.sh SUUM sanatur - aedificatio
# in bin/ arboris, numquam institutio. Tabula hic, non recipe impressa
# (SANANDA): commissio nihil currit quod effusio ei dicat.
IUDICES_STRUERE = {
    'fabrica': ['./tools/fabrica_struere.sh'],
    'compilator': ['./tools/compilator_struere.sh'],
    'aedilis': ['./tools/aedilis_struere.sh'],
}


def _consilium_producentium(malae):
    """CONSILIUM PRODUCENTIUM (consilium S3d, S5c2): artificia commissa
    IGNOTA aut FORTASSE quia producens SUPRA stalus est - e.g.
    bin/natura_canones post caput eius mutatum: generator 'bin/
    natura_canones STALUS' recusat. Facta ex fabrica ipsa ('sanare
    -siccum -machina': SANATIO, EXITUS, UNDA - ordo dependentiae eius);
    candidati = actiones agendae quarum exitus NULLUS commissus est.
    Actiones artificia commissa scribentes in consilio NON sunt: iudicium
    iteratum eas RECENS dicit si octeti idem manent, aliter recusatio
    antiqua valet (additio tacita committendorum vetita).
    POLITICA ELIGIT (S5c2): consilium candidatorum omnium iudicatur; gradus
    quibus sententia non LICET (scriptura extra arborem - classis a
    lectore inferta) omittuntur, consilium reliquorum redditur. Pythonica
    vias non classificat. Reddit textum documenti aut None."""
    r = subprocess.run([FABRICA_BIN, 'sanare', '-siccum', '-machina']
                       + list(malae), cwd=RADIX, capture_output=True,
                       text=True)
    ordines = _machina_legere(r.stdout)
    agendae = [o[2] for o in ordines
               if o[0] == 'SANATIO' and len(o) >= 3 and o[1] == 'AGENDUM']
    exitus = {}
    for o in ordines:
        if o[0] == 'EXITUS' and len(o) >= 3:
            exitus.setdefault(o[1], []).append(o[2])
    unda = dict((o[2], int(o[1])) for o in ordines
                if o[0] == 'UNDA' and len(o) >= 3)
    omnes = sorted(set(v for a in agendae for v in exitus.get(a, [])))
    commissa = VIAE_COMMISSAE(omnes) if omnes else set()
    candidati = [a for a in agendae if exitus.get(a)
                 and not any(v in commissa for v in exitus[a])]
    if not candidati:
        return None
    iudex = os.path.relpath(FABRICA_BIN, RADIX)
    titulus = dict((a, iudex if iudex in exitus[a] else exitus[a][0])
                   for a in candidati)
    secundaria = _arbor_secundaria()
    declarata = _vestigia_sanandi([titulus[a] for a in candidati])

    def documentum(producentes):
        lineae = ['<consilium>'] + _consilium_regulae(secundaria)
        for a in sorted(producentes, key=lambda x: (unda.get(x, 0), x)):
            # ordo fabricae (undae) servatur: prior unda prius
            lineae += _gradus_sanationis(
                titulus[a], 'fabrica:%s' % a, (),
                [titulus[b] for b in producentes
                 if unda.get(b, 0) < unda.get(a, 0)], exitus[a],
                declarata=declarata.get(titulus[a], ()))
        lineae.append('</consilium>')
        return '\n'.join(lineae) + '\n'

    _, iudicium, _ = _consilium_iudicare(documentum(candidati),
                                         'producentes_omnes')
    vetiti = set(o[1] for o in iudicium if o[0] == 'IUDICIUM' and len(o) >= 5
                 and o[4] != 'LICET')
    producentes = [a for a in candidati
                   if 'sana %s' % titulus[a] not in vetiti]
    if not producentes:
        return None
    return documentum(producentes)


def _fabricam_exigere(viae, sine_fabrica=None, _sanati=(), _regenerata=False,
                      _producentes=False):
    """bin/fabrica iudicare -plenus -tacta VIAE ante portas. exitus 0 =
    pergit; 1 = artificium generatum tactum STALUM/IGNOTUM - SilvaError
    cum lineis et sanatione; 2 = iudicare nequit (sera tenetur,
    declarationes fractae) - SilvaError. bin/fabrica deest = MONITUM
    (clonus recens), non obstat. sine_fabrica='<causa>' omittit (causa
    impressa); vacua = SilvaError. Iudices stali et sanabiles
    (IUDICES_STRUERE) sanantur ('iudex sanatus: X') et iudicium iteratur
    USQUE AD PUNCTUM FIXUM (circulus commissionis II T1): fabrica sanata
    aedilem stalum nominare potest (T1 canalis lectionum, conatus 1) -
    olim SEMEL tantum, deinde recusatio. _sanati = iudices iam sanati in
    hac vocatione: iudex sanatus qui ADHUC stalus est = SilvaError (struere
    non sanat - limes circuli); struere fractum = SilvaError."""
    if sine_fabrica is not None:
        if not str(sine_fabrica).strip():
            raise SilvaError('sine_fabrica causam poscit: cur iudicium'
                             ' fabricae omittitur? - nihil cursum')
        print('fabrica OMISSA: %s' % sine_fabrica)
        return
    if not os.path.exists(FABRICA_BIN):
        print('MONITUM: bin/fabrica deest - artificia generata tacta non'
              ' iudicata (./tools/fabrica_struere.sh)')
        return
    print('fabrica iudicat artificia generata tacta (%d viae)...' % len(viae))
    r = subprocess.run([FABRICA_BIN, 'iudicare', '-plenus', '-tacta',
                        '-machina'] + list(viae),
                       cwd=RADIX, capture_output=True, text=True)
    ordines = [o for o in _machina_legere(r.stdout) if o[0] != 'ORPHANUM']
    # lineae legibiles (nuntii) + lineae non-machinae et errata stderr
    # (exitus 2) ut sunt
    lineae = (_machina_humana(ordines)
              + [l for l in r.stdout.splitlines()
                 if l and not (l.split('\t')[0].isupper()
                               and l.split('\t')[0].isalpha() and '\t' in l)]
              + [l for l in r.stderr.splitlines() if l])
    # CUSTODIA MEMORABILIUM (2026-11-11): actio memorabilis cuius
    # regeneratio legit quod ingressus declarati non tegunt - fabrica
    # 'RECENS' cum causa 'MEMORIA NEGATA' et exitu 0 reddit; porta
    # generata (generata_iudicare.sh) eam FRACTAM nominat, commissio olim
    # tacite transibat (rubedo post duas commissiones inventa). Declaratio
    # fracta obstat etiam si artificium non commissum est (build/).
    negatae = [o for o in ordines
               if o[0] == 'IUDICIUM' and len(o) >= 4
               and o[3].startswith('MEMORIA NEGATA')]
    if negatae:
        raise SilvaError(
            'FABRICA (ante portas): DECLARATIO FRACTA - actio memorabilis'
            ' legit quod ingressus eius non declarant; nihil cursum, nihil'
            ' commissum:\n  %s\nDeclara <ingressus> in aedificatio.stml'
            ' actionis (aut lectionem tolle); porta generata idem iudicat.'
            % '\n  '.join('%s - %s' % (o[2], o[3]) for o in negatae))
    if r.returncode == 0:
        print(lineae[-1] if lineae else 'fabrica: sana')
        return
    # STADIUM IUDICUM (fabrica-6 T3): iudex stalus (bin/compilator,
    # bin/aedilis - non commissi) artificia tacta NON IUDICATA reddit;
    # regula 'non commissa non obstant' hic NIHIL iudicatum transmitteret
    recusata = [o for o in ordines
                if o[0] == 'IUDICIUM' and len(o) >= 4
                and o[1] == 'NON IUDICATUM' and o[3].startswith('iudex ')]
    iudices = sorted(set(
        m.group(1) for m in (re.match(r'iudex (\S+) non recens', o[3])
                             for o in recusata) if m))
    if (recusata and iudices
            and all(i in IUDICES_STRUERE for i in iudices)
            and not any(i in _sanati for i in iudices)):
        for i in iudices:
            r2 = _curre(list(IUDICES_STRUERE[i]))
            if r2.returncode != 0:
                raise SilvaError(
                    'FABRICA (ante portas): iudex %s sanari non potuit (%s'
                    ' rc=%d) - nihil cursum, nihil commissum:\n%s'
                    % (i, ' '.join(IUDICES_STRUERE[i]), r2.returncode,
                       (r2.stdout + r2.stderr).strip()[-2000:]))
            print('iudex sanatus: %s (%s)' % (i, ' '.join(IUDICES_STRUERE[i])))
        return _fabricam_exigere(viae, sine_fabrica,
                                 _sanati=tuple(_sanati) + tuple(iudices),
                                 _regenerata=_regenerata,
                                 _producentes=_producentes)
    if recusata:
        raise SilvaError(
            'FABRICA (ante portas): stadium iudicum - artificia tacta NON'
            ' iudicata, nihil cursum, nihil commissum:\n  %s\nSana iudicem'
            ' (linea supra: "sana X prius") et committe iterum.'
            % '\n  '.join(lineae[-40:]))
    # 1b T7: regeneratio etiam artificia in build/ iudicat (capsulae,
    # corpus) - commissio de COMMISSIS solis iudicat; stala non commissa
    # nominantur, non obstant (sanare ea sanat)
    if r.returncode == 1:
        # FORTASSE (parcum 190VQB): producens supra non recens - ut
        # stalum tractatur (sanare producentem ordine prius sanat)
        malae = [o[2] for o in ordines
                 if o[0] == 'IUDICIUM' and len(o) >= 3
                 and o[1] in ('STALUM', 'IGNOTUM', 'FORTASSE')]
        # REGENERATIO IN COMMISSIONE (circulus commissionis II T3, Fran
        # 2026-10-14 (a)): artificium generatum commissum et stalum quod
        # INTER VIAS commissionis est regeneratur (bytes quos vocans
        # proxime committeret; porta generata eos adhuc iudicat) - semel;
        # commissum EXTRA vias recusatur ut antea (additio tacita mutaret
        # quod committitur). Conatus II T1 canalis lectionum: formator
        # commissionis fontes post amalgamare mutavit.
        commissae = VIAE_COMMISSAE(malae) if malae else set()
        in_viis = set(_via_normata(v) for v in viae)
        regenerandae = [m for m in malae if m in commissae]
        if (regenerandae and not _regenerata
                and all(m in in_viis for m in regenerandae)):
            r3 = _curre([FABRICA_BIN, 'sanare', '-machina'] + regenerandae)
            if r3.returncode != 0:
                raise SilvaError(
                    'FABRICA (ante portas): artificia commissionis regenerari'
                    ' non potuerunt (%s, exitus %d) - nihil cursum, nihil'
                    ' commissum:\n%s'
                    % (', '.join(regenerandae), r3.returncode,
                       (r3.stdout + r3.stderr).strip()[-2000:]))
            for m in regenerandae:
                print('regeneratum (in commissione): %s' % m)
            # _sanati PURGATI: regeneratio ingressus iudicis mutare potest
            # (amalgama silvae in clausura bin/fabrica - commissio
            # lexationis pigrae 2026-10-15: fabrica sanata, silva.c
            # regeneratum, fabrica iterum stala -> 'sana fabrica prius').
            # Terminatio manet: regeneratio semel (_regenerata).
            return _fabricam_exigere(viae, sine_fabrica, (),
                                     _regenerata=True,
                                     _producentes=_producentes)
        if malae and not commissae:
            print('fabrica: %d artificia NON commissa non recentia (%s) -'
                  ' commissionem non obstant; bin/fabrica sanare ea sanat'
                  % (len(malae), ', '.join(malae[:3])
                     + (' +%d' % (len(malae) - 3) if len(malae) > 3 else '')))
            return
    # ULTIMUM ANTE RECUSATIONEM (consilium S3d): producentes stali supra
    # artificia commissa - consilium sanationis in arbore, deinde iudicium
    # iterum; regulae priores (regeneratio inter vias, non commissa)
    # intactae manent
    if r.returncode == 1:
        malae = [o[2] for o in ordines
                 if o[0] == 'IUDICIUM' and len(o) >= 3
                 and o[1] in ('STALUM', 'IGNOTUM', 'FORTASSE')]
        commissae = VIAE_COMMISSAE(malae) if malae else set()
        if malae and commissae and not _producentes:
            consilium = _consilium_producentium(malae)
            if consilium is not None:
                rc_c, acta_c, err_c, via_c = _consilium_agere(
                    consilium, 'producentes')
                if rc_c != 0:
                    raise SilvaError(
                        'FABRICA (ante portas): producentes stali, sed'
                        ' consilium sanationis (%s) %s - nihil cursum:\n%s'
                        % (via_c, 'sine iudicio exsequi NON licet'
                           if rc_c in (1, 2) else 'fractum',
                           _consilium_fracturae(acta_c, err_c)))
                sanatae = _consilium_acta(acta_c)
                print('fabrica: producentes stali per consilium in arbore'
                      ' sanati (%s; %s)' % (', '.join(sanatae), via_c))
                return _fabricam_exigere(viae, sine_fabrica, (),
                                         _regenerata=_regenerata,
                                         _producentes=True)
    genus = ('artificia generata tacta NON recentia' if r.returncode == 1
             else 'iudicare nequit (exitus %d)' % r.returncode)
    raise SilvaError(
        'FABRICA (ante portas): %s - nihil cursum, nihil commissum.\n  %s\n'
        'Sana (ordo SANATIO supra) et regenerata committe, aut'
        " sine_fabrica='<causa>'." % (genus, '\n  '.join(lineae[-40:])))


def notae_convertibilium(viae):
    """LINT 5 (credo II T8): suitae VETERES tactae (probationes/probatio_*.c
    cum credo_aperire, sine credo_suitam_currere) quas
    tools/credo_convertere.py vertere potest - lineae notae, NUMQUAM
    obstaculum (migratio incrementalis: suita convertitur cum tangitur).
    Recusatio converteris tacet (forma non mechanica = fixura manu)."""
    lineae = []
    for via in viae:
        if not re.search(r'(?:^|/)probationes/probatio_[^/]+\.c$', via):
            continue
        plena = _absoluta(via)
        if not os.path.exists(plena):
            continue
        textus = open(plena, errors='replace').read()
        if 'credo_suitam_currere' in textus or 'credo_aperire' not in textus:
            continue
        try:
            r = _curre([sys.executable, 'tools/credo_convertere.py',
                        '-probare', via])
        except Exception:
            continue
        if r.returncode == 0:
            m = re.search(r'\(forma (\w), sectiones (\d+)\)', r.stdout)
            lineae.append('nota: %s convertibilis%s - ./tools/'
                          'credo_convertere.py %s (credo v2: sectiones)'
                          % (via, ' (forma %s, %s sectiones)' % m.groups()
                             if m else '', via))
    return lineae


def _lint_praevium_exigere(viae):
    sana, relatio = lint_latinus_praevium(viae)
    if not sana:
        raise SilvaError(
            'LINT LATINUS PRAEVIUS (ante portas - uncus idem ad'
            ' commissionem obstaret) - nihil cursum, nihil commissum:\n'
            + relatio)


class PortaeFractae(SilvaError):
    """_portas_currere(pergere=True): probationes rubrae OMNES collectae
    (fractae = [(nomen, Receptum, via_actorum)]) - fusio eas cum
    commissionibus debentibus in tabula una nominat."""

    def __init__(self, nuntius, fractae):
        SilvaError.__init__(self, nuntius)
        self.fractae = fractae


def _portas_currere(portae, genera, viae, recepta=True, pergere=False):
    """PORTAE CURRUNTUR (ex commissio, gradus-portarum T4: commissio et
    fusio_probare communes): praeiudicia OMNIA currunt, fracturae SIMUL
    nominantur ante probationem primam (probationes ab eis pendent - ergo
    semper sistunt); probatio fracta sistit (SilvaError) - nisi pergere:
    TEMPUS FUSIONIS (desideratum …CECATG, Franus 2026-10-15) probationes
    omnes currunt etiam post rubram, fractae in fine SIMUL nominantur
    (PortaeFractae) - cyclus longus non perditur per singulum vitium.
    Receptum vivum sanum non iterum currit; porta rancida cum plagulis
    viarum mutatis = SilvaError statim (etiam pergens: verdictum de alia
    versione). Reddit nomina portarum viridium TOTARUM (sine filtro) -
    debitum rami earum purgabile."""
    ante = _sigilla_viarum(viae)
    umbra = _umbram_incipere(portae, pergere)
    virides = []
    fractae_prob = []
    # praeiudicia (circulus commissionis II T5): OMNIA currunt, fracturae
    # colliguntur et SIMUL nominantur ante probationem primam; probatio
    # fracta sistit ut antea
    fractae_prae = []

    def _praeiudicia_exigere():
        if fractae_prae:
            raise SilvaError(
                'praeiudicia non sana (%d) - nihil cursum ultra, nihil'
                ' commissum:\n%s' % (len(fractae_prae), '\n'.join(
                    '  %s (%s, rc=%d) - acta: %s%s' % (n, ff.compendium, ff.rc,
                                                      va, relatio_fracturarum(ff.fracturae))
                    for n, ff, va in fractae_prae)))
    for p in portae:
        est_prae = (genera.get(p if isinstance(p, str) else p[0])
                    == 'praeiudicium')
        if not est_prae:
            _praeiudicia_exigere()
        if isinstance(p, str) and p.endswith('.json'):
            f = receptum_validum(p, viae)      # porta ex umbra
            nomen = f.nomen + ' (receptum)'
            filtrum = receptum_legere(p).filtrum
        else:
            nomen, filtrum = (p, None) if isinstance(p, str) else p
            if filtrum is None:
                _umbram_ante(umbra, nomen)
            initium_umbrae = time.time()
            f = receptum_vivum(nomen, filtrum) if recepta else None
            cursa = not (f is not None and f.sana)
            translata = (_translatio_activa(umbra, nomen)
                         if cursa and filtrum is None else None)
            if f is not None and f.sana:
                print('porta %s: %s - non iterum cursa' % (nomen, f.compendium))
            elif translata is not None:
                f, cursa = translata, False
                print('porta %s: %s - non iterum cursa (translatio, scopus'
                      ' a)' % (nomen, f.compendium))
            else:
                audita = filtrum is None and _auditum_commissionis(nomen)
                f = porta(nomen, filtrum, auditus=True if audita else None)
                if audita and f.sana:
                    print('porta %s: %s - auditus (I ex %s)'
                          % (nomen, f.compendium, os.environ.get(
                              'FABRICA_AUDITUS_COMMISSIONIS',
                              AUDITUS_COMMISSIONIS)))
                if f.sana and '[transitus servatus' in f.compendium:
                    # actio iudicium (fabrica spec 3 T6): vestigium idem
                    print('porta %s: %s - non iterum cursa (digestum idem)'
                          % (nomen, f.compendium))
                if f.rancida:
                    post = _sigilla_viarum(viae)
                    mutatae = [v for v in viae if post[v] != ante[v]]
                    if mutatae:
                        raise SilvaError(
                            'porta %s: plagulae commissionis mutatae DUM'
                            ' porta currebat (%s) - verdictum de alia'
                            ' versione; nihil commissum'
                            % (nomen, ', '.join(mutatae[:5])))
                    print('porta %s: arbor mutata dum currebat (plagulae'
                          ' commissionis intactae - cetera libera);'
                          ' receptum non valet' % nomen)
            if filtrum is None:
                _umbram_post(umbra, nomen, f, time.time() - initium_umbrae,
                             cursa)
        if not f.sana:
            # acta portae foris currentis nusquam servata erant: fractura
            # sine causa visibili (2026-09-03, porta pythonica sub md)
            os.makedirs(PORTAE_DIR, exist_ok=True)
            via_acta = os.path.join(PORTAE_DIR, re.sub(r'[^A-Za-z0-9_.-]+', '_', nomen)
                                    + '.fracta.acta')
            with open(via_acta, 'w') as fa:
                fa.write(f.acta or '')
            if est_prae:
                print('praeiudicium %s NON sanum (%s) - cetera praeiudicia'
                      ' currunt' % (nomen, f.compendium))
                fractae_prae.append((nomen, f, via_acta))
                continue
            if pergere:
                print('porta %s FRACTA (%s, rc=%d) - fusio pergit (portae'
                      ' ceterae currunt; fractae in fine nominantur)'
                      % (nomen, f.compendium, f.rc))
                fractae_prob.append((nomen, f, via_acta))
                continue
            raise SilvaError('porta %s non sana (%s, rc=%d) - nihil'
                             ' commissum; acta: %s%s'
                             % (nomen, f.compendium, f.rc, via_acta,
                                relatio_fracturarum(f.fracturae)))
        if filtrum is None:
            virides.append(f.nomen)
    _praeiudicia_exigere()
    if fractae_prob:
        raise PortaeFractae(
            '%d probationes non sanae (pergens - omnes cursae):\n%s'
            % (len(fractae_prob), '\n'.join(
                '  %s non sana (%s, rc=%d) - acta: %s%s'
                % (n, ff.compendium, ff.rc, va,
                   relatio_fracturarum(ff.fracturae))
                for n, ff, va in fractae_prob)), fractae_prob)
    return virides


@_cursu_notatum(lambda *a, **k: 'commissio',
                lambda h: (0, 'commissum %s' % h), 'commissio')
def commissio(nuntius, viae, portae=(), verificare=True, recepta=True,
              opus=None, actor='claude', sine_debitis=None,
              sine_fabrica=None, excusatae=None, _debitae_additae=False,
              _fabrica_facta=False, plena=False, _dilatae=None,
              interventio=None, budget=None):
    """gate, deinde commissio - uno vocamine, in Pythone (crusta 'set -e'
    non honorat; pipestatus fallit). portae: nomina aut (nomen,
    filtrum) aut via recepti umbrae (.json); OMNES sanae esse debent
    (cucurrit ET rc 0) aliter SilvaError et nihil commissum. Porta
    nominata cum RECEPTO VIVO sano (sigillum arboris idem ac in cursu
    priore per porta()/planta()/commissionem fractam) NON iterum
    currit - linea 'non iterum cursa' imprimitur; recepta=False =
    omnes currunt. Porta rancida (arbor mutata dum currebat): plagula
    commissionis ulla mutata = refusio nominata; aliter monitum et
    verdictum accipitur (cetera libera, ut in umbra photographica).
    Viae explicitae solae (numquam -A); VETITAE (plagulae Frani in
    cursu) refutantur. verificare=False = --no-verify (commissiones
    formae solae). Reddit hash brevem; recepta viva omnia post
    commissionem deleta (HEAD mutatum = sigilla rancida).
    opus=ID: OPUS tabularii quod haec commissio PERFICIT. ANTE portas
    praeiudicatur (exstat, genus opus, status pendens|susceptum);
    POST commissionem successam 'effectus' + status 'perfectum' per
    viam frigidam scribuntur (actor). Clausura fracta = SilvaOpusError
    cum .hash - commissum STAT, numquam iterandum.
    interventio='titulus' [budget='B3'] (budget B9): commissum ut
    mutationem perficientiae notat (mensor interventio notare, sha
    plenum) - cohortes ('mensor quaestio cohortes titulus=X') eo
    dividuntur. ANTE portas praeiudicatur (titulus, bin/mensor); nota
    fracta = SilvaInterventioError cum .hash, POST clausuram operis.
    CAUSAE PRAEVIAE OMNES SIMUL (viae vetitae OMNES + opus), ne
    vocans unam sanet et altera statim obstetur.
    PORTAE DEBITAE (project-specs/portae-debitae-spec.md): portae quas
    viae debent (portae_debitae) petitis ADDUNTUR et CURRUNT, linea una
    cum causa; manu debitae nominantur. sine_debitis='<causa>' eas
    omittit (causa impressa; vacua = causa praevia); excusatae={porta:
    causa} singulas omittit, ceterae adduntur. _debitae_additae:
    commissio_umbra eas iam addidit. FABRICA (T8): post lint, ante
    portas, bin/fabrica iudicat artificia generata a viis tacta
    (_fabricam_exigere); sine_fabrica='<causa>' omittit;
    _fabrica_facta: commissio_umbra id iam fecit.
    GRADUS (project-specs/gradus-portarum-spec.md §II): portae debitae
    ADDITAE gradus 'fusio' non currunt sed DILATANTUR ('porta debita
    DILATA ad fusionem') et post commissionem debitum rami fiunt
    (debita_fusionis); petitae semper currunt; plena=True omnes currit
    (mores ante 2026-10-15). _dilatae: commissio_umbra iam divisit.
    Porta viridis tota (sine filtro) debitum rami suum SOLVIT post
    commissionem (_debita_fusionis_purgare)."""
    causae = []
    for v in viae:
        if v in VETITAE:
            causae.append('via VETITA commissioni: %s - plagula Frani in'
                          ' cursu (c89-formatted): Fran ipse eam committit,'
                          ' numquam agens - e viis remove' % v)
    if opus:
        causae.extend(opus_praeiudicare(opus))
    causae.extend(interventio_praeiudicare(interventio, budget))
    if sine_debitis is not None and not str(sine_debitis).strip():
        causae.append('sine_debitis causam poscit (ut --no-verify): cur'
                      ' portae debitae omittuntur? - nihil cursum')
    causae.extend(_excusatas_praeiudicare(excusatae, portae, sine_debitis))
    if causae:
        raise SilvaError(
            causae[0] if len(causae) == 1 else
            'commissio RECUSATA (%d causae) - nihil cursum, nihil'
            ' commissum:\n  %s' % (len(causae), '\n  '.join(
                '%d. %s' % (k + 1, c) for k, c in enumerate(causae))))
    if verificare:
        with _phasis('forma'):
            _formam_custodire(viae, sine_fabrica)
        with _phasis('lint'):
            _lint_praevium_exigere(viae)
        for nota in notae_convertibilium(viae):
            print(nota)
    if not _fabrica_facta:
        with _phasis('fabrica'):
            _fabricam_exigere(viae, sine_fabrica)
    if verificare:
        with _phasis('unci'):
            _uncum_praevium_exigere(viae)
    if sine_debitis is not None:
        print('portae debitae OMISSAE: %s' % sine_debitis)
    binaria, additae = None, {}
    if sine_debitis is None and not _debitae_additae:
        binaria = {}
        with _phasis('portae debitae'):
            portae = _portae_debitas_addere(viae, portae, excusatae,
                                            binaria_out=binaria,
                                            additae_out=additae)
    with _phasis('ordo portarum'):
        portae, genera, _gradus, dilatae = _portas_ordinare(
            portae, additae, plena, recepta)
    # consilium (colloquia T8c): portae debitae - 'stadium x ex y'
    _factum_notare('consilium.portae', len(portae), 'portae')
    dilatae = {**(_dilatae or {}), **dilatae}
    if binaria is not None:
        with _phasis('instrumenta portarum'):
            _instrumenta_portarum_sanare(dict(
                (n, b) for n, b in binaria.items() if n not in dilatae))
    virides = _portas_currere(portae, genera, viae, recepta)
    # renominationes/deletiones per git mv/rm iam in indice: via absens
    # in disco licet si deletio eius in indice stat (viae NOVAE dantur)
    deletae = set(_curre(['git', 'diff', '--cached', '--name-only',
                          '--no-renames', '--diff-filter=D']).stdout.split())
    # deletio in indice + plagula IGNORATA in disco = 'git rm --cached'
    # (via e repositorio remota, plagula manet): non iterum additur
    # (2026-10-08: annales extra arborem - 'git add' viam ignoratam
    # recusabat POST portas omnes). Deleta sed non ignorata in disco =
    # contentum novum, additur ut olim.
    addendae = []
    for v in viae:
        if v in deletae and (
                not os.path.exists(_absoluta(v))
                or _curre(['git', 'check-ignore', '-q', '--no-index',
                           '--', v]).returncode == 0):
            continue
        if os.path.exists(_absoluta(v)):
            addendae.append(v)
        else:
            raise SilvaError('via nec in disco nec deleta in indice: %s' % v)
    if addendae:
        r = _curre(['git', 'add', '--'] + addendae)
        if r.returncode != 0:
            raise SilvaError('git add: %s' % r.stderr.strip())
    args = ['git', 'commit', '-q']
    if not verificare:
        args.append('--no-verify')
    args += ['-F', '-']
    # uncus pre-commit (examen, forma) hic currit - phasis sua
    with _phasis('git commit'):
        r = _curre(args, stdin=_nuntium_cum_trailer(nuntius))
        if r.returncode != 0:
            raise SilvaError('git commit rc=%d: %s'
                             % (r.returncode,
                                (r.stdout + r.stderr).strip()[-600:]))
    h = _curre(['git', 'rev-parse', '--short', 'HEAD']).stdout.strip()
    _debita_fusionis_purgare(h, virides)
    _debita_fusionis_scribere(h, dilatae)
    recepta_viva_rancida_delere()
    defectus = None
    if interventio is not None:
        plenum = _curre(['git', 'rev-parse', 'HEAD']).stdout.strip()
        try:
            print(interventio_notare(plenum, interventio, budget))
        except SilvaInterventioError as ex:
            print(str(ex))
            defectus = ex
    if opus:
        print('opus %s: perfectum - %s'
              % (opus, opus_claudere(opus, h, nuntius, actor)))
    if defectus is not None:
        raise defectus
    return h


def _ramus_status(basis):
    """(basis antecessor HEAD?, viae sordidae praeter VETITAS, merge-base,
    viae rami mutatae merge-base..HEAD - deletae et renominatae utrimque)"""
    antecessor = _curre(['git', 'merge-base', '--is-ancestor', basis,
                         'HEAD']).returncode == 0
    sordidae = [l[3:] for l in _curre(['git', 'status', '--porcelain']
                                      ).stdout.splitlines()
                if l[3:] not in VETITAE]
    mb = _curre(['git', 'merge-base', basis, 'HEAD']).stdout.strip()
    viae = sorted(set(v for v in _curre(['git', 'diff', '--name-only',
                                          '--no-renames', mb, 'HEAD']
                                         ).stdout.splitlines() if v))
    return antecessor, sordidae, mb, viae


def portae_debitae_ramus(basis='main'):
    """INDEX IMPACTUS (gradus-portarum T5, spec §IV): portae debitae viarum
    rami (merge-base..HEAD) ET arboris (viae_mutatae), quaeque cum gradu,
    sumptu (mediana), causa, et commissionibus debiti rami. Reddit textum;
    agens portas e eo eligit (commissio portae=[...] aut porta(X)).
    Nihil currit."""
    _, _, mb, viae_rami = _ramus_status(basis)
    viae = sorted(set(viae_rami) | set(viae_mutatae()))
    lineae = ['portae debitae rami (%s..HEAD + arbor): %d viae'
              % (mb[:8] or basis, len(viae))]
    if not viae:
        return '\n'.join(lineae + ['  (nullae)']) + '\n'
    debita, _ = portae_debitae(viae)
    registratae = [d for d in debita if not d.manu]
    rami = {}
    for _, n, h, _ in debita_fusionis():
        rami.setdefault(n, []).append(h)
    info = {}
    nomina = [d.porta for d in registratae]
    if nomina and os.path.exists(FABRICA_BIN):
        try:
            for l in _portae_fabricae('ordo', nomina, True,
                                      normare=False).splitlines():
                f = l.split('\t')
                if f[0] == 'ORDO' and len(f) == 5:
                    info[f[1]] = (f[4], f[3])
        except SilvaError as ex:
            lineae.append('MONITUM: ordo incomputabilis (%s)'
                          % str(ex).splitlines()[0])
    summae = {'commissio': 0, 'fusio': 0}

    def _clavis(d):
        g, ms = info.get(d.porta, ('?', '-'))
        return (g != 'commissio', -1 if ms == '-' else int(ms))
    for d in sorted(registratae, key=_clavis):
        gradus, ms = info.get(d.porta, ('?', '-'))
        if ms != '-' and gradus in summae:
            summae[gradus] += int(ms)
        lineae.append('  %-9s %-22s %6s  %s%s' % (
            gradus, d.porta, '(nova)' if ms == '-' else
            '%d s' % ((int(ms) + 500) // 1000), d.causa,
            '  [debitum rami: %s]' % ', '.join(rami[d.porta])
            if d.porta in rami else ''))
    for d in debita:
        if d.manu:
            lineae.append('  manu      %-22s         %s' % (d.porta, d.causa))
    lineae.append('summa: commissio %d s, fusio %d s (medianae; transitus'
                  ' servati ~0)' % ((summae['commissio'] + 500) // 1000,
                                    (summae['fusio'] + 500) // 1000))
    return '\n'.join(lineae) + '\n'


def _producentes_fusionis_sanare():
    """PRODUCENTES ANTE PRAEIUDICIA (parcum …J1AJ5V2): artificia commissa
    FORTASSE/STALUM/IGNOTUM quia producens NON commissus supra stalus est
    (capsula speculi: tempus commissi, stala post commissionem quamque) -
    porta generata (iudicare -plenus -omnia) fusionem frustra sistebat.
    Ambitus idem ac porta generata (-omnia); consilium producentium idem
    ac commissio (producentes non commissi soli, politica iudicat) -
    artificia COMMISSA numquam hic regenerantur (fusio commissum iudicat):
    stala vera portam generata ut antea frangunt."""
    if not os.path.exists(FABRICA_BIN):
        return
    r = subprocess.run([FABRICA_BIN, 'iudicare', '-plenus', '-omnia',
                        '-machina'], cwd=RADIX, capture_output=True,
                       text=True)
    if r.returncode != 1:
        return
    malae = [o[2] for o in _machina_legere(r.stdout)
             if o[0] == 'IUDICIUM' and len(o) >= 3
             and o[1] in ('STALUM', 'IGNOTUM', 'FORTASSE')]
    if not malae or not VIAE_COMMISSAE(malae):
        return
    consilium = _consilium_producentium(malae)
    if consilium is None:
        return
    rc_c, acta_c, err_c, via_c = _consilium_agere(consilium,
                                                  'producentes_fusionis')
    sanatae = _consilium_acta(acta_c)
    if sanatae:
        print('fusio: producentes stali per consilium in arbore sanati'
              ' (%s; %s)' % (', '.join(sanatae), via_c))
    # MONITUM, non obstaculum: sanatio commoditas est ante iudicium;
    # porta generata statim verum iudicat (gradus fractus, e.g. corpus
    # silicis 'extra propositum', parcum …AG7, fusionem non sistit si
    # artificia commissa iam recentia sunt)
    if rc_c != 0:
        print('MONITUM fusio: consilium producentium (%s) %s - porta'
              ' generata iudicabit:\n%s'
              % (via_c, 'sine iudicio exsequi NON licet'
                 if rc_c in (1, 2) else 'non totum actum',
                 _consilium_fracturae(acta_c, err_c)))


@_cursu_notatum(lambda *a, **k: 'fusio',
                lambda r: (0, 'fusio viridis: %d portae' % len(r or [])),
                'fusio')
def fusio_probare(basis='main', frigida=True, recepta=True):
    """FUSIO (gradus-portarum T4, spec §III): ramus ante fusionem in basis.
    1. basis antecessor HEAD esse debet ('merge main first'), arbor munda
       (iudicatur COMMISSUM);
    2. portae debitae viarum rami TOTIUS (git diff merge-base..HEAD) +
       debita rami (debita_fusionis), GRADUS AMBO, ordine commissionis
       (praeiudicia simul - rubra sistunt), sed probationes PERGUNT post
       rubram (…CECATG: tempus fusionis ~L min - sistere = cyclus integer
       perditus per vitium); transitus servati ~0, rancida iterum currunt;
    3. frigida=True: tools/frigida_probare.sh (clone novus, ~12+ min) -
       SOLUM si portae omnes virides;
    4. viride: debita rami purgantur et ritus 'merge --ff-only' imprimitur;
       rubrum: SilvaError cum TABULA fractarum - porta, verdictum, acta,
       commissiones quae eam debebant (candidati bisectionis).
    Tardum (>20 min saepe): ex Claude per processum separatum (detach)."""
    antecessor, sordidae, mb, viae = _ramus_status(basis)
    if not antecessor:
        raise SilvaError('fusio: %s non antecessor HEAD - merge %s first'
                         ' (ritus fusionis), deinde fusio_probare' % (basis, basis))
    if sordidae:
        raise SilvaError('fusio: arbor non munda (%d viae, e.g. %s) - fusio'
                         ' COMMISSUM iudicat: committe aut repone prius'
                         % (len(sordidae), sordidae[0]))
    debita_rami = debita_fusionis()
    print('fusio: %d viae rami (%s..HEAD), %d debita rami'
          % (len(viae), mb[:8], len(debita_rami)))
    portae = []
    for n in [d[1] for d in debita_rami]:
        if n not in portae:
            portae.append(n)
    binaria = {}
    with _phasis('portae debitae'):
        portae = _portae_debitas_addere(viae, portae, binaria_out=binaria)
    with _phasis('ordo portarum'):
        portae, genera, _gradus, _ = _portas_ordinare(portae,
                                                      recepta=recepta)
    # PRODUCENTES PRIMUM, deinde instrumenta portarum (parcum …XPBJD,
    # 2026-10-30): producens sanatus (capsula corporis silicis) binarium
    # iam 'recens' iudicatum (bin/briar) stalum reddebat - briar-fumus
    # 'non RECENS' post 23 instrumenta recentia. Commissio ordinem hunc
    # iam tenet (producentes in phasi fabricae).
    with _phasis('producentes'):
        _producentes_fusionis_sanare()
    with _phasis('instrumenta portarum'):
        _instrumenta_portarum_sanare(binaria)
    try:
        _portas_currere(portae, genera, viae, recepta, pergere=True)
    except PortaeFractae as ex:
        lineae = []
        for n, ff, va in ex.fractae:
            culpae = sorted(set(d[2] for d in debita_rami if d[1] == n))
            lineae.append('  %s non sana (%s, rc=%d) - acta: %s - bisectio: %s%s'
                          % (n, ff.compendium, ff.rc, va,
                             ', '.join(culpae) if culpae
                             else '(nulla commissio notata - debitum viarum rami)',
                             relatio_fracturarum(ff.fracturae)))
        raise SilvaError('FUSIO RUBRA: %d ex %d portis fractae (omnes cursae;'
                         ' frigida NON cursa, debita servata):\n%s'
                         % (len(ex.fractae), len(portae), '\n'.join(lineae)))
    except SilvaError as ex:
        culpae = sorted(set(d[2] for d in debita_rami if re.search(
            r'(?<![\w-])%s(?![\w-])' % re.escape(d[1]), str(ex))))
        raise SilvaError('%s%s' % (ex, '\nfusio: commissiones quae eam portam'
                                   ' debebant (bisectio): %s' % ', '.join(culpae)
                                   if culpae else ''))
    if frigida:
        with _phasis('frigida'):
            r = subprocess.run([os.path.join(RADIX, 'tools', 'frigida_probare.sh')],
                               cwd=RADIX)
        if r.returncode != 0:
            raise SilvaError('fusio: frigida_probare rc=%d - clone novus rubrus'
                             ' (supra nominatum); nihil purgatum' % r.returncode)
    if os.path.exists(DEBITA_FUSIONIS_VIA):
        os.remove(DEBITA_FUSIONIS_VIA)
    ramus = _curre(['git', 'rev-parse', '--abbrev-ref', 'HEAD']).stdout.strip()
    print('FUSIO PARATA: %d portae virides%s; debita rami purgata.\n'
          '  in arbore %s: git merge --ff-only %s'
          % (len(portae), ' + frigida' if frigida else '', basis, ramus))
    return portae


# ---------------------------------------------------------------- umbra

import hashlib
import time

PORTAE_DIR = os.path.join(RADIX, 'build', 'portae')
# tempora portarum et phasium commissionis (parcum fabricae …AR15,
# 2026-10-02): recepta durationem non ferebant - commissio (portae
# debitae ~XXX min) erat sumptus maximus NON mensuratus
# SILVA_TEMPORA_VIA: probationes viam temporariam ponunt, quam processus
# filii (operarii umbrae) hereditate accipiunt
TEMPORA_VIA = (os.environ.get('SILVA_TEMPORA_VIA')
               or os.path.join(PORTAE_DIR, 'tempora.tsv'))
# debitum rami (gradus-portarum T3): portae gradus 'fusio' dilatae
DEBITA_FUSIONIS_VIA = (os.environ.get('SILVA_DEBITA_FUSIONIS_VIA')
                       or os.path.join(PORTAE_DIR, 'debita_fusionis.tsv'))
# aestimatio portarum commissionis supra hoc (s) = MONITUM (Franus 10-15:
# ~V minuta obligatoria inter commissiones)
AESTIMATIO_MONITUM = 300
Receptum = namedtuple('Receptum', 'via nomen filtrum sana cucurrit '
                      'compendium rc sigillum rancida finis fracturae '
                      'photographia', defaults=([], None))


# ---------------------------------------------------------------- translatio (umbra)

# TRANSLATIO RECEPTORUM, UMBRA (translatio receptorum spec §III, T4;
# decretum …DC4A8Z). Ante portas 'bin/fabrica portae translatio' SEMEL
# vocatur (iudicium in C - involucrum vocat, lineas legit, receptum
# scribit); linea 'umbra translationis' per portam dicit quid A faceret,
# porta TAMEN currit - verdictum numquam mutatur. Post cursum viridem
# totum cuius receptum vivum sigillo initii ligatum est receptum
# translationis scribitur {arbor, instrumenta, conatus}. Scopi duo: (a)
# receptum EIUSDEM conatus (fusio: merge-base cum main; commissio: HEAD,
# id est iterationes eiusdem commissionis) - quod primum accendetur; (b)
# receptum quodlibet. DISSENSUS = portaretur sed FRACTA: linea clamans +
# TRANSLATIO_ACTA. PORTAE_TRANSLATIO_UMBRA=0 claudit (probationes
# pythonicae, quarum portae fictae annotationem non habent). Fractura
# umbrae ipsius = MONITUM semel, portae ut hodie.
TRANSLATIO_DIR = os.path.join(PORTAE_DIR, 'translatio')
TRANSLATIO_ACTA = os.path.join(PORTAE_DIR, 'translatio_umbra.tsv')


def _translationis_receptum_via(nomen):
    return os.path.join(TRANSLATIO_DIR, re.sub(r'[^A-Za-z0-9_.-]+', '_',
                                               nomen) + '.json')


def _translationis_conatus(pergere):
    """conatus: fusio (pergere) = merge-base HEAD main; commissio = HEAD"""
    if pergere:
        return 'fusio:' + _curre(['git', 'merge-base', 'HEAD',
                                  'main']).stdout.strip()[:12]
    return 'commissio:' + _curre(['git', 'rev-parse',
                                  'HEAD']).stdout.strip()[:12]


def _translationes_umbrae(nomina, recepta):
    """bin/fabrica portae translatio -machina (contractus include/portae.h):
    (arbor, {porta: digestum}, {porta: (genus, causa)}). recepta =
    {porta: {'arbor', 'instrumenta'}}. Linea extra contractum = SilvaError."""
    argumenta = []
    for n in nomina:
        r = recepta.get(n)
        if r:
            argumenta += ['-receptum', n, r['arbor'], r['instrumenta']]
    arbor, instrumenta, decisiones = None, {}, {}
    for linea in _portae_fabricae('translatio', argumenta + list(nomina),
                                  True, normare=False).splitlines():
        f = [_ineffugere(x) for x in linea.split('\t')]
        if f[0] == 'ARBOR' and len(f) == 2:
            arbor = f[1]
        elif f[0] == 'INSTRUMENTA' and len(f) == 3:
            instrumenta[f[1]] = f[2]
        elif f[0] == 'TRANSLATIO' and len(f) == 4:
            decisiones[f[1]] = (f[2], f[3])
        else:
            raise SilvaError('portae translatio: linea extra contractum: %r'
                             % linea)
    if arbor is None:
        raise SilvaError('portae translatio: linea ARBOR deest')
    return arbor, instrumenta, decisiones


def _umbram_incipere(portae, pergere):
    """status umbrae unius cursus portarum, aut None (clausa, fabrica
    absens, fractura - MONITUM)"""
    if os.environ.get('PORTAE_TRANSLATIO_UMBRA', '1') == '0':
        return None
    if not os.path.exists(FABRICA_BIN):
        return None
    nomina = [p for p in portae if isinstance(p, str)
              and not p.endswith('.json')]
    if not nomina:
        return None
    try:
        conatus = _translationis_conatus(pergere)
        sig = sigillum_arboris()
        recepta = {}
        for n in nomina:
            via = _translationis_receptum_via(n)
            if os.path.exists(via):
                with open(via) as fr:
                    recepta[n] = json.load(fr)
        arbor, instrumenta, decisiones = _translationes_umbrae(nomina,
                                                               recepta)
    except Exception as ex:
        print('MONITUM: umbra translationis omissa (%s) - portae ut'
              ' hodie' % str(ex).splitlines()[0][:200])
        return None
    portarentur = [n for n in nomina
                   if decisiones.get(n, ('',))[0] == 'portat']
    if os.environ.get('PORTAE_TRANSLATIO', 'a') == 'a':
        print('translatio (%s): %d ex %d portarentur (scopus b);'
              ' ACTIVA scopo a solo (receptum eiusdem conatus), auditus'
              ' I ex %s' % (conatus, len(portarentur), len(nomina),
                            os.environ.get('PORTAE_TRANSLATIO_AUDITUS',
                                           TRANSLATIO_AUDITUS)))
    else:
        print('umbra translationis (%s): %d ex %d portarentur, ceterae'
              ' currerent - portae TAMEN omnes currunt'
              % (conatus, len(portarentur), len(nomina)))
    return {'conatus': conatus, 'sigillum': sig, 'arbor': arbor,
            'instrumenta': instrumenta, 'decisiones': decisiones,
            'recepta': recepta}


def _umbrae_decisio(umbra, nomen):
    """(genus b, genus a, causa) - a: receptum alius conatus non valet"""
    genus, causa = umbra['decisiones'].get(nomen, ('nullum',
                                                   'porta non quaesita'))
    a = genus
    r = umbra['recepta'].get(nomen)
    if genus == 'portat' and r and r.get('conatus') != umbra['conatus']:
        a = 'nullum'
    return genus, a, causa


def _umbram_ante(umbra, nomen):
    """linea 'umbra translationis' ante portam (causa in loco)"""
    if umbra is None or nomen not in umbra['decisiones']:
        return
    genus, a, causa = _umbrae_decisio(umbra, nomen)
    if genus == 'portat':
        print('umbra translationis: %s portaretur (%s)%s' % (
            nomen, causa, '' if a == genus else
            ' [scopus a: nullum - receptum conatus alius]'))
    else:
        print('umbra translationis: %s curreret (%s: %s)'
              % (nomen, genus, causa))


# TRANSLATIO ACTIVA (A.3, Franus 2026-10-31; spec §IV-quater): scopus
# (a) SOLUS - receptum EIUSDEM conatus (iterationes eiusdem commissionis;
# transitus eiusdem fusionis: transitus primus fusionis recens manet,
# nullum receptum conatus huius adhuc). Umbra hebdomadae (2026-10-24..31,
# quinta): CXXV portationes scopi a, ~DXCIII s, DISSENSUS nullus. Auditus:
# portatio una ex N tamen currit (PORTAE_TRANSLATIO_AUDITUS, ordinarie X;
# 0 = nullus) - verdictum verum contra receptum, DISSENSUS clamat ut in
# umbra. PORTAE_TRANSLATIO=umbra = modus prior (omnes currunt). Scopus
# (b) (receptum conatus alius) umbra manet - decretum proprium.
TRANSLATIO_AUDITUS = 10


def _translatio_activa(umbra, nomen):
    """Porta translata (sana, non cursa) aut None (currenda)"""
    if umbra is None or os.environ.get('PORTAE_TRANSLATIO', 'a') != 'a':
        return None
    if nomen not in umbra['decisiones']:
        return None
    genus, a, causa = _umbrae_decisio(umbra, nomen)
    r = umbra['recepta'].get(nomen)
    if a != 'portat' or not r or r.get('conatus') != umbra['conatus']:
        return None
    try:
        n = int(os.environ.get('PORTAE_TRANSLATIO_AUDITUS',
                               TRANSLATIO_AUDITUS))
    except ValueError:
        n = TRANSLATIO_AUDITUS
    if n > 0 and _alea() < 1.0 / n:
        print('translatio: %s auditur (I ex %d) - porta tamen currit'
              % (nomen, n))
        return None
    return Porta(nomen, True, True, '%s [translatum: %s]'
                 % (r.get('compendium', 'sana'), causa), 0, '', [], False)


def _umbram_post(umbra, nomen, f, secundae, cursa):
    """verdictum verum contra decisionem: acta, DISSENSUS, receptum novum
    (viridis, non rancida, receptum vivum sigillo initii cursus)"""
    if umbra is None or nomen not in umbra['decisiones']:
        return
    try:
        genus, a, causa = _umbrae_decisio(umbra, nomen)
        dissensus = genus == 'portat' and not f.sana
        if dissensus:
            print('UMBRA TRANSLATIONIS DISSENSUS: %s portaretur (%s) sed'
                  ' FRACTA (%s) - translatio verdictum rubrum celaret'
                  % (nomen, causa, f.compendium))
        os.makedirs(os.path.dirname(TRANSLATIO_ACTA), exist_ok=True)
        with open(TRANSLATIO_ACTA, 'a') as fa:
            fa.write('\t'.join([
                '%d' % int(time.time()), umbra['conatus'], nomen, genus, a,
                re.sub(r'[\t\n]+', ' ', causa), '1' if f.sana else '0',
                '1' if cursa else '0', '%.1f' % secundae,
                '1' if dissensus else '0']) + '\n')
        if not f.sana or f.rancida or not f.receptum \
                or not os.path.exists(f.receptum):
            return
        with open(f.receptum) as fr:
            if json.load(fr).get('sigillum') != umbra['sigillum']:
                return
        os.makedirs(TRANSLATIO_DIR, exist_ok=True)
        via = _translationis_receptum_via(nomen)
        with open(via + '.tmp', 'w') as fw:
            json.dump({'nomen': nomen, 'arbor': umbra['arbor'],
                       'instrumenta': umbra['instrumenta'].get(nomen, ''),
                       'conatus': umbra['conatus'], 'finis': time.time(),
                       'compendium': f.compendium}, fw)
        os.rename(via + '.tmp', via)
    except Exception as ex:
        print('MONITUM: umbra translationis post %s fracta (%s)'
              % (nomen, str(ex).splitlines()[0][:200]))


# Portae quae CAPUT (HEAD) aut metadata commissi legunt - verdictum
# earum a commisso pendet, non a contentu solo; sigillum earum HEAD
# servat (budget B1 E1, inspectio 2026-10-30): unci (git read-tree
# HEAD), formator-delta (-delta HEAD super plagulam tractatam),
# aequivalentia (git diff basis). Portae quae 'git ls-files' legunt
# (vexilla, unitates, generata, sera, diagnostica) et fabrica (index:
# viae secutae) per statum secutorum in sigillo ipso tectae sunt.
PORTAE_CAPUT = frozenset(['unci', 'formator-delta', 'aequivalentia'])


# VIA INDICIS per directorium operis (budget B2 J4): 'git rev-parse
# --git-path index' semel per processum - via indicis arboris operis
# non mutatur dum processus vivit
_VIAE_INDICIS = {}


def _via_indicis(cwd):
    if cwd not in _VIAE_INDICIS:
        idx = _curre(['git', 'rev-parse', '--git-path', 'index'],
                     cwd=cwd).stdout.strip()
        if not os.path.isabs(idx):
            idx = os.path.join(cwd, idx)
        _VIAE_INDICIS[cwd] = idx
    return _VIAE_INDICIS[cwd]


def _sigillum_contenti(radix=None, celeriter=True):
    """sigillum CONTENTI arboris operis: arbor git plagularum tractarum
    ut nunc in disco (index temporarius = copia indicis veri, cache stat
    servata; add -u, VETITAE exclusae; write-tree) + plagulae novae non
    ignoratae cum contentu. HEAD NON intrat: commissio contentum non
    mutat, ergo sigillum ante et post commissionem idem (budget B1 E1,
    Franus 2026-10-30) - nisi commissio plagulas novas sequi incipit
    (status secutorum in sigillo: portae 'git ls-files' legunt).
    Index non scribilis (fusio media: conflictus) -> sigillum vetus
    HEAD + differentia (tutum, numquam falso idem).

    VIA MUNDA (budget B2 J4, celeriter): 'git status' vacuum = index
    idem ac HEAD, plagulae tractae intactae, nulla nova non ignorata ->
    write-tree indicis temporarii = HEAD^{tree} et novae nullae: idem
    sigillum, ~73 pro ~130 ms (casus fusionis: arbor munda). Status non
    vacuus -> via plena (status ~58 ms additur)."""
    import shutil
    cwd = radix or RADIX
    if celeriter:
        st = _curre(['git', '--no-optional-locks', 'status', '--porcelain',
                     '-z', '--untracked-files=normal'], cwd=cwd)
        if st.returncode == 0 and st.stdout == '':
            t = _curre(['git', 'rev-parse', 'HEAD^{tree}'], cwd=cwd)
            arbor_capitis = t.stdout.strip()
            if t.returncode == 0 and arbor_capitis:
                h = hashlib.sha256()
                h.update(b'arbor ' + arbor_capitis.encode())
                return h
    idx = _via_indicis(cwd)
    h = hashlib.sha256()
    arbor = None
    fd, temp = tempfile.mkstemp(prefix='sigillum_index.')
    os.close(fd)
    try:
        if os.path.exists(idx):
            shutil.copyfile(idx, temp)
        else:
            os.unlink(temp)
        env = dict(os.environ, GIT_INDEX_FILE=temp)
        r = _curre(['git', 'add', '-u', '--', '.']
                   + [':(exclude)' + v for v in VETITAE], cwd=cwd, env=env)
        if r.returncode == 0:
            w = _curre(['git', 'write-tree'], cwd=cwd, env=env)
            if w.returncode == 0:
                arbor = w.stdout.strip()
    finally:
        try:
            os.unlink(temp)
        except OSError:
            pass
    if arbor:
        h.update(b'arbor ' + arbor.encode())
    else:
        h.update(b'caput ' + _curre(['git', 'rev-parse', 'HEAD'],
                                    cwd=cwd).stdout.encode())
        h.update(_curre(['git', 'diff', 'HEAD', '--', '.']
                        + [':(exclude)' + v for v in VETITAE],
                        cwd=cwd).stdout.encode('utf-8', 'replace'))
    novae = [v for v in _curre(['git', 'ls-files', '--others',
                                '--exclude-standard'],
                               cwd=cwd).stdout.split()
             if v not in VETITAE]
    for v in sorted(novae):
        h.update(b'nova ' + v.encode())
        try:
            with open(os.path.join(cwd, v), 'rb') as f:
                h.update(hashlib.sha256(f.read()).digest())
        except (IOError, OSError):
            h.update(b'?')
    return h


def sigillum_arboris(nomen=None, radix=None, contentum=None, caput=None):
    """sigillum status arboris cui receptum portae ligatur - mutatio
    contenti ulla = rancidum. Contentum solum (_sigillum_contenti):
    receptum commissionem supersunt, fusio_probare portas iam virides
    in contentu eodem non iterum currit (budget B1 E1). Portae in
    PORTAE_CAPUT (verdictum a HEAD pendet) HEAD quoque sigillant.
    contentum/caput (budget B2 J4): sigillum contenti (hashlib) et
    effusio 'git rev-parse HEAD' iam computata - SOLUM intra lectionem
    unam sine processu interposito (recepta_viva); copia sumitur."""
    h = (contentum.copy() if contentum is not None
         else _sigillum_contenti(radix))
    if nomen is not None and nomen in PORTAE_CAPUT:
        if caput is None:
            caput = _curre(['git', 'rev-parse', 'HEAD'], cwd=radix).stdout
        h.update(b'caput ' + caput.encode())
    return h.hexdigest()[:16]


class _SigillaLectionis(object):
    """sigilla unius lectionis receptorum (budget B2 J4): contentum et
    HEAD semel, pigre - recepta_viva() olim arborem per receptum
    sigillabat (LXII recepta = LXII sigilla, ~8 s post omnem
    commissionem). Vita = lectio una; nihil inter lectiones servatur
    (planta: memoria trans lectiones -> receptum rancidum ut sanum)."""

    def __init__(self):
        self._contentum = None
        self._caput = None

    def __call__(self, nomen):
        if self._contentum is None:
            self._contentum = _sigillum_contenti()
        if nomen in PORTAE_CAPUT and self._caput is None:
            self._caput = _curre(['git', 'rev-parse', 'HEAD']).stdout
        return sigillum_arboris(nomen, contentum=self._contentum,
                                caput=self._caput)


# ---------------------------------------------------------------- photographia

# Umbra PHOTOGRAPHICA: porta contra statum operis CAPTUM currit, non
# contra arborem vivam - editio pergit dum porta currit (2026-09-02
# vesperae VI portae ~XX minuta otiosa). Photographia = arbor git status
# operis (index temporarius + add -A + write-tree), materializata ut
# clone localis sine checkout (.git verum, obiecta hardlinked:
# bibliotheca git domus et mensor HEAD legunt; worktree git '.git'
# plagulam dat, clone '-s' alternates quas bibliotheca ignorat) + read-tree
# arboris + clonatio (copy-on-write, APFS) rerum ignoratarum (bin/,
# build/, book_assets/...). Receptum sigillum = arbor photographiae;
# commissio plagulas SUAS contra blobs arboris confert, non arborem
# totam: quod committitur est quod probatum est, cetera libera.
UMBRAE_DIR = os.path.expanduser('~/.rhubarb/umbrae')
Photographia = namedtuple('Photographia', 'arbor basis via')
_IGNORATA_NON_CLONANDA = ('.superpowers', '.claude', '.DS_Store',
                          'tabularium.db', 'tabularium.db-wal',
                          'tabularium.db-shm')
# THESAURUS COMMUNIS (2026-10-14, mensuratum): build/aedilis/obiecta
# (~XCII milia rerum, thesaurus compilationis) clonare XI ex XIII,IV s
# materializationis constabat. Thesaurus contento inscribitur (clavis ex
# ingressibus, viae normatae: clone ictus eosdem habet - probatum),
# scriptura atomica (temporarium + rename, lib/thesaurus.c): in clone
# VINCULUM ad thesaurum vivum, non copia. Purgatio concurrens ictum
# solum perdit, numquam effectum falsum (lib/thesaurus.worklog.md).
_IGNORATA_COMMUNIA = ('build/aedilis/obiecta',)


def photographia_capere():
    """status operis (tractae mutatae + novae non ignoratae; VETITAE
    inclusae - photographia non est commissio) ut arbor git, arbore viva
    intacta. Reddit Photographia(arbor, basis=HEAD, via=None)."""
    import shutil
    index = _absoluta(_curre(['git', 'rev-parse', '--git-path',
                              'index']).stdout.strip())
    tmp = tempfile.NamedTemporaryFile(prefix='index.umbra.', delete=False)
    tmp.close()
    try:
        if os.path.exists(index):
            shutil.copyfile(index, tmp.name)
        else:
            os.unlink(tmp.name)
        ambitus = dict(os.environ, GIT_INDEX_FILE=tmp.name)
        r = subprocess.run(['git', 'add', '-A', '--', '.'], cwd=RADIX,
                           env=ambitus, capture_output=True, text=True)
        if r.returncode != 0:
            raise SilvaError('photographia: git add: %s'
                             % r.stderr.strip()[-300:])
        r = subprocess.run(['git', 'write-tree'], cwd=RADIX, env=ambitus,
                           capture_output=True, text=True)
        if r.returncode != 0:
            raise SilvaError('photographia: write-tree: %s'
                             % r.stderr.strip()[-300:])
        arbor = r.stdout.strip()
    finally:
        try:
            os.unlink(tmp.name)
        except OSError:
            pass
    basis = _curre(['git', 'rev-parse', 'HEAD']).stdout.strip()
    return Photographia(arbor, basis, None)


def photographia_continet(arbor, via):
    """VERUM si contentum PRAESENS plagulae 'via' idem est ac blob eius
    in arbore photographiae (absens utrimque = VERUM): 'quod committo
    est quod probatum est'"""
    r = _curre(['git', 'ls-tree', arbor, '--', via])
    in_arbore = r.stdout.split('\t')[0].split()[2] if r.stdout.strip() \
        else None
    if not os.path.exists(_absoluta(via)):
        return in_arbore is None
    if in_arbore is None:
        return False
    nunc = _curre(['git', 'hash-object', '--', via]).stdout.strip()
    return nunc == in_arbore


def _ignorata():
    r = _curre(['git', 'ls-files', '--others', '--ignored',
                '--exclude-standard', '--directory'])
    exitus = []
    for l in r.stdout.splitlines():
        if not l:
            continue
        primum = l.rstrip('/').split('/')[0]
        if primum in _IGNORATA_NON_CLONANDA or l.endswith('.DS_Store'):
            continue
        exitus.append(l)
    return exitus


# bin/clonare (pythonica S3): clonefile(2) arborum totarum - 'cp -c -R'
# plagulam singulam clonat (XIII,IV s per photographiam mensurata, clonefile
# II,VI s). Substituibilis in probationibus.
CLONARE_BIN = os.path.join(RADIX, 'bin', 'clonare')

# regressus: cp GNU '-c' ignorat; --reflink=auto clonat si systema
# plagularum sinit, aliter octetos copiat
_CP_CLONANS = (['-c'] if sys.platform == 'darwin'
               else ['--reflink=auto', '-p'])


def _clonare_paria(paria, arbores):
    """paria [(fons, destinatio)] copy-on-write clonare: bin/clonare
    (fascibus D parium, processus unus per fascem); binarium absens aut
    fascis fractus -> 'cp -c' (-R si arbores) pro paribus quorum
    destinatio nondum exstat (clonefile destinationem totam aut nullam
    facit). Par etiam per cp fractum: SilvaError par nominans."""
    for i in range(0, len(paria), 500):
        fascis = paria[i:i + 500]
        if os.access(CLONARE_BIN, os.X_OK):
            r = subprocess.run([CLONARE_BIN] + [v for par in fascis for v in par],
                               capture_output=True, text=True)
            if r.returncode == 0:
                continue
        for fons, destinatio in fascis:
            if os.path.lexists(destinatio):
                continue
            r = subprocess.run(['cp'] + _CP_CLONANS
                               + (['-R'] if arbores else [])
                               + [fons, destinatio], capture_output=True,
                               text=True)
            if r.returncode != 0:
                raise SilvaError('clonatio %s: %s' % (fons, r.stderr.strip()[-200:]))


def _ignorata_dividere(ignorata):
    """(directoria, plagulae) ordinata, sine '/' finali; res INTRA
    directorium ignoratum omissa (git status 'x/.claude/' et
    'x/.claude/settings.local.json' simul nominat): cum directorio
    clonatur - seorsum destinationem directorii ante clonationem faceret
    (clonefile EEXIST, photographia tacite incompleta)"""
    directoria = sorted(l.rstrip('/') for l in ignorata if l.endswith('/'))
    def tecta(via):
        return any(via != d and via.startswith(d + '/') for d in directoria)
    return ([d for d in directoria if not tecta(d)],
            sorted(l for l in ignorata if not l.endswith('/') and not tecta(l)))


def _communia_excidere(directoria, communia, radix):
    """directoria clonanda SINE communibus: directorium quod commune
    continet in filios suos solvitur (gradatim) donec commune ipsum
    seorsum stet, deinde excipitur. Commune absens aut extra directoria
    clonanda omittitur. Reddit (directoria ordinata, communia excisa)."""
    directoria = list(directoria)
    excisa = []
    for c in communia:
        if not os.path.isdir(os.path.join(radix, c)):
            continue
        while True:
            pater = next((d for d in directoria
                          if c == d or c.startswith(d + '/')), None)
            if pater is None:
                break
            directoria.remove(pater)
            if pater == c:
                excisa.append(c)
                break
            directoria.extend(pater + '/' + f for f in
                              sorted(os.listdir(os.path.join(radix, pater))))
    return sorted(directoria), excisa


def _clonare_ignorata(ad):
    """res ignoratae (bin/, build/, silva/build/, book_assets/*.txt ...)
    in clone: copy-on-write (_clonare_paria: clonefile per bin/clonare,
    regressus cp -c) - spatium nullum donec scribantur. Directoria
    PRIMUM, deinde parentes plagularum solutarum. _IGNORATA_COMMUNIA
    vincula ad arborem vivam fiunt, non clonantur."""
    directoria, plagulae = _ignorata_dividere(_ignorata())
    directoria, communia = _communia_excidere(directoria,
                                              _IGNORATA_COMMUNIA, RADIX)
    for c in communia:
        os.makedirs(os.path.join(ad, os.path.dirname(c)), exist_ok=True)
        os.symlink(os.path.join(RADIX, c), os.path.join(ad, c))
    for d in directoria:
        os.makedirs(os.path.join(ad, os.path.dirname(d)), exist_ok=True)
    _clonare_paria([(os.path.join(RADIX, d), os.path.join(ad, d))
                    for d in directoria], arbores=True)
    for l in plagulae:
        os.makedirs(os.path.join(ad, os.path.dirname(l)), exist_ok=True)
    _clonare_paria([(os.path.join(RADIX, l), os.path.join(ad, l))
                    for l in plagulae], arbores=False)


def _tempora_speculari(ad, arbor):
    """tempora (mtime) plagularum tractarum arboris vivae in clone
    speculari. read-tree omnes 'nunc' stampat, res ignoratae (bin/,
    build/ per clonefile) tempora sua servant - ordo temporum in clone
    INVERSUS fit et custodes binariorum ('fons recentior binario':
    probatio_natura_glossae/canones) in umbra RUBRI mentiuntur
    (2026-09-03, porta radicis umbrae B1.1 md). Speculum ordinem vivum
    reddit; plagula viva absens (nata post captum, deleta) tempus
    checkout servat."""
    r = _curre(['git', 'ls-tree', '-r', '-z', '--name-only', arbor])
    for p in r.stdout.split('\0'):
        if not p:
            continue
        try:
            st = os.stat(os.path.join(RADIX, p))
            os.utime(os.path.join(ad, p), ns=(st.st_atime_ns, st.st_mtime_ns))
        except OSError:
            pass


def photographia_materializare(ph, nomen='umbra'):
    """photographiam ut directorium operis vivum: clone localis sine
    checkout (obiecta hardlinked, .git verum, HEAD = basis), read-tree
    arboris, res ignoratae clonatae. Reddit ph cum via."""
    _nomen_planum(nomen, 'nomen photographiae')
    os.makedirs(UMBRAE_DIR, exist_ok=True)
    via = os.path.join(UMBRAE_DIR, '%s.%d' % (nomen, int(time.time() * 1000)))
    # clone LOCALIS (obiecta per hardlinks), non '-s' (alternates):
    # bibliotheca git domus alternates non sequitur - in clone
    # communi HEAD vacuum videbat, differre_git plagulam totam
    # ADDITAM dicebat (porta prima rubra, 2026-09-02)
    r = _curre(['git', 'clone', '-q', '-n', RADIX, via])
    if r.returncode != 0:
        raise SilvaError('photographia: clone: %s' % r.stderr.strip()[-300:])
    # DOMINUS (parcum PKM86A): UMBRAE_DIR omnibus arboribus communis -
    # purgatio recepta DOMINI legit, non sua (alias clonem rubrum arboris
    # alterius ad inspiciendum servatum deleret)
    open(os.path.join(via, UMBRA_DOMINUS), 'w').write(RADIX)
    try:
        r = subprocess.run(['git', 'read-tree', '--reset', '-u', ph.arbor],
                           cwd=via, capture_output=True, text=True)
        if r.returncode != 0:
            raise SilvaError('photographia: read-tree: %s'
                             % r.stderr.strip()[-300:])
        _clonare_ignorata(via)
        _tempora_speculari(via, ph.arbor)
    except BaseException:
        photographia_delere(via)     # clone dimidius numquam relinquitur
        raise
    return ph._replace(via=via)


PURGATORIUM = '.purgatorium'
# signum domini in clone (arbor quae eum fecit) et exspiratio: clone quem
# solum receptum RUBRUM arboris suae tenet, aut clone sine domino (codex
# ante PKM86A), post tot dies purgatur (parcum PKM86A: 14 GB, V clones
# 10-05..10-14 - 'ad inspiciendum' servati, numquam inspecti)
UMBRA_DOMINUS = '.umbra.radix'
UMBRA_EXSPIRATIO = 3 * 86400


def _purgatorium_vacuare(viae):
    """'rm -rf' in fundo (sessio propria) - nemo exspectat"""
    subprocess.Popen(['rm', '-rf', '--'] + list(viae), start_new_session=True,
                     stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                     stderr=subprocess.DEVNULL)


def photographia_delere(ph_aut_via):
    """clone photographiae delere ASYNCHRONE (profilum T9: rmtree 52,9 s
    in porta pythonica): nomen in UMBRAE_DIR/.purgatorium/ mutatum
    (rename atomicum, eadem area) - clone STATIM abest - deinde 'rm -rf'
    in fundo. Rename fractum -> rmtree ut olim. Reliquias (rm interruptum)
    umbrae_purgare vacuat."""
    import shutil
    via = ph_aut_via.via if hasattr(ph_aut_via, 'via') else ph_aut_via
    if not (via and via.startswith(UMBRAE_DIR) and os.path.isdir(via)):
        return
    purgatorium = os.path.join(UMBRAE_DIR, PURGATORIUM)
    meta = os.path.join(purgatorium, '%s.%d.%d' % (
        os.path.basename(via.rstrip('/')), os.getpid(), int(time.time() * 1000)))
    try:
        os.makedirs(purgatorium, exist_ok=True)
        os.rename(via, meta)
    except OSError:
        shutil.rmtree(via, ignore_errors=True)
        return
    _purgatorium_vacuare([meta])


def _receptum_via(nomen, filtrum):
    _nomen_planum(nomen, 'nomen portae')
    if filtrum:
        _nomen_planum(filtrum, 'filtrum')
    return os.path.join(PORTAE_DIR, '%s%s.%d.json' % (
        nomen, '.' + filtrum if filtrum else '', int(time.time())))


def porta_umbra(nomen, filtrum=None, photographica=True):
    """portam in umbra currere (processus separatus, sessio propria):
    receptum JSON in build/portae/ scriptum in fine. photographica
    (ordinarius): porta contra PHOTOGRAPHIAM status operis currit (clone
    in ~/.rhubarb/umbrae) - editio pergere licet; commissio plagulas
    suas contra blobs photographiae confert. photographica=False: mos
    vetus, sigillum arboris vivae (rancidum si quid mutatum). Reddit
    viam recepti (pendens: '.pendens' iuxta eam dum currit).
    exspectare(via) manet; commissio(portae=[via]) receptum accipit."""
    if nomen not in PORTAE:
        raise SilvaError('porta ignota: %s' % nomen)
    os.makedirs(PORTAE_DIR, exist_ok=True)
    via = _receptum_via(nomen, filtrum)      # nomina plana hic iudicata
    extra = []
    if photographica:
        # PURGATIO SPONTE (PKM86A): clones solum cum novo nascuntur
        # cumulantur - ibi purgantur (orphani, exspirati), linea si quid
        purgatae = umbrae_purgare()
        if purgatae:
            print('umbrae purgatae: %d (%s)' % (len(purgatae), ', '.join(
                os.path.basename(v) for v in purgatae[:3])
                + (' +%d' % (len(purgatae) - 3) if len(purgatae) > 3 else '')))
        ph = photographia_materializare(photographia_capere(), nomen)
        extra = [ph.via, ph.arbor, ph.basis]
        # sera processus: clone vivus dum PID vivit (lanceans nunc,
        # operarius post furcam) - umbrae_purgare ex quovis contextu
        # eum servat
        open(os.path.join(ph.via, '.umbra.pid'), 'w').write(str(os.getpid()))
    p = subprocess.Popen(
        [sys.executable, os.path.abspath(__file__), '-umbra', nomen,
         filtrum or '', via] + extra, cwd=RADIX, start_new_session=True,
        stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL)
    # signum pendens = PID operarii (linea I; operarius mortuus sine
    # recepto nominatur - portae_pendentes 'mortua', exspectare levat
    # statim) + via clonis (linea II; umbrae_purgare eum vivum tenet)
    open(via + '.pendens', 'w').write('%d\n%s\n' % (p.pid, extra[0] if extra else ''))
    if extra:
        open(os.path.join(extra[0], '.umbra.pid'), 'w').write(str(p.pid))
    return via


def _pendens_mortua(via):
    """VERUM si signum pendens PID mortuum fert (operarius abiit sine
    recepto); FALSUM si vivus aut signum vetus sine PID"""
    try:
        pid = int(open(via + '.pendens').read().strip().splitlines()[0])
    except (IOError, OSError, ValueError, IndexError):
        return False
    try:
        os.kill(pid, 0)
    except ProcessLookupError:
        return True
    except OSError:
        return False
    return False


def _umbra_currere(nomen, filtrum, via, via_operis=None, arbor=None,
                   basis=None):
    """corpus operarii umbrae (processus separatus). Ruina QUAELIBET
    receptum FRACTUM scribit (traceback in .acta) et signum pendens
    tollit - operarius numquam tacite abit. via_operis/arbor/basis:
    umbra photographica (porta in clone, sigillum = arbor)."""
    import traceback
    photo = ({'via_operis': via_operis, 'arbor': arbor, 'basis': basis}
             if via_operis else None)
    sig = '?'
    try:
        sig = arbor if photo else sigillum_arboris(nomen)
        p = porta(nomen, filtrum or None, radix=via_operis, receptum=False)
        acta = p.acta
        d = {'nomen': nomen, 'filtrum': filtrum or None, 'sana': p.sana,
             'cucurrit': p.cucurrit, 'compendium': p.compendium,
             'rc': p.rc, 'sigillum': sig,
             'rancida': False if photo else sig != sigillum_arboris(nomen),
             'finis': time.time(),
             'fracturae': [list(f) for f in (p.fracturae or [])],
             'photographia': photo}
    except Exception:
        acta = traceback.format_exc()
        ultima = acta.strip().splitlines()[-1][:200]
        d = {'nomen': nomen, 'filtrum': filtrum or None, 'sana': False,
             'cucurrit': False, 'compendium': 'UMBRA FRACTA: ' + ultima,
             'rc': -1, 'sigillum': sig, 'rancida': False,
             'finis': time.time(), 'fracturae': [], 'photographia': photo}
    with open(via + '.acta', 'w') as f:
        f.write(acta)
    with open(via + '.tmp', 'w') as f:
        json.dump(d, f)
    os.rename(via + '.tmp', via)
    try:
        os.unlink(via + '.pendens')
    except OSError:
        pass


def receptum_legere(via):
    if not os.path.exists(via):
        if os.path.exists(via + '.pendens'):
            raise SilvaError('receptum pendens (porta adhuc currit): %s'
                             % via)
        raise SilvaError('receptum absens: %s' % via)
    with open(via) as f:
        d = json.load(f)
    return Receptum(via, d['nomen'], d['filtrum'], d['sana'], d['cucurrit'],
                    d['compendium'], d['rc'], d['sigillum'], d['rancida'],
                    d['finis'],
                    [Fractura(*f) for f in d.get('fracturae', [])],
                    d.get('photographia'))


def receptum_validum(via, viae=None, sigilla=None):
    """Porta ex recepto. Photographicum: sana si receptum sanum, HEAD =
    basis, et plagulae 'viae' (quae committentur) contentu idem ac in
    arbore photographiae - cetera libera. Vetus: sigillum arboris vivae
    idem (nihil mutatum post cursum)."""
    r = receptum_legere(via)
    causa = r.compendium
    if r.photographia:
        basis_eadem = _curre(['git', 'rev-parse', 'HEAD']).stdout.strip() \
            == r.photographia['basis']
        mutatae = [v for v in (viae or [])
                   if not photographia_continet(r.photographia['arbor'], v)]
        recens = basis_eadem and not mutatae
        if not basis_eadem:
            causa += ' [HEAD mutatum post photographiam]'
        if mutatae:
            causa += ' [plagulae post photographiam mutatae aut extra eam:'
            causa += ' %s]' % ', '.join(mutatae[:5])
    else:
        recens = r.sigillum == (sigilla(r.nomen) if sigilla is not None
                                else sigillum_arboris(r.nomen))
        if r.rancida:
            causa += ' [arbor mutata DUM currebat]'
        elif not recens:
            causa += ' [arbor mutata POST cursum - receptum rancidum]'
    sana = r.sana and r.cucurrit and not r.rancida and recens
    return Porta(r.nomen, r.cucurrit, sana, causa, r.rc, '', r.fracturae,
                 r.rancida, via)


def receptum_relatio(via):
    """relatio recepti, etiam diu post cursum: nomen, compendium,
    probationes fractae cum lineis diagnosticis suis - lectio sola"""
    r = receptum_legere(via)
    caput = '%s: %s [%s]' % (r.nomen, r.compendium,
                             'sana' if r.sana else 'FRACTA')
    return caput + relatio_fracturarum(r.fracturae)


def receptum_delere(via):
    """receptum cum actis et signo pendenti delere - post consumptionem
    (commissio) aut in fine probationis; absens = nihil. Clone
    photographiae (si adest) quoque sublatus."""
    try:
        r = receptum_legere(via)
        if r.photographia and r.photographia.get('via_operis'):
            photographia_delere(r.photographia['via_operis'])
    except SilvaError:
        pass
    for suffixum in ('', '.acta', '.pendens', '.tmp'):
        try:
            os.unlink(via + suffixum)
        except OSError:
            pass


# ---------------------------------------------------------------- receptum vivum

# RECEPTUM VIVUM (2026-09-07): porta in arbore viva cursa (porta(),
# planta(), commissio) receptum scribit sigillo arboris ANTE cursum
# ligatum, unum per clavem (nomen[.filtrum]) - cursus proximus obruit.
# commissio idem sigillum inveniens portam sanam NON iterum currit:
# porta rubra sera in indice (radix post oratio + pythonica) cursus
# virides priores perdebat (ter 2026-09-07, ~XV min), et porta viridis
# ante commissionem cursa (planta, porta manu) commissioni sufficit
# dum arbor immota manet - ergo scripta ante portam ultimam. Sigillum
# = CONTENTUM arboris TOTUM (arbor git tractarum ut in disco + novae,
# VETITAE exclusae): mutatio ulla rancidum facit. Lex honesta
# consulto: lint orationis plagulas .c/.h omnes et corpora md legit,
# scopus per portam declaratus mentiretur. HEAD NON intrat (budget B1
# E1, Franus 2026-10-30): post commissionem contentum idem, recepta
# manent et fusio_probare portas commissionis non iterum currit -
# re-cursus fusionis non est probatio secunda. Exceptiones: portae
# PORTAE_CAPUT (HEAD legunt) HEAD sigillant et post commissionem
# deletur; commissio plagulas novas sequi incipiens sigillum mutat.


def _receptum_vivum_via(nomen, filtrum=None):
    clavis = re.sub(r'[^A-Za-z0-9_.-]+', '_',
                    nomen + ('.' + filtrum if filtrum else ''))
    return os.path.join(PORTAE_DIR, clavis + '.viva.json')


def _receptum_vivum_scribere(p, filtrum, sig):
    """receptum vivum portae p (cursae in arbore viva); reddit viam"""
    via = _receptum_vivum_via(p.nomen, filtrum)
    os.makedirs(PORTAE_DIR, exist_ok=True)
    d = {'nomen': p.nomen, 'filtrum': filtrum or None, 'sana': p.sana,
         'cucurrit': p.cucurrit, 'compendium': p.compendium, 'rc': p.rc,
         'sigillum': sig, 'rancida': p.rancida, 'finis': time.time(),
         'fracturae': [list(f) for f in (p.fracturae or [])],
         'photographia': None}
    with open(via + '.acta', 'w') as f:
        f.write(p.acta or '')
    with open(via + '.tmp', 'w') as f:
        json.dump(d, f)
    os.rename(via + '.tmp', via)
    return via


def _aetas(secunda):
    if secunda < 90:
        return '%d s' % secunda
    if secunda < 5400:
        return '%d min' % (secunda / 60)
    return '%.1f h' % (secunda / 3600.0)


def receptum_vivum(nomen, filtrum=None, sigilla=None):
    """Porta ex recepto vivo (cursus proximus portae in arbore viva):
    sana si receptum sanum, non rancidum, sigillum arboris IDEM nunc;
    compendium causam fert ('[receptum vivum, ante N min]' aut
    '[arbor mutata POST cursum - receptum rancidum]' aut '[arbor
    mutata DUM currebat]'). None si receptum absens (aut clavis aliena
    sub nomine sanato)."""
    via = _receptum_vivum_via(nomen, filtrum)
    if not os.path.exists(via):
        return None
    r = receptum_legere(via)
    if r.nomen != nomen or (r.filtrum or None) != (filtrum or None):
        return None
    p = receptum_validum(via, sigilla=sigilla)
    if p.sana:
        p = p._replace(compendium='%s [receptum vivum, ante %s]'
                       % (p.compendium, _aetas(time.time() - r.finis)))
    return p


def recepta_viva():
    """[(via, Porta)] recepta viva praesentia (lectio; Porta.sana =
    valet nunc, compendium causam fert)"""
    if not os.path.isdir(PORTAE_DIR):
        return []
    exitus = []
    sigilla = _SigillaLectionis()
    for f in sorted(os.listdir(PORTAE_DIR)):
        if f.endswith('.viva.json'):
            via = os.path.join(PORTAE_DIR, f)
            try:
                r = receptum_legere(via)
                p = receptum_vivum(r.nomen, r.filtrum, sigilla=sigilla)
            except (SilvaError, ValueError, KeyError):
                continue
            if p is not None:
                exitus.append((via, p))
    return exitus


def recepta_viva_delere():
    """recepta viva omnia delere (post commissionem: HEAD mutatum,
    sigilla omnia rancida)"""
    for via, _ in recepta_viva():
        receptum_delere(via)


def recepta_viva_rancida_delere():
    """post commissionem: recepta viva quae non iam valent delere
    (portae PORTAE_CAPUT - HEAD mutatum - et rancida). Cetera manent:
    sigillum contenti commissionem supersunt, fusio_probare portas
    iam virides in contentu eodem non iterum currit (budget B1 E1)"""
    for via, p in recepta_viva():
        if not p.sana:
            receptum_delere(via)


def exspectare(via, tectum=1800, intervallum=0.1):
    """receptum manere (secunda); SilvaError post tectum. Intervallum
    breve (profilum T9: II s -> XV exspectationes 30,1 s, operarii
    plerumque intra intervallum unum finiti) - exstantia plagulae vilis"""
    finis = time.time() + tectum
    while time.time() < finis:
        if os.path.exists(via):
            return receptum_legere(via)
        if _pendens_mortua(via):
            raise SilvaError('operarius umbrae mortuus sine recepto: %s'
                             % via)
        time.sleep(intervallum)
    raise SilvaError('receptum non venit intra %ds: %s' % (tectum, via))


def portae_pendentes():
    """[(via, status)] status: pendens | sana | fracta | rancida -
    orientatio post compactionem: quid in cursu erat"""
    if not os.path.isdir(PORTAE_DIR):
        return []
    exitus = []
    sigilla = _SigillaLectionis()
    caput = _curre(['git', 'rev-parse', 'HEAD']).stdout.strip()
    for f in sorted(os.listdir(PORTAE_DIR)):
        via = os.path.join(PORTAE_DIR, f)
        if f.endswith('.pendens'):
            exitus.append((via[:-8], 'mortua (operarius abest, receptum'
                           ' nullum)' if _pendens_mortua(via[:-8])
                           else 'pendens'))
        elif f.endswith('.json'):
            r = receptum_legere(via)
            if r.photographia:
                rancida = r.rancida or r.photographia.get('basis') != caput
            else:
                rancida = r.rancida or r.sigillum != sigilla(r.nomen)
            if rancida:
                exitus.append((via, 'rancida'))
            else:
                exitus.append((via, 'sana' if r.sana else 'fracta'))
    for via in umbrae_orphanae():
        exitus.append((via, 'clone orphanus'))
    return exitus


def _pid_vivus(pid):
    try:
        os.kill(int(pid), 0)
    except (ProcessLookupError, ValueError, TypeError):
        return False
    except OSError:
        return True
    return True


def _clones_vivi():
    """clones quos receptum, signum pendens, aut PROCESSUS VIVUS
    (<clone>/.umbra.pid) tenet - trans contextus: porta in clone
    currens sua recepta non videt (build/portae eius alter est), sed
    PID eius vivus est ubique (porta pythonicae in clone se ipsam
    delevit, 2026-09-02). DOMINI (parcum PKM86A): recepta arboris quae
    clonem fecit (<clone>/.umbra.radix) leguntur - UMBRAE_DIR communis
    est, build/portae non. Clone sine domino (codex vetus) RECENS
    (< UMBRA_EXSPIRATIO) servatur: arbor eius ignota est."""
    vivi = set()
    sedes = {PORTAE_DIR}
    nunc = time.time()
    clones = []
    if os.path.isdir(UMBRAE_DIR):
        for f in os.listdir(UMBRAE_DIR):
            via = os.path.join(UMBRAE_DIR, f)
            if f.startswith('.') or not os.path.isdir(via):
                continue
            clones.append(via)
            try:
                dominus = open(os.path.join(via, UMBRA_DOMINUS)).read().strip()
            except (IOError, OSError):
                dominus = None
            if dominus is None:
                try:
                    if nunc - os.path.getmtime(via) < UMBRA_EXSPIRATIO:
                        vivi.add(via)
                except OSError:
                    pass
            elif dominus != RADIX:
                sedes.add(os.path.join(dominus, 'build', 'portae'))
    for sedes_portarum in sedes:
        if not os.path.isdir(sedes_portarum):
            continue        # dominus abiit: clones eius orphani
        for f in os.listdir(sedes_portarum):
            via = os.path.join(sedes_portarum, f)
            try:
                if f.endswith('.json'):
                    r = receptum_legere(via)
                    if r.photographia and r.photographia.get('via_operis'):
                        vivi.add(r.photographia['via_operis'])
                elif f.endswith('.pendens'):
                    lineae = open(via).read().splitlines()
                    if len(lineae) > 1 and lineae[1]:
                        vivi.add(lineae[1])
            except (SilvaError, ValueError, KeyError, IOError, OSError):
                pass
    for via in clones:
        sera = os.path.join(via, '.umbra.pid')
        if os.path.exists(sera):
            try:
                if _pid_vivus(open(sera).read().strip()):
                    vivi.add(via)
            except (IOError, OSError):
                pass
    return vivi


def umbrae_orphanae():
    """clones sine recepto, sine signo pendenti, sine processu vivo
    (lectio sola)"""
    if not os.path.isdir(UMBRAE_DIR):
        return []
    vivi = _clones_vivi()
    # nomina cum puncto (.purgatorium) clones non sunt
    return [os.path.join(UMBRAE_DIR, f) for f in sorted(os.listdir(UMBRAE_DIR))
            if not f.startswith('.')
            and os.path.isdir(os.path.join(UMBRAE_DIR, f))
            and os.path.join(UMBRAE_DIR, f) not in vivi]


def umbrae_purgare():
    """clones orphanos delere (umbrae_orphanae) - porta fracta clonem
    servat donec receptum deleatur, oblivio eos cumulat (~C MB veri
    quisque). Reddit vias deletas."""
    deletae = []
    # EXSPIRATIO (PKM86A): receptum umbrae ARBORIS HUIUS cum clone, finitum
    # ante UMBRA_EXSPIRATIO, deletur cum clone (receptum_delere) - 'ad
    # inspiciendum' quod dies III nemo inspexit. Recepta aliarum arborum
    # numquam hic deleta (dominus suam purgat).
    if os.path.isdir(PORTAE_DIR):
        for f in sorted(os.listdir(PORTAE_DIR)):
            via = os.path.join(PORTAE_DIR, f)
            if not f.endswith('.json') or f.endswith('.viva.json'):
                continue
            try:
                r = receptum_legere(via)
            except (SilvaError, ValueError, KeyError, IOError, OSError):
                continue
            clone = (r.photographia or {}).get('via_operis')
            if (clone and os.path.isdir(clone)
                    and time.time() - (r.finis or 0) > UMBRA_EXSPIRATIO):
                receptum_delere(via)
                deletae.append(clone)
    # reliquiae purgatorii (rm in fundo interruptum): iterum - 'rm -rf'
    # geminum innocuum
    purgatorium = os.path.join(UMBRAE_DIR, PURGATORIUM)
    if os.path.isdir(purgatorium) and os.listdir(purgatorium):
        _purgatorium_vacuare([os.path.join(purgatorium, f)
                              for f in os.listdir(purgatorium)])
    for via in umbrae_orphanae():
        photographia_delere(via)
        deletae.append(via)
    return deletae


def _totum_actorum(acta):
    m = re.search(r'Total Time:\s*\S*?([\d.]+)s', acta)
    return float(m.group(1)) if m else None


def commissio_umbra(nuntius, viae, portae, verificare=True, tectum=1800,
                    siccum=False, sine_debitis=None, sine_fabrica=None,
                    excusatae=None, plena=False):
    """Portae umbrae SERIATIM (tempora non contendunt - mensurae suitae
    fidae manent), quaeque in clone photographiae suae (editio pergit),
    deinde commissio contra recepta OMNIA (plagulae viae contra blobs
    photographiae), recepta et clones deleti. Porta fracta: SilvaError
    cum probationibus fractis et lineis diagnosticis earum (fracturae);
    receptum et clone servantur ad inspectionem (receptum_relatio,
    receptum_delere; umbrae_purgare orphanos). siccum: portae solae,
    nihil commissum. Reddit (hash | None, [(nomen, compendium,
    totum_secunda)]). Portae DEBITAE (vide commissio) hic ante umbras
    adduntur, ut in umbra quoque currant; sine_debitis et excusatae ut in
    commissio.
    Lint latinus praevius et iudicium fabricae ANTE umbras (ut in
    commissio; sine_fabrica idem). Forma ANTE omnia (…QGT1). Gradus ut
    in commissio: additae 'fusio' dilatae nisi plena."""
    causae = _excusatas_praeiudicare(excusatae, portae, sine_debitis)
    if causae:
        raise SilvaError('commissio_umbra RECUSATA - nihil cursum:\n  %s'
                         % '\n  '.join(causae))
    if verificare:
        _formam_praeparare(viae)
        _lint_praevium_exigere(viae)
        for nota in notae_convertibilium(viae):
            print(nota)
    _fabricam_exigere(viae, sine_fabrica)
    if sine_debitis is not None:
        if not str(sine_debitis).strip():
            raise SilvaError('sine_debitis causam poscit (ut --no-verify):'
                             ' cur portae debitae omittuntur? - nihil'
                             ' cursum')
        print('portae debitae OMISSAE: %s' % sine_debitis)
        dilatae = {}
    else:
        additae = {}
        portae = _portae_debitas_addere(viae, portae, excusatae,
                                        additae_out=additae)
        portae, _, _, dilatae = _portas_ordinare(portae, additae, plena)
    recepta = []
    for p in portae:
        nomen, filtrum = (p, None) if isinstance(p, str) else p
        via = porta_umbra(nomen, filtrum)
        r = exspectare(via, tectum)
        acta = open(via + '.acta').read()
        tot = _totum_actorum(acta)
        if tot is None:
            praef = {'radix': '', 'silva': 'silva.', 'css': 'css.',
                     'materia': 'materia.', 'md': 'md.', 'html': 'html.',
                     'briar': 'briar.', 'crusta': 'crusta.',
                     'oratio': 'oratio.', 'toml': 'toml.',
                     'xml': 'xml.',
                     'umbrator': 'umbrator.'}.get(nomen)
            if praef is not None:
                ss = mensurae(praef, 1, plenae=False)
                if ss and (time.time() - float(ss[0].mensurae.get('suita.tempus.totum', 0)) > 0):
                    tot = ss[0].mensurae.get('suita.tempus.totum')
        recepta.append((via, nomen, r, tot))
        if not r.sana:
            rel = relatio_fracturarum(r.fracturae) or '\n' + acta[-800:]
            raise SilvaError('porta umbrae %s non sana: %s%s\n(acta: %s.acta;'
                             ' receptum et clone servata - post inspectionem'
                             ' silva.receptum_delere(%r))'
                             % (nomen, r.compendium, rel, via, via))
    h = None
    if not siccum:
        h = commissio(nuntius, viae, portae=[v for v, _, _, _ in recepta],
                      verificare=verificare, _debitae_additae=True,
                      _fabrica_facta=True, _dilatae=dilatae)
    for v, _, _, _ in recepta:
        receptum_delere(v)
    return h, [(n, r.compendium, tot) for _, n, r, tot in recepta]


# ---------------------------------------------------------------- planta

# TECTUM TEMPORIS plantae (II.7c, 2026-12-08): planta quae programma
# in ansam infinitam vertit portam sine fine tenebat (officina II.7:
# XXII horae; II.7b: IV dies) - nec rubra nec viridis, et fons
# plantatus interim in disco manebat. Vigil post 'mora' secundas
# PROLEM NOVAM processus huius necat (ps: descendentes qui ante cursum
# portae non erant - legatus residens aliaque priora intacta manent)
# et necare pergit donec porta redeat (cursor necatus gradum proximum
# gignere potest). Portae per vias plures gignunt (_curre,
# bin/fabrica, subprocess crudus) - ideo proles tota, non canalis unus.
PLANTA_MORA = 1800


def _proles(radix):
    """pid omnium descendentium processus 'radix' (ps ipsum exceptum)"""
    ps = subprocess.Popen(['ps', '-axo', 'pid=,ppid='],
                          stdout=subprocess.PIPE, text=True)
    effusum = ps.communicate()[0]
    filii = {}
    for linea in effusum.splitlines():
        partes = linea.split()
        if len(partes) == 2 and partes[0].isdigit() and partes[1].isdigit():
            filii.setdefault(int(partes[1]), []).append(int(partes[0]))
    omnes = set()
    acervus = [radix]
    while acervus:
        for f in filii.get(acervus.pop(), ()):
            if f not in omnes and f != ps.pid:
                omnes.add(f)
                acervus.append(f)
    return omnes


class _Vigil(object):
    """custos temporis circa cursum unum portae: 'with _Vigil(mora) as
    v: ...'; post exitum v.expiravit dicit an tectum transierit (tum
    proles nova necata est et fructus portae NIHIL probat)."""

    def __init__(self, mora):
        self.mora = mora
        self.expiravit = False
        self.necati = 0
        self._finis = threading.Event()
        self._filum = None
        self._ante = set()

    def _vigilare(self):
        if self._finis.wait(self.mora):
            return
        self.expiravit = True
        while True:
            for pid in _proles(os.getpid()) - self._ante:
                try:
                    os.kill(pid, signal.SIGKILL)
                    self.necati += 1
                except OSError:
                    pass
            if self._finis.wait(0.2):
                return

    def __enter__(self):
        self._ante = _proles(os.getpid())
        self._filum = threading.Thread(target=self._vigilare, daemon=True)
        self._filum.start()
        return self

    def __exit__(self, *_):
        self._finis.set()
        self._filum.join()
        return False


def planta(via, vetus, novus, porta_nomen, filtrum=None, tolerans=True,
           mora=None):
    """ritus culpae plantatae uno vocamine: ancora vetus -> novus, porta
    RUBRA esse debet (et cucurrisse, et aedificatio non fracta),
    reversio, porta VIRIDIS esse debet - reversio in 'finally' etiam
    per errorem. porta_nomen: nomen portae aut functio (via) -> Porta.
    Reddit (rubra, viridis) compendia. mora: tectum temporis cursus
    cuiusque portae in secundis (None = PLANTA_MORA); transitum =
    SilvaError 'planta PENDET' post fontem restitutum - exitus TERTIUS,
    nec rubrum nec viride."""
    if mora is None:
        mora = PLANTA_MORA
    e = Editio(via)
    e.replace(vetus, novus, tolerans=tolerans)
    ante = e.originalis
    plantata = e.textus
    # praevolatus: planta compilans quaeritur - clang -fsyntax-only super
    # copiam (plagula viva intacta, porta non cursa) ante ritum; planta
    # aedificationem frangens (parametrum inutile sub -Werror, B1.1)
    # cursum totum portae olim perdebat
    causa = syntaxis(via, plantata) if via.endswith(('.c', '.h')) else None
    if causa:
        raise SilvaError('planta non compilat (praevolatus, nihil cursum):'
                         ' %s' % causa)

    def currere(gradus):
        pendet = ('planta PENDET (%s): porta ultra %s s cucurrit - '
                  'proles necata, fons restitutus; nec rubra nec viridis'
                  % (gradus, mora))
        with _Vigil(mora) as vigil:
            try:
                if callable(porta_nomen):
                    fructus = porta_nomen(via)
                else:
                    fructus = porta(porta_nomen, filtrum)
            except Exception:
                # porta cuius proles necata est saepe ipsa levat -
                # causa vera tectum est, non error eius
                if vigil.expiravit:
                    raise SilvaError(pendet)
                raise
        if vigil.expiravit:
            raise SilvaError(pendet)
        return fructus

    with open(_absoluta(via), 'w') as f:
        f.write(plantata)
    try:
        rubra = currere('cum planta')
        # fractura aedificationis = linea diagnostica compilatoris aut
        # nexoris, aut 'FRACTA (compilatio)' cursoris - NON 'error:'
        # ubicumque: porta quae erratum alienum imprimit (crusta
        # differentia: 'bash: ... syntax error: unexpected ...') rubra
        # vera est (2026-09-16, P11b)
        if re.search(r'^(?:\S+:\d+:\d+: (?:fatal )?error:'
                     r'|(?:clang|cc|gcc|ld): error:)'
                     r'|FRACTA \(compilatio\)',
                     rubra.acta or '', re.M):
            raise SilvaError('planta AEDIFICATIONEM fregit (error:) - '
                             'nihil probat; planta compilans quaeritur')
        if not rubra.cucurrit:
            raise SilvaError('porta cum planta non cucurrit (%s)'
                             % rubra.compendium)
        if rubra.sana:
            raise SilvaError('porta cum planta VIRIDIS - porta muta:'
                             ' %s' % rubra.compendium)
    finally:
        with open(_absoluta(via), 'w') as f:
            f.write(ante)
    viridis = currere('post reversionem')
    if not viridis.sana:
        raise SilvaError('porta post reversionem non viridis: %s'
                         % viridis.compendium)
    # testimonium rubrum servatur (acta rubra a cursu viridi obteruntur -
    # receptum vivum quoque): compendium + quae probationes ruberint et
    # qua linea, ET acta rubra INTEGRA in build/portae/<porta>.planta_rubra
    # .acta - compendium unius lineae assertionem fractam non semper
    # nominat (2026-09-07: linea fixturae interioris 'planta rubra: ficta'
    # pro assertione vera portae pythonicae)
    titulus = porta_nomen if isinstance(porta_nomen, str) \
        else getattr(porta_nomen, '__name__', 'functio')
    os.makedirs(PORTAE_DIR, exist_ok=True)
    via_rubra = os.path.join(PORTAE_DIR, re.sub(r'[^A-Za-z0-9_.-]+', '_', titulus)
                             + '.planta_rubra.acta')
    with open(via_rubra, 'w') as f:
        f.write(rubra.acta or '')
    rubrum = rubra.compendium
    if rubra.fracturae:
        rubrum += ' | fractae: ' + ', '.join(
            '%s (%s)' % (f.nomen, _summa_fracturae(f)) for f in rubra.fracturae)
    print('planta rubra: %s (acta: %s)' % (rubrum, via_rubra))
    return rubrum, viridis.compendium


# ---------------------------------------------------------------- sera

# SERA cursorum (tools/sera.sh, 2026-09-07) in Pythone: lex eadem
# (directorium mkdir atomicum cum 'radix' et 'pid'; vetus = tenens
# mortuus / radix aliena (sera in clonem umbrae copiata) / aetas > LX
# min / sine pid > I min; reentrantia per SERA_TENTA in ambitu).
# Pythonica eam tenet ubi ipsa in directorium aedificationis suitae
# legit aut scribit (probatio_currere: binarium suitae currit - cursor
# alienus id recompilans binarium currens obtereret, 137); cursores
# quos intra 'with' vocat reentrant. Porta: tools/sera_fumus.sh
# gradus X (utrumque contra alterum).
import contextlib


class Sera(object):
    def __init__(self, via, tectum=None):
        if not via.endswith('.sera'):
            raise SilvaError('sera: via sine suffixo .sera refutata: %s'
                             % via)
        self.via = _absoluta(via)
        self.tectum = int(os.environ.get('SERA_TECTUM', 600)) \
            if tectum is None else tectum
        self.capta = False
        self._prior = None

    def _tenens(self):
        try:
            return open(os.path.join(self.via, 'pid')).read().strip()
        except (IOError, OSError):
            return ''

    def _vetus(self):
        pid = self._tenens()
        try:
            aetas = time.time() - os.stat(self.via).st_mtime
        except OSError:
            return False
        if not pid:
            return aetas > 60
        try:
            radix = open(os.path.join(self.via, 'radix')).read().strip()
        except (IOError, OSError):
            radix = ''
        if radix != RADIX:
            return True
        if not _pid_vivus(pid):
            return True
        return aetas > 3600

    def __enter__(self):
        import shutil
        if os.environ.get('SERA_TENTA') == self.via:
            return self                          # avus tenet
        os.makedirs(os.path.dirname(self.via), exist_ok=True)
        t0 = time.time()
        nuntiatum = False
        while True:
            try:
                os.mkdir(self.via)
                break
            except FileExistsError:
                if self._vetus():
                    shutil.rmtree(self.via, ignore_errors=True)
                    continue
                if not nuntiatum:
                    print('sera: %s tenetur (pid %s) - exspecto usque ad %ds'
                          % (self.via, self._tenens() or '?', self.tectum),
                          file=sys.stderr)
                    nuntiatum = True
                if time.time() - t0 >= self.tectum:
                    raise SilvaError('sera %s tenetur post %ds (pid %s) -'
                                     ' nihil cursum' % (self.via, self.tectum,
                                                        self._tenens() or '?'))
                time.sleep(1)
        with open(os.path.join(self.via, 'radix'), 'w') as f:
            f.write(RADIX + '\n')
        with open(os.path.join(self.via, 'pid'), 'w') as f:
            f.write('%d\n' % os.getpid())
        self.capta = True
        self._prior = os.environ.get('SERA_TENTA')
        os.environ['SERA_TENTA'] = self.via
        return self

    def __exit__(self, *ignota):
        import shutil
        if self.capta:
            if self._tenens() == str(os.getpid()):
                shutil.rmtree(self.via, ignore_errors=True)
            if self._prior is None:
                os.environ.pop('SERA_TENTA', None)
            else:
                os.environ['SERA_TENTA'] = self._prior
            self.capta = False
        return False


def sera(via, tectum=None):
    """with silva.sera('oratio/build/cursor.sera'): ... - sera cursorum
    (tools/sera.sh), tectum secunda (SERA_TECTUM, DC)"""
    return Sera(via, tectum)


def sera_suitae(suita, tectum=None):
    """sera cursoris suitae (eadem quam cursor eius capit): radix
    build/cursor.sera, ceterae <suita>/build/cursor.sera"""
    if suita not in SUITAE:
        raise SilvaError('suita ignota: %s (notae: %s)'
                         % (suita, ', '.join(sorted(SUITAE))))
    d = os.path.dirname(SUITAE[suita][0])       # '' radix, 'silva' ...
    return Sera(os.path.join(d, 'build', 'cursor.sera') if d
                else os.path.join('build', 'cursor.sera'), tectum)


# ---------------------------------------------------------------- probatio una

# suita -> (directorium fontium, porta, via binarii (% nomen)). Cursores
# omnes probationem e RADICE incipiunt; sub-suitae radicem per
# RHUBARB_RADIX praebent (defaltum in probationibus '..' = cursus manualis
# ex silva/ - e radice sine ambitu 'corpus non apertum' fallit, 2026-09-02);
# radix binaria in build/probationes/<nomen> aedificat (olim /tmp/<nomen>
# fixum - collisio inter arbores et clones umbrae, 2026-09-04).
SUITAE = {
    'radix': ('probationes', 'build/probationes/%s'),
    'silva': ('silva/probationes', 'silva/build/%s'),
    'css': ('css/probationes', 'css/build/%s'),
    'materia': ('materia/probationes', 'materia/build/%s'),
    'md': ('md/probationes', 'md/build/%s'),
    'html': ('html/probationes', 'html/build/%s'),
    'crusta': ('crusta/probationes', 'crusta/build/%s'),
    'toml': ('toml/probationes', 'toml/build/%s'),
    'xml': ('xml/probationes', 'xml/build/%s'),
    'umbrator': ('umbrator/probationes', 'umbrator/build/%s'),
    'briar': ('briar/probationes', 'briar/build/%s'),
    'oratio': ('oratio/probationes', 'oratio/build/%s'),
    'officina': ('officina/probationes', 'officina/build/%s'),
    'gesta': ('gesta/probationes', 'gesta/build/%s'),
    'tessera': ('tessera/probationes', 'tessera/build/%s'),
    'saltuarius': ('saltuarius/probationes', 'saltuarius/build/%s'),
    'ludus_tessera': ('ludus_tessera/probationes',
                      'ludus_tessera/build/%s'),
}
Cursus = namedtuple('Cursus', 'nomen suita rc secunda acta fracturae partitio'
                    ' via_partitionis', defaults=(None,))


def _binarium_probationis(suita, nomen):
    """via binarii probationis (radici relativa). Suita CONVERSA (cursores
    ad gradus: compositum in PORTAE_GRADUUM, cursor = ianua 'bin/fabrica
    probare') binarium in area membri habet - <sub>/build/ binaria
    cursoris veteris STALA servat. radix excipitur: compositum habet sed
    compile_tests.sh (filtrum, aedificare) adhuc build/probationes/
    struit."""
    compositum = PORTAE_GRADUUM.get(suita)
    if compositum is not None and suita != 'radix':
        return 'build/fabrica/area/%s/%s/%s' % (compositum, nomen, nomen)
    return SUITAE[suita][1] % nomen


def probatio_suita(nomen):
    """suita cui probatio nominata pertinet (fons <dir>/<nomen>.c)"""
    for suita, (fontes, _) in SUITAE.items():
        if os.path.exists(os.path.join(RADIX, fontes, nomen + '.c')):
            return suita
    raise SilvaError('probatio ignota: %s (fons in nulla suita: %s)'
                     % (nomen, ', '.join(sorted(SUITAE))))


def _partitio(pid, secunda, via_effusus):
    """sample <pid> <secunda> -> [(numerus, functio, bibliotheca)] ex tabula
    'Sort by top of stack' (folia: ubi tempus consumitur), ordine ponderis;
    effusus crudus in via_effusus (arbor vocationum tota)"""
    # sample rc 255 sine nuntio = attachio fracta (processus in exec, onus
    # machinae: porta pythonica sub commissione T19b semel, 2026-09-07) -
    # iterum dum processus vivit, ter; mortuus = error verus
    conatus = 0
    while True:
        r = _curre(['sample', str(pid), str(secunda), '-mayDie', '-file',
                    via_effusus])
        if r.returncode == 0 and os.path.exists(via_effusus):
            break
        conatus += 1
        if conatus >= 3 or not _pid_vivus(pid):
            raise SilvaError('sample fractum (rc=%d, conatus %d): %s'
                             % (r.returncode, conatus,
                                (r.stdout + r.stderr).strip()[-300:]))
        time.sleep(0.2)
    folia = []
    f = False
    for l in open(via_effusus, errors='replace'):
        if l.startswith('Sort by top of stack'):
            f = True
            continue
        if not f:
            continue
        m = re.match(r'\s+(\S+)\s+\(in ([^)]+)\)\s+(\d+)\s*$', l)
        if m:
            folia.append((int(m.group(3)), m.group(1), m.group(2)))
        elif folia and not l.strip():
            break
    return folia


def partitio_textus(partitio, tectum=15):
    """tabula foliorum: pars centesima, numerus, functio (bibliotheca)"""
    summa = sum(n for n, _, _ in partitio) or 1
    return '\n'.join('  %5.1f%%  %6d  %s  (%s)' % (100.0 * n / summa, n, fn, bib)
                     for n, fn, bib in partitio[:tectum])


def probatio_currere(nomen, aedificare=False, secunda=0, mora=2.0,
                     tectum=1800):
    """probationem UNAM currere sicut cursor eius (sub SERA suitae: cursor
    alienus binarium currens non recompilat): e radice, RHUBARB_RADIX
    praebita, binarium suitae. nomen = nomen probationis (suita ex fonte
    invenitur) aut via binarii exsecutabilis. aedificare: cursorem suitae
    cum filtro primum currere (aedificat ET currit semel - pretium
    acceptum; error aedificationis SilvaError cum relatione). secunda > 0:
    post moram (s) processum vivum per 'sample' secunda profilare ->
    Cursus.partitio = folia [(numerus, functio, bibliotheca)], effusus
    crudus build/sample/<nomen>.probatio.txt. Reddit Cursus(nomen, suita,
    rc, secunda cursus, acta, fracturae (generica, si rc != 0), partitio)."""
    suita = None if ('/' in nomen and os.path.exists(nomen)) \
        else probatio_suita(nomen)
    with (sera_suitae(suita) if suita else contextlib.nullcontext()):
        return _probatio_currere(nomen, aedificare, secunda, mora, tectum)


def _probatio_currere(nomen, aedificare, secunda, mora, tectum):
    if '/' in nomen and os.path.exists(nomen):
        suita, binarium = '?', os.path.abspath(nomen)
        titulus = os.path.basename(nomen)
    else:
        suita = probatio_suita(nomen)
        titulus = nomen
        if aedificare:
            p = porta(suita, nomen)
            if not p.cucurrit or re.search(r'\berror:|COMPILATION FAILED|'
                                           r'FRACTA \(compilatio\)', p.acta):
                raise SilvaError('aedificatio %s fracta (%s)%s' % (
                    nomen, p.compendium,
                    relatio_fracturarum(p.fracturae) or '\n' + p.acta[-800:]))
        binarium = os.path.join(RADIX, _binarium_probationis(suita, nomen))
        if not os.path.exists(binarium):
            raise SilvaError('binarium absens: %s (aedificare=True ut cursor'
                             ' suitae id aedificet)' % binarium)
    ambitus = dict(os.environ)
    ambitus['RHUBARB_RADIX'] = RADIX
    via_acta = tempfile.NamedTemporaryFile(prefix='cursus.', suffix='.log',
                                           delete=False)
    via_acta.close()
    t0 = time.time()
    with open(via_acta.name, 'wb') as effusus:
        proc = subprocess.Popen([binarium], cwd=RADIX, env=ambitus,
                                stdin=subprocess.DEVNULL, stdout=effusus,
                                stderr=subprocess.STDOUT)
        partitio = []
        via_p = None
        if secunda > 0:
            finis_morae = time.time() + mora
            while time.time() < finis_morae and proc.poll() is None:
                time.sleep(0.05)
            if proc.poll() is None:
                os.makedirs(os.path.join(RADIX, 'build', 'sample'),
                            exist_ok=True)
                via_p = os.path.join(RADIX, 'build', 'sample',
                                     titulus + '.probatio.txt')
                partitio = _partitio(proc.pid, secunda, via_p)
        try:
            rc = proc.wait(timeout=tectum)
        except subprocess.TimeoutExpired:
            proc.kill()
            rc = proc.wait()
            raise SilvaError('probatio %s tectum %ds excessit (occisa)'
                             % (titulus, tectum))
    t1 = time.time()
    acta = _ANSI.sub('', open(via_acta.name, errors='replace').read())
    os.unlink(via_acta.name)
    fr = [] if rc == 0 else fracturae(acta, titulus, forma='generica')
    return Cursus(titulus, suita, rc, t1 - t0, acta, fr, partitio, via_p)


def _partitio_arbor(via):
    """arbor vocationum ex effusu 'sample' (sectio 'Call graph'):
    [(altitudo, numerus, functio)] ordine plagulae; numerus = exempla
    INCLUSIVA subarboris illius"""
    frusta = []
    f = False
    for l in open(via, errors='replace'):
        if l.startswith('Call graph'):
            f = True
            continue
        if l.startswith('Total number in stack'):
            break
        if not f:
            continue
        m = re.match(r'^([\s+!:|]*)(\d+) (\S+)', l)
        if m:
            frusta.append((len(m.group(1)), int(m.group(2)), m.group(3)))
    return frusta


def partitio_inclusivum(via, tectum=30):
    """tempus INCLUSIVUM per functionem ex effusu sample - recursione
    COLLAPSA: occurrentia functionis sub se ipsa non numeratur (summa
    ingenua per gradus recursionis ambulatores recursivos septies
    inflabat, 2026-09-02). [(pars, numerus, functio)] ordine ponderis;
    fila/start/main omissa."""
    frusta = _partitio_arbor(via)
    summae = {}
    acervus = []
    totum = frusta[0][1] if frusta else 1
    for altitudo, n, fn in frusta:
        while acervus and acervus[-1][0] >= altitudo:
            acervus.pop()
        if fn not in [s[1] for s in acervus]:
            summae[fn] = summae.get(fn, 0) + n
        acervus.append((altitudo, fn))
    ordo = sorted(summae.items(), key=lambda kv: -kv[1])
    exitus = []
    for fn, n in ordo:
        if fn.startswith('Thread') or fn in ('start', 'main'):
            continue
        exitus.append((100.0 * n / totum, n, fn))
        if len(exitus) >= tectum:
            break
    return exitus


def partitio_viae(via, functio, minimum=0, tectum=12):
    """semitae vocationum quae in 'functio' desinunt, a main deorsum:
    [(numerus, 'a > b×3 > functio')] ordine ponderis - cursus eiusdem
    functionis (recursio) in unum 'fn×k' comprimitur, occurrentia
    functionis sub se ipsa omissa (numeratur semel, in summo)."""
    frusta = _partitio_arbor(via)
    acervus = []
    summae = {}
    for altitudo, n, fn in frusta:
        while acervus and acervus[-1][0] >= altitudo:
            acervus.pop()
        catena = [s[1] for s in acervus]
        if fn == functio and functio not in catena:
            if 'main' in catena:
                catena = catena[catena.index('main') + 1:]
            catena = catena + [fn]
            compressa = []
            for c in catena:
                if compressa and compressa[-1][0] == c:
                    compressa[-1][1] += 1
                else:
                    compressa.append([c, 1])
            clavis = ' > '.join(c if k == 1 else '%s×%d' % (c, k)
                                for c, k in compressa)
            summae[clavis] = summae.get(clavis, 0) + n
        acervus.append((altitudo, fn))
    ordo = sorted(summae.items(), key=lambda kv: -kv[1])
    return [(n, s) for s, n in ordo if n >= minimum][:tectum]


def partitio_inclusivum_textus(inclusivum, tectum=15):
    return '\n'.join('  %5.1f%%  %6d  %s' % (p, n, fn)
                     for p, n, fn in inclusivum[:tectum])


def cursus_textus(c, tectum=15):
    """compendium cursus: verdictum, tempus, compendium credo, fracturae,
    partitio (si sumptum)"""
    m = re.search(r'Totalis:\s*(\d+).*?Fracti:\s*(\d+).*?Conditio: ([^\n]*)',
                  c.acta, re.S)
    credo_ = ('assertiones %s, fractae %s, %s' % m.groups()) if m \
        else '(compendium credo absens)'
    lineae = ['%s (%s): exitus %d, %.2f s - %s'
              % (c.nomen, c.suita, c.rc, c.secunda, credo_)]
    if c.fracturae:
        lineae.append(relatio_fracturarum(c.fracturae).lstrip('\n'))
    if c.partitio:
        lineae.append('partitio (folia, %d exempla):'
                      % sum(n for n, _, _ in c.partitio))
        lineae.append(partitio_textus(c.partitio, tectum))
    if c.via_partitionis and os.path.exists(c.via_partitionis):
        lineae.append('partitio (inclusivum, recursione collapsa):')
        lineae.append(partitio_inclusivum_textus(
            partitio_inclusivum(c.via_partitionis), tectum))
        lineae.append('  (semitae: partitio_viae(%r, functio))' % c.via_partitionis)
    return '\n'.join(lineae)


# ---------------------------------------------------------------- imagines

# Oraculum identitatis octetorum: effusus imperii per plagulam ANTE
# mutationem servatus, POST conlatus - methodus probationis domus
# (aequivalentia parsurae, clausurae aedilis, lineae census) quae ter
# uno die manu gyro crustae scribebatur (2026-09-02).
IMAGINES_DIR = os.path.join(RADIX, 'build', 'imagines')
Imago = namedtuple('Imago', 'nomen via imperium plagulae numerus')


class Collatio(object):
    """fructus imago_conferre: eaedem / diversae / absentes (in imagine,
    non in lista) / novae (in lista, sine imagine); .sana = eaedem
    solae"""

    def __init__(self, nomen, eaedem, diversae, absentes, novae):
        self.nomen = nomen
        self.eaedem = eaedem
        self.diversae = diversae
        self.absentes = absentes
        self.novae = novae

    @property
    def sana(self):
        return not (self.diversae or self.absentes or self.novae)

    def __str__(self):
        s = 'imago %s: %d eaedem, %d diversae, %d absentes, %d novae' % (
            self.nomen, len(self.eaedem), len(self.diversae),
            len(self.absentes), len(self.novae))
        for titulus, lista in (('diversae', self.diversae),
                               ('absentes', self.absentes),
                               ('novae', self.novae)):
            for v in lista[:20]:
                s += '\n  %s: %s' % (titulus[:-1], v)
            if len(lista) > 20:
                s += '\n  ... (%d plures)' % (len(lista) - 20)
        return s


def _imago_nomen_plagulae(via):
    return via.replace('/', '__')


def _imago_currere(imperium, via):
    args = ([via if a == '{}' else a for a in imperium]
            if '{}' in imperium else list(imperium) + [via])
    r = subprocess.run(args, cwd=RADIX, stdout=subprocess.PIPE,
                       stderr=subprocess.PIPE)
    return r.returncode, r.stdout


def imago_capere(nomen, imperium, plagulae):
    """imaginem effusus imperii per plagulam servare: build/imagines/
    <nomen>/<via>.out (octeti stdout) + .rc, manifestum.json (imperium,
    plagulae, HEAD, momentum). imperium: lista argumentorum, '{}' = via
    plagulae (absens: via appenditur). Imago prior eiusdem nominis
    deletur."""
    import json as _json
    import shutil
    _nomen_planum(nomen, 'nomen imaginis')
    d = os.path.join(IMAGINES_DIR, nomen)
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d)
    for via in plagulae:
        rc, octeti = _imago_currere(imperium, via)
        basis = os.path.join(d, _imago_nomen_plagulae(via))
        with open(basis + '.out', 'wb') as f:
            f.write(octeti)
        with open(basis + '.rc', 'w') as f:
            f.write(str(rc))
    with open(os.path.join(d, 'manifestum.json'), 'w') as f:
        _json.dump({'imperium': list(imperium), 'plagulae': list(plagulae),
                    'commissio': _curre(['git', 'rev-parse', '--short',
                                         'HEAD']).stdout.strip(),
                    'momentum': time.time()}, f)
    return Imago(nomen, d, list(imperium), list(plagulae), len(plagulae))


def imago_manifestum(nomen):
    import json as _json
    _nomen_planum(nomen, 'nomen imaginis')
    via = os.path.join(IMAGINES_DIR, nomen, 'manifestum.json')
    if not os.path.exists(via):
        raise SilvaError('imago absens: %s (imago_capere primum)' % nomen)
    with open(via) as f:
        return _json.load(f)


def imago_conferre(nomen, imperium=None, plagulae=None):
    """imaginem cum effusu PRAESENTI conferre (idem imperium, eaedem
    plagulae nisi datae): Collatio; .sana = octeti et rc idem ubique.
    Effusus novus in <nomen>.post/ servatur (imago_differentia)."""
    m = imago_manifestum(nomen)
    imperium = list(imperium) if imperium is not None else m['imperium']
    plagulae = list(plagulae) if plagulae is not None else m['plagulae']
    d = os.path.join(IMAGINES_DIR, nomen)
    d_post = d + '.post'
    import shutil
    shutil.rmtree(d_post, ignore_errors=True)
    os.makedirs(d_post)
    eaedem, diversae, novae = [], [], []
    for via in plagulae:
        rc, octeti = _imago_currere(imperium, via)
        basis = os.path.join(d, _imago_nomen_plagulae(via))
        basis_post = os.path.join(d_post, _imago_nomen_plagulae(via))
        with open(basis_post + '.out', 'wb') as f:
            f.write(octeti)
        with open(basis_post + '.rc', 'w') as f:
            f.write(str(rc))
        if not os.path.exists(basis + '.out'):
            novae.append(via)
            continue
        with open(basis + '.out', 'rb') as f:
            antea = f.read()
        rc_antea = open(basis + '.rc').read().strip()
        if antea == octeti and rc_antea == str(rc):
            eaedem.append(via)
        else:
            diversae.append(via)
    absentes = [v for v in m['plagulae'] if v not in plagulae]
    return Collatio(nomen, eaedem, diversae, absentes, novae)


def imago_differentia(nomen, via, contextus=3):
    """differentia unificata effusus imaginis contra effusum ultimae
    conlationis (<nomen>.post) pro plagula una"""
    _nomen_planum(nomen, 'nomen imaginis')
    d = os.path.join(IMAGINES_DIR, nomen)
    a = os.path.join(d, _imago_nomen_plagulae(via) + '.out')
    b = os.path.join(d + '.post', _imago_nomen_plagulae(via) + '.out')
    for v in (a, b):
        if not os.path.exists(v):
            raise SilvaError('effusus absens: %s' % v)
    ta = open(a, errors='replace').read().splitlines(True)
    tb = open(b, errors='replace').read().splitlines(True)
    return ''.join(difflib.unified_diff(ta, tb, 'imago/' + via,
                                        'nunc/' + via, n=contextus))


# ---------------------------------------------------------------- mensurae

VOLUMEN_MENSURARUM = os.path.expanduser('~/.rhubarb/mensurae.volumen')
Sessio = namedtuple('Sessio', 'clavis momentum commissio mensurae')


def mensurae(praefixum='', quantum=1, plenae=True, via=None):
    """Sessiones suitae ex volumine mensoris, recentissimae primum:
    praefixum '' = radix, 'silva.' = silva (tools/mensor_suitae.sh).
    Tituli praefixo EXUTI (suita.tempus.totum, probatio.cursus.X ...)
    ut claves suitarum omnium eaedem sint. plenae: solae sessiones cum
    suita.probationes.totae >= dimidium maximi (cursus filtrati
    exclusi, ut facies). [] si volumen abest."""
    import sqlite3
    v = via or VOLUMEN_MENSURARUM
    if not os.path.exists(v):
        return []
    db = sqlite3.connect(v)
    rows = db.execute("select momentum, genus, datum from acta"
                      " where genus in ('sessio','mensura') order by seq"
                      ).fetchall()
    db.close()
    meta = {}
    mens = {}
    ordo = []
    for mom, g, d in rows:
        p = d.split('\t')
        if g == 'sessio':
            meta[p[0]] = (mom, p[2][:8] if len(p) > 2 else '')
            continue
        if len(p) < 6 or not p[3].startswith(praefixum):
            continue
        cauda = p[3][len(praefixum):]
        if cauda.split('.')[0] not in ('suita', 'probatio'):
            continue
        if p[0] not in mens:
            mens[p[0]] = {}
            ordo.append(p[0])
        try:
            mens[p[0]][cauda] = float(p[4])
        except ValueError:
            pass
    sessiones = [s for s in ordo if 'suita.tempus.totum' in mens[s]]
    if plenae and sessiones:
        maximum = max(mens[s].get('suita.probationes.totae', 0)
                      for s in sessiones)
        sessiones = [s for s in sessiones
                     if mens[s].get('suita.probationes.totae', 0) * 2
                     >= maximum]
    exitus = []
    for s in reversed(sessiones[-quantum:]):
        mom, comm = meta.get(s, ('', ''))
        exitus.append(Sessio(s, mom, comm, mens[s]))
    return exitus


def compendium_mensurae(sessio, quantum=5):
    """textus: totum/cursus/compilatio/praevolatus + probationes
    tardissimae"""
    m = sessio.mensurae
    lineae = ['sessio %s %s %s: totum %.1fs cursus %.1fs compilatio %.1fs'
              ' praevolatus %.1fs probationes %d' % (
                  sessio.clavis, sessio.momentum[:16], sessio.commissio,
                  m.get('suita.tempus.totum', 0),
                  m.get('suita.tempus.cursus', 0),
                  m.get('suita.tempus.compilatio', 0),
                  m.get('suita.tempus.praevolatus', 0),
                  int(m.get('suita.probationes.totae', 0)))]
    tarda = sorted(((v, k) for k, v in m.items()
                    if k.startswith('probatio.cursus.')), reverse=True)
    for v, k in tarda[:quantum]:
        lineae.append('  %8.2fs  %s' % (v, k[len('probatio.cursus.'):]))
    return '\n'.join(lineae)


Mensura = namedtuple('Mensura', 'via parsare_ms lexare_ms phases allocationes usus ordo'
                    ' campi', defaults=(None,))


Coctio = namedtuple('Coctio', 'rc recens viae acta')


def registrum_coquere(via, scribere=False):
    """involucrum tenue instrumenti C89 ./materia/coquere.sh (registrum
    coctum ex declaratione STML, 2026-09-15): via declarationis radici
    relativa. Sine scribere = comparatio (rc 0 recens, 1 RANCIDUM, 2
    recusatio/defectus); scribere=True plagulas scribit. viae = plagulae
    generatae nominatae in effusione (recens:/scriptum:), radici
    relativae. Instrumentum ipsum iudicat et generat - hic nihil
    interpretatur praeter effusionem."""
    args = ['./materia/coquere.sh', via] + (['-scribere'] if scribere else [])
    r = _curre(args)
    acta = r.stdout + r.stderr
    viae = []
    for linea in r.stdout.splitlines():
        for praefixum in ('recens: ', 'scriptum: '):
            if linea.startswith(praefixum):
                v = linea[len(praefixum):].strip()
                radix = RADIX + '/'
                viae.append(v[len(radix):] if v.startswith(radix) else v)
    return Coctio(r.returncode, r.returncode == 0 and not scribere, viae, acta)


def metiri(via, n=7, nudum=False):
    """computus min-of-n (singuli +-X%): parsare/lexare ms, phases,
    allocationes, usus - pro A/B optimizationum. Instrumentum ex
    suffixo: .css -> css/computus.sh, .md -> md/computus.sh, .html ->
    html/computus.sh, .sh -> crusta/computus.sh, .txt ->
    oratio/computus.sh, .toml -> toml/computus.sh (semita
    materiae; phases emittendi/arbor_scribendi/arbor_legendi/comparandi),
    aliter silva/computus.sh (lex/expansio/glr/commissio). Columnae per
    TITULOS capitis '#' lectae (campi = dict cursus optimi), ordo =
    ordo TSV crudus."""
    cliens = ('css' if via.endswith('.css')
              else 'md' if via.endswith('.md')
              else 'html' if via.endswith('.html')
              else 'crusta' if via.endswith('.sh')
              else 'oratio' if via.endswith('.txt')
              else 'toml' if via.endswith('.toml') else None)
    best = None
    for _ in range(n):
        if cliens:
            args = ['./%s/computus.sh' % cliens, _absoluta(via), '-machina']
        else:
            args = ['./silva/computus.sh', _absoluta(via), '-machina'] \
                + (['-nudum'] if nudum else [])
        out = _curre(args).stdout.splitlines()
        caput = [l[1:].strip().split('\t') for l in out if l.startswith('#')]
        rows = [l.split('\t') for l in out if l and not l.startswith('#')]
        if not rows or not caput:
            raise SilvaError('computus sine ordine: %s' % via)
        campi = dict(zip(caput[0], rows[0]))
        v = float(campi['ms_parsandi'])
        if best is None or v < best[0]:
            best = (v, rows[0], campi)
    v, r, campi = best
    if cliens:
        phases = dict((k[3:], float(campi[k])) for k in
                      ('ms_emittendi', 'ms_arbor_scribendi',
                       'ms_arbor_legendi', 'ms_comparandi') if k in campi)
        lexare = 0.0
    else:
        phases = dict((k[3:], float(campi[k])) for k in
                      ('ph_lexandi', 'ph_expandendi', 'ph_glr',
                       'ph_committendi') if k in campi)
        phases = {'lex': phases.get('lexandi', 0.0),
                  'expansio': phases.get('expandendi', 0.0),
                  'glr': phases.get('glr', 0.0),
                  'commissio': phases.get('committendi', 0.0)}
        lexare = float(campi.get('ms_lexandi', 0))
    return Mensura(via, v, lexare, phases, int(campi['allocationes']),
                   int(campi['usus']), r, campi)


# ---------------------------------------------------------------- selecta

Selectum = namedtuple('Selectum', 'linea_a linea_b textus')


def selecta(via, selector, intra=None):
    """sedes structurales per selectorem (selecta.sh): [Selectum] cum
    lineis et textu byte-exacto - ancorae sine textu litterali"""
    args = ['./silva/selecta.sh', _absoluta(via), selector, '-omnia']
    if intra:
        args += ['-intra', intra]
    r = _curre(args)
    if r.returncode == 2:
        raise SilvaError('selecta fractus: %s' % r.stderr.strip()[-200:])
    exitus = []
    caput = re.compile(r'^\[(.+):(\d+)-(\d+)\]$')
    cur = None
    corpus_lineae = []
    for linea in r.stdout.splitlines():
        m = caput.match(linea)
        if m:
            if cur is not None:
                exitus.append(Selectum(cur[0], cur[1],
                                       '\n'.join(corpus_lineae).rstrip('\n')
                                       + '\n'))
            cur = (int(m.group(2)), int(m.group(3)))
            corpus_lineae = []
        elif cur is not None:
            corpus_lineae.append(linea)
    if cur is not None:
        exitus.append(Selectum(cur[0], cur[1],
                               '\n'.join(corpus_lineae).rstrip('\n') + '\n'))
    return exitus


def origo (via, linea, columna=None):
    """historia expansionis ad sedem (origo.sh) - textus"""
    sedes = '%d:%d' % (linea, columna) if columna else str(linea)
    return _curre(['./silva/origo.sh', _absoluta(via), sedes,
                   '-omnia']).stdout


def _cliens_materiae(via):
    """cliens materiae ex suffixo (instrumenta <cliens>/arbor.sh); None =
    C per silvam"""
    for suffixum, cliens in (('.sh', 'crusta'), ('.html', 'html'),
                             ('.md', 'md'), ('.txt', 'oratio'),
                             ('.toml', 'toml')):
        if via.endswith(suffixum):
            return cliens
    return None


def arbor(via, nudum=False, sedes=False):
    """documentum STML canonicum plagulae - textus. Instrumentum ex
    suffixo (ut metiri): .sh -> crusta/arbor.sh, .html -> html, .md -> md,
    .txt -> oratio, .toml -> toml (clientes materiae; proiectio tota, '-tacitus' eorum
    solum numerum octetorum imprimeret), aliter silva/arbor.sh (C;
    'nudum' solius silvae). sedes: VISIO sedium clientis materiae
    (attributa sedes="L:C-L:C" octeti="B-B" in omni elemento nodi et
    lexematis, involucrum visio="sedes"; lector materiae eam recusat) -
    silva (C) refutat."""
    cliens = _cliens_materiae(via)
    if cliens:
        if nudum:
            raise SilvaError('arbor: nudum solius silvae (C), non %s'
                             % cliens)
        args = ['./%s/arbor.sh' % cliens, _absoluta(via)]
        if sedes:
            args.append('-sedes')
        r = _curre(args)
        if r.returncode != 0:
            raise SilvaError('arbor %s fractus (rc %d): %s'
                             % (cliens, r.returncode,
                                r.stderr.strip()[-200:]))
        return r.stdout
    if sedes:
        raise SilvaError('arbor: sedes solius clientium materiae, non '
                         'silvae (C)')
    args = ['./silva/arbor.sh', _absoluta(via), '-tacitus']
    if nudum:
        args.append('-nudum')
    r = _curre(args)
    if r.returncode != 0 and not r.stdout:
        raise SilvaError('arbor fractus: %s' % r.stderr.strip()[-200:])
    return r.stdout


# ---------------------------------------------------------------- crusta: coctum

Coctum = namedtuple('Coctum', 'textus sana mala clausurae_absentes')


def coctum(via):
    """forma normalis plagulae .sh (crusta/coctum.sh = 'declare -f' bash
    5.2: commentaria et lineae vacuae abiectae, redirectiones post verba,
    substitutiones reimpressae) -> Coctum(textus, sana, mala,
    clausurae_absentes). Parsura non sana textum tamen reddit (sana
    False, numeri ex nuntio instrumenti). Duae plagulae eodem textu =
    bash eas idem legit: differentia semantica sine commentis."""
    if not via.endswith('.sh'):
        raise SilvaError('coctum: solum plagulae .sh (crusta): %s' % via)
    r = _curre(['./crusta/coctum.sh', _absoluta(via)])
    if r.returncode != 0:
        raise SilvaError('coctum fractum (rc %d): %s'
                         % (r.returncode, r.stderr.strip()[-200:]))
    m = re.search(r'mala (\d+), clausurae absentes (\d+)', r.stderr or '')
    if m:
        return Coctum(r.stdout, False, int(m.group(1)), int(m.group(2)))
    return Coctum(r.stdout, True, 0, 0)





def _stml_binarium():
    binarium = os.path.join(RADIX, 'bin', 'stml')
    if not os.path.exists(binarium):
        binarium = os.path.expanduser('~/.bin/stml')
    if not os.path.exists(binarium):
        raise SilvaError('stml absens - strue: ./tools/stml_struere.sh')
    return binarium






def _viae_expandere(viae):
    """via una, lista, aut forma git ('*.sh', 'crusta/**/*.sh': plagulae
    TRACTAE per git ls-files, ordine)"""
    if isinstance(viae, str):
        if any(c in viae for c in '*?['):
            r = _curre(['git', 'ls-files', viae])
            return [l for l in r.stdout.splitlines() if l]
        return [viae]
    return list(viae)


SedesRelata = namedtuple('SedesRelata',
                         'linea columna linea_finis columna_finis '
                         'initium finis nota')

Diagnosticum = namedtuple('Diagnosticum', 'via linea columna linea_finis '
                          'columna_finis initium finis gravitas codex '
                          'causa textus nota relata')






def _sedem_relatam(frustum):
    """'L:C-L:C@B-B|nota' -> SedesRelata (nota optionalis -> None).

    OCTETI quoque feruntur, sicut sedes primaria eos campis VI-VII
    fert: pictor (lib/excerptum) OCTETIS pingit, non lineis, ergo forma
    sine eis excerptum reddere non posset - quod porta reversionis
    instrumenti invenit.

    Scissio per ';' et '|' tuta est quia instrumentum utrumque (et TAB
    et NOVAM LINEAM) in nota spatio mutat antequam scribit: nota
    mutilari potest, campum scindere non potest."""
    sedes, _, nota = frustum.partition('|')
    sedes, _, octeti = sedes.partition('@')
    principium, _, terminus = sedes.partition('-')
    linea, _, columna = principium.partition(':')
    linea_finis, _, columna_finis = terminus.partition(':')
    octetus_primus, _, octetus_ultimus = octeti.partition('-')
    return SedesRelata(int(linea), int(columna), int(linea_finis),
                       int(columna_finis), int(octetus_primus),
                       int(octetus_ultimus), nota or None)



def diagnostica_materiae(viae):
    """diagnostica plagularum CLIENTIUM MATERIAE (.sh crusta, .css css) per
    ./tools/diagnostica.sh -machina: declarata in registro clientis et
    per materiam derivata, plus refutatio scriptoris
    (materia:scriptura). viae: via, lista, aut forma git. Reddit
    [Diagnosticum] ordine plagularum et octetorum; textus = segmentum
    fontis. Refutat si nihil iudicatum (exit 2).

    SEDES MULTIPLICES: 'relata' tupla SedesRelata est (vacua si nulla),
    'nota' nota sedis primariae aut None. Diagnosticum 'absentia'
    aperturam suam GRATIS fert - tractus nodi ipsius, nota 'hic
    coepit', primaria 'hic exspectatur'.

    NOMEN: 'diagnostica' SIMPLEX iam capta est (verdictum legati super
    plagulam C89 - aliud genus omnino: verdictum unum, non lista
    locata). Planum et spec nomen captum petiverunt; Python
    definitionem priorem TACITE obumbrat, ergo probatio manualis sola
    id invenit."""
    lista = _viae_expandere(viae)
    if not lista:
        raise SilvaError('diagnostica: nullae plagulae (%r)' % (viae,))
    absolutae = {_absoluta(v): v for v in lista}
    r = _curre(['./tools/diagnostica.sh', '-machina']
               + list(absolutae))
    if r.returncode == 2:
        raise SilvaError('diagnostica: nihil iudicatum: %s'
                         % (r.stderr or '').strip()[-200:])
    fontes = {}
    exitus = []
    for linea in r.stdout.splitlines():
        campi = linea.split('\t')
        if len(campi) != 12:
            raise SilvaError('diagnostica: linea TSV prava: %r' % linea)
        via = campi[0]
        initium, finis = int(campi[5]), int(campi[6])
        textus = ''
        if initium >= 0:
            if via not in fontes:
                with open(via, 'rb') as f:
                    fontes[via] = f.read()
            textus = fontes[via][initium:finis].decode('utf-8', 'replace')
        relata = tuple(_sedem_relatam(f)
                       for f in campi[10].split(';') if f)
        exitus.append(Diagnosticum(absolutae.get(via, via), int(campi[1]),
                                   int(campi[2]), int(campi[3]),
                                   int(campi[4]), initium, finis,
                                   campi[7], campi[8], campi[9], textus,
                                   campi[11] or None, relata))
    return exitus
















def differre_git(via, ref_vetus='HEAD', ref_novum=None,
                 gradus='cosmetica'):
    """differentia unitatum contra historiam git (arbor operis
    ordinaria) cum verdicto"""
    args = ['./silva/differre.sh', '-git', via, ref_vetus]
    if ref_novum:
        args.append(ref_novum)
    args += ['-machina', '-verdictum', gradus]
    r = _curre(args)
    paria = []
    verd = None
    for o in _tsv(r.stdout):
        if o and o[0] == 'VERDICTUM' and len(o) > 1:
            verd = o[1]
        elif len(o) >= 6:
            paria.append(Par(o[0], o[1], o[2], o[3], o[4], o[5]))
    if verd is None:
        raise SilvaError('differre -git sine verdicto (rc=%d): %s'
                         % (r.returncode, r.stderr.strip()[-200:]))
    return Differentia(paria, verd, r.returncode == 0, r.returncode)


# ---------------------------------------------------------------- legati

import atexit
import json


class Legati(object):
    """Pons ad legatum (servum MCP silvae) per stdio JSON-RPC (lineae):
    idem apparatus quem Claude per MCP videt - vocantes/vocata/
    inclusiones/caput/symbolum/corpus/diagnostica/quaestio - scriptis
    patens. Processus proprius (non residens sessionis), pigre natus,
    in exitu clausus. Effusum = textus fragmenti primi."""

    def __init__(self):
        self.proc = None
        self.id = 0

    def _nasci(self):
        if self.proc is not None:
            return
        self.proc = subprocess.Popen(
            ['./officina/legatus.sh', '-mcp'], cwd=RADIX,
            stdin=subprocess.PIPE, stdout=subprocess.PIPE,
            stderr=subprocess.DEVNULL, text=True, bufsize=1)
        atexit.register(self.claudere)
        self._petere('initialize', {
            'protocolVersion': '2024-11-05', 'capabilities': {},
            'clientInfo': {'name': 'pythonica', 'version': '0'}})
        self._mittere({'jsonrpc': '2.0',
                       'method': 'notifications/initialized'})

    def _mittere(self, nuntius):
        self.proc.stdin.write(json.dumps(nuntius) + '\n')
        self.proc.stdin.flush()

    def _petere(self, methodus, params):
        self.id += 1
        self._mittere({'jsonrpc': '2.0', 'id': self.id,
                       'method': methodus, 'params': params})
        while True:
            linea = self.proc.stdout.readline()
            if not linea:
                raise SilvaError('legatus tacuit (processus mortuus?)')
            try:
                n = json.loads(linea)
            except ValueError:
                continue
            if n.get('id') == self.id:
                if 'error' in n:
                    raise SilvaError('legatus: %s' % n['error'])
                return n.get('result')

    def voca(self, instrumentum, **argumenta):
        self._nasci()
        r = self._petere('tools/call', {'name': instrumentum,
                                        'arguments': argumenta})
        partes = (r or {}).get('content') or []
        return '\n'.join(p.get('text', '') for p in partes)

    def claudere(self):
        if self.proc is not None:
            try:
                self.proc.stdin.close()
                self.proc.wait(timeout=5)
            except Exception:
                self.proc.kill()
            self.proc = None


_legati = Legati()


def legati(instrumentum, **argumenta):
    """vocatio cruda instrumenti legati (textus)"""
    return _legati.voca(instrumentum, **argumenta)


def vocantes(titulus):
    return legati('vocantes', titulus=titulus)


def vocata(titulus):
    return legati('vocata', titulus=titulus)


def inclusiones(via):
    return legati('inclusiones', via=via)


def caput(via):
    return legati('caput', via=via)


def symbolum(titulus, via=None):
    return legati('symbolum', titulus=titulus, **({'via': via} if via
                                                     else {}))


def diagnostica(via):
    return legati('diagnostica', via=via)


# ---------------------------------------------------------------- refactio

def _caput_definitionis(textus_nodi):
    """caput definitionis (specificatores + declarator) sine corpore:
    lineae ante primam '{' solam in columna I"""
    lineae = textus_nodi.splitlines(True)
    for i, l in enumerate(lineae):
        if l.rstrip('\n') == '{':
            return ''.join(lineae[:i]).rstrip()
    raise SilvaError('caput definitionis: brachium apertum in columna I'
                     ' non inventum (forma domus?)')


class Refactio(object):
    """Transactio trans plagulas: Editio una per viam (editio(via)),
    applicare() unum - custos lectionis rancidae in OMNIBUS ante
    scripturam ullam, tum scriptura omnium, forma omnium, iudicium
    omnium (examen post omnes scriptas: plagula A functionem in B
    additam vocans B scriptam requirit). strictum: examen ullum non
    ACCIPE -> omnes restitutae. Reddit [Fructus]."""

    def __init__(self):
        self.editiones = {}
        self.ordo = []

    def editio(self, via):
        if via not in self.editiones:
            self.editiones[via] = Editio(via)
            self.ordo.append(via)
        return self.editiones[via]

    def prototypum_synchronizare(self, via_c, via_h, nomen,
                                 si_absens='error'):
        """prototypum functionis in via_h ex capite definitionis in via_c
        (textus PRAESENS transactionis) regenerare. via_h == via_c =
        acervus prototyporum localium. si_absens: 'error' | 'finis'
        (ante '#endif' ultimum inseritur, capitibus solis)."""
        ec = self.editio(via_c)
        x = _extentum_nominis(ec._extenta_praesentia(), nomen, True)
        lineae = ec._lineae()
        caput = _caput_definitionis(''.join(lineae[x.linea_nodi - 1:
                                                   x.linea_b]))
        prototypum = caput + ';\n'
        eh = self.editio(via_h)
        try:
            px = _extentum_nominis(eh._extenta_praesentia(), nomen, False)
        except SilvaError:
            if si_absens != 'finis':
                raise
            k = eh.textus.rfind('#endif')
            if k < 0:
                raise SilvaError('prototypum absens et #endif absens: %s'
                                 % via_h)
            eh.textus = eh.textus[:k] + prototypum + '\n' + eh.textus[k:]
            eh.acta.append('prototypum %s insertum' % nomen)
            return self
        lh = eh._lineae()
        eh.textus = ''.join(lh[:px.linea_nodi - 1]) + prototypum \
            + ''.join(lh[px.linea_b:])
        eh.acta.append('prototypum %s synchronizatum' % nomen)
        return self

    def applicare(self, forma=True, iudica=True, strictum=False):
        for via in self.ordo:
            self.editiones[via]._custodire()
        mutatae = [v for v in self.ordo if self.editiones[v].mutata()]
        antea = {}
        for via in mutatae:
            antea[via] = self.editiones[via]._scribere()
        formatae = {}
        for via in mutatae:
            formatae[via] = self.editiones[via]._formare() if forma \
                else False
        fructus = []
        for via in self.ordo:
            e = self.editiones[via]
            if via not in antea:
                fructus.append(Fructus(via, '', None, False, None))
                continue
            fructus.append(e._fructus(antea[via], formatae[via], iudica))
        if strictum and any(not f.sana for f in fructus):
            for via in mutatae:
                self.editiones[via]._restituere(antea[via])
            raise SilvaError('examen non ACCIPE in %s - omnes restitutae'
                             ' (strictum)' % [f.via for f in fructus
                                              if not f.sana])
        for via in mutatae:
            self.editiones[via].originalis = self.editiones[via].textus
        return FructusOmnes(fructus)


def prototypum_synchronizare(via_c, via_h, nomen, si_absens='error',
                             **optiones):
    """forma brevis: transactio unius operationis"""
    r = Refactio()
    r.prototypum_synchronizare(via_c, via_h, nomen, si_absens)
    return r.applicare(**optiones)


# ---------------------------------------------------------------- iudicia

def examen(via):
    """verdictum examinis C89: 'ACCIPE' | 'REICE' | 'RECUSO'"""
    r = _curre(['./silva/examen.sh', _absoluta(via), '-machina'])
    for o in _tsv(r.stdout):
        if o and o[0] == 'VERDICTUM' and len(o) > 1:
            return o[1]
    raise SilvaError('examen sine verdicto (rc=%d): %s'
                     % (r.returncode, r.stderr.strip()[-200:]))


def lint(via):
    """divergentiae formae (regulae omnes) - lista Divergentia"""
    r = _curre(['./silva/formator.sh', _absoluta(via), '-machina']
               + _capita(via))
    if r.returncode == 2:
        raise SilvaError('formator fractus: %s' % r.stderr.strip()[-200:])
    exitus = []
    for o in _tsv(r.stdout):
        if len(o) >= 8:
            exitus.append(Divergentia(int(o[1]), int(o[2]), o[3],
                                      int(o[4]), int(o[5]), o[6], int(o[7])))
    return exitus


def forma_delta(via, ref='HEAD'):
    """divergentiae formae NOVAE contra ref (lex basis): (novae, evanidae)"""
    r = _curre(['./silva/formator.sh', _absoluta(via), '-delta', ref,
                '-machina'])
    for o in _tsv(r.stdout):
        if o and o[0] == 'DELTA' and len(o) >= 4:
            return int(o[2].lstrip('+')), int(o[3].lstrip('-'))
    raise SilvaError('formator -delta sine ordine DELTA (rc=%d)'
                     % r.returncode)


def _novus_in_situ(textus, a, b, novus):
    """LEX SITUS (2026-09-07): novus cum lineis novis ad lexema PRIMUM
    ancorae scribitur (a) - indentatio lineae primae novi abicitur ubi
    lexema primum lineam suam incipit (plagula indentationem tenet;
    novus cum indentatione contextus scriptus eam duplicabat, quinquies
    uno die, et formator vicinos ad lineam nimis indentatam ordinabat),
    et linea nova finalis UNA abicitur ubi plagula post lexema ultimum
    (b) ipsa linea nova pergit (linea vacua spuria post substitutionem:
    'intervalla 13 pro 1'). Novus planus intactus."""
    if '\n' not in novus:
        return novus
    initium_lineae = textus.rfind('\n', 0, a) + 1
    if textus[initium_lineae:a].strip() == '':
        novus = novus.lstrip(' \t')
    if novus.endswith('\n') and textus[b:b + 1] == '\n':
        novus = novus[:-1]
    return novus


def _intra_commentum(textus, vetus):
    """refusio DIAGNOSTICA (2026-09-07, gradus I desiderati 01M1Z4B3FT):
    ancora cuius textus in plagula adest sed intra lexema commenti
    incipit aut finit (aut tota intra commentum iacet) numquam ut
    series lexematum congruit - commentum lexema UNUM est. Linea
    commenti et exitus nominantur; '' si non hic casus."""
    try:
        m = _exemplar_tolerans(vetus).search(textus)
    except Exception:
        return ''
    if m is None:
        return ''
    a, b = m.span()
    for t, ca, cb in _lexemata(textus):
        if not t.startswith('/*'):
            continue
        if ca <= a and b <= cb and not (ca == a and b == cb):
            linea = textus.count('\n', 0, ca) + 1
            return (" - ancora tota intra lexema commenti (linea %d) iacet:"
                    " commentum lexema UNUM est - tolerans='verba' pro prosa"
                    " intra commentum, aut commentum totum ut ancora, aut"
                    " Editio.commentum(fragmentum)" % linea)
        incipit = ca < a < cb
        finit = ca < b < cb
        if incipit or finit:
            linea = textus.count('\n', 0, ca) + 1
            return (" - ancora intra lexema commenti (linea %d) %s: commentum"
                    " lexema UNUM est - ancoram in commento toto aut in linea"
                    " codicis vicina pone (aut tolerans=False pro octetis)"
                    % (linea, 'incipit' if incipit else 'finit'))
    return ''


def _commentum_refluere(textus, indentatio, primum=True, latitudo=72):
    """prosa -> lineae commenti: '/* ' (aut ' * ' cum primum=False) et
    ' * ' sequentes ad columnam '/*' + I, paragraphi (linea vacua in
    prosa) linea ' *' separati, verba ad LXXII columnas refluxa; sine
    ' */' finali (vocans addit)"""
    praefixum = ' ' * indentatio + ' * '
    vacua = ' ' * indentatio + ' *'
    lineae = []
    paragraphi = [p for p in re.split(r'\n[ \t]*\n', textus.strip())
                  if p.strip()]
    for k, p in enumerate(paragraphi):
        if k:
            lineae.append(vacua)
        cur = (' ' * indentatio + '/* ') if (k == 0 and primum) else praefixum
        for verbum in p.split():
            candidatus = cur + verbum
            if len(candidatus) > latitudo and cur.strip() not in ('/*', '*'):
                lineae.append(cur.rstrip())
                cur = praefixum + verbum + ' '
            else:
                cur = candidatus + ' '
        lineae.append(cur.rstrip())
    return lineae


def _commentum_claudere(lineae, indentatio, latitudo=72):
    """' */' in linea ultima si capit, aliter linea sua"""
    if len(lineae[-1]) + 3 <= latitudo:
        lineae[-1] = lineae[-1] + ' */'
    else:
        lineae.append(' ' * indentatio + ' */')
    return '\n'.join(lineae)


class Commentum(object):
    """commentum ut RES editionis (gradus II desiderati 01M1Z4B3FT,
    2026-09-07): Editio.commentum(fragmentum) - lexema commenti unicum
    quod fragmentum (spatiis collapsis) continet, aut commentarium
    ducens functionis nominatae. .textus = prosa marginibus exuta
    (paragraphi '\\n\\n' separati); .substituere(textus) = commentum
    totum ex prosa refluxum (' * ' margines, LXXII columnae, ' */');
    .paragraphum_addere(textus, ubi='finis') = lineae priores VERBATIM
    (tabulae, ordines usus intacti) + linea ' *' + paragraphus
    refluxus. Post editionem res consumpta: selige iterum."""

    def __init__(self, editio, nomen):
        self.editio = editio
        textus = editio.textus
        norma = ' '.join(nomen.split())
        commenta = [(t, a, b) for t, a, b in _lexemata(textus)
                    if t.startswith('/*')]
        sedes = []
        if re.fullmatch(r'[A-Za-z_]\w*', nomen):
            # nomen functionis primum (identificator brevis in prosa
            # cuiusvis commenti ut fragmentum lateret)
            try:
                x = editio._extentum_praesens(nomen)
            except SilvaError:
                x = None
            if x is not None:
                lineae = textus.splitlines(True)
                initium = sum(len(l) for l in lineae[:x.linea_a - 1])
                finis = sum(len(l) for l in lineae[:x.linea_nodi - 1])
                sedes = [(t, a, b) for t, a, b in commenta
                         if initium <= a and b <= finis]
        if not sedes:
            sedes = [(t, a, b) for t, a, b in commenta
                     if norma in _lexema_norma(t)]
        if len(sedes) != 1:
            raise SilvaError('commentum %d vicibus inventum (exspectatum 1)'
                             ' - lineae %s: %r'
                             % (len(sedes),
                                [textus.count('\n', 0, a) + 1
                                 for _, a, _ in sedes], nomen[:60]))
        self.crudus, self.a, self.b = sedes[0]
        self.indentatio = self.a - (textus.rfind('\n', 0, self.a) + 1)
        self.linea = textus.count('\n', 0, self.a) + 1
        crudae = self.crudus[2:-2].split('\n')
        nudae = [crudae[0]] + [_MARGO.sub('', l) for l in crudae[1:]]
        # grupi = lineae CRUDAE per paragraphum (rescriptura verbatim
        # paragraphorum intactorum, gradus III); paragraphi = prosa
        self._grupi, self.paragraphi = [], []
        cur_cruda, cur = [], []
        for cruda, nuda in zip(crudae, nudae):
            s = nuda.strip()
            if s == '':
                if cur:
                    self._grupi.append(cur_cruda)
                    self.paragraphi.append(' '.join(cur))
                    cur_cruda, cur = [], []
            else:
                cur_cruda.append(cruda)
                cur.append(s)
        if cur:
            self._grupi.append(cur_cruda)
            self.paragraphi.append(' '.join(cur))
        self.textus = '\n\n'.join(self.paragraphi)

    def _scribere(self, novus, actus):
        if self.a is None:
            raise SilvaError('commentum iam editum - selige iterum'
                             ' (Editio.commentum)')
        e = self.editio
        e.textus = e.textus[:self.a] + novus + e.textus[self.b:]
        e.acta.append('%s commentum l.%d' % (actus, self.linea))
        self.a = self.b = None
        return e

    def substituere(self, textus):
        """commentum totum ex prosa refluxum"""
        lineae = _commentum_refluere(textus, self.indentatio)
        return self._scribere(_commentum_claudere(lineae, self.indentatio),
                              'substituere')

    def _rescribere(self, k, prosa):
        """commentum totum: paragraphus k ex prosa refluxus, ceteri
        lineis crudis VERBATIM (separator ' *' unus)"""
        n = len(self._grupi)
        lineae = []
        for i, g in enumerate(self._grupi):
            if i:
                lineae.append(' ' * self.indentatio + ' *')
            if i == k:
                novae = _commentum_refluere(prosa, self.indentatio,
                                            primum=(i == 0))
                if i == n - 1:
                    novae = _commentum_claudere(novae, self.indentatio) \
                        .split('\n')
                lineae.extend(novae)
            else:
                crudae = list(g)
                if i == 0:
                    crudae[0] = '/*' + crudae[0]
                if i == n - 1:
                    crudae[-1] = crudae[-1] + '*/'
                lineae.extend(crudae)
        return '\n'.join(lineae)

    def sententia(self, n=None, continet=None):
        """SententiaCommenti (gradus III desiderati 01M1Z4B3FT,
        2026-09-07): sententia n (ordine commenti toto) aut UNICA quae
        'continet' tenet, per LECTOREM SENTENTIARUM orationis (silva.
        Oratio: abbreviationes e.g./par./spec, nomina codicis cum
        punctis) - .textus, .paragraphus, .substituere(prosa) =
        paragraphus eius solus refluxus, ceteri verbatim."""
        o = Oratio(self.textus + '\n')
        ss = o.sententiae()
        if continet is not None:
            sedes = [s for s in ss if continet in s.textus]
            if len(sedes) != 1:
                raise SilvaError('sententia %d vicibus inventa (exspectata'
                                 ' 1) - %s: %r'
                                 % (len(sedes), [s.textus[:40] for s in ss],
                                    continet))
            s = sedes[0]
        else:
            if n is None or n < 0 or n >= len(ss):
                raise SilvaError('sententia %r absens (sententiae %d): %s'
                                 % (n, len(ss), [x.textus[:40] for x in ss]))
            s = ss[n]
        octeti = self.textus.encode('utf-8')
        initia, pos = [], 0
        for p in self.paragraphi:
            initia.append(pos)
            pos += len(p.encode('utf-8')) + 2
        k = max(i for i, a in enumerate(initia) if a <= s.initium)
        return SententiaCommenti(self, k, s.initium - initia[k],
                                 s.finis - initia[k], s.textus)

    def paragraphum_addere(self, textus, ubi='finis'):
        """paragraphus refluxus post lineas priores (verbatim); ubi
        'finis' solum (nota datata in commento capitis)"""
        if ubi != 'finis':
            raise SilvaError("ubi %r: 'finis' solum" % (ubi,))
        corpus = self.crudus[:-2].rstrip()
        priores = corpus.split('\n')
        novae = _commentum_refluere(textus, self.indentatio, primum=False)
        lineae = priores + [' ' * self.indentatio + ' *'] + novae
        return self._scribere(_commentum_claudere(lineae, self.indentatio),
                              'paragraphum_addere')


class SententiaCommenti(object):
    """sententia una commenti: paragraphus (index), initium/finis
    (octeti intra prosam paragraphi), textus; substituere(prosa) =
    sententia sola mutata, paragraphus refluxus, commentum consumptum"""

    def __init__(self, commentum, paragraphus, initium, finis, textus):
        self.commentum = commentum
        self.paragraphus = paragraphus
        self.initium = initium
        self.finis = finis
        self.textus = textus

    def substituere(self, prosa):
        c = self.commentum
        octeti = c.paragraphi[self.paragraphus].encode('utf-8')
        nova = (octeti[:self.initium] + prosa.encode('utf-8')
                + octeti[self.finis:]).decode('utf-8')
        return c._scribere(c._rescribere(self.paragraphus, nova),
                           'sententia')


def formare(via, nomina=None):
    """-scribere (tota, aut -intra nomina); VERUM si scripta"""
    args = ['./silva/formator.sh', _absoluta(via), '-scribere'] + _capita(via)
    for n in nomina or []:
        args += ['-intra', n]
    r = _curre(args)
    if r.returncode == 2:
        raise SilvaError('formator recusavit: %s' % r.stderr.strip()[-300:])
    return 'formator: scriptum' in r.stderr


def verdictum(via, ref='HEAD'):
    """examen + forma uno vocamine: dict(examen, forma_novae, forma_evanidae)"""
    novae, evanidae = forma_delta(via, ref)
    return {'examen': examen(via), 'forma_novae': novae,
            'forma_evanidae': evanidae}


# ---------------------------------------------------------------- symbola

Sedes = namedtuple('Sedes', 'via linea columna genus')
Usus = namedtuple('Usus', 'sedes usus')   # sedes: [Sedes]; usus: {via: [lineae]}


def usus(symbolum):
    """sedes definitionum + usus per plagulam (nexus.sh, tabula se-sanans);
    symbolum ignotum = Usus([], {})"""
    r = _curre(['./silva/nexus.sh', symbolum])
    if r.returncode == 2:
        raise SilvaError('nexus fractus: %s' % r.stderr.strip()[-200:])
    sedes = []
    per_viam = {}
    for linea in r.stdout.splitlines():
        if linea.startswith('SEDES '):
            partes = linea.split()
            via, l, c = partes[1].rsplit(':', 2)
            sedes.append(Sedes(via, int(l), int(c),
                               partes[2] if len(partes) > 2 else ''))
        elif linea.startswith('  ') and '(' in linea and '):' in linea:
            via = linea.split()[0]
            lineae = [int(x) for x in linea.split('):', 1)[1].split()]
            per_viam[via] = lineae
    return Usus(sedes, per_viam)


def renominare(vetus, novum, viae=None, scribere=False, intra_via=None):
    """renominatio semantica (renominare.sh): planum ordinarium, scribere
    applicat. Reddit textum plani/relationis; refusio (1) et recusatio
    (3) levant SilvaError cum causa; apparatus (2) et fractum (4)
    quoque."""
    args = ['./silva/renominare.sh', vetus, novum] + list(viae or [])
    if intra_via:
        args += ['-via', intra_via]
    if scribere:
        args.append('-scribere')
    r = _curre(args)
    if r.returncode != 0:
        raise SilvaError('renominare rc=%d: %s' % (
            r.returncode, (r.stdout + r.stderr).strip()[-400:]))
    return r.stdout


# transformare (spec project-specs/transformare-spec.md V): argv in, TSV ex.
# genus situs: 'situs' | 'macro' (census; clavis = nomen macro) | 'facta' |
# 'recusata' (regulae; regula = index, causa = verdictum nominatum).
Situs = namedtuple('Situs', 'genus via linea columna clavis scriptura')
Census = namedtuple('Census', 'situs fractae')
Rescriptio = namedtuple('Rescriptio',
                        'genus via linea columna regula causa clavis')
Transformatio = namedtuple('Transformatio', 'rescriptiones fractae nuntii rc')


def _fractas_et_reliquas(effusum):
    """lineae 'fracta' (via, causa) separatim; ceterae ut TSV"""
    fractae, ceterae = [], []
    for o in _tsv(effusum):
        if o and o[0] == 'fracta' and len(o) >= 3:
            fractae.append((o[1], o[2]))
        elif o:
            ceterae.append(o)
    return fractae, ceterae


def census(functio, viae):
    """census situum functionis (transformare.sh -census -machina): Census
    (situs = [Situs] ordine plagularum, fractae = [(via, causa)] plagulae
    non iudicatae). Directoria recursive (.c/.h)."""
    r = _curre(['./silva/transformare.sh', '-census', functio]
               + [_absoluta(v) for v in viae] + ['-machina'])
    if r.returncode == 2:
        raise SilvaError('transformare -census fractum: %s'
                         % r.stderr.strip()[-300:])
    fractae, ceterae = _fractas_et_reliquas(r.stdout)
    situs = [Situs(o[0], o[1], int(o[2]), int(o[3]), o[4],
                   o[5] if len(o) > 5 else '')
             for o in ceterae if o[0] in ('situs', 'macro') and len(o) >= 5]
    return Census(situs, fractae)


def transformare(regulae, viae, scribere=False):
    """regulae STML super viae (transformare.sh -regulae -machina):
    Transformatio (rescriptiones = [Rescriptio], fractae, nuntii = summa
    et SCRIPTA/NON SCRIPTA ex stderr, rc: 0 omnes rescripti/scripti, 1
    recusati aut non scripti). Sine scribere nihil scribitur; scribere =
    custodia (examen + clang) per plagulam, deinde scriptio."""
    args = ['./silva/transformare.sh', '-regulae', _absoluta(regulae)] + \
        [_absoluta(v) for v in viae] + ['-machina']
    if scribere:
        args.append('-scribere')
    r = _curre(args)
    if r.returncode == 2:
        raise SilvaError('transformare -regulae fractum: %s'
                         % r.stderr.strip()[-300:])
    fractae, ceterae = _fractas_et_reliquas(r.stdout)
    res = [Rescriptio(o[0], o[1], int(o[2]), int(o[3]), int(o[4]), o[5],
                      o[6] if len(o) > 6 else '')
           for o in ceterae if o[0] in ('facta', 'recusata') and len(o) >= 6]
    return Transformatio(res, fractae, r.stderr, r.returncode)


def _ut_plagula(x, praefixum):
    """x = via aut textus (cum '\\n'): via temporaria pro textu"""
    if '\n' not in x and os.path.exists(_absoluta(x)):
        return _absoluta(x), None
    fd, via_t = tempfile.mkstemp(prefix=praefixum, suffix='.c',
                                 dir=os.path.join(RADIX, 'build'))
    with os.fdopen(fd, 'w') as f:
        f.write(x)
    return via_t, via_t


def differre(vetus, novus, gradus='cosmetica'):
    """differentia unitatum (viae aut textus). verdictum: 'cosmetica' |
    'documentaria' | 'substantiva'; cosmetica_solum = verdictum intra
    gradum datum (gradus 'documentaria' commentaria quoque tolerat)."""
    va, ta = _ut_plagula(vetus, '.differre_a_')
    vb, tb = _ut_plagula(novus, '.differre_b_')
    try:
        r = _curre(['./silva/differre.sh', va, vb, '-machina',
                    '-verdictum', gradus])
    finally:
        for t in (ta, tb):
            if t:
                os.unlink(t)
    paria = []
    verd = None
    for o in _tsv(r.stdout):
        if o and o[0] == 'VERDICTUM' and len(o) > 1:
            verd = o[1]
        elif len(o) >= 6:
            paria.append(Par(o[0], o[1], o[2], o[3], o[4], o[5]))
    if verd is None:
        raise SilvaError('differre sine verdicto (rc=%d): %s'
                         % (r.returncode, r.stderr.strip()[-200:]))
    return Differentia(paria, verd, r.returncode == 0, r.returncode)


# ---------------------------------------------------------------- iudicium

# VERDICTA (fabrica spec 3 par. II.1, T5c): porta ut actio fabricae
# 'iudicium' - mandatum eius 'python3 -B pythonica/silva.py -iudicium
# <porta>'. Signum portae in PORTAE manet (sedes una, nulla copia in
# STML). -B: importatio silva.py __pycache__ in arbore non scribit
# (photographia sanationis id 'extra vestigium' iudicaret).
VERDICTA_DIR = os.path.join(RADIX, 'build', 'fabrica', 'verdicta')


def iudicium_currere(nomen):
    """portam currere ut porta() (signum, sine filtro, receptum=False) et
    verdictum scribere SOLUM si sana: build/fabrica/verdicta/<nomen>.txt
    = '<nomen>: <compendium>' (octeti deterministici - signum, nulla
    tempora). Verdictum prius ANTE cursum deletur: porta fracta nihil
    relinquit. Reddit codicem exitus (0 sana, 1 fracta)."""
    via = os.path.join(VERDICTA_DIR, nomen + '.txt')
    try:
        os.unlink(via)
    except OSError:
        pass
    # via cruda: numquam fabrica; tempus a porta() exteriore notatur
    p = _porta_cruda(nomen, receptum=False, notare=False)
    # acta portae in effusione: fabrica eas in build/fabrica/acta/
    # porta_<nomen>.log servat (porta() inde fracturas legit)
    sys.stdout.write(p.acta or '')
    if not p.sana:
        sys.stderr.write('iudicium %s: FRACTA (%s, rc=%d)\n'
                         % (nomen, p.compendium, p.rc))
        return 1
    os.makedirs(VERDICTA_DIR, exist_ok=True)
    with open(via + '.tmp', 'w') as f:
        f.write('%s: %s\n' % (nomen, p.compendium))
    os.rename(via + '.tmp', via)
    print('iudicium %s: %s' % (nomen, p.compendium))
    return 0


if __name__ == '__main__':
    if len(sys.argv) == 3 and sys.argv[1] == '-iudicium':
        sys.exit(iudicium_currere(sys.argv[2]))
    if len(sys.argv) >= 5 and sys.argv[1] == '-umbra':
        if len(sys.argv) >= 8:
            _umbra_currere(sys.argv[2], sys.argv[3], sys.argv[4],
                           sys.argv[5], sys.argv[6], sys.argv[7])
        else:
            _umbra_currere(sys.argv[2], sys.argv[3], sys.argv[4])
    else:
        sys.stderr.write('usus: silva.py -umbra <porta> <filtrum|""> '
                         '<receptum.json> [<clone> <arbor> <basis>]\n')
        sys.exit(2)


# ---------------------------------------------------------------- vocabula (oratio)
Verbum = namedtuple('Verbum', 'verbum status sedes symbola commenta prosa classis '
                    'lemma analyses lemmata via linea regula identificator')
Vocabula = namedtuple('Vocabula', 'numeri verba ignota ambigua permissa')


def vocabula(fons='omnia', omnes_viae=False):
    """RECENSIO VOCABULORUM (./oratio/vocabula.sh -machina; T10):
    identificatores (build/nexus.tsv, sedes; scissi ad '_' et ad limitem
    minuscula->CAPITALIS) et/aut commentaria (lib/*.c, silva/fontes/*.c
    per lexatorem silvae et arborem orationis), verbum quodque SEMEL
    quaesitum - glossarium oratio/glossarium.stml primum, tabula WORDS
    deinde: status 'notum' | 'ambiguum' (lemmata plura) | 'permissum'
    (glossarium classis ignotum-permissum: offset, index ...) | 'ignotum'
    (INVENTUM, non vitium: Anglica gradus IV, nomina propria,
    abbreviationes, vocabula domus nondum in glossario). fons = 'symbola'
    | 'commenta' | 'omnia'. Reddit Vocabula(numeri {verba sedes notum
    ambiguum permissum ignotum}, verba [Verbum ordine sedium
    descendentium: verbum status sedes symbola commenta classis lemma
    analyses lemmata via linea (sedes prima)], ignota, ambigua,
    permissa). Relatio glossarium alit (termini technici) et T8b metitur.
    Viae knotapel/ vendor/ archivum/ EXCLUSAE (lint Latinus domus, decisio
    Frani 2026-09-04) nisi omnes_viae=True. fons='prosa' (T15a) = CONTEXTUS
    ANGLICUS: nodi TEXTUS plagularum markdown tractarum (saepta, verbatim,
    nexus, html numquam), glossarium (entria anglice licita) primum, Moby
    deinde, tabula Latina tertia -> status 'latinum' (Latine notum, NON
    inventum); 'ambiguum' numquam; ambitus = iudex prosa_anglica
    (unitates.stml): vendor/ archivum/, generata, fixturae exclusa,
    knotapel/ INCLUSUM. Verbum.prosa = sedes in prosa; Verbum.regula = regula
    morphologica (T15b: pluralis-s, praeteritum-ed, participium-ing,
    possessivum, adverbium-ly, comparativus-er, compositum ...) qua forma
    non listata ad basin (lemma) redacta est, vacua = forma exacta."""
    if fons not in ('symbola', 'commenta', 'omnia', 'prosa'):
        raise SilvaError("fons: 'symbola' | 'commenta' | 'omnia' | 'prosa'")
    r = _curre(['./oratio/vocabula.sh', '-' + fons, '-machina']
               + (['-omnes-viae'] if omnes_viae else []))
    if r.returncode != 0:
        raise SilvaError('vocabula.sh fractus: %s' % r.stderr.strip()[-200:])
    verba = []
    for linea in r.stdout.splitlines():
        if not linea or linea.startswith('#'):
            continue
        p = linea.split('\t')
        if len(p) < 13:
            continue
        verba.append(Verbum(p[0], p[1], int(p[2]), int(p[3]), int(p[4]), int(p[5]),
                            p[6], p[7], int(p[8]), int(p[9]), p[10], int(p[11]), p[12],
                            p[13] if len(p) > 13 else ''))
    numeri = {'verba': len(verba), 'sedes': sum(v.sedes for v in verba)}
    for st in ('notum', 'ambiguum', 'permissum', 'ignotum', 'latinum'):
        numeri[st] = sum(1 for v in verba if v.status == st)
    return Vocabula(numeri, verba,
                    [v for v in verba if v.status == 'ignotum'],
                    [v for v in verba if v.status == 'ambiguum'],
                    [v for v in verba if v.status == 'permissum'])


# ---------------------------------------------------------------- oratio (T14)
OratioSententia = namedtuple('OratioSententia',
                             'index initium finis linea forma textus')
OratioVocabulum = namedtuple('OratioVocabulum',
                             'index initium finis linea paragraphus sententia'
                             ' forma classes linguae lemma analyses'
                             ' decisio auctor clausula clausula_causa'
                             ' habitus')
ORATIO_PARTITIO = ('praelatio', 'impletio', 'umbra', 'decretum', 'una', 'aperta', 'nulla')
# T20a: clausula sententiae - index intra sententiam, species (principalis
# subordinata relativa coordinata parenthetica), semen (ordinalis elementi
# aperientis; None = principalis sine semine), pater (index clausulae
# continentis; None = summa), membra = indices vocabulorum documenti
OratioClausula = namedtuple('OratioClausula',
                            'sententia index species semen pater membra')
ORATIO_CAUSAE_CLAUSULAE = ('semen', 'extentum', 'clausura', 'catena', 'unica',
                           'verbum')
OratioAnalysis = namedtuple('OratioAnalysis',
                            'index classis lemma lingua fons nativum sensus'
                            ' accidentia umbrae')
ORATIO_ACCIDENTIA = ('casus', 'numerus', 'genus', 'persona', 'tempus', 'modus',
                     'vox', 'forma-verbi', 'gradus', 'species', 'declinatio',
                     'coniugatio')


class Oratio(object):
    """QUAESTIONES super orationem (textum planum; T14): sententiae
    (./oratio/sententiae.sh), vocabula annotata et analyses
    (./oratio/verba.sh - arbor orationis + tabula Latina WORDS + glossarium
    oratio/glossarium.stml, gradus III). Argumentum: via plagulae
    exsistentis aut TEXTUS ipse (str aut bytes; in build/pythonica per
    vocamen scriptus et deletus). LECTIO SOLA - nihil hic editur (Prosa
    editiones markdown fert et Prosa.sententia huc delegat). Extenta
    OCTETIM [initium, finis) in fonte, caudae exclusae; index =
    ordinalis vocabuli in documento (clavis analysium); sententia =
    ordinalis sententiae ut in sententiae(); classes/linguae = tuplae
    ordine analysium (loci compendiarii vocabuli), ('ignotum',) sine
    analysi (INVENTUM, non vitium); lemma = analysis primae (ordo FONTIS,
    non gradus V: 'virum' -> virus, 'rosam' -> rodo). Analysis: classis
    (substantivum verbum ... ignotum), lemma, lingua (latina anglica),
    fons (vocabularium-la glossarium regula ...), nativum (codex fontis
    verbatim 'N 1 1 NOM S C' | 'capitalis'), sensus, accidentia {titulus:
    optio} - casus numerus genus persona tempus modus vox forma-verbi
    gradus species declinatio coniugatio, absentia OMISSA, declinatio/
    coniugatio numeri ut chordae. Instrumentum semel per quaestionem
    cursum, memoriter. RESOLUTIO (T17, gradus V): ordo analysium =
    ordo RESOLUTUS per oratio/partes/resolutio.stml (regulae: adpositio
    casum regit ...) si programma adest - prima = primaria; crudus=True
    = ordo fontis (WORDS/Moby, lectiones Latinae ante Anglicas)."""

    def __init__(self, via_aut_textus, crudus=False):
        t = via_aut_textus
        self.crudus = crudus   # T17: ordo fontis, sine resolutione
        if isinstance(t, bytes):
            self.via, self.octeti = None, t
        elif t and '\n' not in t and os.path.isfile(_absoluta(t)):
            self.via, self.octeti = _absoluta(t), None
        elif t.endswith('.txt') and ' ' not in t and '\n' not in t:
            raise SilvaError('Oratio: plagula absens: %s' % t)
        else:
            self.via, self.octeti = None, t.encode('utf-8')
        self._sententiae = None
        self._vocabula = None
        self._analyses = None
        self._clausulae = None

    @property
    def textus(self):
        """fons decodificatus (utf-8)"""
        if self.octeti is None:
            self.octeti = open(self.via, 'rb').read()
        return self.octeti.decode('utf-8', errors='replace')

    def _cum_plagula(self, f):
        if self.via:
            return f(self.via)
        d = os.path.join(RADIX, 'build', 'pythonica')
        os.makedirs(d, exist_ok=True)
        fd, via_t = tempfile.mkstemp(prefix='.oratio_', suffix='.txt', dir=d)
        with os.fdopen(fd, 'wb') as h:
            h.write(self.octeti)
        try:
            return f(via_t)
        finally:
            os.unlink(via_t)

    def _machina(self, imperium, optiones=()):
        """lineae TSV instrumenti (-machina): rc 1 = nihil (lista vacua),
        rc 2 = fractura"""
        def f(via):
            r = _curre([imperium, via, '-machina'] + list(optiones)
                       + (['-crudus'] if self.crudus and 'verba' in imperium
                          else []))
            lineae = r.stdout.splitlines()
            # caput '#' = instrumentum cucurrit; rc 1 sine capite =
            # involucrum fractum (compilatio), non 'nihil inventum'
            if r.returncode == 2 or not any(l.startswith('#') for l in lineae):
                raise SilvaError('%s fractus (rc %d): %s'
                                 % (imperium, r.returncode,
                                    r.stderr.strip()[-300:]))
            return [l.split('\t') for l in lineae
                    if l and not l.startswith('#')]
        return self._cum_plagula(f)

    def sententiae(self):
        """[OratioSententia] ordine documenti (forma paragraphi: prosa
        versus titulus tabula index; textus lineis novis in spatia versis)"""
        if self._sententiae is None:
            self._sententiae = [
                OratioSententia(i, int(p[0]), int(p[1]), int(p[2]), p[3], p[4])
                for i, p in enumerate(self._machina('./oratio/sententiae.sh'))]
        return list(self._sententiae)

    def vocabula(self, classis=None, lingua=None, ignota=False, sententia=None):
        """[OratioVocabulum] ordine documenti; classis = quae eam inter
        classes ferunt (candidatum quodque, non primum solum); lingua item;
        ignota = sine analysi; sententia = ordinalis sententiae"""
        if self._vocabula is None:
            self._vocabula = [
                OratioVocabulum(int(p[1]), int(p[2]), int(p[3]), int(p[4]),
                                int(p[5]), int(p[6]), p[7],
                                tuple(p[8].split()), tuple(p[9].split()),
                                p[10], int(p[11]), p[12], p[13],
                                int(p[14]) if len(p) > 14 and p[14] else None,
                                p[15] if len(p) > 15 else '',
                                p[16] if len(p) > 16 else '')
                for p in self._machina('./oratio/verba.sh')]
        xs = self._vocabula
        if classis is not None:
            xs = [v for v in xs if classis in v.classes]
        if lingua is not None:
            xs = [v for v in xs if lingua in v.linguae]
        if ignota:
            xs = [v for v in xs if 'ignotum' in v.classes]
        if sententia is not None:
            xs = [v for v in xs if v.sententia == sententia]
        return list(xs)

    def ignota(self):
        """vocabula sine analysi (inventa)"""
        return self.vocabula(ignota=True)

    def clausulae(self, sententia=None):
        """[OratioClausula] ordine documenti (T20a): nodi clausulae
        sententiae cuiusque - species, semen, pater, membra (indices
        vocabulorum); sententia = ordinalis sententiae. [] sine
        resolutione (crudus) - stampa pars resolutionis est."""
        if self.crudus:
            return []
        if self._clausulae is None:
            self._clausulae = [
                OratioClausula(int(p[1]), int(p[2]), p[3],
                               int(p[4]) if p[4] else None,
                               int(p[5]) if p[5] else None,
                               tuple(int(x) for x in p[6].split())
                               if len(p) > 6 and p[6] else ())
                for p in self._machina('./oratio/verba.sh', ['-clausulae'])]
        xs = self._clausulae
        if sententia is not None:
            xs = [c for c in xs if c.sententia == sententia]
        return list(xs)

    def partitio(self):
        """dict genus -> vocabula (T19g, decretum SUDOKU decisio XL):
        praelatio | impletio | umbra (decisio in arbore scripta, auctor =
        titulus regulae) | una (lectio una, nemo decidit) | aperta
        (lectiones plures, nemo decidit: ordo fontis) | nulla (sine
        lectione). coactae = impletio + umbra (testimonium). CLAUSULAE
        (T20a, decisiones XLIII-XLVII): vocabulum.clausula = index
        clausulae intra sententiam suam (None = APERTA: nemo posuit),
        vocabulum.clausula_causa = stratum quod posuit (semen extentum
        clausura catena unica; '' aperta); clausulae() = nodi clausulae
        per sententiam (./oratio/verba.sh -clausulae)."""
        p = dict((k, 0) for k in ORATIO_PARTITIO)
        for v in self.vocabula():
            if 'ignotum' in v.classes:
                p['nulla'] += 1
            elif v.decisio:
                p[v.decisio] += 1
            elif v.analyses == 1:
                p['una'] += 1
            elif v.analyses > 1:
                p['aperta'] += 1
            else:
                p['nulla'] += 1
        p['coactae'] = p['impletio'] + p['umbra'] + p['decretum']
        return p

    def analyses(self, vocabulum):
        """[OratioAnalysis] vocabuli (OratioVocabulum aut index) ordine
        fontis; [] sine analysi"""
        if self._analyses is None:
            self._analyses = {}
            for p in self._machina('./oratio/verba.sh', ['-analyses']):
                i = int(p[1])
                acc = dict((k, v) for k, v in zip(ORATIO_ACCIDENTIA, p[9:])
                           if v)
                # umbrae (T19d): columna post accidentia XII -
                # 'relatio:casus.numerus.genus=vocabulum.analysis' ligata,
                # '...=?' vacua (inventum), spatiis separatae
                umbrae = tuple(p[21].split(' ')) if len(p) > 21 and p[21] \
                    else ()
                self._analyses.setdefault(i, []).append(
                    OratioAnalysis(i, p[3], p[4], p[5], p[6], p[7], p[8], acc,
                                   umbrae))
        i = vocabulum.index if isinstance(vocabulum, OratioVocabulum) \
            else int(vocabulum)
        return list(self._analyses.get(i, []))
