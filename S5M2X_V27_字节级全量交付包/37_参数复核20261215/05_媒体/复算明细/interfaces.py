from core import *
import audio
def check(ids,text,result,src,test):group(ids,test,result,text,src)
def pb(ids,text,res,off):check(ids,text,res,PB+f' @{off:#x}','函数入口、错误串和分支值')
def ap(ids,text,res,off):check(ids,text,res,APP+f' @{off:#x}','静态常量与调用关系')
assert u(P,40,8)==0x11f416000
pb('VCLF-0001 VAV-0001 VCLVT-0001 VCL2-0002','加载头64位基址0x11f416000。','吻合',40)
pb('VCLF-0002',f'加载头入口{u(P,48,8):#x}。','吻合',48)
pb('AAC-0003 AUDMAP-0005','加载头与虚表均支持0x11f416000。0x121576000与本镜像不符。','差异',40)
for j in [242,243,244,245,246,247,248,249,250,251,252,253]:
    rid=name('AUD2',j);d=master[rid];off=int(d['file_offset'],0);va=int(d['va'],0)
    how='名字串' if off>0x500000 else '分支代码'
    pb(rid,f'{how} file={off:#x}，按加载头VA={off+0x11f416000:#x}，旧列{va:#x}。','差异' if off+0x11f416000!=va else '限定',off)
for rid,off,tag,delta in [('AAC-0005',0x14b070,'convAudioFrameInputSize',0xc8),('AAC-0010',0x14b180,'convAudioFrameOutputSize',0x120),('AAC-0017',0x14b260,'getAudioEncodeInterval',0x168)]:
    assert tag in cstr(P,0x525258+delta) and f'#{delta:#x}' in code(P,off,0xf0)
    pb(rid,f'{tag}入口file={off:#x}，VA={off+0x11f416000:#x}。原入口文件偏移正确，VA基址偏移。','差异',off)
