"""Helpers to adapt PBH Spanish to Super Emerald's style."""
import csv, os, re

HERE = os.path.dirname(os.path.abspath(__file__))
SE_ROOT = os.environ.get('SE_ROOT', '/home/claude/se-es')

NAMEBAR = re.compile(r'\{TEXT_COLORS (\w+) (\w+) (\w+)\}([^{]*?):\{TEXT_COLORS (\w+) (\w+) (\w+)\} ?')
CODES = re.compile(r'\{(?:TEXT_COLORS|COLOR|SHADOW|PAUSE|PAUSE_UNTIL_PRESS|PLAY_SE|PLAY_BGM|FONT_\w+|RESET_FONT|CLEAR_TO|CLEAR|SPEED)[^}]*\}')


def glossary():
    g = {}
    path = os.path.join(SE_ROOT, 'localization', 'glossary.csv')
    if os.path.exists(path):
        for r in csv.DictReader(open(path, encoding='utf-8')):
            g[r['en']] = r['es']
    return g


GLOSS = glossary()


SPEAKER = re.compile(r"(^|\\p)[A-ZÁÉÍÓÚÑ][A-ZÁÉÍÓÚÑé.' ]*[A-ZÁÉÍÓÚÑé.]: ")


def norm(t):
    t = NAMEBAR.sub(' ', t)
    t = SPEAKER.sub(lambda m: m.group(1) + ' ', t)
    t = CODES.sub('', t)
    t = t.replace('$', '')
    t = re.sub(r'\\[nlp]', ' ', t)
    t = t.replace('POKéMON', 'pokemon').replace('Pokémon', 'pokemon').replace('Pokemon', 'pokemon')
    t = t.lower()
    t = re.sub(r'\s+', ' ', t).strip()
    return t


# --- capitals ---------------------------------------------------------------
KEEP = {'PC', 'PS', 'MT', 'MO', 'TV', 'OK', 'VS', 'EV', 'IV', 'PP', 'KO', 'II', 'III', 'IV', 'VI', 'DNI',
        'S.S.', 'MÁX', 'NV', 'ID', 'CD', 'DJ', 'UV', 'AM', 'PM', 'PE', 'MP', 'SOS', 'GTS', 'IA', 'XP', 'EX',
        'PSI', 'MTs', 'MOs', 'PCs', 'TVs', 'MSG', 'LV', 'BP', 'PV', 'FM', 'AM'}
SPECIAL = {
    'POKéMON': 'Pokémon', 'POKéDEX': 'Pokédex', 'POKéNAV': 'PokéNav', 'POKéCUBO': 'Pokécubo',
    'POKéCUBOS': 'Pokécubos', 'POKéBALL': 'Poké Ball', 'POKéBALLS': 'Poké Balls', 'POKéMONES': 'Pokémon',
    'POKéCHAT': 'Pokéchat', 'POKé': 'Poké', 'POKéMART': 'Tienda', 'POKéDÓLARES': 'Pokédólares',
    'BALL': 'Ball', 'BALLS': 'Balls', 'EXP.': 'Exp.', 'TV': 'TV',
}
LOWER_INSIDE = {'DE', 'DEL', 'LA', 'LAS', 'LOS', 'EL', 'Y', 'E', 'O', 'A', 'EN', 'CON', 'POR', 'PARA', 'AL', 'UN', 'UNA'}
WORD = re.compile(r"[A-ZÁÉÍÓÚÑÜa-záéíóúñüé][A-ZÁÉÍÓÚÑÜa-záéíóúñüé.'é]*")


def is_caps(w):
    letters = [c for c in w if c.isalpha()]
    if len(letters) < 2:
        return w in ('Y', 'E', 'O', 'A') and False
    return all(c.isupper() or c == 'é' for c in letters) and any(c.isupper() for c in letters)


def tc(w):
    if w in SPECIAL:
        return SPECIAL[w]
    if w.startswith('POKé'):
        return 'Poké' + w[4:].lower()
    if w.rstrip('.') in KEEP or w in KEEP:
        return w
    return w[:1] + w[1:].lower()


def decaps(text):
    """Title-cases runs of all-caps words outside {} codes and escapes."""
    parts = re.split(r'(\{[^}]*\}|\\.)', text)
    out = []
    for part in parts:
        if part.startswith('{') or (part.startswith('\\') and len(part) == 2):
            out.append(part)
            continue
        tokens = re.split(r'([^A-ZÁÉÍÓÚÑÜa-záéíóúñüé.\'é]+)', part)
        run_pos = 0
        res = []
        for i, tok in enumerate(tokens):
            if i % 2 == 1:
                res.append(tok)
                if tok.strip() not in ('',):
                    run_pos = 0
                continue
            if not tok:
                continue
            if is_caps(tok):
                bare = tok.rstrip('.')
                if run_pos > 0 and bare in LOWER_INSIDE:
                    res.append(tok.lower())
                else:
                    res.append(tc(tok))
                run_pos += 1
            else:
                run_pos = 0
                res.append(tok)
        out.append(''.join(res))
    return ''.join(out)


