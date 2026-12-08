"""Original project glyphs; optional regeneration with Python 3 and Pillow."""
from pathlib import Path
from PIL import Image, ImageDraw
out = Path(__file__).resolve().parent
def draw(name, kind, level=4, state='idle'):
    im=Image.new('RGBA',(128,128)); d=ImageDraw.Draw(im)
    d.rounded_rectangle((2,2,125,125),radius=29,fill='#1e3445')
    white='#f4fbfc'; green='#75e2b2'
    if kind=='battery':
        d.rounded_rectangle((17,40,102,91),9,outline=white,width=6)
        d.rounded_rectangle((103,53,111,77),3,fill=white)
        widths=(4,14,27,41,61)
        colors=('#d83b36','#ed8c25','#e1c72a','#90c940','#309537')
        if state!='unknown': d.rectangle((26,49,26+widths[level],82),fill=colors[level])
        if state=='ac': d.ellipse((81,4,121,43),fill='#147555');d.line((89,23,113,23),fill=white,width=5);d.line((101,11,101,35),fill=white,width=5)
        if state=='out': d.polygon([(86,9),(113,9),(100,31)],fill='#ffc36e')
        if state=='unknown': d.line((42,65,76,65),fill=white,width=6)
    elif kind=='balanced':
        green='#71baff'
        d.line((63,27,63,97),fill=white,width=8);d.line((25,43,100,43),fill=green,width=7)
        for x in (33,91):d.polygon([(x,47),(x-16,72),(x+16,72)],fill=green)
        d.line((42,98,84,98),fill=white,width=7)
    elif kind=='performance':
        d.arc((18,29,110,119),180,360,fill=white,width=10)
        d.line((63,78,91,48),fill='#ed8c25',width=10)
        d.ellipse((54,68,73,87),fill=white)
    elif kind=='saver':
        d.polygon([(23,83),(26,56),(46,36),(106,22),(94,71),(71,92),(38,97)],fill=green)
        d.line((24,108,83,51),fill=white,width=7)
    else:
        for x in (33,63,93):d.ellipse((x-7,57,x+7,71),fill=white)
    im.save(out/(name+'.ico'),sizes=[(16,16),(20,20),(24,24),(32,32),(48,48),(64,64),(128,128)])
for kind in ('balanced','saver','performance','other'):draw(kind,kind)
draw('battery','battery')
draw('unknown','battery',0,'unknown')
for i,state in enumerate(('idle','ac','out')):
    for level in range(5): draw(f'pack{5*i+level}','battery',level,state)