assert 'bl #0x14b480' in code(P,0x148180,0x90) and '#0x2a8' in code(P,0x14b480,0x70) and '#0x2f0' in code(P,0x14b500,0x70)
pb('AAC-0055','convAudioChannel在0x14b480，0..3映到1..4，默认5。convQBits在0x14b500，16/24/32原样返回，其他255。错误串分别0x525500/548。','差异',0x14b480)
pb('AUDMAP-0062','输入、输出、间隔入口依次0x14b070、0x14b180、0x14b260。0x5253c0是名字串。','差异',0x14b070)
pb('AAC-0006 AAC-0007 AAC-0008 AAC-0009','类型6返回4096，0或未定义类型返回6144。类型4按1536/2304/3072/4608/6144/9216/12288 kbps依次返回4096/6144/8192/12288/16384/24576/32768 B。','吻合',0x14b070)
pb('AAC-0011','128档返回335。理论128000/375=341.333，ceil为342，原文ceil=341有误。','差异',0x14b180)
pb('AAC-0012','256档返回0x2a3即675，0x600与0x900档返回4096与6144。','吻合',0x14b180)
pb('AAC-0013','0x1336f4直调0x14b070，结果写+0x838。未重扫调用唯一性。','限定',0x1336f4)
pb('AAC-0014 AAC-0015','0x1877e8调0x14b180，存+0x48。返回值乘50与缓冲比较。335×50=16750。','限定',0x1877d8)
pb('AAC-0018','类型4/6与异常回退1920，类型0为32。单位未定。','限定',0x14b260)
pb('AAC-0019 AAC-0052','0x1481bc取码率，0x1481dc取采样率，分别存+8/+0x10。参数0x80返回128000。','限定',0x148180)
pb('AAC-0024','+4来自0x14b2f0的编码类型，+0x14来自0x14b480的声道枚举。原VA也偏移。','差异',0x148180)
pb('AAC-0021','入口VA=0x11f55da20，64位输入经虚槽+0x70转发。原VA偏移。','差异',0x147a20)
pb('AAC-0033','从引用取8字节，经虚槽+0x70转发。无法证明源自DMA时间戳。','未决',0x147a20)
br=[32,48,56,64,80,96,112,128,160,192,224,256,320,384,448,768,1536,2304,3072,4608,6144,9216,12288]
assert all('mov w0, #'+hex((k*1000)&65535) in code(P,0x14ad10,0x220) for k in br)
pb('MED-0109 AAC-0049 AAC-0050 AUDMAP-0060','码率分支23档，32..12288 kbps，128档拼0x1f400=128000 bps。异常默认48000。','吻合',0x14ad10)
pb('MED-0110 AUDMAP-0061','0/1/2/4/5/6→48000/44100/32000/96000/192000/24000。','吻合',0x14af30)
pb('AAC-0051','0x14af30索引6→0x5dc0即24000。包装0x14afe0才改成48000。0x1481dc调前者。','差异',0x14af30)
check('AAC-0053 AUDMAP-0063 AAC-0016','589帧×1024样本，48 kHz，21.333 ms/帧，196108 B约124.857 kbps，差额原因未定。','限定','work/videos/P1074915.MP4','音轨采样表和净码率')
pb('DEEP-05-0028','全文件IDR/GOP/FrameRate字节串次数22/50/62。','限定',0)
assert all(k in P for k in [b'ftyp',b'moov',b'mdat',b'stss',b'stts',b'avcC',b'hvcC',b'esds',b'mp42',b'qt  '])
pb('DEEP-05-0027','10个封装标识均在PB3出现。只证字符串和文件盒一致性。','限定',0x5d77f8)
pb('MED-0120','0x5536c0为AAC封装类型的名称串，未据此判定实际执行路径。','限定',0x5536c0)
ap('AUD2-0236','样本数低16位×(参数为1则4否则2)×0x3d0790返回值低8位。','吻合',0x3d07e0)
ap('AUD2-0018 AUD2-0019 AUD2-0020 MED-0105 MED-1060 MED-1078 AUDMAP-0041','寄存器地址大端4字节，≤0x2fff时载荷2字节，否则4字节，首字节写清bit7、读置bit7。帧形态支持SPI，物理总线未采。','限定',0x748540)
ap('MED-1057 AUD2-0027 AAC-0034','0x3dfe80调用0x748540。另有12个AUD2直接调用位置，不能称唯一通道。','限定',0x3dfe80)
ap('AUD2-0021','0x7486b0读取路径可见设备索引0xc，调用0x7f3d50。','限定',0x7486b0)
for j in range(73,133):
    rid=name('AUDMAP',j);d=master[rid];o=int(d['register'],0);txt=cstr(A,o).strip();m=re.search(r'pair@file (0x[0-9a-fA-F]+)',d['meaning']);detail=f'@{o:#x}={txt}。';ok=txt in d['meaning']
    if m:
        addr=int(m[1],0);ptr=u(A,addr+8,8)-BASE
        short=title(addr+8).strip() if 0<=ptr<len(A) else '?'
        ok=ok and title(addr).strip()==txt and 'short='+short in d['meaning'];detail+=f'槽@{addr:#x}短名{short}。'
    ap(rid,detail+'不推定实际MMIO位置。','限定' if ok else '差异',o)
for rid,d in master.items():
    if d['workflow']!='WF11' or not d['file_offset']:continue
    i=int(rid.split('-')[-1]);o=int(d['file_offset'],0)
    if rid.startswith('MED5-') and 11<=i<=38 or rid.startswith('MED-') and (1090<=i<=1099 or 1120<=i<=1124 or i in [1001,1002,1112]) or rid in ['AUD2-0254','AUD2-0255','AUD2-0256','MISC-0100']:
        text=cstr(A,o).strip();assert len(text)<300
        if rid=='MISC-0100':ap(rid,'0x1530e24从Music开始，完整AUD_MusicControl首址0x1530e20。','差异',o-4)
        else:ap(rid,f'名称串@{o:#x}取到 {text[:56]}。仅核名称位置。','限定',o)
