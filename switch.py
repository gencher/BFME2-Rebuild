# rewrite the STL lines of every listed unit: EA's vendored tree, no per-unit STL switch. mode A keeps /EH and /D_CRTIMP=; mode B drops them too
import sys,re,json
units=json.load(open(sys.argv[1])); mode=sys.argv[2]; n=0; touched=[]
for f in units:
    b=open(f,"rb").read(); nl=b"\r\n" if b"\r\n" in b else b"\n"; L=b.split(b"\n"); o=[]; special=False
    for l in L:
        s=l.rstrip(b"\r"); e=l[len(s):]
        if re.fullmatch(rb"// (stlport46|bfmealloc_alloconly)[ \t]*",s): o.append(b"//"+e); continue
        if s.startswith(b"// cl:"):
            t=s[6:].split(); k=[]
            for x in t:
                if re.match(rb"[-/]D_STLP",x) or re.match(rb"[-/]D_BFME_RETAIL_TREE_INSERT_LAYOUT",x) or b"bfmealloc" in x.lower(): continue
                if re.match(rb"[-/]D_CRTIMP=",x) or re.match(rb"[-/]EH",x):
                    special=True
                    if mode=="B": continue
                k.append(x)
            o.append(b"// cl: "+b" ".join(k)+e if k else b"//"+e); continue
        o.append(l)
    if mode=="B" and not special: continue
    b=b"\n".join(o)
    if not b.endswith(b"\n"): b+=nl
    open(f,"wb").write(b+b"// msvcstl"+nl+b"// cl: -Iinclude/eastl_t"+nl); touched.append(f); n+=1
json.dump(touched,open(sys.argv[3],"w")); print(mode,n,"units rewritten")
