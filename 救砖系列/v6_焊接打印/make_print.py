from pathlib import Path
import json, csv, hashlib
from PIL import Image, ImageDraw, ImageFont
ROOT=Path('<workdir>/pcb/NAND_RAW_READER_v6')
OUT=Path(__file__).parent
G=json.loads((ROOT/'04_设计源文件与审计_design_audit/v6_geometry.json').read_text())
R=json.loads((ROOT/'04_设计源文件与审计_design_audit/v6_routed.json').read_text())
FPS={x['ref']:x for x in G['footprints']}
BOM={x['Designator']:x for x in csv.DictReader((ROOT/'01_投版制造_manufacturing/NAND_RAW_READER_v6_SMT_BOM.csv').open())}
FONT='/System/Library/Fonts/Supplemental/Arial Unicode.ttf'
W,H=2480,3508
BLACK='#18232d'; BLUE='#16527a'; RED='#a32525'; GRAY='#59636b'
pages=[]
def f(n): return ImageFont.truetype(FONT,n)
def txt(x,y,s,n=36,c=BLACK,anchor=None): d.text((int(x),int(y)),s,font=f(n),fill=c,anchor=anchor)
def line(a,b,c=BLACK,w=3): d.line([a,b],fill=c,width=w)
def box(x,y,w,h,fill='white',outline=BLACK,lw=3): d.rectangle([int(x),int(y),int(x+w),int(y+h)],fill=fill,outline=outline,width=lw)
def new(title,sub,num):
 global im,d
 im=Image.new('RGB',(W,H),'white');d=ImageDraw.Draw(im)
 txt(160,115,title,62,BLUE);txt(160,210,sub,31,GRAY)
 line((160,285),(2320,285),BLUE,4)
 txt(160,3350,'NAND RAW READER v6 | 焊接辅助图 | 2027-01-01 | 原工程未改动',28,GRAY)
 txt(2310,3350,f'{num} / 3',28,GRAY,'ra')
def finish(name):
 im.save(OUT/name,dpi=(300,300));pages.append(im)
def footnote(y,s,c=BLACK): txt(170,y,s,32,c)
# 1: clean assembly top view, exact pad positions, no copper traces
new('v6 元件焊接位置图','顶层俯视／不镜像：核心板在左，LED 在右上，JP1 在右下。所有元件在顶层。',1)
S=.90;OX=220;OY=550
def xy(x,y):return (OX+x*S,OY+(2100-y)*S)
def bt(x,y,s,n=28,c=BLACK,anchor='mm'):txt(*xy(x,y),s,n,c,anchor)
p0=xy(0,2100);box(*p0,2160*S,2100*S,'#fcfcfc',BLACK,5)
# U1 module outline
a=xy(64.65,2055.9);box(*a,830.7*S,2011.8*S,'#f0f4f7',BLUE,3)
# U2 body outline based on geometry bbox
a=xy(1485.06,1183.95);box(*a,328.42*S,287.086*S,'#f0f4f7',BLACK,3)
for ref,fp in FPS.items():
 for pad in fp['pads']:
  x,y=pad['boardAt'];px,py=xy(x,y);pw=pad['width']*S;ph=pad['height']*S
  if ref=='U2' or pad['shape']=='ELLIPSE':
   d.ellipse((px-pw/2,py-ph/2,px+pw/2,py+ph/2),fill='#c7cdd2',outline=BLACK,width=2)
  else:box(px-pw/2,py-ph/2,pw,ph,'#c7cdd2',BLACK,2)
  if pad.get('hole'):d.ellipse((px-8,py-8,px+8,py+8),fill='white',outline=BLACK,width=2)
# U1 numbers face inward, not confused with resistor labels
for pad in FPS['U1']['pads']:
 x,y=pad['boardAt'];left=x<480
 bt(x+95 if left else x-95,y,pad['num'],27,BLUE,'lm' if left else 'rm')
bt(480,1230,'U1',58,BLUE)
bt(480,1120,'合宙 LuatOS',35,BLUE)
bt(480,1045,'RP2040 核心板',34,BLUE)
bt(480,950,'元件面朝上',32)
bt(480,820,'按 1 / 36 / 40 脚核对',27)
bt(480,700,'勿只凭 USB 外形判断',27,RED)
bt(480,210,'40 = VBUS      1 = GP0',25,RED)
# pin 1 highlight
px,py=xy(861.5,100);box(px-64,py-36,128,72,None,RED,5)
bt(700,100,'1 脚 →',31,RED,'rm')
bt(480,-65,'USB 端（按 Pico 脚序推定，焊前核实实物）',25,RED)
for ref in [f'R{i}' for i in range(1,16)]:
 x,y,_=R['pcb']['place'][ref];bt(x-75,y,ref+' 33Ω',29,BLACK,'rm')
for i in range(16,20):
 ref=f'R{i}';x,y,_=R['pcb']['place'][ref]
 bt(x,2130,ref,29);bt(x,1980,'4.7k' if i==16 else '10k',28,RED if i==16 else BLACK)
