from core import *
pages={i:page(f'{i:X}') for i in (0x16480000,0x16484000,0x16488000,0x1648f000,0x16496000,0x16497000)}
disp=pages[0x16484000];slotrows=[];pg=rel(SVC)+'/'
def report(ids,desc,result='吻合',src='page_16484000.bin',test='显示工件逐字解码'):
    group(ids,test,result,desc,src if src.startswith('work/') else pg+src)
layer=dump('disp_layer');cl=dump('disp_clbdt');lis=dump('lisize');vt=dump('vif_t');vd=dump('vif_d_ch1');ov=dump('disp_ovsize');out=dump('disp_outsize')
assert len(layer)==128 and len(cl)==64 and len(vt)==304 and len(vd)==152
for base,buf in pages.items():
    for i in range(0,len(buf),4):
        extra=u(layer,i-512) if base==0x16484000 and 512<=i<640 else None
        if base not in (0x16496000,0x16497000) and not 0x210<=i<=0x24c:slotrows.append((hex(base),hex(i),hex(u(buf,i)),hex(extra) if extra is not None else ''))
save('显示帧面.csv','page offset u32 layer_txt',slotrows)
assert u(A,0x10942e8,8)==0x16000000
moni={};known={}
for off in range(0xf28000,0xf2d000,8):
    ptr=u(A,off,8)-BASE;address=u(A,off+8,8)
    if 0<=ptr<len(A) and 0x16002c00<=address<=0x16002fff and '.MONI[' in title(off):moni[address]=(off,title(off))
print('MONI',len(moni))
for rid,d in master.items():
    st=d['stage'];reg=d['register'];meaning=d['meaning']
    if d['workflow']!='WF10':continue
    if st.startswith('VOU-'):
        off=int(d['file_offset'],0);label=title(off);lo,hi=unpack(A,off+8,'QQ');known[label]=(off,lo,hi)
        assert int(reg,0)==lo and hi-lo+1==int(d['length']) and meaning.startswith(label)
        report(rid,f'{label} 登记首末地址{lo:#x}..{hi:#x}，表长按含末地址计{hi-lo+1}，末地址为寄存器起点。','限定',APP+f' @{off:#x}','VOU 24字节记录补算')
    if st=='VOU TABLE':
        o=int(d['file_offset'],0);n=0
        while u(A,o+n*24,8):n+=1
        assert unpack(A,o+n*24,'3Q')==(0,0,0)
        report(rid,f'{n}条×24字节，终止三元组@{o+n*24:#x}全零。','吻合',APP+f' @{o:#x}','查找窗口终止记录')
    if st in ('DISP MMIO','DISP 72 槽分类','DISP 未登记槽位'):
        if reg.startswith('CLBDT'):
            k=int(reg.split('[')[1][:-1]);addr=int(d['pa'],0);base=addr-4*k-0x1440
            assert base in (0x16480000,0x16484000) and '#0x510' in code(A,0x105eca0,64)
            report(rid,f'通道基址{base:#x} +4×(0x510+{k})={addr:#x}。'+(f'快照值{u(cl,4*k):#x}。' if base==0x16484000 else 'ch0未留该段快照。'),'吻合' if base==0x16484000 else '限定',APP+' @0x105eca0'+(' + '+pg+'disp_clbdt.txt' if base==0x16484000 else ''),'CLBDT循环及边界')
            continue
        addr=int(reg,0);base=addr&~4095;o=addr-base;assert 512<=o<768 and o%4==0 and (not d['pa'] or int(d['pa'],0)==addr)
        v=u(pages[base],o);state='限定';why='快照只证该槽一次读值。'
        if st=='DISP 72 槽分类':
            old=int(re.search(r'live=(0x[\da-fA-F]+)',meaning)[1],0)
            if v!=old:state='差异';why=f'原记{old:#x}。需核会话。'
        if st=='DISP 未登记槽位':
            assert master[meaning.split('：')[0]]['register']==reg
            if re.search(r'服务模式实读 (0x[\dA-Fa-f]+)',meaning):
                old=int(re.search(r'服务模式实读 (0x[\dA-Fa-f]+)',meaning)[1],0)
                if v!=old:state='差异';why=f'原记{old:#x}。需核会话。'
        if v==0 and '未登记' in meaning:why='零值不足以确定保留语义。'
        report(rid,f'{base:#x}+{o:#x}={addr:#x} 实采{v:#x}。'+why,state,f'page_{base:X}.bin','基址与偏移反查快照')
    if st in ('MONI MMIO','MONI BLOCK'):
        addr=int(reg,0);c,off=divmod(addr-0x16002c00,256);assert 0<=c<4 and off<=0x58 and addr==int(d['pa'],0)
        stage='限定';detail=f'0x16002c00+{c}×0x100+{off:#x}={addr:#x}。';source=APP+' @0x1094260'
        if addr in moni:
            o,txt=moni[addr];source+=f' + @{o:#x}';detail+=txt
            if txt.split('.')[-2] in meaning:stage='吻合'
        elif off in [0x4,0x38,0x3c,0x40,0x44,0x48,0x50]:
            detail+='HAL实写槽。';source+=' + @0x1089190'
        elif '—' in meaning:stage='未决';detail+='只证通道地址，缺寄存器名称与实采值。'
        report(rid,detail,stage,source,'通道步长、MONI名表和HAL偏移')
