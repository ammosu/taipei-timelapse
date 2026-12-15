import json,math,glob,os,csv,re,xml.etree.ElementTree as T
from PIL import Image,ImageDraw,ImageFont
S='/tmp/claude-chrome-screenshots-Yz63vW/'
sv={'beimen':(25.0480,121.5110,150,8,{4:'2009-09',9:'2012-05',5:'2014-04',6:'2016-07',7:'2018-12',8:'2022-03'}),
'tmc':(25.05183,121.59754,50,10,{14:'2014-12',15:'2018-11'}),
'tpac':(25.08407,121.52459,335,12,{16:'2009-04',17:'2012-01',18:'2015-03',19:'2016-06',20:'2018-11',21:'2019-08',22:'2022-01'}),
'dome':(25.04138,121.55839,50,12,{23:'2009-11',24:'2012-09',25:'2014-04',26:'2015-01',27:'2017-06',28:'2020-09',29:'2022-10'})}
rows=[]
for k,(la,lo,h,p,m) in sv.items():
    os.makedirs(f'ref/{k}/streetview',exist_ok=True)
    for i,d in m.items():
        f=glob.glob(f'{S}screenshot-*-{i}.jpg')[0]; o=f'ref/{k}/streetview/{d}.jpg'
        Image.open(f).convert('RGB').crop((2,2,1566,617)).save(o,quality=93)
        rows.append([k,o,d,'Google Street View (c) Google, private reference only','Google',f'https://www.google.com/maps/@?api=1&map_action=pano&viewpoint={la},{lo}&heading={h}&pitch={p}'])
os.makedirs('ref/video',exist_ok=True)
for i,n in enumerate(['dome','tmc_tpac','beimen','beimen_plaza']):
    Image.open(glob.glob(f'{S}screenshot-*-{i}.jpg')[0]).convert('RGB').crop((0,0,1327,558)).save(f'ref/video/{n}.jpg',quality=92)
with open('ref/manifest.csv','a') as f: csv.writer(f).writerows(rows)
# OSM -> metres
O={'beimen':(25.04772,121.51121,260),'dome':(25.04242,121.5594,340),'tpac':(25.08518,121.5243,230),'tmc':(25.0525,121.5984,360)}
for k,(la0,lo0,R) in O.items():
    X=lambda a,o:(round((o-lo0)*111320*math.cos(math.radians(la0)),1),round((a-la0)*110780,1))
    els=[]
    if os.path.exists(f'/tmp/tpe/osm_{k}.json') and os.path.getsize(f'/tmp/tpe/osm_{k}.json'):
        for e in json.load(open(f'/tmp/tpe/osm_{k}.json'))['elements']:
            g=e.get('geometry') or [p for m in e.get('members',[]) if m['role']=='outer' for p in m.get('geometry',[])]
            els.append((e['tags'],[(p['lat'],p['lon']) for p in g]))
    else:
        r=T.parse(f'/tmp/tpe/osm_{k}.xml').getroot();N={n.get('id'):(float(n.get('lat')),float(n.get('lon'))) for n in r.iter('node')}
        W={w.get('id'):[N[x.get('ref')] for x in w.iter('nd') if x.get('ref') in N] for w in r.iter('way')}
        for e in r.iter('way'):els.append(({x.get('k'):x.get('v') for x in e.findall('tag')},W[e.get('id')]))
        for e in r.iter('relation'):
            t={x.get('k'):x.get('v') for x in e.findall('tag')}
            if 'building' in t: els.append((t,[p for m in e.findall('member') if m.get('role')=='outer' and m.get('ref') in W for p in W[m.get('ref')]]))
    out=dict(site=k,origin_lat=la0,origin_lon=lo0,axes='x=east m, y=north m',source='(c) OpenStreetMap contributors, ODbL; present-day state',buildings=[],roads=[],rail=[])
    la,lo,h,p,_=sv[k]; out['streetview_camera']=dict(xy=X(la,lo),heading_deg_from_north=h,pitch_up_deg=p,vertical_fov_deg_approx=70,eye_height_m=2.5,note='approximate; panos shift a few metres between years')
    for t,g in els:
        g=[X(*q) for q in g]
        if not g or min(math.hypot(*q) for q in g)>R: continue
        keep={a:t[a] for a in('name','height','building:levels','highway','lanes','width','bridge','layer','railway') if a in t}
        if 'building' in t: out['buildings'].append(dict(**keep,poly=g))
        elif 'railway' in t: out['rail'].append(dict(**keep,line=g))
        elif 'highway' in t and t['highway'] not in('footway','steps','cycleway','path','corridor'): out['roads'].append(dict(**keep,line=g))
    json.dump(out,open(f'ref/{k}/osm_plan.json','w'),ensure_ascii=False,indent=None);print(k,len(out['buildings']),len(out['roads']),len(out['rail']),out['streetview_camera']['xy'])
F=ImageFont.truetype(glob.glob('/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc')[0],20)
for k in O:
    for tag,fs in(('streetview',sorted(glob.glob(f'ref/{k}/streetview/*.jpg'))),('commons',sorted(glob.glob(f'ref/{k}/*.jpg'),key=lambda f:(os.path.basename(f).replace('between_','')[:4],f)))):
        c=4;w=390;hh=270;im=Image.new('RGB',(c*w,-(-len(fs)//c)*hh),(20,20,20));d=ImageDraw.Draw(im)
        for i,f in enumerate(fs):
            q=Image.open(f).convert('RGB');q.thumbnail((w-6,hh-30));x,y=i%c*w,i//c*hh;im.paste(q,(x+3,y+26));d.text((x+4,y+1),os.path.basename(f)[:36],font=F,fill=(255,230,120))
        os.makedirs('out/ref_sheets',exist_ok=True);im.save(f'out/ref_sheets/{k}_{tag}.jpg',quality=88)
