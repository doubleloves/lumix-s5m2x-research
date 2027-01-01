"""Generate metadata-only function targets. Offsets are relative to each file."""
from pathlib import Path
import csv,io,re,capstone as cs
DIR=Path(__file__).resolve().parent
ROOT=DIR.parents[3]
with (ROOT/'analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv').open(encoding='utf-8-sig') as f:
    master={z['rid']:z for z in csv.DictReader(f) if z['workflow']=='WF08'}
app=(ROOT/'work/compress_pr_app.bin').read_bytes()
pb=ROOT/'work/sdlogic/upd_v27_plain'
data={'app':app,'pb1':(pb/'07_postboot1_r.bin').read_bytes(),'pb3':(pb/'09_postboot3_r.bin').read_bytes()}
md=cs.Cs(cs.CS_ARCH_ARM64,cs.CS_MODE_ARM)
out={}
def target(ids,mod,p,s):
    assert mod in data and p%4==0
    inst=next(md.disasm(data[mod][p:p+4],p))
    assert inst.mnemonic in {'sub','stp','str','mov','adrp','and','ands','ldr','ldrb'}
    for k in ids.split():
        assert k in master
        out[k,mod,p]=s
def seq(st,i,j):return ' '.join(f'{st}-{n:04}' for n in range(i,j+1))
def ap(ks,p,s):target(ks,'app',p,s)
for k,v in master.items():
    if k.startswith('CIFT-'):
        ap(k,0x99ad90,'CameraIFD '+v['meaning'].split()[0]+' 记录来源与物理含义')
    if k.startswith('EXIF2-') and 7<=int(k[6:])<=95:
        ap(k,0x99ad90,'CameraIFD '+v['value'].split()[0]+' 取值与参数宽度')
ap('MED-8031 MED-0895 EXIF2-0001 EXIF2-0002 EXIF2-0206 DNGCIF-0001 MED-0861 MED-0852 MED-0853 MED-0857 MED-0858',0x99ad90,'89 项结构与语义分界及计数回填')
ap('EXIF2-0003 MED-0854',0x999610,'四字节内联门限和外置数据偏移')
ap('EXIF2-0004 MED-0855',0x999520,'count 实际仅低字节有效')
ap('EXIF2-0005 MED-0856 MED-8032',0x999580,'私有类型宽度判别')
ap('DNGCIF-0009 DNGCIF-0010 DNGCIF-0008',0x3c9610,'RAW 文件任务队列入口')
ap('DNGCIF-0007 DNGCIF-0006',0x3c9460,'RAW 分派与操作号 1')
ap('DNGCIF-0004 DNGCIF-0005 DNGCIF-0013 DNGCIF-0014 DNGCIF-0015 DNGCIF-0017 DNGCIF-0043 DNGCIF-0044 DNGCIF-0045',0x3c6b00,'操作号 1 分支及元数据输出条件')
ap('DNGCIF-0002 DNGCIF-0003 DNGCIF-0016 MED-0859 MED-0860 EXIF2-0006',0x4aa2c0,'格式码分支与 RAW 参数缩放')
ap('DNGCIF-0016 MED-0859',0x2f8cf0,'缩放码查询函数')
for p in (0x4abd40,0x4abda0,0x4abe00,0x4ac2f0):ap('DNGCIF-0011',p,'mode 索引和记录步长')
ap('DNGCIF-0012',0x4ac040,'CameraIFD 目的缓冲描述符')
ap(seq('MED',862,866)+' MED-0868 MED-0869 EXIF2-0203 EXIF2-0205 EXIF2-0207 EXIF2-0208 MED-0896 DNGCIF-0033',0x119150,'RAW 标签状态及标签号跨目录重名辨析')
ap('MED-0867 EXIF2-0204 DNGCIF-0032 DNGCIF-0033',0x29d9d0,'类型设置与描述符步长')
ap(seq('EXIF2',96,139)+' EXIF2-0209 '+seq('MED',870,875),0x833900,'内部 RAW 头参数来源与预置分支')
ap('EXIF2-0140 EXIF2-0209',0x73b220,'内部 RAW 头调用者及输出游标')
ap('MED-0877 MED-0878 MED-0897 MED-8051 EXIF2-0148 EXIF2-0149',0xd80380,'RAW 压缩编号及行宽约束')
ap('MED-0845',0x758220,'JPEG 目录字段字节序')
ap('MED-0846 EXIF2-0173',0x7582e0,'JPEG 标记扫描')
ap('MED-0847 MED-0848 MED-0849 EXIF2-0177',0x758390,'JPEG 采样与宽高')
ap(seq('EXIF2',172,176)+' MED-0894 MED-8044 EXIF2-0194',0x758570,'Exif 缩略图读取及目录偏移基址')
ap('MED-0850',0x7587e0,'JPEG 字节序转换')
ap('MED-8001',0xaffd60,'拍照按键任务入口')
ap('MED-8002',0xab6ae0,'JPEG 处理任务入口')
for ks,p,s in [('EXIF2-0164 MED-0842 MED-8043',0x8a670,'模板首地址'),('EXIF2-0165 MED-0843',0x8a690,'模板长度'),('EXIF2-0166 MED-0844 EXIF2-0201',0x94410,'模板复制与 SOF 读取'),('EXIF2-0167 EXIF2-0168 MED-0894 MED-8044',0x8b660,'模板使用者实际函数入口')]:target(ks,'pb1',p,s)
for i,label in enumerate(['SOI','APP1','APP2','Exif','MPF']):
    target(f'EXIF2-{178+i:04} MED-0893','pb3',0x4b9be0+i*0x20,label+' 常量获取与长度')
    target(f'EXIF2-{183+i:04} EXIF2-0202 MED-0894','pb3',0x4c3b30+i*0x70,label+' 片段装配与调用方')
target('EXIF2-0197 MED-0894','pb3',0x4c1360,'目录类型检查与写出职责划分')
target('EXIF2-0198 EXIF2-0202 MED-8044','pb3',0x4c3d60,'APP 段长计算')
f=io.StringIO(newline='');w=csv.writer(f,lineterminator='\n');w.writerow(['rid','module','offset','topic'])
for (k,mod,p),s in sorted(out.items()):w.writerow([k,mod,f'0x{p:X}',s])
path=DIR/'targets.csv'
if not path.exists() or path.read_text()!=f.getvalue():path.write_text(f.getvalue())
print(len(out),'mappings',len({k for k,m,p in out}),'RIDs',len({(m,p) for k,m,p in out}),'distinct offsets')
