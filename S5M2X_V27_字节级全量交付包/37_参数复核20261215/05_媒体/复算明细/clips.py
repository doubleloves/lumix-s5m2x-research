"""ISO BMFF box tree -> sample tables -> NAL units. No image or audio extraction."""
from core import *
def ue_gen(rbsp):
    bits=''.join(f'{v:08b}' for v in rbsp.replace(b'\x00\x00\x03',b'\x00\x00'))
    while bits:
        n=bits.index('1');yield int(bits[n:n+n+1],2)-1;bits=bits[2*n+1:]
def avc(data):
    length=int.from_bytes(data[6:8],'big');s=data[8:8+length];sps=ue_gen(s[4:]);next(sps);chroma=next(sps);assert chroma!=3
    luma=8+next(sps);chroma_depth=8+next(sps);assert luma==chroma_depth
    pps=data[8+length+3:];assert pps[0]&31==8
    bits=''.join(f'{v:08b}' for v in pps[1:6]);
    for _ in range(2):bits=bits[2*bits.index('1')+1:]
    return (data[1],data[2],data[3],chroma,luma,'CABAC' if bits[0]=='1' else 'CAVLC')
tracks=[];frames=[]
def analyse(p):
    buf=get(p)
    def val(pos,n=4):return int.from_bytes(buf[pos:pos+n],'big')
    def boxes(begin,end):
        while begin+8<=end:
            size=val(begin) or (end-begin);kind=buf[begin+4:begin+8].decode('latin1');skip=8
            if size==1:size=val(begin+8,8);skip=16
            assert skip<=size<=end-begin,(kind,size,end-begin)
            yield kind,(begin+skip,begin+size);begin+=size
    def one(ext):return dict(boxes(*ext))
    def md(box):
        i=box[0];v=buf[i];idx=i+12+8*v;return val(idx),val(idx+4,4+4*v)
    root=one((0,len(buf)));ft,end=root['ftyp'];brand=buf[ft:ft+4].decode().strip();compat=buf[ft+8:end].decode().strip();moov=one(root['moov']);ts,dur=md(moov['mvhd']);sec=dur/ts
    print(p.name,len(buf),sec,8*len(buf)/sec/1e6,brand,compat)
    for num,trak in enumerate([v for k,v in boxes(*root['moov']) if k=='trak'],1):
        media=one(one(trak)['mdia']);stbl=one(one(media['minf'])['stbl']);ts,dur=md(media['mdhd']);dd=dur/ts
        i=stbl['stsd'][0]+8;tag=buf[i+4:i+8].decode();sz=stbl['stsz'][0]+4;fixed=val(sz);n=val(sz+4)
        sizes=[fixed]*n if fixed else list(struct.unpack_from('>'+str(n)+'I',buf,sz+8));total=sum(sizes)
        off=stbl['stts'][0]+4;timings=list(struct.iter_unpack('>II',buf[off+4:off+4+8*val(off)]));assert sum(a*b for a,b in timings)==dur and sum(a for a,b in timings)==n
        csz=8 if 'co64' in stbl else 4;c0=stbl['co64' if csz==8 else 'stco'][0]+4
        chunks=[val(c0+4+csz*j,csz) for j in range(val(c0))]
        sc=stbl['stsc'][0]+4;scmap=dict((k,v) for k,v,_ in struct.iter_unpack('>III',buf[sc+4:sc+4+val(sc)*12]))
        n0=0;per=0;lo,hi=root['mdat'];params='';sync=[];types=Counter();idr=0;allintra=0;length=0
        if tag in ('avc1','hvc1'):
            ww=val(i+32,2);hh=val(i+34,2);cc=one((i+86,i+val(i)));k1,k2=cc['avcC' if tag=='avc1' else 'hvcC'];data=buf[k1:k2]
            if tag=='avc1':
                pf,co,lev,chr_,dep,entropy=avc(data);length=(data[4]&3)+1
            else:
                pf,co,lev,chr_,dep,entropy=data[1]&31,'-',data[12],data[16]&3,(data[17]&7)+8,'-';length=(data[21]&3)+1
            params=f'{ww}x{hh},fps={n/dd:.6f},profile={pf},compat={co},level={lev},chroma={chr_},depth={dep},entropy={entropy},length={length},visual_depth={val(i+82,2)}'
            if 'colr' in cc:
                a,b=cc['colr'];params+=',colr='+buf[a:a+4].decode()+str(struct.unpack_from('>3H',buf,a+4))+(f',full={buf[a+10]>>7}' if b-a>10 else '')
            if 'stss' in stbl:
                pos=stbl['stss'][0]+4;sync=list(struct.unpack_from('>'+str(val(pos))+'I',buf,pos+4))
        elif tag=='lpcm':
            assert val(i+16,2)==2
            hz=struct.unpack_from('>d',buf,i+40)[0];ch=val(i+48);bits=val(i+56);bs=val(i+64);samples=val(i+68)
            params=f'v2 {hz:g}Hz ch={ch} depth={bits} packet={bs}/{samples}'
            assert hz==ts and ch*bits*n==8*total
        elif tag=='mp4a':
            a,b=one((i+36,i+val(i)))['esds'];esz=buf[a:b];j=esz.index(b'\x05\x02')+a;dsi=val(j+2,2);rate=[96000,88200,64000,48000,44100,32000][dsi>>7&15]
            params=f'AOT={dsi>>11},DSI={dsi:#x},{rate}Hz ch={dsi>>3&15} max/avg={val(j-8)}/{val(j-4)}'
        for j,loc in enumerate(chunks,1):
            per=scmap.get(j,per);assert per>0 and lo<=loc<hi
            if length:
                for m in range(n0,n0+per):
                    end=loc+sizes[m];slices=set();vcl=set()
                    while loc<end:
                        size=val(loc,length);loc+=length;assert 0<size<=end-loc
                        if tag=='avc1':
                            nt=buf[loc]&31
                            if nt in (1,5):
                                vcl.add(nt);g=ue_gen(buf[loc+1:loc+15]);next(g);slices.add('PBIsp'[next(g)%5])
                        else:
                            nt=(buf[loc]>>1)&63
                            if nt<32:vcl.add(nt)
                        loc+=size
                    assert loc==end and len(vcl)==1
                    nt=next(iter(vcl));types[nt]+=1
                    key=nt in ((5,) if tag=='avc1' else (19,20));idr+=key;allintra+=slices=={'I'}
                    frames.append((p.name,m+1,sizes[m],int(not sync or m+1 in sync),nt,int(key),''.join(sorted(slices))))
            else:loc+=sum(sizes[n0:n0+per])
            n0+=per;assert loc<=hi
        assert n0==n
        if types:params+=f',VCL={dict(types)},AVC_I_only={allintra}'
        tracks.append((p.name,num,brand,compat,len(buf),sec,round(len(buf)*8/sec,3),tag,n,ts,dur,dd,str(timings),total,min(sizes),max(sizes),round(total*8/dd,3),len(chunks),chunks[0],chunks[-1],len(sync),sorted(set(v-u for u,v in zip(sync,sync[1:]))),idr,params))
        if num<=2 or num==6:print(tracks[-1][7:])
