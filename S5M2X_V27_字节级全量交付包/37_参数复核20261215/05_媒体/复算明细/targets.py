"""主表→本地静态反编译入口。指针和字符串地址不当作代码。"""
from core import *
targets={};pb0=u(P,0x28,8);assert pb0==0x11f416000
def tgt(ids,off,topic,module='app'):
    b={'app':A,'rtos':R,'pb3':P,'pb1':p1}[module];assert 0<off<len(b) and off%4==0
    if not dis(b,off,4) or dis(b,off,4)[0][2]=='udf':print('无指令',hex(off),ids);return
    for rid in ids.split():
        assert rid in master,rid;targets[rid,module,hex(off)]=topic
p1=(PLAIN/'07_postboot1_r.bin').read_bytes()
def ids(pre,a,b):return ' '.join(name(pre,i) for i in range(a,b+1))
for rid,d in master.items():
    if rid.startswith(('VAV-','VCL2-','VCLVT-')) and re.search(r'ctor|#slot|\.slot|\.D[01]|\.factory|factory\.|noop_helpers',d['meaning'],re.I):
        for s in re.findall(r'0x[1][1][fF][0-9a-fA-F]{6}',d['meaning'].split('；')[0]):
            if 0<(off:=int(s,0)-pb0)<0x510000:tgt(rid,off,d['meaning'].split('：')[0][:60],'pb3')
for rid,off,why in [('MF4-0027 MF4-0028 MF4-0035 MF4-0036 MF4-0043 MF4-0044',0x54f950,'quality code→RecMode'),('DEEP-05-0017 MF4-0001 MF4-0008 MF4-0009 MF4-0010 MED-0035 MED-0036',0x83bcc0,'查容器和行key'),('DEEP-05-0018 MED-0035 MF4-0037 MF4-0038',0x83ccf0,'T0 getter及默认值'),('DEEP-05-0012',0x83cd20,'T1 getter候选'),('DEEP-05-0019 DEEP-05-0014',0x83cf10,'T1b字段索引位置'),('DEEP-05-0015',0x83c560,'辅助表'),('DEEP-05-0015',0x83cb54,'辅助表2'),('DEEP-05-0013',0x83cc34,'T4'),('DEEP-05-0013',0x83cccc,'T3'),('DEEP-05-0013',0x83cf28,'T2'),('MF4-0025 MF4-0044 VID-0004',0x149fc0,'RCP名字消费者'),('VID-0011 VID2-0017',0x141050,'参数分派'),('VID-0017 VID2-0015',0x141000,'ABC物化'),('VID-0032 VID-0035 VID2-0074 VID2-0082',0x151270,'码率预算'),('VID2-0075',0x151390,'参数校验'),('VID2-0068',0x150aa0,'编码上下文'),('VID2-0071',0x1519c0,'预算来源'),('VID2-0072',0x151a70,'flag来源'),('VID-0044 VID-0049',0xfd68fc,'RCM 快照输出'),('MED-0075 MED-0076',0x97e190,'裁剪结构读者'),('MED-0077',0x98b440,'几何提交候选'),('FMT-0015 FMT-0016 FMT-0023 FMT-0024',0x101d5e0,'VIF格式构造'),('FMT-0016',0x105d2f0,'矩形寄存器'),('MED-0061 FMT-0008',0x105e0b0,'显示位置'),('FMT-0017 FMT-0018',0x105cc00,'输入几何与行跨度'),('MED-0078',0x1067410,'层扩展字段'),('MED-0078',0x105cb00,'层数据格式'),('AUDMAP-0070',0x3d7e20,'AVIO 控制寄存器打印'),('AUDMAP-0070',0x3d7848,'AVIO 读取'),('MED-0101 AUD2-0007 AUD2-0008 AAC-0054',0x3dbe20,'AVIO通道'),('AUDMAP-0051 CPLL-0025 AAC-0045 AAC-0048',0x3d4db0,'AIF时钟/格式候选'),('AAC-0056 MED-0026 MED-0117',0x9abdd0,'AUD_IN任务入口'),('MED-0027 MED-0117',0x9af8a0,'AUD_OUT任务入口'),('AAC-0035 AAC-0047 CPLL-0009 CPLL-0016 AUDMAP-0051 CODEC-0213',0x3dff00,'Codec初始化两档分支'),('MED-1004 MED-1056 CODEC-0209 CODEC-0210',0x3e21fc,'Codec寄存器读回层'),('MED-1051 AUD2-0232',0x3e0170,'EQ初始化'),('MED-1052',0x3e1120,'ROUTE1写入'),('MED-1053',0x3e0620,'0x400寄存器组'),('MED-1054 MED4-0012',0x748cf0,'音量输出'),('MED-1055',0x3e1820,'模拟音量与DRC'),('MED-0105 AUDMAP-0041',0x748540,'音频芯片控制帧'),('MED-0105',0x7486b0,'音频芯片读取'),('AUDMAP-0043',0x7f3d50,'IOS音频传输'),('AUDMAP-0043',0x1005370,'IOS设备选择')]:tgt(rid,off,why)
for rid,d in master.items():
    if d['stage'].endswith(' CODE') or rid in ids('AUD2',236,239).split():tgt(rid,int(d['file_offset'],0),d['meaning'].split('：')[0][:60])
    if rid.startswith('MED5-') and (m:=re.search(r'file (0x[\da-fA-F]+)',d['meaning'])) and 11<=int(rid[-4:])<=35:tgt(rid,int(m[1],0),d['value'][:60])
for rid,off,why in [('AAC-0005 AAC-0008 AUDMAP-0062',0x14b070,'输入帧长度'),('AAC-0010 AAC-0011 AAC-0012 MED-0112',0x14b180,'输出帧长度'),('AAC-0018',0x14b260,'音频编码间隔'),('AAC-0049 AAC-0050',0x14ad10,'音频码率'),('AAC-0051',0x14af30,'音频采样率'),('AAC-0051',0x14afe0,'音频采样率包装'),('AAC-0055 AAC-0024',0x148180,'音频初始化结构赋值'),('AAC-0033 AAC-0021',0x147a20,'音频PTS'),('AAC-0014 AAC-0015',0x1877e8,'帧长调用点'),('AAC-0013',0x1336f4,'输入长度调用点'),('VID-0068 VID2-0135',0x1e6970,'逐帧头消费'),('VID-0059 VCLF-0009',0x180530,'码流环构造'),('VID-0061 VCLF-0009',0x180580,'读指针'),('VID-0060 VCLF-0009',0x1805f0,'写指针'),('VID-0062 VID-0070',0x176680,'三个环形缓冲'),('VCLF-0013 VID-0067',0x1e1270,'逐帧头'),('VCLF-0006',0x3cd2b0,'changeRate'),('VCLF-0007',0x3cef60,'insertIDR'),('VID2-0133',0x1862b0,'封装参数')]:tgt(rid,off,why,'pb3')
for i in [64,66]:tgt(name('MISC',i),int(master[name('MISC',i)]['file_offset'],0),'字体消费者','pb1')
tgt('MED-0119 AUD2-0014 AUD2-0015',0x12320,'任务迭代点','rtos')
for loc,label in [(0x14b480,'声道枚举'),(0x14b500,'量化位数'),(0x14b2f0,'编码格式')]:tgt('AAC-0055',loc,label,'pb3')
save('../targets.csv','rid module offset topic',[(*key,val) for key,val in targets.items()]);print(len(targets),len(set(x[1:] for x in targets)))