# --- widths -----------------------------------------------------------------
_cm, _w = {}, []


def _load():
    if _cm:
        return
    for line in open(os.path.join(SE_ROOT, 'charmap.txt'), encoding='utf-8'):
        line = line.split('@')[0].strip()
        m = re.match(r"'(.+)'\s*=\s*([0-9A-Fa-f]{2})", line)
        if m:
            _cm.setdefault(m.group(1).replace("\\'", "'"), int(m.group(2), 16))
    src = open(os.path.join(SE_ROOT, 'src', 'fonts.c'), encoding='utf-8').read()
    m = re.search(r"gFontNormalLatinGlyphWidths\[\]\s*=\s*\{(.*?)\};", src, re.S)
    _w.extend(int(x) for x in re.findall(r"\d+", re.sub(r"//.*", "", m.group(1))))


def width(line):
    _load()
    line = NAMEBAR.sub('', line)
    line = re.sub(r"\{(PLAYER|RIVAL)\}", "MMMMMMM", line)
    line = re.sub(r"\{STR_VAR_\d\}", "MMMMMMMMMM", line)
    line = re.sub(r"\{[^}]*\}", "", line).replace('\\"', '"').replace('$', '')
    return sum(_w[_cm[c]] if c in _cm and _cm[c] < len(_w) else 6 for c in line)


def wrap(text, limit=208):
    """Re-wraps field text: pages kept, lines refilled (\\n then \\l)."""
    term = text.endswith('$')
    body = text[:-1] if term else text
    pages = body.split('\\p')
    out = []
    for pg in pages:
        prefix = ''
        m = NAMEBAR.match(pg)
        if m:
            prefix, pg = m.group(0), pg[m.end():]
        words = re.sub(r'\\[nl]', ' ', pg).split(' ')
        lines, cur = [], ''
        for w in words:
            if not w:
                continue
            t = (cur + ' ' + w) if cur else w
            if width(t) <= limit or not cur:
                cur = t
            else:
                lines.append(cur)
                cur = w
        if cur:
            lines.append(cur)
        s = ''
        for i, l in enumerate(lines):
            s += l if i == 0 else ('\\n' if i == 1 else '\\l') + l
        out.append(prefix + s)
    return '\\p'.join(out) + ('$' if term else '')


PH = re.compile(r'\{(?:PLAYER|RIVAL|KUN|STR_VAR_\d|B_[A-Z_0-9]+|DYNAMIC \w+)\}')


def is_field(file):
    return file.startswith('data/maps/') or file.startswith('data/text/') or file.startswith('data/scripts/')


def adapt(es, en, file):
    problems = []
    bare_en = re.sub(r'\{[^}]*\}|\\.', '', en)
    if re.search(r'[a-zà-ÿ]', bare_en.replace('é', '')):
        es = decaps(es)
    # Speaker names shown in the name bar.
    bars = list(NAMEBAR.finditer(en))
    if bars:
        pages_en = en.split('\\p')
        pages_es = es.split('\\p')
        starts = [i for i, pg in enumerate(pages_en) if NAMEBAR.match(pg)]
        if len(starts) != len(bars):
            problems.append('speaker name inside a page')
        elif len(starts) > 1 and len(pages_en) != len(pages_es):
            problems.append('several speakers, different pages')
        else:
            if len(starts) == 1 and len(pages_en) != len(pages_es):
                if starts[0] != 0:
                    problems.append('speaker not on the first page')
                pages_es = [es]  # one speaker for the whole text: put the bar first
                starts_es = {0: starts[0]}
            else:
                starts_es = {i: i for i in starts}
            for i_es, i_en in starts_es.items():
                b = NAMEBAR.match(pages_en[i_en])
                es_name = GLOSS.get(b.group(4))
                if not es_name:
                    problems.append('speaker name not in glossary: ' + b.group(4))
                    continue
                pg = pages_es[i_es]
                pg = re.sub(r'^(' + re.escape(es_name) + r'|[A-ZÁÉÍÓÚÑ][\\wáéíóúñ.]*(?: [A-ZÁÉÍÓÚÑ][\\wáéíóúñ.]*)?): ', '', pg)
                pages_es[i_es] = '{TEXT_COLORS %s %s %s}%s:{TEXT_COLORS %s %s %s} ' % (
                    b.group(1), b.group(2), b.group(3), es_name, b.group(5), b.group(6), b.group(7)) + pg
            es = '\\p'.join(pages_es)
    if en.endswith('$') and not es.endswith('$'):
        es += '$'
    elif es.endswith('$') and not en.endswith('$'):
        es = es[:-1]
    if set(PH.findall(en)) != set(PH.findall(es)):
        problems.append('placeholders %s vs %s' % (sorted(set(PH.findall(en))), sorted(set(PH.findall(es)))))
    if is_field(file) and not problems:
        if any(width(seg) > 208 for seg in re.split(r'\\[nlp]', es)):
            es = wrap(es)
            if any(width(seg) > 208 for seg in re.split(r'\\[nlp]', es)):
                problems.append('too wide')
    return es, problems
