from core import *
def record(ids,text,result='吻合',origin=APP+' @0x3dff00',test='Codec初始化分支及常量复算'):
    group(ids,test,result,text,origin)
def immediate(d):return int(d.split('#')[-1].rstrip(']'),0) if '#' in d else 0
# 每一个名字的地址来自三处独立量，打印参数 x1/x2，打印参数 w3 的偏移，读回缓冲相同偏移的寄存器地址。
reads={};rlist=dis(A,0x3e2280,0x6dc)
for ix,(addr,_,m,args) in enumerate(rlist):
    if m=='bl' and args=='#0x7486b0':
        off=0x214 if rlist[ix-2][3]=='x1, x21' else immediate(rlist[ix-2][3]);reg=immediate(rlist[ix-1][3]);reads[off]=(reg,addr)
plist=dis(A,0x3e2978,0xfa8);printed={};events=[]
for ix,(addr,_,m,args) in enumerate(plist):
    if m=='mov' and args.startswith('x1, #'):
        reg=immediate(args);loc=immediate(plist[ix+2][3]);param=plist[ix-1][3]
        if param=='x2, x27':ptr=0x3e3d30
        elif param=='x2, x26':ptr=0x3e3d38
        else:ptr=immediate(plist[ix-2][3])+immediate(param)
        label=title(ptr).strip();raw,caller=reads[loc];assert label.startswith('CRUS_ADR_')
        events.append([hex(ptr),label,hex(reg),hex(loc),hex(raw),hex(caller),hex(addr)])
        printed[ptr]=(label,reg,loc,raw,caller,addr)
print('音频读表',len(reads),len(printed),len(events),[(x[1],x[2],x[4])for x in events if x[2]!=x[4]])
assert len(printed)==len(set(x[1] for x in events))==145 and len(events)==147 and all(x[2]==x[4] for x in events)
save('音频名称映射.csv','string_slot name printed_reg buf_off read_reg read_call print_arg',events)
glabels=['CLOCK','INTERFACE','PORT','ROUTE1','ROUTE2','ANALOG_VOL','LHPF','HP_GAIN','SP_GAIN','DRC1_EQ3']
groupcount=Counter();headers=[];groups={};j=0
for off in range(0x3e3930,0x3e3e38,8):
    label=title(off).strip()
    if label.startswith('AUDIO_IC '):headers.append(off)
    if off not in printed:continue
    g=glabels[len(headers)-1];groupcount[g]+=1;txt,reg,loc,raw,caller,addr=printed[off];groups[raw]=g
    rid=name('CODEC',25+j);d=master[rid];j+=1
    correct=(txt==d['meaning'].split('：')[0].split(':')[-1] and reg==raw==int(d['register'],0))
    record(rid,f'{txt} 输出@{addr:#x}={reg:#x}，缓冲+{loc:#x}对应读取@{caller:#x}={raw:#x}。','吻合' if correct else '差异',APP+f' 指针槽@{off:#x}','名字槽→打印参数→读回偏移')
assert all(x[2]=='吻合' for x in tests if x[0].startswith('CODEC-'))
assert len(headers)==10 and len(groups)==145
save('Codec145.csv','rid name group reg name_slot read_buf_off read_call print_arg',[(name('CODEC',i+25),v[0],groups[v[1]],hex(v[1]),hex(k),hex(v[2]),hex(v[4]),hex(v[5])) for i,(k,v) in enumerate(sorted(printed.items()))])
for i,(hdr,g) in enumerate(zip(headers,glabels)):
    chosen=[off for off in printed if hdr<off<(headers+[0x3e3e38])[i+1]]
    n=groupcount[g];assert len(chosen)==n;label=title(hdr).strip()
    detail=f'{g} 标题槽{hdr:#x}→串@{u(A,hdr,8)-BASE:#x}，名槽{min(chosen):#x}..{max(chosen):#x}共{n}项。'
    for rid in [name('MED',1010+i),name('MED',1030+i),name('MED5',1+i),name('CODEC',15+i)]:
        d=master[rid];off=d['file_offset'];good=not off or int(off,0) in [hdr,u(A,hdr,8)-BASE]
        result='差异' if not good or i==0 and rid=='MED-1030' else '限定'
        record(rid,detail+('首组标题后夹有列标题及格式串。' if not i else '仅核分组名数和位置。'),result,APP+f' @{hdr:#x}','标题、独立名槽和打印交叉')
