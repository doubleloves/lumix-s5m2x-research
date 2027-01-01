from pathlib import Path as P
import csv,struct,re,collections,capstone,json
out=P(__file__).resolve().parent;root=out.parents[3]
def rows(f):
    with (root/f).open(encoding='utf-8-sig',newline='') as a:return list(csv.DictReader(a))
prior=set()
for p in out.parent.glob('*/rid.csv'):
    if p.parent!=out:prior.update(x['rid'] for x in rows(p))
rr={r['rid']:r for r in rows('analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv') if r['workflow'] in ['WF12','WF15']}
e={};up='work/unpacked/';r0=up+'rootfs0/tree/';r1=up+'rootfs1/tree/';module='lib/modules/4.19.124/';sdd=r0+module+'extra/sdd.ko';dfs=r0+'usr/pvc/bin/dfs'
def read(p):return (root/p).read_bytes()
def add(ids,t,d,p,res='限定'):
    for k in ids.split():
        if k in prior:continue
        assert k in rr and k not in e,k
        e[k]=(k,t,res,d,p)
def unpack(b,o,f):return struct.unpack_from('<'+f,b,o)
def elf(p):
    b=read(p);assert b[:6]==b'\x7fELF\x02\x01';q=unpack(b,40,'Q')[0];w,n,ns=unpack(b,58,'HHH');h=[unpack(b,q+w*i,'IIQQQQIIQQ') for i in range(n)]
    names=b[h[ns][4]:h[ns][4]+h[ns][5]];sections={names[x[0]:].split(b'\0',1)[0].decode():x for x in h};syms={}
    table=sections.get('.symtab',sections.get('.dynsym'));pool=h[table[6]];s=b[pool[4]:pool[4]+pool[5]]
    for i in range(table[4],table[4]+table[5],table[9]):
        index,info,other,sid,val,length=unpack(b,i,'IBBHQQ')
        if 0<sid<len(h) and index:
            name=s[index:].split(b'\0',1)[0].decode(errors='replace');a=h[sid];syms[name]=(val,a[4]+val-a[3],length,info&15)
    return sections,syms
sec,sy=elf(sdd);b=read(sdd);assert sec['.text'][4]==104
def match(rid,n,p,sy):
    v,off,size,_=sy[n];r=rr[rid];o=int(r['file_offset'],16) if r['file_offset'] else None
    res='限定' if (o is None or o==off) and (not r['length'] or int(r['length'],0)==size) else '差异'
    d=f'{n} 符号长度 {size} B，节内值 {v:#x}，换算文件偏移 {off:#x}。'
    if o is not None and off!=o:d+=f'原列 {o:#x}。'
    if r['length'] and size!=int(r['length'],0):d+=f'原长 {r["length"]} B。'
    add(rid,'ELF64 节表及符号范围',d,p,res)
for rid,z in rr.items():
    if rid in prior:continue
    n=int(rid.split('-')[-1]);pre=rid.split('-')[0]
    if not ((pre=='IO7' and (50<=n<=79 or n in (82,84,89) or 91<=n<=98)) or (pre=='STOR' and (137<=n<=156 and n!=154 or n in [163,169,174,176,177,178,179,180,182,183,184,185,186,187,188,189,190,191,192,193,200,203,205,206,209,210,211,212,213]))):continue
    if not re.fullmatch('0x[0-9a-fA-F]+',z['file_offset']):continue
    o=int(z['file_offset'],16);s=' '.join(z[k] for k in ['register','value','meaning','evidence'])
    found=[k for k,(v,off,size,t) in sy.items() if t==2 and size and k in s and (off==o or v==o)]
    if found:match(rid,found[0],sdd,sy)
for j,cmd in enumerate(['00','08','A41','02','03','07','09','A51','06','19'],1):
    name='MD_SD1_Send_'+('A' if cmd.startswith('A') else '')+'Command'+cmd[-2:];match(f'IO2-{j:04}',name,sdd,sy)