ap('MED-0107 AUD2-0240','格式字符串0x1530be0/bf8/c10依次为L_JUST/R_JUST/I2S。','吻合',0x1530be0)
ap('MED-0108 AUDMAP-0052','AudioClockControl和AudioClockOutEnable位于0x15375c0/e0，主从值未定。','限定',0x15375c0)
av=get(SVC/'page_0E200000.bin');ab=dump('avio');assert ab==av[:16]==bytes(16) and len(av)==1024
avvals=[(hex(k),hex(u(av,k))) for k in range(0,len(av),4) if u(av,k)];assert len(avvals)==40
save('AVIO非零.csv','offset u32',avvals)
def avio(ids,detail,res='吻合'):check(ids,detail,res,rel(SVC)+'/page_0E200000.bin + avio.txt','短窗和页面同偏移逐字比较')
avio('MED-0100 RR-0017','首字0，整页256个字中40个非零，+0x100=1、+0x108=1。')
avio('RR-0013 MED-0104','文本16字节与页面前16字节完全相同，首个非零在+0x18。不足以断言不同会话发生变化或未启动。','差异')
avio('MED-0102','+0x134至0x140步4均0x400000。无证据表明单位为字节。','限定')
avio('MED-0103','+0x100/108/110/114=1/1/8/65528，未确证该位代表音频启动。','限定')
ap('AUD2-0001 AUD2-0011 MED-1100','0x3dbea0有基址0xe200000。','吻合',0x3dbea0)
ap('MED-0101 AAC-0054 AUD2-0007','0x3dbe20起0x338字节中有33条movk加载0xe20高半字。不能把常数出现次数当作实际传送次数。','限定',0x3dbe20)
assert u(R,0x12410,8)==0x10f926000+0xa9af0
tpath=ROOT/'work/rtosdump/tcb_pool.bin';t=get(tpath);tsource=RT+' @0x12320/0x12410/0xa9af0 + '+rel(tpath)
for i,key in enumerate(['AUD_IN','AUD_OUT']):
    obj=0xa9af0+i*104;idx=u(R,obj-16);nameoff=u(R,obj-8,8)-0x10f926000;fn=u(R,obj+16,8);tc=336*i
    assert cstr(R,nameoff)==cstr(R,obj+80)==cstr(t,tc+320)==key
    assert idx==2+i and u(t,tc+16)&0xffffff==3+i and u(t,tc+40,8)==fn and u(t,tc+56)==0x5000 and u(t,tc+64,1)==27
    assert u(R,obj+24)==27 and u(R,obj+32)==0x3000 and u(R,0x12e148+16*i)==28
    detail=f'{key} 迭代点{obj:#x}，−8→{nameoff:#x}，+0x10入口{fn:#x}。模板27/0x3000，覆盖表28，TCB实采27/0x5000。'
    check(name('MED',26+i)+' '+name('MED4',6+i*4),detail,'吻合',tsource,'迭代器、名指针、入口和TCB对齐')
    check(name('AUD2',14+i),detail+'旧版从尾部内联名起算，误配下条记录。','差异',tsource,'迭代器、名指针、入口和TCB对齐')
check('MED-0119','AUD_IN/AUD_OUT模板均27/0x3000，实采27/0x5000。模板56/0x8000由指针指向UART_RX。','差异',tsource,'指针与实采入口交叉')
check('AUD2-0016','0xacef8和0xacf00是字符串本体，指向它们的槽位为0xa9ae8和0xa9b50。','差异',RT+' @0xacef8','字符串和指针方向')
for i,start in enumerate([0xa8420,0xa8448]):
    label=cstr(R,start+16);did=u(R,start+24);assert did==186+i and u(R,start)==65
    check(name('AUD2',12+i),f'{label} 40B记录首{start:#x}，class=65，编号{did}。','差异' if i else '吻合',RT+f' @{start:#x}','设备表步长及名字')
check('MED-0118','AUDIN/AUDOUT名字位于0xa8430/458。记录起点0xa8420/448，间距40字节。','吻合',RT+' @0xa8420','设备表')
ldr=PLAIN/'01_loader1.bin';lc=code(get(ldr),0xccc,44)
assert all(x in lc for x in ['#0xc27e0000','#0xb400000','#0xacf0','#0x8000','#0x180000','#0x38','#0x40'])
check('MED-0032 VID-0054 VID-0055 VID-0056 VID-0057','视频描述+0x28/+0x30为0x4c27e0000和0xb400000，180 MiB，排他末址0x4cdbe0000。','吻合',rel(ldr)+' @0xccc','静态描述符常量重组')
check('MED-0114 MED-1110 MED4-0005 MED-0028','音频描述+0x38/+0x40为0x4acf08000和0x180000即1.5 MiB。不能据此确认消费者。','限定',rel(ldr)+' @0xce0','静态描述符常量重组')
assert not any(struct.pack('<Q',0x4acf08000) in b for b in [R,A,P])
check('MED-0117','三组件中该64位基址字面量均未命中，消费者未定。','未决',APP+' + '+PB+' + '+RT,'音频环指针字面量复扫')