for i in range(20,23):
 ref=f'R{i}';x,y,_=R['pcb']['place'][ref];bt(x,155,ref,28);bt(x,-65,'10k',27)
for i in range(1,6):
 ref=f'C{i}';x,y,_=R['pcb']['place'][ref]
 bt(x-85,y+28,ref,29,BLACK,'rm');bt(x-85,y-25,'10µF/10V' if i in [2,5] else '100nF',26,BLACK,'rm')
for i in range(1,4):
 x,y,_=R['pcb']['place'][f'D{i}']
 bt(1800,y,f'R{i+22}',26,BLACK,'rm');bt(1880,y-48,'470Ω',24)
 bt(2030,y+49,f'D{i} '+['绿','黄','红'][i-1],25)
 px,py=xy(2092,y);line((px,py-20),(px,py+20),RED,5)
bt(2010,1608,'左 A(+) / 右 K(-)',26,RED)
bt(1650,1250,'U2 NAND',33,BLUE)
bt(1650,825,'定位角在左下 ↖',30,RED)
px,py=xy(1508.27,939.76);d.ellipse((px-13,py-13,px+13,py+13),outline=RED,width=4)
bt(1960,440,'JP1',33,BLUE);bt(1930,260,'默认不插帽',29,RED)
footnote(2570,'位置按工程坐标绘制；为便于焊接已隐藏走线。板子实物：54.864 × 53.34 mm。')
footnote(2630,'打印：A4 纵向，实际大小／100%，不要选镜像；本页板框约 3 倍放大。')
footnote(2740,'最容易焊错的 4 件事')
for j,s in enumerate(['① R16 是 4.7kΩ；R17–R22 才是 10kΩ。','② C2、C5 是 10µF／10V；C1、C3、C4 是 100nF。','③ D1 绿、D2 黄、D3 红；全部阴极 K 朝右侧板边（GND）。','④ JP1 只焊排针，暂不插跳线帽；U2 定位细节见第 3 页。']):footnote(2820+j*85,s,RED if j in [0,2] else BLACK)
finish('01_焊接位置总图.png')
# page 2 BOM and sequence
new('焊接清单与检查顺序','照位号分袋、逐行焊接打勾；R/C/LED 均为英制 0603（约 1.6 × 0.8 mm）。',2)
rows=[('R1–R15','33Ω','15','无方向，串联电阻'),('R16','4.7kΩ','1','RY/BY# 上拉；不要按旧说明焊 10k'),('R17–R22','10kΩ','6','无方向，上拉／下拉'),('R23–R25','470Ω','3','无方向，三个 LED 限流'),('C1、C3、C4','100nF／50V X7R','3','陶瓷电容，无正负'),('C2、C5','10µF／10V X5R','2','陶瓷电容，无正负'),('D1／D2／D3','绿／黄／红 LED','3','有极性：左 A，右 K 接 GND'),('JP1','2.54mm 1×2 排针','1','无电气方向；跳线帽先不插'),('U1','合宙 LuatOS RP2040','1','2×20 邮票孔；非 RP2040-Zero'),('U2','TC58NVG1S3HBAI6','1','BGA67，3.3V；按第 3 页定位')]
yy=370
for k,s in enumerate(['位号','规格／数值','数量','焊接提示']):txt([180,610,1270,1430][k],yy,s,36,BLUE)
yy+=75
for idx,row in enumerate(rows):
 if idx%2==0:box(160,yy-10,2160,128,'#f0f4f7',None)
 for k,s in enumerate(row):txt([180,610,1270,1430][k],yy+22,s,30,RED if idx==1 else BLACK)
 yy+=128
