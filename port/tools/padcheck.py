# Lists struct fields whose real 32-bit offset differs from the offset in their comment or name
import re,glob
SZ={'char':1,'u8':1,'s8':1,'bool':1,'short':2,'u16':2,'s16':2,'int':4,'u32':4,'s32':4,'f32':4,'float':4,'long':4,'unsigned':4,'f64':8,'double':8,'s64':8,'u64':8}
for p in sorted(glob.glob('src/**/*.cpp',recursive=True)+glob.glob('src/**/*.tpl',recursive=True)+glob.glob('include/**/*.h',recursive=True)):
    t=open(p,errors='replace').read()
    known={}
    for m in re.finditer(r'(?:struct|class)\s+(\w+)\s*\{([^{}]*)\}',t):
        off=0;al=1;ok=True
        for line in m[2].split('\n'):
            code,_,com=line.partition('//')
            code=re.sub(r'/\*.*?\*/','',code).strip()
            cm=re.match(r'\s*(?:0x|\+0x)([0-9A-Fa-f]+)\b',com)
            for d in [x.strip() for x in code.split(';') if x.strip()]:
                if '(' in d and '*)' not in d and '(*' not in d or d.endswith(':') or ':' in d: ok=False;break
                f=re.match(r'(?:const |volatile |struct |unsigned |signed )*(\w+)\s*(.*)$',d)
                if not f: ok=False;break
                ty=f[1]; rest=f[2]
                if '(*' in d: rest='*'+re.search(r'\(\*\s*(\w+)',d)[1]
                for part in rest.split(','):
                    part=part.strip(); n=re.match(r'(\**)\s*(\w+)((?:\s*\[[^\]]+\])*)$',part)
                    if not n: ok=False;break
                    if n[1]: s=a=4
                    elif ty in SZ: s=a=SZ[ty]
                    elif ty in known: s,a=known[ty]
                    else: ok=False;break
                    c=1
                    for b in re.findall(r'\[([^\]]+)\]',n[3]):
                        try:c*=eval(b,{})
                        except Exception: ok=False
                    if not ok:break
                    off=(off+a-1)//a*a; al=max(al,a)
                    nm=re.match(r'(?:f|unk|field_?|x|obj|name|count|items|m_?)_?([0-9A-F]{1,4})$',n[2])
                    want=int(cm[1],16) if cm and ',' not in rest else int(nm[1],16) if nm else None
                    if want is not None and want!=off:
                        print(f'{p}: {m[1]}.{n[2]} real 0x{off:X} said 0x{want:X}'); ok=False;break
                    off+=s*c
                if not ok:break
            if not ok:break
        if ok: known[m[1]]=((off+al-1)//al*al,al)
