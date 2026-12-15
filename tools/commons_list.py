import urllib.request,urllib.parse,urllib.error,json,time,re,collections,sys
UA={'User-Agent':'ref-research-script/1.0'}
def get(host,**k):
    k.update(format='json',action='query'); u=f'https://{host}/w/api.php?'+urllib.parse.urlencode(k)
    for i in range(5):
        try: return json.load(urllib.request.urlopen(urllib.request.Request(u,headers=UA),timeout=30))
        except urllib.error.HTTPError as e: w=int(e.headers.get('Retry-After') or 5); print('HTTP',e.code,'wait',w); time.sleep(w+1)
        except Exception as e: print('ERR',e); time.sleep(3)
    return {}
Y=lambda p,a,b:[f'{p} in {y}' for y in range(a,b+1)]
cats={'dome':['Taipei Dome']+Y('Construction of the Taipei Dome',2012,2023),
'tpac':['Taipei Performing Arts Center','Construction of the Taipei Performing Arts Center']+Y('Construction of the Taipei Performing Arts Center',2012,2022),
'tmc':['Taipei Music Center','Taipei Music Center under construction'],
'beimen':['North Gate of Taipei City','North Gate Square, Taipei City','Demolition of Zhongxiao Bridge Connection Ramp']}
if __name__=='__main__':
    for t in []and['臺北大巨蛋','臺北表演藝術中心','臺北流行音樂中心','臺北府城北門','忠孝橋 (臺北市)']:
        r=get('zh.wikipedia.org',titles=t,prop='extracts',explaintext=1,redirects=1)
        for p in r.get('query',{}).get('pages',{}).values(): open('/tmp/tpe/wp_'+t+'.txt','w').write(p.get('extract','')); print(t,len(p.get('extract','')))
    out=json.load(open('/tmp/tpe/c.json'))
    for k,cs in cats.items():
        if k in out: continue
        fs={}
        for c in cs:
            r=get('commons.wikimedia.org',generator='categorymembers',gcmtitle='Category:'+c,gcmtype='file',gcmlimit=100,prop='imageinfo',iiprop='extmetadata|size|url',iiurlwidth=1280,iiextmetadatafilter='DateTimeOriginal|LicenseShortName|Artist')
            n=0
            for p in r.get('query',{}).get('pages',{}).values():
                if 'imageinfo' not in p or p['title'] in fs: continue
                i=p['imageinfo'][0];m=i['extmetadata'];v=lambda x:m.get(x,{}).get('value','');n+=1
                fs[p['title']]=dict(title=p['title'],cat=c,date=re.sub('<.*?>','',v('DateTimeOriginal')),lic=v('LicenseShortName'),artist=re.sub('<.*?>','',v('Artist')).strip(),thumb=i.get('thumburl'),page=i['descriptionurl'],w=i['width'],h=i['height'])
            print(k,c,n); time.sleep(3)
        out[k]=list(fs.values()); json.dump(out,open('/tmp/tpe/c.json','w'),ensure_ascii=False)