txt(170,1800,'建议顺序（全程断电，U2 不用电烙铁直接焊球）',42,BLUE)
steps=['1. 裸板核对版本与方向；先测 3V3 与 GND 无明显短路。','2. U2 为 BGA：先规划植球／回流工艺及定位，避免后焊高件挡风。','   U2 与周边小件的回流先后按实际工装安排；不熟悉 BGA 请交专业焊接。','3. 焊 R/C 与三个 LED；每焊一组就复核数值、连锡和 LED 极性。','4. 焊 JP1 排针；U1 高模块最后焊，先对角固定，再补完两排焊点。','5. 清洁并显微检查。首次供电前重新检查 U1 方向、供电与 GND。','6. 上电验证另行安排：先不焊相机飞线、不接相机、不做任何 NAND 写入。']
for j,s in enumerate(steps):txt(170,1900+j*94,s,33)
txt(170,2620,'焊完后打勾',42,BLUE)
checks=['□ 33 个小件 + U1 + U2 + JP1，共 36 个板上位号；帽不计入。','□ LED K 端对 GND 导通；U1.36 对 3V3、U1.38 对 GND 连通。','□ 3V3–GND 无持续近零电阻；勿仅凭蜂鸣器瞬间响声判短路。','□ JP1 无帽；无焊桥、立碑、虚焊或元件错位。','□ BGA 外观正常不等于焊接合格，隐藏焊点需电气检查／必要时 X-ray。']
for j,s in enumerate(checks):txt(170,2710+j*83,s,33)
txt(170,3170,'注意：现有 05/06 固件与上位机未验收，焊好 ≠ 已可直接读写。',32,RED)
finish('02_焊接清单与检查.png')
# page 3 BGA full net labels
new('方向放大图：U2 与 LED','仍按第 1 页方向看顶层，不镜像。BGA 下图是载板顶层焊盘视图，不是芯片底视图。',3)
txt(170,350,'U2：TC58NVG1S3HBAI6（3.3V，BGA67）',43,BLUE)
txt(170,425,'定位角 = 左下 A1 角；A1 本身无焊球，不要寻找“第一个圆焊盘”。',34,RED)
Z=3.3;CX=1200;CY=1050
def zxy(x,y):return CX+(x-1650)*Z,CY-(y-1050)*Z
p=FPS['U2']['pads']; xs=sorted(set(q['boardAt'][0] for q in p));ys=sorted(set(q['boardAt'][1] for q in p))
letters={round(q['boardAt'][0],2):q['num'][0] for q in p}
nums={round(q['boardAt'][1],2):q['num'][1:] for q in p}
for x in xs:txt(*zxy(x,ys[-1]+50),letters[round(x,2)],30,BLUE,'mm')
for y in ys:txt(*zxy(xs[-1]+55,y),nums[round(y,2)],30,BLUE,'mm')
def short(net):return {'3V3':'3V3','GND':'GND','NC':'NC','NAND_RYBY_N':'RY/BY#','NAND_WP_N':'WP#','NAND_WE_N':'WE#','NAND_RE_N':'RE#','NAND_CE_N':'CE#','NAND_ALE':'ALE','NAND_CLE':'CLE'}.get(net,net.replace('NAND_',''))
for q in p:
 px,py=zxy(*q['boardAt']);net=short(q['net']);color=RED if net=='3V3' else BLUE if net!='NC' else GRAY
 d.ellipse((px-12,py-12,px+12,py+12),fill=color)
 txt(px,py-28,q['num'],24,color,'ms');txt(px,py+22,net,23,color,'mt')
ax,ay=zxy(xs[0],ys[0]);box(ax-35,ay-38,70,76,None,RED,4);txt(ax-70,ay,'A1 空位 →',31,RED,'rm')
txt(170,1580,'左侧是 A 列，右侧是 K 列；下侧是 1 排，上侧是 8 排。',34)
txt(170,1650,'芯片顶面的定位点／定位角应对准图中左下角；以实物规格书再复核。',33,RED)
txt(170,1720,'不要把数据手册的 Bottom View（底视图）不经转换直接照搬。',33,RED)
txt(170,1840,'LED：三颗方向完全一致',43,BLUE)
box(640,2010,1200,190,'#f0f4f7',BLACK,4)
box(650,2030,240,150,'#c7cdd2',BLACK,4);box(1590,2030,240,150,'#c7cdd2',BLACK,4)
line((1670,1980),(1670,2230),RED,9)
txt(770,1935,'A 阳极（+）',36,BLUE,'mm');txt(1705,1935,'K 阴极（−）',36,RED,'mm')
txt(1240,2100,'D1 绿 / D2 黄 / D3 红',34,BLACK,'mm')
txt(1240,2290,'靠 R23–R25  ←    LED    →  靠右板边／GND',34,BLACK,'mm')
txt(170,2400,'以本板网络为准：左焊盘接限流电阻，右焊盘接 GND。',35)
txt(170,2470,'不同厂家 LED 的脚号／背面图案可能不同，不要只凭“1 脚”判断极性。',33,RED)
txt(170,2540,'焊前可用万用表二极管档确认 A/K；不要假定所有绿点、缺口均同义。',33)
txt(170,2690,'U1：先核对这三个位置，再落焊',43,BLUE)
txt(170,2780,'第 1 页方向下：右下 = 1 脚 GP0；左下 = 40 脚 VBUS。',35)
txt(170,2850,'左侧自下往上第 5 个 = 36 脚 3V3；第 3 个 = 38 脚 GND。',35)
txt(170,2930,'USB 端在下方是按 Pico 脚序推定；合宙实物仍须对照模块丝印／iBOM。',33,RED)
txt(170,3070,'资料依据：最终 EDA 布局、geometry 焊盘坐标、最新 SMT/ORDER BOM。',30,GRAY)
txt(170,3130,'仅提供离线装配辅助，未验证实物模块、BGA 焊接质量或 NAND 读写功能。',30,GRAY)
finish('03_方向与BGA放大.png')
pages[0].save(OUT/'NAND_RAW_READER_v6_焊接打印_A4.pdf','PDF',resolution=300,save_all=True,append_images=pages[1:])
assert len(BOM)==33 and len(FPS)==36
assert BOM['R16']['Value']=='4.7k'
assert all(BOM[x]['MPN']=='CL10A106KP8NNNC' for x in ['C2','C5'])
print('Created 3 A4 pages at 300 dpi; 36 references; 33 SMT values checked.')
for x in OUT.glob('*.pdf'): print(x,x.stat().st_size)
