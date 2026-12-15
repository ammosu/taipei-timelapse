"""Local QA only. Reference photos never enter the renderer or distributable data."""
import calendar,datetime,sys,pathlib
from PIL import Image
P=pathlib.Path
def year(s):
    parts=list(map(int,s.split('-')))
    if len(parts)==2:parts.append(15)
    dt=datetime.date(*parts)
    return dt.year+((dt-datetime.date(dt.year,1,1)).days+.5)/(366 if calendar.isleap(dt.year) else 365)
def compare(site):
    for p in sorted(P('ref',site,'streetview').glob('*.jpg')):
        label=f'{site}_{p.stem}'
        image=P('build/qa',label+'.png')
        if mode=='list':
            print(site,year(p.stem),'streetview',image)
        elif mode=='join':
            P('out/compare').mkdir(parents=True,exist_ok=True)
            with Image.open(p) as photo, Image.open(image) as render:
                w,h=photo.size
                result=Image.new('RGB',(2*w+4,h),(20,20,20))
                result.paste(photo)
                result.paste(render.resize((w,h),Image.Resampling.LANCZOS),(w+4,0))
                result.save('out/compare/'+label+'.jpg',quality=94)
                result.thumbnail((1720,520))
                result.save('build/qa/'+label+'.jpg',quality=91)
if __name__=='__main__':
    mode=sys.argv[1]
    for s in sys.argv[2:]:compare(s)