files=[ROOT/'work/videos'/s for s in ('P1074915.MP4','P1061690.MOV','P1061691.MOV')]
for path in files:analyse(path)
save('样片逐轨.csv','file track major compatible bytes mvhd_seconds gross_bps entry sample_count timescale duration seconds stts sample_bytes min_B max_B sample_bps chunks first_offset last_offset stss_count sync_deltas idr_frames parsed_fields',tracks)
save('视频逐帧.csv','file frame size_B sync vcl_nal_type idr avc_slice_type',frames)
assert len(tracks)==14 and len(frames)==1530 and all(z[3]==z[5] for z in frames)
assert [t[8] for t in tracks if t[7]=='lpcm']==[408408]*4+[432432]*4
assert [t[22] for t in tracks if t[7] in ('avc1','hvc1')]==[25,510,18]
S=[rel(x) for x in files]
def clip(ids,j,details,result='吻合'):
    group(ids,'BMFF盒、采样表及逐帧NAL复算',result,details,S[j])
facts=['mp42 与 mp42/avc1，45444871 B，mvhd=2252250/180000=12.5125 s。',
       'avc1 1920×1080。VisualSampleEntry depth=24，SPS每分量8 bit。',
       'avcC profile/compat/level=100/0/42，NAL长度宽4，PPS=CABAC。',
       '750×3003@180000=59.940060 fps，25个同步点全部NAL类型5，间隔30帧。',
       '42757883 B，min/max=948/316690 B，27.337707 Mbps。',
       'nclx 1/1/1 full=0。',
       '45444871×8/12.5125=29.055662 Mbps。',
       'DSI=0x1190，AAC-LC，48 kHz双声道，ESDS max/avg均128000 bps。',
       '589×1024=603136，196108 B / 12.565333 s=124856.537 bps。',
       '两轨各25块。视频首末偏移2490880与43751204。',
       'qt/pana，169213968 B，810810/90000=9.009 s。',
       'hvc1 3840×2160。',
       'hvcC profile=2 level=153 chroma=1 depth=10。',
       '270×3003@90000，29.970030 fps，18个sync均为NAL类型20，间隔15。',
       '161532824 B，min/max=355480/1210029 B，143.441291 Mbps。',
       '4条lpcm各432432×3 B，48 kHz单声道24 bit，各1.152 Mbps。另有tmcd。',
       '169213968×8/9.009=150.262154 Mbps。',
       'qt/pana 1920×1080 AVC 217334223 B，精确时长8.5085 s。',
       'avcC 122/16/42，长度宽4，SPS 4:2:2 10 bit，PPS=CAVLC。',
       '510×3003@180000，510帧均NAL类型5、I片。199454647×8/8.5085=187.534486 Mbps，旧187.55来自先截时长。',
       '4条lpcm共4.608 Mbps，整文件217334223×8/8.5085=204.345511 Mbps，原204.36使用8.508 s。']
for i,text in enumerate(facts,1):clip(name('VID',1000+i),0 if i<=10 else 2 if i<=17 else 1,text,'差异' if i>=20 else '吻合')
clip('DEEP-05-0029',0,'30×3003/180000=0.5005 s，原写1 s有误。25个IDR均按此间隔。','差异')
clip('MED-0030',2,facts[13]);clip('MED-0031',1,'无stss。510帧逐帧全为AVC NAL类型5，所有slice为I。')
clip('MED-0111',0,facts[8]+' '+facts[7])
clip('MED-0112',0,'每帧实算332.951 B，标称128000/375=341.333 B。平均低2.46%，范围265..458 B。','限定')
clip('MED-0113',1,'4条lpcm，v2扩展头每条48kHz 24bit 1ch。每轨408408×3=1225224 B，不能外推到另一MOV。')
