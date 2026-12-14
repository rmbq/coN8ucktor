import re,sys
src=open(sys.argv[1],encoding='utf-8',errors='replace').read()
lo,hi=int(sys.argv[2],16),int(sys.argv[3],16)
stub=set()
parts=re.split(r'(?m)^// ===== ',src)[1:]
for p in parts:
    a=int(p.split()[0],16)
    if lo<=a<hi:
        name=p.split()[1]
        offs=sorted(set(re.findall(r'\+ (0x[0-9a-f]+|\d+)\)',p)))
        lines=re.findall(r'FUN_[0-9a-f]+\([^;]*?,(0x[0-9a-f]+)\)',p)
        calls=sorted(set(re.findall(r'\b([A-Za-z_][A-Za-z0-9_]*)\(',p))-{'if','while','for','switch','return',name})
        print(f"{a:08x} {name} offs={','.join(offs)[:80]} lines={','.join(lines)[:80]} calls={','.join(calls)[:160]}")
