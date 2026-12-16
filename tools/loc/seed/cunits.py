"""Extract C string units with keys like tools/loc/loc.py (regex approximation)."""
import re
STRPIECES=r'((?:\s*"(?:[^"\\\n]|\\.)*")+)'
MAC=r'(?:\b__?|\bCOMPOUND_STRING|\bITEM_NAME|\bMOVE_NAME|\bABILITY_NAME|\bSPECIES_NAME|\bTRAINER_NAME)\s*\(\s*'
CALL=re.compile(MAC+STRPIECES+r'\s*\)')
def join(pieces):
    return ''.join(re.findall(r'"((?:[^"\\\n]|\\.)*)"',pieces))
def strip_comments(s):
    s=re.sub(r'/\*.*?\*/',lambda m:' '*len(m.group(0)) if '\n' not in m.group(0) else '\n'*m.group(0).count('\n'),s,flags=re.S)
    return re.sub(r'//[^\n]*','',s)
def units(text):
    s=strip_comments(text)
    out=[]
    for m in CALL.finditer(s):
        ctx=s[max(0,m.start()-800):m.start()]
        ctx=ctx[ctx.rfind(';')+1:]
        ctx=re.sub(r'\s+',' ',ctx).strip()
        key=None
        mm=re.search(r"\[\s*(\w+)\s*\]\s*=\s*\{(?:(?!\[\s*\w+\s*\]\s*=).)*?\.(\w+)\s*=\s*[^=]*$",ctx)
        if mm: key='[%s].%s'%(mm.group(1),mm.group(2))
        else:
            mm=re.search(r"\[\s*(\w+)\s*\]\s*=\s*[^=\[\]]*$",ctx)
            if mm: key='[%s]'%mm.group(1)
            else:
                mm=re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*=\s*(?:\{[^=]*)?$",ctx)
                if mm and not re.search(r"\b(if|while|return|case)\b",ctx[mm.start():]): key=mm.group(1)
                else:
                    calls=re.findall(r"(\w+)\s*\(",ctx); key=calls[-1] if calls else 'text'
        out.append((key,join(m.group(1))))
    return out
