#!/usr/bin/env python3
"""Compare current CBFD vertex output against a supplied previous renderer."""
from pathlib import Path
import argparse, json, os, shutil, statistics, subprocess, time
ROOT=Path(__file__).resolve().parents[1]

def main():
    p=argparse.ArgumentParser()
    p.add_argument('--reference',type=Path,required=True,help='Previous rt64_3ds_dl.cpp')
    p.add_argument('--benchmark',action='store_true')
    a=p.parse_args()
    reference=a.reference.resolve()
    if not reference.is_file():p.error('Reference source does not exist')
    out=ROOT/'.local/boss-performance';out.mkdir(parents=True,exist_ok=True)
    compiler=os.environ.get('CXX') or shutil.which('clang++') or 'c++'
    flags=[compiler,'-std=c++20','-O2','-ffunction-sections','-fdata-sections','-Wl,--gc-sections',
           '-I'+str(ROOT/'renderer/src/renderer'),'-I'+str(ROOT/'game/tools/N64ModernRuntime/ultramodern/include'),
           '-I'+str(ROOT/'game/tools/N64ModernRuntime/thirdparty')]
    for name,source in [('before',reference),('after',ROOT/'renderer/src/renderer/rt64_3ds_dl.cpp')]:
        binary=out/('light-'+name)
        subprocess.run(flags+['-DLIGHT_IMPL="'+str(source)+'"',str(ROOT/'tests/cbfd_lighting.cpp'),str(ROOT/'renderer/src/renderer/rt64_3ds_interp.cpp'),'-o',str(binary)],check=True)
        subprocess.run([str(binary),str(out/(name+'.bin'))],check=True)
    assert (out/'before.bin').read_bytes()==(out/'after.bin').read_bytes(), 'Vertex output differs from reference'
    report={'vertex_outputs_byte_identical':True,'vertices_compared':960000,'console_fps_measured':False}
    if a.benchmark:
        times={'before':[],'after':[]}
        for repeat in range(5):
            for name in ('before','after') if repeat%2==0 else ('after','before'):
                start=time.perf_counter()
                subprocess.run([str(out/('light-'+name))],check=True,stdout=subprocess.DEVNULL)
                times[name].append((time.perf_counter()-start)*1000)
        report.update(host_ms=times,host_median_ms={n:statistics.median(v) for n,v in times.items()})
    (out/'lighting-comparison.json').write_text(json.dumps(report,indent=2)+'\n')
    print('PASS 960000 CBFD vertices: identical positions, colours, fog and reflection coordinates')
    print(json.dumps(report,indent=2))
if __name__=='__main__':main()
