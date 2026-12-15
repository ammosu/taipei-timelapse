import json,re,time,urllib.request,urllib.error,os,csv
d=json.load(open('/tmp/tpe/c.json'))
PICK={
'beimen':['between 18','between 19','1934','1961-10','North Gate of Taipei City view from Yanping South Road 20080805a','North Gate, MTC 702-AB','West Side of Old Taipei City North Gate','North-Gate-01','North-Gate-02','Taipei North Gate, 2014','20160209-001','20160209-003','20160209-008','20160209-016','20160209-023','20160209-030','20160209-037','20160209-043','North Side of Old Taipei City North Gate','TaipeiNorthGate S62','North Gate Square 20170803','National Taxation Bureau of Taipei 20170805','West Taipei Cityscape','North Gate and Taipei Commerce Building 20190813','North Gate Square & National','North Gate of Taipei City 20240225','North Side of Taipei City North Gate 20240626'],
'dome':['Taipei Dome 20140729','(15277003026)','20150918a','20150918b','Taipei-Dome-01','20160422','Aussichtsplattform auf Sun Yat Sen Memorial 2','Station Exit 5 20160715','CTS Media Park and Taipei Dome 20170502','Taipei 101 November 2017','忠孝東路側 20171031','Exit 5 20180929','Taipei Dome site 201911','Construction of the Taipei Dome 20200621','松山菸廠鳥瞰','Former Songshan Tobacco','Gate 6, Taipei Dome','Gate 1, Taipei Dome','Taipei dome.png','Taipei Dome and Sun Yat-sen Memorial Hall.jpg'],
'tpac':['Jiantan Station 20120502','20140828','construction 20160306','zebra crossings 20161210','TPAC Globe Playhouse and bus stops','20171111a','20171111b','site 20190217','site 20190629','aerial photograph 202010','20210402','20221127','20221215.jpg','07.23 (2)','bus shelters 20230730'],
'tmc':['construction site 20150830','(33130744461)','Concert Hall 20181222','建築透視圖','Taipei Music Center Concert Hall.jpg','aerial photography.jpg','panorama','晚間景象A','文化館 08','文化館 07']}
rows=[]
for k,ps in PICK.items():
    os.makedirs(f'ref/{k}',exist_ok=True)
    for p in ps:
        m=[f for f in d[k] if p in f['title'] or f['date'].startswith(p)]
        if not m: print('MISS',k,p);continue
        f=m[0]; y=re.search(r'(20\d\d)[-]?(\d\d)?[-]?(\d\d)?',f['title']) if f['date'].startswith('Taken') else None
        dt=re.sub(r'[^\w-]+','_',f['date'])[:24].strip('_') or 'undated'
        if y: dt='-'.join(x for x in y.groups() if x)
        n=f"ref/{k}/{dt}_{re.sub(r'[^A-Za-z0-9]+','-',f['title'][5:].rsplit('.',1)[0])[:40].strip('-')}.jpg"
        url=f['thumb']
        if not os.path.exists(n):
            for i in range(5):
                try: b=urllib.request.urlopen(urllib.request.Request(url,headers={'User-Agent':'ref-research-script/1.0'}),timeout=40).read(); open(n,'wb').write(b); break
                except urllib.error.HTTPError as e: w=int(e.headers.get('Retry-After') or 10); print(e.code,w); time.sleep(w+1)
                except Exception as e: print(e); time.sleep(4)
            time.sleep(1.5)
        rows.append([k,n,f['date'],f['lic'],f['artist'],f['page']])
        csv.writer(open('ref/manifest.csv','w')).writerows([['site','file','date','license','author','source']]+rows)
    print(k,len([r for r in rows if r[0]==k]))