record('MED-1003','145个唯一寄存器名称均以CRUS_ADR_起始，料号未确证。','限定',APP+' @0x3e3930..0x3e3e30','打印名称去重')
record('MED-1004','末标题槽0x3e3d60，末寄存器槽0x3e3e30。0x3e3938..50为列标题等，0x3e3960为格式，原写145名紧密连续有误。','差异',APP+' @0x3e3930..0x3e3e30','逐槽判型')
record('CODEC-0209 CODEC-0210','单独核到SP音量0x429，0x409另属HP。DRC1为0xe80..84，EQ3为0xe3c..50。','吻合',APP+' @0x3e35a0..0x3e38fc','打印参数与读回表')
record('MED-1056',f'批量读取段{len(rlist)}条指令，{len(reads)}个缓冲偏移，147个打印项中的0x400、0x409各被重复打印。','限定',APP+' @0x3e2270..0x3e3920','读回和打印分别计数')
# 取调用点往前，不越过前一调用。遇到非常量定义保持未知，不采信历史传播出来的值。
def args_at(off):
    result={};target=code(A,off,4).strip()
    for pc in range(off-4,off-36,-4):
        inst=dis(A,pc,4)
        if not inst:break
        _,_,op,args=inst[0]
        if op in ('bl','b','ret','blr'):break
        dst=args.split(',')[0]
        if dst not in ('w0','w1') or dst in result:continue
        if op=='mov' and '#' in args:result[dst]=immediate(args)
        elif op=='mov' and args=='w1, w19' and off in (0x3e0150,0x3e015c):result[dst]=3
        else:result[dst]=None
    return result.get('w0'),result.get('w1'),target
def hx(x):return '?' if x is None else hex(x)
calls=rows(ROOT/'analysis/443-data/08c-audio/evidence/crus_write_calls.csv');wrows=[]
for x in calls:
    pc=int(x['call_off']);reg,val,target=args_at(pc);assert target=='bl #0x3dfe80'
    wrows.append((hex(pc),hx(reg),hx(val),groups.get(reg,''),x['reg'],x['val']))
save('音频写调用.csv','call_file reg value dump_group legacy_reg_decimal legacy_value_decimal',wrows)
print('writes',len(wrows),sum('?' not in row[:3] for row in wrows));init={};rawcl=[]
for pc,_,op,arg in dis(A,0x3dff00,0x270):
    if op in ('bl','b') and arg=='#0x3dfe80':
        reg,val,_=args_at(pc);assert val is not None
        for cond in [False,True]:
            if 0x3dff94<=pc<0x3e003c and cond:continue
            if pc>=0x3e00c4 and not cond:continue
            init.setdefault(cond,{})[reg]=val
        rawcl.append((pc,reg,val,op))
