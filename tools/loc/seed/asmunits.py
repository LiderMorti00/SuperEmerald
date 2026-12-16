import re, os, glob
LABEL=re.compile(r'^([A-Za-z_][\w]*)::?')
STR=re.compile(r'^\s*\.string\s+"((?:[^"\\]|\\.)*)"\s*(?:,\s*(\S+))?\s*(?:@.*)?$')
def units(path):
    """Yield (key, raw_text) for .string units in an asm file."""
    out=[]; label=None; idx=0; cur=None
    def flush():
        nonlocal cur, idx
        if cur is not None:
            out.append((f'{label}' if idx==0 else f'{label}#{idx}', cur)); idx+=1; cur=None
    for line in open(path, encoding='utf-8', errors='replace'):
        m=LABEL.match(line)
        if m:
            flush(); label=m.group(1); idx=0; continue
        m=STR.match(line)
        if m:
            if m.group(2): flush(); cur=m.group(1); flush(); continue
            cur=(cur or '')+m.group(1)
            if cur.endswith('$'): flush()
            continue
        if line.strip() and not line.strip().startswith('@'): flush()
    flush()
    return out
def tree(root):
    d={}
    for f in glob.glob(os.path.join(root,'data/**/*.inc'),recursive=True)+glob.glob(os.path.join(root,'data/**/*.s'),recursive=True):
        rel=os.path.relpath(f,root)
        for k,t in units(f): d[(rel,k)]=t
    return d
