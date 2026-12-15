"""Write the stills manifest consumed by taipei --batch. No photo inputs."""
from views import year
from pathlib import Path
import sys

dates = {
    'beimen': ['1895-07-01', '1903-09-15', '1934-04-15', '1976-09-17', '2009-09-15',
               '2012-05-15', '2014-04-15', *[f'2016-02-{d:02d}' for d in range(7,14)],
               '2016-07-15', '2017-08-03', '2018-12-15', '2022-03-15', '2025-03-01'],
    'dome': ['2009-11-15', '2012-09-15', '2014-04-15', '2015-01-15', '2015-12-15',
             '2017-06-15', '2017-11-27', '2018-09-15', '2019-11-23', '2020-09-15',
             '2022-10-15', '2023-12-02'],
    'tpac': ['2009-04-15', '2012-01-15', '2013-09-11', '2014-08-28', '2015-03-15',
             '2016-06-15', '2016-12-10', '2017-11-11', '2018-11-15', '2019-08-15',
             '2020-10-13', '2022-01-15']
}
street={'beimen':['1895-07-01','1934-04-15','2016-02-09','2022-03-15'],
        'dome':['2014-04-15','2017-06-15','2023-12-02'],
        'tpac':['2014-08-28','2016-12-10','2017-11-11','2022-01-15']}
if __name__=='__main__':
    for site in sys.argv[1:] or dates:
        for date in dates[site]:
            for camera in ['streetview', 'aerial']+(['street'] if date in street[site] else []):
                print(site,format(year(date),'.11f'),camera,Path('out/final',f'{site}_{date}_{camera}.png'))