assert len(init[0])==len(init[1])==36 and [k for k,v in init[0].items() if init[1][k]!=v]==[0x102,0x500,0x540]
save('AIF双分支.csv','reg arg_ne_3 arg_eq_3 group',[(hex(k),hex(v),hex(init[True][k]),groups.get(k,'')) for k,v in init[False].items()])
assert len(rawcl)==50 and init[0][0x552]==init[1][0x552]==1
wrcheck=[]
for j in range(28,231):
    rid=name('AUD2',j);d=master[rid];pc=int(d['file_offset'],0);reg,val,op=args_at(pc)
    expected=int(d['register'].split(':')[-1],0);sv=int(d['value'],0);oldgrp=d['meaning'].split()[0];newgrp=groups.get(expected,'')
    assert op in ('bl #0x3dfe80','b #0x3dfe80','bl #0x748540')
    equiv=reg==expected and val==sv
    result='差异' if (newgrp and oldgrp!=newgrp or val!=None and not equiv) else '吻合' if equiv and newgrp else '限定'
    assert equiv
    wrcheck.append((rid,hex(pc),hex(reg),hex(expected),hex(val),hex(sv),oldgrp,newgrp,result))
    record(rid,f'文件{pc:#x}，{op}，实参寄存器{hx(reg)}，值{hx(val)}，原组{oldgrp}，按读回表归{newgrp or "未列"}。',result,APP+f' @{pc:#x}','写调用实参→读回表组名')
save('写入203点比对.csv','rid call_file actual_reg old_reg actual_value old_value old_group group_from_dump result',wrcheck)
assert sum(r[-1]=='差异' for r in wrcheck)==137
record('AUD2-0232','0x3e0188的实参为寄存器0xe10，值0x6319。原value仍为未命中，meaning已有纠正。','差异',APP+' @0x3e0188')
record('AUD2-0231','220个传统调用样本中，PORT静态立即数命中数='+str(sum(row[3]=='PORT' for row in wrows))+'，不证明只读。','限定')
record('MED-1050','49个BL加1个尾调用。单一路径均36写，11项时钟和25项接口。','限定')
record('AUD2-0233 MED-0106 AUDMAP-0044 AUDMAP-0045 AUDMAP-0046 AAC-0035 AAC-0036 AAC-0037 AAC-0038','w0≠3与=3两条路径分别写0x102=3/4，0x500和0x540=13/15。分支互斥，不能解作先后切换。','限定')
record('AUD2-0234 AUDMAP-0047 AUDMAP-0048 AAC-0039 AAC-0040 AAC-0041','两路0x504/544=2，507/508/547/548=0x1820，上字节24、下字节32。509/50a及549/54a为0/1。格式待硬件证。','限定')
record('AUD2-0235 AAC-0042 AAC-0043','两档0x519/51a/559/55a=3，0x511/512/551/552=0/1。0x552为末尾跳转写。')
record('AAC-0044 AUDMAP-0049 AUDMAP-0050','初始化先写'+','.join(f'{k:#x}={v:#x}'for k,v in list(init[0].items())[:11]))
record('AAC-0047','13 XOR 15=2，仅bit1不同。')
for j in range(170,208):
    rid=name('CODEC',j);d=master[rid];m=re.search(r'：0x([\da-fA-F]+) = ',d['meaning'])
    if not m:continue
    k=int(m[1],16);record(rid,f'{k:#x}在档位≠3/=3时分别为{init[0][k]:#x}/{init[1][k]:#x}。仅核寄存器和值。','限定')
record('CODEC-0171 CODEC-0184 CODEC-0211 CODEC-0219 AAC-0046','由0x1820拆为24/32，假设两时隙即64 BCLK，则48/96k对应3.072/6.144MHz。未观测物理时钟。','限定')
for j,k,mask,shift in [(2,0x175,15,8),(3,0x172,1023,0),(4,0x173,65535,0),(5,0x174,65535,0),(6,0x176,15,0),(7,0x176,3,6),(9,0x101,7,8),(10,0x101,15,0),(11,0x120,7,8),(12,0x100,3,0),(13,0x179,15,2),(14,0x17a,15,12),(16,0x17a,2047,0)]:
    v=init[0][k];record(name('CPLL',j),f'{k:#x}={v:#x}，右移{shift}与{mask:#x}得到{(v>>shift)&mask:#x}。未验证外设型号及枚举。','限定')
record('CPLL-0008 CPLL-0015 CODEC-0208','若FRATIO=1、REF分频=1、时钟档4=73.728 MHz，8+0/1=8，MCLK1条件解为9.216 MHz。','限定')
print('subject count',Counter(t[2] for t in tests))
