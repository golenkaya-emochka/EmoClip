#!/usr/bin/env python3
"""Build native .res without Windows SDK or third-party Python modules."""
import struct as s
from pathlib import Path
import sys

def align(b): return b + b'\0' * (-len(b)%4)
def w(t): return (t+'\0').encode('utf-16le')
def resource(typ, rid, data, lang=0x409, flags=0x1030):
    hdr=s.pack('<HHHHIHHII',0xffff,typ,0xffff,rid,0,flags,lang,0,0)
    return s.pack('<II',len(data),8+len(hdr))+hdr+align(data)

def block(key,value=b'',children=(),text=False):
    data=align(s.pack('<HHH',0,len(value)//2 if text else len(value),int(text))+w(key))+value
    for child in children: data=align(data)+child
    return s.pack('<H',len(data))+data[2:]

ico=Path(__file__).with_name('EmoClip.ico').read_bytes()
zero,kind,count=s.unpack_from('<HHH',ico)
assert zero==0 and kind==1 and count>0
out=resource(0,0,b'',0,0)
group=s.pack('<HHH',0,1,count)
for i in range(count):
    width,height,colors,reserved,planes,bpp,size,offset=s.unpack_from('<BBBBHHII',ico,6+i*16)
    image=ico[offset:offset+size]
    assert len(image)==size
    rid=i+1
    out+=resource(3,rid,image)
    group+=s.pack('<BBBBHHIH',width,height,colors,reserved,planes or 1,bpp,size,rid)
out+=resource(14,101,group)
strings={'FileDescription':'EmoClip - Region Capture','FileVersion':'0.1.7.3','ProductName':'EmoClip','ProductVersion':'0.1.7.3','InternalName':'EmoClip','OriginalFilename':'EmoClip.exe','LegalCopyright':'EmoClip project, 2026'}
table=block('040904B0',children=[block(k,w(v),text=True) for k,v in strings.items()],text=True)
string_info=block('StringFileInfo',children=[table],text=True)
var_info=block('VarFileInfo',children=[block('Translation',s.pack('<HH',0x409,1200))],text=True)
fixed=s.pack('<13I',0xFEEF04BD,0x10000,1,0x70003,1,0x70003,0x3f,0,0x40004,1,0,0,0)
version=block('VS_VERSION_INFO',fixed,[string_info,var_info])
out+=resource(16,1,version)
Path(sys.argv[1]).write_bytes(out)
