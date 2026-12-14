import re,struct,sys,collections
src=open('host/all.c',encoding='utf-8',errors='replace').read()
d=open('../extracted/host_0x08004000.bin','rb').read();B=0x08004000
parts=re.split(r'(?m)^// ===== ',src)[1:]
def lit(name):
    m=re.match(r'DAT_([0-9a-f]{8})',name)
    if not m: return None
    a=int(m.group(1),16)
    if B<=a<B+len(d)-4: return struct.unpack_from('<I',d,a-B)[0]
rows=[]
for p in parts:
    a=int(p.split()[0],16); body=p
    cls=set()
    if 'FUN_08013d08' in body or 'FUN_08013db8' in body: cls.add('emwin')
    if re.search(r'FUN_080199d6|FUN_08019106|FUN_08024a24|xTaskCreate',body): cls.add('rtos')
    per=set()
    for m in re.finditer(r'DAT_[0-9a-f]{8}',body):
        v=lit(m.group())
        if v and 0x40000000<=v<0x50000000: per.add(v&0xfffffc00)
        if v and 0xE000E000<=v<0xE000F000: per.add(0xE000E000)
    for m in re.finditer(r'0x4[0-9a-f]{7}',body):
        v=int(m.group(),16); per.add(v&0xfffffc00)
    if per: cls.add('periph:'+','.join('%x'%x for x in sorted(per)))
    s=re.findall(r's_([A-Za-z_]{3,24})_[0-9a-f]{8}',body)
    if s: cls.add('str:'+','.join(sorted(set(s))[:3]))
    rows.append((a,p.split()[1],';'.join(sorted(cls))))
for a,n,c in rows: print('%08x %-22s %s'%(a,n,c[:110]))