for j in range(5):
    rid=name('HW',j+1);label=master[rid]['meaning'].split('：')[0];o,lo,hi=known[label];assert int(master[rid]['register'],0)==lo
    report(rid,f'{label}登记{lo:#x}..{hi:#x}。'+('ch2截取的1KiB有6个非零字。' if j==4 else ''),'差异' if j==4 else '吻合',APP+f' @{o:#x}'+(' + '+pg+'page_16488000.bin' if j==4 else ''),'三元组反查')
for ids,offs in [('MED-0050 RR-0004',[0x200]),('MED-0051',[0x204]),('MED-0052 RR-0005',[0x208]),('MED-0053',[0x250,0x254]),('RR-0006',[0x250]),('RR-0007',[0x254]),('RR-0008',[0x270]),('MED-0054',[0x2c0]),('MED-0055',[0x20c]),('MED-0056',[0x280,0x284])]:
    same=offs[0]<0x280
    if same:assert all(u(disp,o)==u(layer,o-512) for o in offs)
    report(ids,','.join(f'ch1+{o:#x}={u(disp,o):#x}'for o in offs)+('，两工件同值。' if same else '，文本仅覆盖+0x200..27c，超出部分只有页面支持。'),'限定' if not same or ids=='MED-0055' else '吻合','page_16484000.bin'+(' + disp_layer.txt' if same else ''))
assert u(disp,520)==u(lis,0)==u(disp,704)==(640<<16|960) and unpack(ov,0,'2I')==unpack(out,8,'2I')==(640,960)
report('MED-0057 RR-0019',f'Y/C低32位，页面{u(disp,528):#x}/{u(disp,560):#x}，文本{u(layer,16):#x}/{u(layer,48):#x}。动态指针按会话分开，RR-0019另值在这两份中未复得。','限定','page_16484000.bin + disp_layer.txt')
report('MED-0058 RR-0002 RR-0003 RR-0014 FMT-0019','两个输出窗口工件均为V=640 H=960，LISIZE与THSIZE/TVSIZE同宽高，仅限菜单态。','吻合','disp_ovsize.txt + disp_outsize.txt + lisize.txt + page_16484000.bin')
report('MED-0059','16个u32仅首项0x808000，其余0。','吻合','disp_clbdt.txt')
report('MED-0065 RR-0024','ch0/2各6个非零字，ch1为16个。三页均为1KiB，不包含输出窗口。','吻合','page_16480000.bin + page_16484000.bin + page_16488000.bin')
report('MED-0023','ch2有6个非零字，+0x20c=0x03020100，原称全零有误。','差异','page_16488000.bin')
report('MED-0021 MED-0022','通道步长0x4000。ch0/1 +0x208分别0与0x28003c0。','限定','page_16480000.bin + page_16484000.bin')
report('FMT-0017 RR-0015','FHSIZE=1024且pitch=1536字节，商为12 bit。960有效+64对齐可解释该数值，不能据此定完整打包格式。','限定')
report('FMT-0018','ceil((3042/2)/32)×32=1536，仅数值相同。','限定')
report('FMT-0015','LIDT=0x203，低5位为3。仅验格式字。','限定')
report('MED-0066','VIF T +0x18/+0x20 各u64='+hex(u(vt,24,8))+'/'+hex(u(vt,32,8)),'吻合','vif_t.txt')
report('RR-0010',f'VIF T +0x20 C={u(vt,32,8):#x}，与原0x44f526000不符。','差异','vif_t.txt')
report('MED-0067','Y/C pitch='+str(unpack(vt,40,'2I')),'吻合','vif_t.txt')
report('MED-0068','+0x48、+0x58、+0x68三对都是960/640。服务模式T结构无法直接确证取景D的裁剪字段。','限定','vif_t.txt')
assert unpack(vd,0,'38I')==(0,1)+(0,)*36
report('MED-0069','38个字只有+4非零，+0x58仍0。','吻合','vif_d_ch1.txt')
report('RR-0011','+0=0，+4=1，原称首字为1错位。','差异','vif_d_ch1.txt')
report('FMT-0023 FMT-0024','VIF T=960×640，D有效画幅字段全零，缺同期普通态D像素数据。','未决','vif_t.txt + vif_d_ch1.txt')
for i,base in enumerate([0x16496000,0x16497000]):
    b=pages[base];off=[0x90,0][i];n=sum(bool(x) for x in unpack(b,0,'256I'));report(name('MED',70+i),f'非零字{n}，+{off:#x}={u(b,off):#x}，不据此证明对端在出图。','限定',f'page_{base:X}.bin')
