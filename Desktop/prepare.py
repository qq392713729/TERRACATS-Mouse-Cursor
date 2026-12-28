from pathlib import Path
out = ['#include "../M3/cat_clips.h"']
for h in ['cat_pose.h','canvas2d.h','cat_clips.h']:
    assert (Path('../M3')/h).read_bytes()==(Path('../Kaltsit')/h).read_bytes()
for name in ['M3','Kaltsit']:
    folder=Path('..')/name
    rig=(folder/'cat_rig.h').read_text(encoding='utf8')
    out.append(rig[rig.index('namespace cat {'):].replace('CatRig',name+'Rig').replace('CatCoat',name+'Coat'))
    src=(folder/'render.cpp').read_text(encoding='utf8')
    ids=src[src.index(' int ids'):src.index(' for(int k=')]
    opts=src[src.index('   o.fx'):src.index('   o.scale=k')]
    pose=src[src.index('     auto pose='):src.index('     for(int y=0;')]
    out.append(f'''
void draw{name}(cat::Canvas2D& cv,int k,double t,double yaw,double scale,double x,double y){{
 using namespace cat;
 static {name}Rig rig;
 {name}Rig::DrawOpts o;
 o.x=x;o.y=y;o.scale=scale;
 {ids}
 {opts}
 {pose}
}}
''')
Path('models.inc').write_text('\n'.join(out),encoding='utf8')
Path('notices.txt').write_bytes(b'Based on Nemo-TuTu/CatCursor-Native and SpaceX-Vision/CatCursor\r\n'+b'\r\n'.join((Path('../M3')/f).read_bytes() for f in ['LICENSE','LICENSE-upstream.txt']))
