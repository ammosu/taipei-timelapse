"""Export coordinates and level/lane counts only. OSM contributors, ODbL."""
import json,pathlib
pathlib.Path('data').mkdir(exist_ok=True)
for site in ('beimen','dome','tpac'):
    plan=json.loads(pathlib.Path('ref',site,'osm_plan.json').read_text())
    with open('data/'+site+'.plan','w') as out:
        for kind,shape,key in [('buildings','poly','building:levels'),('roads','line','lanes'),('rail','line','layer')]:
            for index,feature in enumerate(plan[kind]):
                coords=feature[shape]
                if shape=='poly' and coords[-1]==coords[0]:coords=coords[:-1]
                try:n=int(feature.get(key,0))
                except ValueError:n=0
                print(kind[0] if kind!='rail' else 't',index,n,len(coords),*(c for xy in coords for c in xy),file=out)
