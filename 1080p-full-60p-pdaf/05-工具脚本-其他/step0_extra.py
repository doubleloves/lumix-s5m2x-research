import sys, json, time
sys.path.insert(0, 'work/el3warm')
import el3warm
cam = el3warm.Cam(logpath='work/round11/step0_extra.log', cap48=120, timeout=2.0) if False else el3warm.Cam(logpath='work/round11/step0_extra.log', cap48=120)
addrs = {
 'ctx6f8_u32': 0x4_15C0C8D8, 'ctx6fc_u32': 0x4_15C0C8DC,
 'F8E8': 0x4_16D2F8E8, 'class_F8E4': 0x4_16D2F8E4,
 'cam16a0': 0x4_172BDA80, 'camD9C_u16': 0x4_172BD17C,
 'D4': 0x4_15C893D4, 'status98': 0x4_15C89470, 'status9C': 0x4_15C89474,
 'statusB8': 0x4_15C89490, 'statusC0': 0x4_15C89498,
 'status6C_6F': 0x4_15C89444, 'statusB4_B7': 0x4_15C8948C,
 'cam17E4': 0x4_172BDBC4, 'camAA0': 0x4_172BCE80,
 'P1_lens528': 0x4_172BFB48, 'cam2F44_47': 0x4_172BF324,
 'tag2F38_3B': 0x4_172BF318, 'tag2F3C_3F': 0x4_172BF31C,
 'sdm10_8C': 0x4_1EAF9FEC, 'sdm10_8E_90': 0x4_1EAF9FEE,
 'T0_0': 0x4_1EAD4810,
 'eep188D8': 0x4_0F8888D8, 'eep188DC': 0x4_0F8888DC,
 'lens4': 0x4_172BF624, 'lens44': 0x4_172BF664,
 'lastframe': 0x4_10FA3B430, 'HDRptr': 0x4_15C21A70,
 'camA_eSM': 0x4_172BDB24, 'camB_eSM': 0x4_172BDB74,
 'rate_src_u32': 0x4_15C209A4,
}
out={}
for k,a in addrs.items():
    try:
        v=cam.read48(a)
        out[k]={'addr':hex(a),'hex':v.hex(),'u32':int.from_bytes(v,'little')}
    except Exception as e:
        out[k]={'addr':hex(a),'err':str(e)}
        break
# HDR ptr deref +0xAC
if 'HDRptr' in out and 'u32' in out['HDRptr']:
    p=out['HDRptr']['u32']+0xAC
    try:
        v=cam.read48(p); out['HDR_AC']={'addr':hex(p),'hex':v.hex(),'u32':int.from_bytes(v,'little')}
    except Exception as e:
        out['HDR_AC']={'err':str(e)}
out['n48']=cam.n48
json.dump(out, open('work/round11/step0_extra.json','w'), indent=1, ensure_ascii=False)
for k,v in out.items():
    if isinstance(v,dict): print(k, v.get('addr',''), v.get('hex',''), v.get('err',''), hex(v.get('u32',0)) if 'u32' in v else '')
print('n48=',cam.n48)
