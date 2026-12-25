"""Small synthetic schedule for deterministic CI, independent of the HFCC host."""
from zipfile import ZipFile, ZIP_DEFLATED
with ZipFile('build/sample.zip', 'w', ZIP_DEFLATED) as z:
    rows = ['; B26 fixture']
    for i in range(120):
        freq = [6020,7305][i] if i<2 else 9000+i
        lang = 'Pol' if i < 2 else 'Eng'
        site = 'SZG' if i != 1 else 'URU'
        rows.append(f'{freq:5} 2000 2100 28N                            {site}  500 315       0 218 1234567 251026 280327 D  8180 {lang}        CHN CRI RTC  1636')
    z.writestr('B26all00.TXT','\r\n'.join(rows))
    z.writestr('language.txt','Pol Polish\nEng English')
    z.writestr('admin.txt','CHN China')
    z.writestr('site.txt','SZG Shijiazhuang                   CHN 38N04 114E28\nURU Urumqi                         CHN 43N35 087E30')
    z.writestr('broadcas.txt','CRI China Radio International')
