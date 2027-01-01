from core import *
pb0=u(P,40,8)
def vt(ids,msg,o,res='限定'):group(ids,'PB3虚表槽位与文件地址互算',res,msg,PB+f' @{o:#x}')
vrows=[];vtables={}
for va,n,ids in [(0x11f9d6360,19,'VCL2-0007'),(0x11f9bac30,81,'VAV-0036'),(0x11f9bb280,81,'VAV-0045 VCLVT-0039'),(0x11f9b7650,27,'VAV-0003'),(0x11f9b7808,27,'VAV-0012'),(0x11f9b7990,27,'VAV-0015'),(0x11f9b7aa8,27,'VAV-0018')]:
    off=va-pb0;lst=unpack(P,off,str(n)+'Q');assert all(0<addr-pb0<0x510000 and dis(P,addr-pb0,4) for addr in lst)
    assert not 0<u(P,off+n*8,8)-pb0<0x510000
    vt(ids,f'表@{off:#x}，连续{n}个对齐的代码指针，首指针{lst[0]:#x}。仅证槽位。',off)
    vrows.extend((hex(off),i,hex(addr),hex(addr-pb0))for i,addr in enumerate(lst));vtables[off]=lst
save('PB3虚表.csv','table_file slot va target_file',vrows)
for rid,d in master.items():
    if rid.startswith('VCL2-') and (m:=re.search(r'VT_(StcRingBufferManager|VclDirector)#slot(\d+)：0x([A-Fa-f\d]+)',d['meaning'])):
        start=0x5c0360 if m[1]=='StcRingBufferManager' else 0x5a4c30;ix=int(m[2]);target=vtables[start][ix]
        vt(rid,f'{m[1]} 槽{ix}={target:#x}，入口文件偏移{target-pb0:#x}。不据此确认虚方法语义。',start+8*ix,'限定' if target==int(m[3],16) else '差异')
for lo,hi,start,ix0 in [(5,6,0x5a1650,0),(7,10,0x5a1650,16),(14,14,0x5a1808,1),(17,17,0x5a1990,1),(20,20,0x5a1aa8,1),(38,43,0x5a4c30,75),(46,51,0x5a5280,75)]:
    for j in range(lo,hi+1):
        ix=ix0+j-lo;rid=name('VAV',j);addr=vtables[start][ix];assert hex(addr) in master[rid]['meaning'].lower()
        vt(rid,f'表@{start:#x} 槽{ix}={addr:#x}，入口文件偏移{addr-pb0:#x}。',start+ix*8)
for j in range(21,25):
    rid=name('VAV',j);p=int(re.search(r'0x[\da-fA-F]+',master[rid]['meaning'])[0],0)-pb0
    if cstr(P,p).endswith('.cpp'):vt(rid,f'@{p:#x}可读到cpp文件名。',p)
for j,pc,op in [(60,0x1805f0,'#0x18'),(61,0x180580,'#0x20')]:
    assert all(s in code(P,pc,40) for s in ['#8','#0x10',op]);vt(name('VID',j)+' '+name('VID2',j+42),f'基址+8和容量+0x10校验后存至{op[1:]}。',pc)
assert all(s in code(P,0x180530,64) for s in ['#8','#0x18','dup v1.2d'])
vt('VID-0059 VID2-0100 VID2-0101','构造中以两个16B向量对+8和+0x18写入基址、容量、初始读写指针。',0x180530)
for component in ['25_music.bin','26_osdover.bin','27_osddata.bin']:
    p=PLAIN/component;b=get(p)
    def addmisc(i,msg,res='吻合'):add(name('MISC',i),'资源边界与字段逐值复算',res,msg,rel(p))
    if component.startswith('25'):
        addmisc(89,f'{len(b)} B，文件头无容器签名。短串fmt在内部偶现{b.count(b"fmt")}次。','限定')
        addmisc(90,f'起始连续0x80计{len(b)-len(b.lstrip(bytes([128])))}字节。')
        addmisc(91,f'0/128/255出现次数{b.count(0)}/{b.count(128)}/{b.count(255)}。')
        os=[0,0x100000,0x1c0000,0x280000,0x360000]
        for i,(lo,hi) in enumerate(zip(os,os[1:])):
            n=len(b[lo:hi].rstrip(bytes(1)));z=hi-lo-n;assert b[lo:hi].count(0)==z
            assert n==[960000,768000,672000,896000][i]
            addmisc(92+i,f'{lo:#x}起非零{n} B，尾零{z} B。若每秒48000 B则{n/48000:.3f} s。','限定')
            if i in (0,2):addmisc(97+i//2,f'零填充{lo+n:#x}..{hi:#x}半开区间，共{z}字节。')
        addmisc(96,f'非零{len(b)-b.count(0)} B，零{b.count(0)} B位于段尾。')
        addmisc(99,'前三段按单通道每秒48000个8位样本折合20/16/14秒，缺原生格式头。','限定')
    if component.startswith('26'):
        heads=[m.start() for m in re.finditer(b'FDL Font',b)];assert len(heads)==8
        addmisc(36,'FDL Font签名从首字节开始，共8处。')
        for i,p0 in enumerate(heads):
            assert int(master[name('MISC',37+i)]['file_offset'],0)==p0
            addmisc(37+i,f'第{i}块首{p0:#x}，+0x38版本{u(b,p0+56,2):#x}，到下一块或文件末{(heads+[len(b)])[i+1]-p0} B。','限定')
        addmisc(45,f'版本{u(b,56,2):#x}。');size=u(b,58);addmisc(46,f'字形长度{size} B。');addmisc(47,f'cMap计数{u(b,89,2)}。')
        x=[u(b,232+3*j,3) for j in range(699)];assert all(a<b1 for a,b1 in zip(x,x[1:]))
        addmisc(50,f'699个严格递增的u24，首{x[0]}，尾{x[-1]:#x}。');addmisc(51,f'0x919+{size:#x}={0x919+size:#x}。')
        addmisc(52,'尾区1875 B，无法为699个字形各存6 B。属性适用范围待定。','限定')
        for j in range(56,61):
            off=int(master[name('MISC',j)]['file_offset'],0);x=unpack(b,off,'600H');n=next(j+1 for j in range(599) if x[j+1]<=x[j])
            addmisc(j,f'{off:#x}起递增{n}个u16。前6项{x[:6]}。')
    if component.startswith('27'):
        addmisc(76,f'{len(b)} B，末尾连续0xff共{len(b)-len(b.rstrip(bytes([255])))} B。','限定')
