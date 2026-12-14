import struct,sys
fn,B,f_sc=sys.argv[1],int(sys.argv[2],16),int(sys.argv[3],16)
d=open(fn,'rb').read()
u=lambda a:struct.unpack_from('<I',d,a-B)[0]
t0=f_sc+0x20; t1=f_sc+0x24   # literal pool words after __scatterload (offsets relative)
start=t0+u(t0); end=t1+u(t1)
print('table',hex(start),hex(end))
ram={}
a=start
while a<end:
    off=u(a); func=(a+off)&~1
    src_rel,dst,size=struct.unpack_from('<III',d,a+4-B)
    src=(a+4)+src_rel if src_rel<0x80000000 else (a+4+src_rel-(1<<32))
    print('entry func',hex(func),'src',hex(src),'dst',hex(dst),'size',hex(size))
    a+=16
