import sys,re
src=open(sys.argv[1],encoding='utf-8',errors='replace').read()
parts=re.split(r'(?m)^// ===== ',src)
idx={p.split()[0].lower():p for p in parts[1:]}
for a in sys.argv[2:]:
    a=a.lower().replace('0x','').zfill(8)
    print('// =====',idx.get(a,'NOT FOUND '+a)[:6000])