for rid,n in [('IO-0008','MD_SD1_Init_Card'),('IO-0009','MD_SD1U2_Initialize')]:match(rid,n,sdd,sy)
for i in [179,180,181,182]:
    rid=f'LIN-{i:04}';r=rr[rid];p=(r0 if r['component'].startswith('rootfs0') else r1)+r['component'].split(':/')[-1];
    if (root/p).is_file():match(rid,r['value'],p,elf(p)[1])
for i in (12,13,14,15,16,17,18):
    rid=f'IO7-{i:04}';r=rr[rid];p=r1+'usr/pvc/lib/libDFSLib.so';name=r['register']
    if (root/p).is_file() and name in elf(p)[1]:match(rid,name,p,elf(p)[1])
md=capstone.Cs(capstone.CS_ARCH_ARM64,0)
def immed(off):
    x=next(md.disasm(b[off:off+4],off));assert x.mnemonic in ('mov','movk');return int(x.op_str.split('#')[1].split(',')[0],0)
for i,(lo,hi,sz) in enumerate([(0x171c0,0,0x171b8),(0x17150,0x17164,0x1715c),(0x240f0,0x24104,0x240fc),(0x24150,0x24160,0x24158),(0x18628,0,0x1861c),(0x186d8,0,0x186cc),(0x18670,0x18680,0x18678),(0x18720,0x18730,0x18728),(0x18778,0x18788,0x18780),(0x187d0,0x187e0,0x187d8)],12):
    rid=f'DEEP-06-{i:04}';z=rr[rid];base=immed(lo)+(immed(hi)<<16 if hi else 0);size=immed(sz);assert base==int(z['register'],16) and size==int(z['length'],16)
    old=int(z['file_offset'].split('/')[0],16);d=f'窗口 {base:#x} 长 {size} B，基址首个常量在文件 +{lo:#x}，原列首项 +{old:#x}，差 {lo-old} B。仅比较首个常量位置。'
    add(rid,'静态常量拼合与文件偏移换算',d,sdd,'差异' if lo!=old else '吻合')
    if i<=15:
        k=[170,171,173,172][i-12];add(f'STOR-{k:04}','双控制器窗口大小',f'第 {1 if i<=13 else 2} 通道，窗口长 {size} B，起点 {base:#x}，仅静态定义。',sdd,'吻合')
for i,o,n in [(164,0x4330,50000),(165,0x4398,25000),(175,0x3238,15)]:
    assert immed(o)==n;rid=f'STOR-{i:04}';old=int(rr[rid]['file_offset'],16);add(rid,'块内常量定位',f'常量 {n} 在文件 +{o:#x}，原列 +{old:#x} 仅作邻近代码位置，不能直接从该字读取。',sdd)
