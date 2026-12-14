import re,sys
src=open(sys.argv[1],encoding='utf-8',errors='replace').read()
lo,hi,n=int(sys.argv[2],16),int(sys.argv[3],16),int(sys.argv[4])
for p in re.split(r'(?m)^// ===== ',src)[1:]:
    a=int(p.split()[0],16); name=p.split()[1]
    if not (lo<=a<hi): continue
    if not (name.startswith('FUN_') or name.startswith('thunk_FUN')): continue
    body=p[p.find('{')+1:]
    stm=[l.strip() for l in body.splitlines() if l.strip() and not re.match(r'^(undefined\d?|int|uint|char|byte|bool|short|ushort|code|longlong|ulonglong|float|double)\s[^=(]*;$',l.strip())]
    sig=[l for l in p.splitlines() if '(' in l and name in l][:1]
    print('##',f'{a:08x}',(sig[0] if sig else name)[:90],'|',' '.join(stm)[:n])
