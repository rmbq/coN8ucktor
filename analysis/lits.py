import re,struct,sys
tag=sys.argv[1]; names=sys.argv[2:]
binf={'host':('../firmware/nxxp_2.2.0.4/NXHOSTP_host_0x00006000.bin',0x6000),'slave':('../firmware/nxxp_2.2.0.4/NXSLAVEP_slave_0x00003800.bin',0x3800)}[tag]
d=open(binf[0],'rb').read();B=binf[1]
src=open(tag+'/all.c',encoding='utf-8',errors='replace').read()
parts={p.split()[1]:p for p in re.split(r'(?m)^// ===== ',src)[1:]}
parts.update({p.split()[0]:p for p in re.split(r'(?m)^// ===== ',src)[1:]})
for n in names:
    p=parts.get(n)
    if not p: print(n,'?'); continue
    out=[]
    for m in sorted(set(re.findall(r'_?DAT_([0-9a-f]{8})',p))):
        a=int(m,16)
        if B<=a<B+len(d)-3: out.append(f"{m}={struct.unpack_from('<I',d,a-B)[0]:#x}")
    print(n,' '.join(out))