assert immed(0xd42c)+(immed(0xd430)<<16)==206440 and immed(0xd44c)==5 and immed(0x8684)==8
add('IO7-0087','时钟常量复算','低位 0x2668 与高位 3 合成 206440，数值等于 51610×4。未确认实测频率。',sdd)
add('IO7-0083','逐项小端读取','7×8=56 B，模式 6..0 对应掩码 64、32、16、8、4、2、1。',sdd,'吻合')
assert list(struct.iter_unpack('<II',b[0x2e2a0:0x2e2d8]))==[(i,1<<i) for i in range(6,-1,-1)]
rates=[0,100,120,130,150,200,250,300,350,400,450,500,550,600,700,800];mhz=[rates[x>>3&15]*10**(x&7)//1000 for x in (43,11,90,50)];assert mhz==[200,100,50,25]
add('IO7-0085','CSD 时钟索引复算','字段是 bit6..3 的四位索引，须先查系数表。0x2B 的索引 5 对应系数 200，原公式直接以 5 相乘会少算。',sdd+' + analysis/180-SD卡BUG深入分析.md L75–96','差异')
add('IO7-0086','历史系数表复算','0x2B、0x0B、0x5A、0x32 算得声明速率 200、100、50、25 MHz。协商后时钟另计。','analysis/180-SD卡BUG深入分析.md L75–96')
uh='work/oss/panasonic/linux-4.19.124/include/linux/mmc/uhs2.h';header=read(uh).decode();defines=dict(re.findall(r'^#define\s+UHS2_(\w+)\s+(0x[\da-fA-F]+|\d+)\s*$',header,re.M))
for i,(params,expected,desc) in enumerate([('NATIVE_PACKET_POS PACKET_TYPE_POS SRC_ID_POS TRANS_ID_POS',[7,4,12,8],'16 位头部四字段起始位'),('NATIVE_CMD_RW_POS DCMD_DM_POS DCMD_LM_POS DCMD_TLUM_POS NATIVE_DCMD_DAM_POS',[7,6,5,4,3],'传输参数五字段起始位'),('SD_CMD_INDEX_POS SD_CMD_APP_POS',[8,14],'索引与应用标志起始位'),('RES_NACK_POS RES_ECODE_POS RES_ECODE_COND RES_ECODE_ARG RES_ECODE_GEN',[7,4,1,2,3],'应答标志位、错误码起始位及三个枚举值'),('IOADR_GENERIC_CAPS IOADR_PHY_CAPS IOADR_LINK_CAPS',[0,2,4],'通用、物理、链路能力字段位置'),('IOADR_GENERIC_SETTINGS IOADR_PHY_SETTINGS IOADR_LINK_SETTINGS',[8,10,12],'三个设置字段位置'),('DEV_INT_REG DEV_STATUS_REG DEV_CMD_REG',[256,384,512],'状态组偏移'),('RCLK_MIN RCLK_MAX',[26000000,52000000],'参考时钟范围 Hz')],99):
    if not all(k in defines for k in params.split()):continue
    actual=[int(defines[k],0) for k in params.split()];assert actual==expected
    add(f'IO7-{i:04}','GPL 宏逐项复算',f'{desc} {actual}，仅为标准驱动定义。',uh)
assert 'struct uhs2_command {' in header and struct.calcsize('<HH4xQIIQB7x')==40
add('IO7-0107','LP64 结构对齐','7 个成员偏移为 0、2、8、16、20、24、32，末尾补齐到 40 B。',uh+' L124–132','吻合')
ks=up+'kernel/kallsyms.csv';sym={r['name']:r for r in rows(ks)};image=read(up+'kernel/Image');vm=read(up+'kernel/vmlinux.elf')
for i in [194,195,196]:
    rid=f'STOR-{i:04}';r=rr[rid];s=sym[r['value']];off=int(s['offset'],16);size=int(s['size']);assert off+4096==int(r['file_offset'],16) and size==int(r['length']) and image[off:off+size]==vm[off+4096:off+4096+size]
    add(rid,'内核符号及镜像交叉','原始 Image 与 ELF 内容连续一致，尺寸 '+str(size)+' B，文件坐标差 4096 B。',ks+' + '+up+'kernel/Image + '+up+'kernel/vmlinux.elf','吻合')
for i,sub in [(198,'mmc/host/sdhci-milbeaut.ko'),(243,'usb/dwc3/dwc3.ko'),(245,'usb/host/xhci-plat-hcd.ko')]:
    rid=f'STOR-{i:04}';p=r1+module+'kernel/drivers/'+sub;match(rid,rr[rid]['value'],p,elf(p)[1])
lock=r0+module+'extra/pvc_dfs_lock.ko';ls,syms=elf(lock)
for i,k in [(258,'.modinfo'),(261,'.data'),(262,'__ksymtab')]:
    rid=f'STOR-{i:04}';o,n=ls[k][4:6];add(rid,'ELF 逐节核验',f'{k} 文件偏移 {o:#x}，长 {n} B。',lock,'吻合' if o==int(rr[rid]['file_offset'],16) and n==int(rr[rid]['length']) else '差异')
for i,k in [(259,'pvc_dfs_lock'),(260,'pvc_dfs_unlock')]:match(f'STOR-{i:04}',k,lock,syms)
rt=up+'rtos/rtos.bin';t=read(rt)
for i in range(13,18):
    rid=f'STOR-{i:04}';o=int(rr[rid]['file_offset'],16);name='MWNF' if i in [13,16,17] else 'MWSD';assert t.startswith(name.encode(),o+(16 if i<=15 else 0))
    if i<=15:
        c=unpack(t,o+4,'I')[0];ident=unpack(t,o+28,'i')[0];add(rid,'RTOS 40 B 相邻描述记录',f'{name} 类别 {c}，+28 字段有符号值 {ident}。原列 {i+92}。不能将相邻序号直接当作该字段。',rt,'吻合' if ident==i+92 else '差异')
    else:add(rid,'名称位置','MWNF 在原表所列文件偏移 '+hex(o)+' 处逐字节命中。',rt,'吻合')
grid='analysis/comps/49_grid_data.bin';data=read(grid);assert len(data)==64**3*9 and not any(data)
versions=[]
for v in range(21,28):
    p=root/f'work/upd_tools/out/v{v}_plain';recs=json.loads((p/'manifest.json').read_text())['records'];hits=[x for x in recs if 'grid_data' in x['file']]
    if hits:versions.append(v);assert data==(p/hits[0]['file']).read_bytes()
assert versions==[24,25,26,27]
add('MISC-0115 MISC-0118','七版组件清单与实体逐字节比较','V21–23 清单未列，V24–27 已含同一份 2359296 B 全零区域，早于原表 V26。','work/upd_tools/out/v{21..27}_plain/manifest.json + '+grid,'差异')
add('MISC-0116','尺寸分解','64³×9=2359296 B，尺寸巧合不能证明数据格式。',grid)
add('MISC-0119','非零字节计数','V24–27 共四份，非零字节均为 0，现有内容不足以裁定用途。',grid,'未决')
for i in [64,65,76,77,79,249]:
    rid=f'STOR-{i:04}';r=rr[rid];o=int(r['file_offset'],16);n=int(r['length']);a=read(dfs)[o:o+n];expected=r['value'].split('"')[1];assert a.rstrip(b'\0')==expected.encode()
    add(rid,'介质名称静态定位',f'文件 +{o:#x} 处有效串 {len(expected)} B，原长度 {n} B，仅核字符串。',dfs)
for i in [86,87,88,95,96,115,116]:
    rid=f'LIN-{i:04}';r=rr[rid];comp=r['component'].split()[0];p=(r0 if comp.startswith('rootfs0') else r1)+comp.split(':/')[-1];o=int(r['file_offset'],16);raw=read(p);v=r['value'].encode();actual=raw[o:].split(b'\0')[0];
    if actual==v:add(rid,'用户态介质字段起点与长度',f'偏移 {o:#x}，含终止符 {len(actual)+1} B，主表长 {r["length"]} B。',p,'吻合' if len(actual)+1==int(r['length']) else '差异')
add('LIN-0097','外置存储两路径宽度','两个 8 B 字符串偏移分别为 0x6E8C8 与 0x6E8D8，含终止符合计 18 B，连续跨度为 25 B。',dfs)
assert all(k in read(dfs) for k in [b'/dev/sda',b'/dev/sdb',b'/dev/sdd0',b'/dev/sdd1'])
add('DEEP-06-0039 IO-0010','存储设备引用计数','静态字符串含两个 SD 槽和两个外置存储候选名。无法从静态字串确认当前接入状态。',dfs)
assert all(k in read(dfs) for k in [b'FAT12   ',b'FAT16   ',b'FAT32   ',b'EXFAT   '])
add('IO7-0024','文件系统类型字串','四个 8 B 类型串分别为 FAT12、FAT16、FAT32 和 exFAT，起始位置间隔 16 B。',dfs)
with (out/'rid.csv').open('w',encoding='utf-8',newline='') as f:
    w=csv.writer(f,lineterminator='\n');w.writerow('rid test result detail source'.split());w.writerows(e[k] for k in rr if k in e)
print(len(e),collections.Counter((rr[k]['workflow'],x[2]) for k,x in e.items()));print([k for k,x in e.items() if x[2]=='差异'])
