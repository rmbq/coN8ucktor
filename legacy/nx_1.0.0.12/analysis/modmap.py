import struct,re,bisect,sys
tag,fn,B=sys.argv[1],sys.argv[2],int(sys.argv[3],16)
d=open(fn,'rb').read()
F=[l.split('\t') for l in open(tag+'/functions.tsv').read().splitlines()[1:]]
starts=[int(f[0],16) for f in F]; names={int(f[0],16):f[1] for f in F}; sizes={int(f[0],16):int(f[2]) for f in F}
def owner(a):
    i=bisect.bisect_right(starts,a)-1
    return starts[i] if i>=0 else None
# find file strings
for m in re.finditer(rb'[A-Z]:\\[^\x00]+?\\([a-z0-9_]+\.c)\x00',d):
    sa=B+m.start(); f=m.group(1).decode()
    refs=set()
    for o in range(0,len(d)-4,4):
        if struct.unpack_from('<I',d,o)[0]==sa: refs.add(owner(B+o))
    print(f, hex(sa), ' '.join('%08x'%r for r in sorted(x for x in refs if x)))
