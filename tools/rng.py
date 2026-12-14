import sys,re
src=open(sys.argv[1],encoding='utf-8',errors='replace').read()
lo,hi,n=int(sys.argv[2],16),int(sys.argv[3],16),int(sys.argv[4])
for p in re.split(r'(?m)^// ===== ',src)[1:]:
    a=int(p.split()[0],16)
    if lo<=a<hi:
        L=[l for l in p.splitlines() if l.strip() and not l.strip().startswith(('undefined','int ','uint ','char ','byte ','ushort ','short ','bool ')) or l.startswith(('void','undefined','int','uint','char','byte','bool','longlong','ulonglong'))]
        print('##',' '.join(L[:n]).replace('  ',' ')[:1400])
