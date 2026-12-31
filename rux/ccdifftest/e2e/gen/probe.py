import sys,glob,importlib.util,os
from multiprocessing import Pool
s=importlib.util.spec_from_file_location('lib','/home/claude/e2e/gen/lib.py');lib=importlib.util.module_from_spec(s);s.loader.exec_module(lib)
def f(p):
    w='/home/claude/e2e/tmp/pr%d'%os.getpid(); n=os.path.basename(p)
    r=lib.build('ref1',p,w+'r')
    if r[0]!='ok': return n+' REFREFUSE '+r[2][:200]
    a=lib.build('rux0',p,w+'0');b=lib.build('rux1',p,w+'1')
    x,y=lib.cls(a,r),lib.cls(b,r)
    if x==y=='same': return n+' ok'
    t='%s O0=%s O1=%s'%(n,x,y)
    if 'refuse' not in x+y: t+='\n   want %r\n   O0   %r\n   O1   %r'%(r[1],a[1],b[1])
    return t
if __name__=='__main__':
    with Pool(3) as q:
        for l in q.imap(f,sorted(sys.argv[1:])):
            if not l.endswith(' ok'): print(l[:900])
