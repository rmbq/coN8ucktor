import re,sys
src=open(sys.argv[1],encoding='utf-8',errors='replace').read()
lo,hi,n,minsz=int(sys.argv[2],16),int(sys.argv[3],16),int(sys.argv[4]),int(sys.argv[5])
F={l.split('\t')[0]:l.split('\t') for l in open(sys.argv[1].replace('all.c','functions.tsv')).read().splitlines()[1:]}
for p in re.split(r'(?m)^// ===== ',src)[1:]:
    a=p.split()[0]; name=p.split()[1]; ai=int(a,16)
    if not (lo<=ai<hi) or not re.match(r'(FUN_|thunk_FUN_)',name) or int(F[a][2])<=minsz: continue
    body=p[p.find('{')+1:]
    stm=[l.strip() for l in body.splitlines() if l.strip() and not re.match(r'^(undefined\d?|int|uint|char|byte|bool|short|ushort|code|longlong|ulonglong|float|double)\s[^=(]*;$',l.strip())]
    print('##',a,F[a][2],'|',' '.join(stm)[:n])