report('RR-0023','TX1/2非零字74/150，+0x90/+0为0xe400/0x5412。','吻合','page_16496000.bin + page_16497000.bin')
report('MED-0072','TX1/2的窗口表记录起点为0x114a220/238，起始地址字段位于0x114a228/240。仅核登记。','限定',APP+' @0x114a220')
report('MED-0073','0x11499c8起按5×u64记录核对，前三组源偏移均为0xa80/a94，目标依次0x16c8d000/e000/c000。','限定',APP+' @0x11499c8')
report('MED-0078','ch0和ch1各36个分类槽中，+0x20c均为0x03020100。其他读0不能确定语义。','限定','page_16480000.bin + page_16484000.bin')
def inst(ids,pc,n,desc,pattern,grade='吻合'):
    s=code(A,pc,n);assert all(t in s for t in pattern),(hex(pc),pattern)
    report(ids,desc,grade,APP+f' @{pc:#x}','静态指令中的寻址与位宽')
for j,o in enumerate([0x250,0x254,0x208,0x270,0x274,0x2c0,0x2c4],1):
    inst(name('FMT',j),0x105d0bc,0x7c,f'配置拷贝落到+{o:#x}，寄存器保存32位。',[f'#{o:#x}]'])
inst('HW-0737 MED-0063',0x105d0bc,0x7c,'输入尺寸7槽，H低16，V取14位左移16，pitch独立。',['#0x208','#0x250','#0x254','#0x270','#0x2c0','#0x2c4'])
inst('HW-0738 MED-0062',0x105cb30,12,'LIDT低高两字在+0x200及+0x204。',['#0x200','#0x204'])
inst('HW-0739',0x105d250,52,'通道×0x4000 + bank×8 + 0x210/230，两条64位写。',['#0x42','#0x46','lsl #3'])
inst('HW-0740 MED-0064 FMT-0013 FMT-0014',0x1060b9c,16,'配置+0x30/32读取u16，扩到32位写+0x1328/132c。',['#0x30','#0x32','#0x1328','#0x132c'])
inst('HW-0741 MED-0060 FMT-0010 FMT-0011 FMT-0012',0x105eca0,72,'CLBDT地址=(0x510+i)×4，数量最大16，索引12/13得0x1470/1474。',['#0x510','#0x10','lsl #2'])
inst('MED-0061 FMT-0008 FMT-0009',0x105e0b0,72,'通道索引左移14，32位位置字写+0x800。',['#0x800','#0xe'])
inst('FMT-0016',0x105d2f0,96,'0x105d2f0只见四字从参数起点装入、写到+0x400等。未见直接取+0x58，裁剪结构基址仍需上游证据。',['#0x400','#0x404'],'未决')
inst('HW-0729 MED-0020',0x1089190,64,'Set_Area写4/38/3c/40/44/48，源+0x18的64位地址写+0x50。',['#0x18','#0x50','#0x48'])
inst('HW-0730',0x1094260,44,'通道≤3，地址0x16000000+0x2c00+ch×256，转0x1089190。',['#3','#0x2c00','#0x1089190'])
