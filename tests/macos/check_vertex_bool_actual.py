#!/usr/bin/env python3
from pathlib import Path
import struct,sys
import argparse, subprocess, tempfile
parser=argparse.ArgumentParser(description='Exact vertex boolean DXBC compiler proof on real cached microcode and pipeline modification keys')
parser.add_argument('--shader-cache',type=Path,required=True)
parser.add_argument('--pipeline-cache',type=Path,required=True)
parser.add_argument('--build-dir',type=Path)
args=parser.parse_args()
root=Path(__file__).resolve().parents[2]
sdk=root/'out/sdk-source/rexglue-sdk'
build=(args.build_dir or root/'out/build/mac-arm64-metal').resolve()
lib=sdk/'out/mac-arm64'
obj=build/'rexglue-sdk/src/gpu/xenos/CMakeFiles/rexgpu-xenos-metal.dir'
work=tempfile.TemporaryDirectory(prefix='doa4-vertex-bool-actual-')
folder=Path(work.name)
exe=folder/'actual'
includes=[sdk,sdk/'src',sdk/'include', build/'rexglue-sdk/include',sdk/'thirdparty/simde',sdk/'thirdparty/simde/simde',sdk/'thirdparty/xxHash',sdk/'thirdparty/dxbc',sdk/'thirdparty/imgui']
objects=[obj/'pipeline/shader'/name for name in ('dxbc.cpp.o','dxbc_translator.cpp.o','dxbc_translator_alu.cpp.o','dxbc_translator_fetch.cpp.o','dxbc_translator_memexport.cpp.o','dxbc_translator_om.cpp.o')]
objects.append(obj/'__/__/__/thirdparty/dxbc/DXBCChecksum.cpp.o')
libs=[lib/name for name in ('librexgpu-xenos-base.a','librexxenos.a','libxxhash.a')]
for p in objects+libs:
    if not p.is_file():sys.exit(f'Build SDK before running actual vertex bool proof: {p.name} missing')
cmd=['clang++','-std=c++23','-fexperimental-library','-fno-char8_t','-O2','-DNDEBUG','-DREX_PHYSICAL_OFFSET_IN_CODE=1','-DREX_SAVESTATE_ANNOUNCE','-ffp-model=strict','-fno-strict-aliasing']
cmd+=['-I'+str(p) for p in includes]
cmd += [str(Path(__file__).with_name('vertex_bool_actual.cpp'))]+[str(p) for p in objects+libs]
cmd += ['-L'+str(build),'-Wl,-rpath,'+str(build),'-lrexbase','-lrexgpu','-lrexui','-framework','Foundation','-framework','Metal','-o',str(exe)]
subprocess.run(cmd,check=True)
subprocess.run([str(exe),str(args.shader_cache.resolve()),str(args.pipeline_cache.resolve()),str(folder)],check=True)


def chunks(path):
    data=path.read_bytes();assert data[:4]==b'DXBC'
    total,n=struct.unpack_from('<II',data,24);assert total==len(data)
    result={}
    for off in struct.unpack_from('<'+'I'*n,data,32):
        name=data[off:off+4];size=struct.unpack_from('<I',data,off+4)[0]
        result[name]=data[off+8:off+8+size]
    return result

def instructions(ch):
    data=ch[b'SHEX'] if b'SHEX' in ch else ch[b'SHDR'];words=struct.unpack('<'+'I'*(len(data)//4),data);assert words[1]==len(words)
    result=[];i=2
    while i<len(words):
        op=words[i]&0x7ff
        n=words[i+1] if op==53 else (words[i]>>24)&0x7f
        assert n>0 and i+n<=len(words),(op,n,i,len(words))
        result.append(tuple(words[i:i+n]));i+=n
    return result

def op(x):return x[0]&0x7ff

def ot(t):return(t>>12)&0xff

def compare(a,b,word):
    # Assert complete I/O signature parity: no resource/interpolator ABI changes.
    ac,bc=chunks(a),chunks(b)
    for k in [b'ISGN',b'OSGN',b'ISG1',b'OSG1',b'OSG5']:
        assert ac.get(k)==bc.get(k),(k,a)
    a,b=instructions(ac),instructions(bc)
    i=j=0;replaced=[]
    while i<len(a) and j<len(b):
        x,y=a[i],b[j]
        if x==y:i+=1;j+=1;continue
        # Changing the maximum temporary count but preserving every operand is safe.
        if op(x)==op(y)==104 and len(x)==len(y)==2:
            assert y[1]<=x[1],(i,j,x,y);i+=1;j+=1;continue
        # Original AND temp.x, b2 word0.x, 1<<k; IF temp.x. Variant IF literal bool.
        if op(x)==1 and i+1<len(a) and op(a[i+1])==op(y)==31:
            xif=a[i+1]
            if len(x)==9 and len(xif)==3 and len(y)==3 and ot(x[1])==0 and ot(x[3])==8 and x[5:7]==(2,0) and ot(x[7])==4 and ot(xif[1])==0 and xif[2]==x[2] and ot(y[1])==4 and x[8] and not x[8]&(x[8]-1) and x[8]<8192:
                assert (xif[0]&0x80ffffff)==(y[0]&0x80ffffff),(i,j,xif,y)
                assert y[2]==(0xffffffff if word&x[8] else 0),(i,j,x,y,word)
                replaced.append(x[8].bit_length()-1)
                i+=2;j+=1;continue
        raise AssertionError(f'non-branch instruction mismatch i={i} ({op(x)}) j={j} ({op(y)}) base={list(map(hex,x))} variant={list(map(hex,y))}')
    assert i==len(a) and j==len(b),(i,j,len(a),len(b))
    return len(replaced),sorted(set(replaced)),len(a),len(b)

pass_count=0;literal_total=0;fail_count=0
for a in sorted(folder.glob('*-a.dxbc')):
    b=Path(str(a).replace('-a.dxbc','-b.dxbc'));word=int(a.stem.split('-')[-2],16)
    try:
        n,bits,base_ops,variant_ops=compare(a,b,word)
        print(f'{a.stem}: literal branch replacements={n} bits={bits} instructions {base_ops}->{variant_ops}')
        pass_count+=1;literal_total+=n
    except AssertionError as ex:
        print(f'FAIL {a.stem}: {ex}');fail_count+=1
print(f'Passed={pass_count}; failed={fail_count}; exact branch replacements={literal_total}')
if not pass_count or fail_count or not literal_total:sys.exit(1)
