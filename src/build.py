import subprocess,re,sys,zlib
def sh(*a): subprocess.run(a,check=True)
def build(region,rom,out,base=0x087F0000,limit=0x1000):
    # the animation step is found by its code, so that it does not need an address per region
    r=open(rom,'rb').read(); a=r.find(bytes.fromhex('027ffb231a400277')); assert a>0 and r[a+0x1a:a+0x20]==bytes.fromhex('ff223523ca54'),'animation step not found'
    a+=0x1e; h,l=int.from_bytes(r[a+2:a+4],'little'),int.from_bytes(r[a+4:a+6],'little'); off=(h&0x7ff)<<12|(l&0x7ff)<<1; off-=(off&0x400000)<<1
    ANIM,MOTION=0x8000000+a,0x8000000+a+6+off
    fl0=r.find(bytes.fromhex('49460f390804')); assert fl0>0; FLOOR=0x8000000+fl0+0xc
    hdr=subprocess.run(['arm-none-eabi-gcc','-E','-dM','-D'+region,'region.h'],capture_output=True,text=True).stdout
    F=dict(re.findall(r'#define ((?:F_|A_MENU)\w+) +(0x\w+)',hdr)); F.setdefault('F_ANIM',hex(ANIM)); F.setdefault('F_FLOOR',hex(FLOOR)); assert region!='EU' or int(F['F_FLOOR'],16)==FLOOR; assert region!='EU' or int(F['F_ANIM'],16)==ANIM and int(F['F_MOTION'],16)==MOTION
    fl=[f'-DUSA_ANIM={ANIM:#x}',f'-DUSA_MOTION={MOTION:#x}',f'-DUSA_FLOOR={FLOOR:#x}','-D'+region,'-mcpu=arm7tdmi','-mthumb','-mthumb-interwork','-Os','-ffreestanding','-fno-builtin','-Wall','-Wextra','-Wno-unused-parameter']
    sh('arm-none-eabi-gcc',*fl,'-c','solo.c','-o','solo.o')
    sh('arm-none-eabi-gcc',*fl,'-x','assembler-with-cpp','-c','hooks.s','-o','hooks.o')
    open('l.ld','w').write(f"SECTIONS {{ .hook_link {F['F_LINKUPD']} : {{ *(.hook_link) }} .hook_unpack {F['F_UNPACK']} : {{ *(.hook_unpack) }} .hook_clash {F['F_CLASH']} : {{ *(.hook_clash) }} .hook_icongfx {F['F_ICONGFX']} : {{ *(.hook_icongfx) }} .hook_iconobj {F['F_ICONOBJ']} : {{ *(.hook_iconobj) }} .hook_anim {F['F_ANIM']} : {{ *(.hook_anim) }} .hook_floor {F['F_FLOOR']} : {{ *(.hook_floor) }} .hook_encounter {F['F_ENCOUNTER']} : {{ *(.hook_encounter) }} .hook_after {F['F_AFTER']} : {{ *(.hook_after) }} .menu0 {int(F['A_MENUTABLE'],16):#x} : {{ *(.menu0) }} .menu1 {int(F['A_MENUTABLE'],16)+4:#x} : {{ *(.menu1) }} .menu4 {int(F['A_MENUTABLE'],16)+16:#x} : {{ *(.menu4) }} .text {base:#x} : {{ *(.text*) *(.rodata*) *(.glue*) }} .data : {{ *(.data*) *(.bss*) }} ASSERT(SIZEOF(.data)==0,\"no data\") }}")
    sh('arm-none-eabi-gcc','-nostdlib','-nostartfiles','-mthumb','-mthumb-interwork','-Wl,-T,l.ld','-o','solo.elf','solo.o','hooks.o','-lgcc')
    d=bytearray(open(rom,'rb').read())
    for s in('.hook_link','.hook_unpack','.hook_clash','.hook_icongfx','.hook_iconobj','.hook_anim','.hook_floor','.hook_encounter','.hook_after','.menu0','.menu1','.menu4','.text'):
        sh('arm-none-eabi-objcopy','-O','binary','-j',s,'solo.elf','sec.bin'); b=open('sec.bin','rb').read()
        o={'.hook_link':int(F['F_LINKUPD'],16),'.hook_unpack':int(F['F_UNPACK'],16),'.hook_clash':int(F['F_CLASH'],16),'.hook_icongfx':int(F['F_ICONGFX'],16),'.hook_iconobj':int(F['F_ICONOBJ'],16),'.hook_anim':int(F['F_ANIM'],16),'.hook_floor':int(F['F_FLOOR'],16),'.hook_encounter':int(F['F_ENCOUNTER'],16),'.hook_after':int(F['F_AFTER'],16),'.menu0':int(F['A_MENUTABLE'],16),'.menu1':int(F['A_MENUTABLE'],16)+4,'.menu4':int(F['A_MENUTABLE'],16)+16,'.text':base}[s]-0x8000000
        if s=='.text': assert set(d[o:o+len(b)])<={0xff,0},'cave not empty'; print('code',len(b))
        if s.startswith('.menu'): assert d[o:o+4]==int(F[{'.menu0':'F_MENUINIT','.menu1':'F_MENUSLIDE','.menu4':'F_MENUKEYS'}[s]],16).to_bytes(4,'little'),'menu table'; assert int.from_bytes(b,'little')&1
        assert o%4==0; d[o:o+len(b)]=b
    open(out,'wb').write(d)
if __name__=='__main__': build(*sys.argv[1:4])
