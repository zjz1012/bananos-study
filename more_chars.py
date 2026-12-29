"""Build a separate dictation deck, reusing tone-specific clips and stroke paths."""
from pathlib import Path
from collections import Counter
import struct, zipfile

def expand(root):
    paths = set()
    with (root/'paths.bin').open('rb') as f:
        while header := f.read(8):
            cp, n = struct.unpack('<II', header)
            paths.add(chr(cp))
            for _ in range(n):
                f.seek(4*int.from_bytes(f.read(4),'little'),1)
    clips = {}
    with (root/'tones.pcm').open('rb') as f:
        for row in f:
            name, size = row.decode().split()
            data = f.read(int(size))
            if len(data)==int(size) and len(data)>500 and len(set(data))>10:
                clips[name] = data
    freq = Counter()
    used = set()
    for line in (root/'lessons.tsv').read_text().splitlines():
        level, word, *_ = line.split('\t')
        freq.update(word)
        if len(word)==1 and level!='0':
            used.add(word)
    preferred = {}
    with zipfile.ZipFile("out/uni.zip") as z:
        for row in z.open("Unihan_Readings.txt"):
            if b"\tkMandarin\t" in row:
                cp,_,py=row.decode().split("\t")
                preferred[chr(int(cp[2:],16))]=py.split()[0]
    options = {}
    for line in (root/'cedict.tsv').read_text().splitlines():
        word,trad,py,num,en,proper = line.split('\t')
        if len(word)!=1 or word in used or word not in paths or num not in clips:
            continue
        try:
            code=word.encode('gb2312')
        except UnicodeError:
            continue
        if len(code)!=2 or code[0]<176:
            continue
        options.setdefault(word,[]).append((proper,py,num,en))
    with (root/'lessons.tsv').open('a') as dst,(root/'zh.pcm').open('ab') as audio:
        for word in sorted(options,key=lambda k:(k.encode('gb2312')[0]>215,-freq[k],k)):
            if len(used)>=3500: break
            _,py,num,en=min(options[word],key=lambda r:(r[1]!=preferred.get(word),r[0],r[2].endswith("5")))
            data=clips[num]
            print(7,word,py,en,num[:-1],num[-1],audio.tell(),len(data),sep='\t',file=dst)
            audio.write(data)
            used.add(word)
    print("Unique dictation characters:",len(used))
    assert len(used)==3500

if __name__=='__main__':
    expand(Path('out/package/store/apps/study'))
